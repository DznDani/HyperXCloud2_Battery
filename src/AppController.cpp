#include "AppController.h"

#include "TrayIconGenerator.h"
#include "WinDwmHelper.h"

#include <QAction>
#include <QApplication>
#include <QColorDialog>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QEvent>
#include <QMenu>
#include <QMetaObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QSystemTrayIcon>
#include <QTimer>
#include <QUrl>
#include <QWindow>

#include <algorithm>

AppController::AppController(const FontFamilies& fonts, QObject* parent)
    : QObject(parent)
    , m_fonts(fonts)
    , m_settingsManager(QCoreApplication::applicationDirPath() + QStringLiteral("/settings.xml"))
{
    m_settings = m_settingsManager.load();
    m_offlineIcon = loadOfflineTrayIcon();

    setupTray();
    setupRefreshTimer();
}

AppController::~AppController()
{
    if (m_pollThread.joinable()) {
        m_pollThread.join();
    }
    destroyUi();
    if (m_trayIcon != nullptr) {
        m_trayIcon->hide();
    }
}

void AppController::setupTray()
{
    m_trayMenu = new QMenu();
    QAction* openAction = m_trayMenu->addAction(QStringLiteral("Open"));
    QAction* settingsAction = m_trayMenu->addAction(QStringLiteral("Settings"));
    QAction* refreshAction = m_trayMenu->addAction(QStringLiteral("Refresh"));
    m_trayMenu->addSeparator();
    QAction* exitAction = m_trayMenu->addAction(QStringLiteral("Exit"));

    connect(openAction, &QAction::triggered, this, [this]() {
        showWindow(0);
        refreshNow();
    });
    connect(settingsAction, &QAction::triggered, this, [this]() {
        showWindow(1);
    });
    connect(refreshAction, &QAction::triggered, this, [this]() {
        refreshNow();
    });
    connect(exitAction, &QAction::triggered, this, &AppController::requestQuit);

    m_trayIcon = new QSystemTrayIcon(m_offlineIcon, this);
    m_trayIcon->setToolTip(QStringLiteral("No headset device detected."));
    m_trayIcon->setContextMenu(m_trayMenu);

    connect(m_trayIcon, &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::DoubleClick) {
            showWindow(0);
            refreshNow();
        }
    });

    m_trayIcon->show();
}

void AppController::setupRefreshTimer()
{
    if (m_refreshTimer == nullptr) {
        m_refreshTimer = new QTimer(this);
        connect(m_refreshTimer, &QTimer::timeout, this, &AppController::refreshNow);
    }
    m_refreshTimer->stop();
    const int minutes = std::clamp(m_settings.refreshMinutes, 1, 999);
    m_refreshTimer->setInterval(minutes * 60 * 1000);
    m_refreshTimer->start();
}

void AppController::setActiveTab(int tab)
{
    const int clamped = (tab == 1) ? 1 : 0;
    if (m_activeTab == clamped) {
        return;
    }
    m_activeTab = clamped;
    emit activeTabChanged();
}

QString AppController::toHex(const QColor& color)
{
    return color.name(QColor::HexRgb).toUpper();
}

QString AppController::colorHigh() const { return toHex(m_settings.colorHigh); }
QString AppController::colorHighText() const { return toHex(m_settings.colorHighText); }
QString AppController::colorMed() const { return toHex(m_settings.colorMed); }
QString AppController::colorMedText() const { return toHex(m_settings.colorMedText); }
QString AppController::colorLow() const { return toHex(m_settings.colorLow); }
QString AppController::colorLowText() const { return toHex(m_settings.colorLowText); }

void AppController::showWindow(int tabIndex)
{
    setActiveTab(tabIndex);

    if (m_engine == nullptr) {
        m_tearingDownUi = false;
        m_engine = new QQmlApplicationEngine(this);
        m_engine->rootContext()->setContextProperty(QStringLiteral("backend"), this);
        m_engine->loadFromModule(QStringLiteral("HyperX"), QStringLiteral("Main"));

        if (!m_engine->rootObjects().isEmpty()) {
            m_window = qobject_cast<QWindow*>(m_engine->rootObjects().constFirst());
            if (m_window != nullptr) {
                m_window->installEventFilter(this);
                connect(m_window, &QWindow::windowStatesChanged, this, [this](Qt::WindowStates states) {
                    if (!m_tearingDownUi && (states & Qt::WindowMinimized)) {
                        requestHideToTray();
                    }
                });
                applyCobaltTitleBar(m_window);
            }
        }
    }

    if (m_window != nullptr) {
        if (m_window->windowStates() & Qt::WindowMinimized) {
            m_window->setWindowStates(m_window->windowStates() & ~Qt::WindowMinimized);
        }
        m_window->show();
        m_window->raise();
        m_window->requestActivate();
        applyCobaltTitleBar(m_window);
    }
}

bool AppController::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_window && event->type() == QEvent::Close && !m_tearingDownUi) {
        event->accept();
        requestQuit();
        return true;
    }
    return QObject::eventFilter(watched, event);
}

void AppController::requestHideToTray()
{
    QTimer::singleShot(0, this, &AppController::destroyUi);
}

void AppController::destroyUi()
{
    if (m_engine == nullptr) {
        return;
    }

    m_tearingDownUi = true;
    if (m_window != nullptr) {
        m_window->removeEventFilter(this);
        m_window->hide();
        m_window = nullptr;
    }

    delete m_engine;
    m_engine = nullptr;
    m_tearingDownUi = false;
}

void AppController::requestQuit()
{
    if (m_refreshTimer != nullptr) {
        m_refreshTimer->stop();
    }
    if (m_trayIcon != nullptr) {
        m_trayIcon->hide();
    }
    destroyUi();
    QApplication::quit();
}

void AppController::refreshNow()
{
    if (m_pollInFlight.exchange(true)) {
        return;
    }

    m_polling = true;
    emit pollingChanged();

    if (m_pollThread.joinable()) {
        m_pollThread.join();
    }

    m_pollThread = std::thread([this]() {
        const HeadsetSnapshot snap = queryHeadsetSnapshot();
        QMetaObject::invokeMethod(
            this,
            [this, snap]() {
                m_pollInFlight.store(false);
                m_polling = false;
                emit pollingChanged();
                applySnapshot(snap);
            },
            Qt::QueuedConnection);
    });
}

void AppController::applySnapshot(const HeadsetSnapshot& snap)
{
    if (!snap.deviceFound) {
        m_statusText = QStringLiteral("No headset device detected.");
        m_deviceSubtitle = QStringLiteral("Connect USB dongle and refresh");
        m_headsetConnected = false;
        m_headsetActive = false;
        m_batteryLevel = 0;
        m_lastProductName.clear();
        m_lowBatteryPopupShown = false;

        if (m_trayIcon != nullptr) {
            m_trayIcon->setIcon(m_offlineIcon);
            m_trayIcon->setToolTip(QStringLiteral("No headset device detected."));
        }
        emit monitorChanged();
        return;
    }

    if (!snap.opened) {
        m_statusText = QStringLiteral("Could not connect to headset.");
        m_deviceSubtitle = QStringLiteral("Unable to open HID interface");
        m_headsetConnected = false;
        m_headsetActive = false;
        m_batteryLevel = 0;
        m_lastProductName.clear();
        m_lowBatteryPopupShown = false;

        if (m_trayIcon != nullptr) {
            m_trayIcon->setIcon(m_offlineIcon);
            m_trayIcon->setToolTip(QStringLiteral("No headset device detected."));
        }
        emit monitorChanged();
        return;
    }

    m_headsetConnected = true;
    m_lastProductName = snap.productName;

    if (!snap.manufacturer.isEmpty() && !snap.productName.isEmpty()) {
        m_deviceSubtitle = snap.manufacturer + QStringLiteral(" · ") + snap.productName;
    } else if (!snap.productName.isEmpty()) {
        m_deviceSubtitle = snap.productName;
    } else if (!snap.manufacturer.isEmpty()) {
        m_deviceSubtitle = snap.manufacturer;
    } else {
        m_deviceSubtitle = QStringLiteral("HyperX Wireless Headset");
    }

    if (snap.batteryLevel <= 0) {
        m_headsetActive = false;
        m_batteryLevel = 0;
        m_statusText = QStringLiteral("Headset found but not active.");
        m_lowBatteryPopupShown = false;
    } else {
        m_headsetActive = true;
        m_batteryLevel = std::clamp(snap.batteryLevel, 1, 100);
        m_statusText = QStringLiteral("Headset found.");

        if (m_settings.lowBatteryPopupEnabled &&
            m_batteryLevel <= m_settings.lowBatteryPopupLevel) {
            if (!m_lowBatteryPopupShown && m_trayIcon != nullptr) {
                m_trayIcon->showMessage(
                    QStringLiteral("Battery monitor"),
                    QStringLiteral("Battery level low: %1%").arg(m_batteryLevel),
                    QSystemTrayIcon::Warning,
                    5000);
                m_lowBatteryPopupShown = true;
            }
        } else {
            m_lowBatteryPopupShown = false;
        }
    }

    updateTrayVisuals(m_batteryLevel, m_lastProductName);
    emit monitorChanged();
}

void AppController::updateTrayVisuals(int batteryLevel, const QString& productName)
{
    if (m_trayIcon == nullptr) {
        return;
    }

    const QString baseLabel = productName.isEmpty() ? QStringLiteral("Battery monitor") : productName;
    if (batteryLevel > 0 && batteryLevel <= 100) {
        QColor bg = m_settings.colorLow;
        QColor fg = m_settings.colorLowText;
        if (batteryLevel > 49) {
            bg = m_settings.colorHigh;
            fg = m_settings.colorHighText;
        } else if (batteryLevel > 19) {
            bg = m_settings.colorMed;
            fg = m_settings.colorMedText;
        }

        const QIcon icon = m_settings.batteryIcon
            ? createBatteryTrayIcon(batteryLevel, bg, fg)
            : createNumericTrayIcon(batteryLevel, bg, fg);
        m_trayIcon->setIcon(icon);
        m_trayIcon->setToolTip(QStringLiteral("%1\nBattery level: %2%").arg(baseLabel).arg(batteryLevel));
    } else {
        m_trayIcon->setIcon(m_offlineIcon);
        m_trayIcon->setToolTip(QStringLiteral("%1\nBattery level: N/A").arg(baseLabel));
    }
}

QString AppController::pickColor(const QString& currentHex)
{
    const QColor parsed(currentHex);
    const QColor initial = parsed.isValid() ? parsed : QColor(Qt::red);
    const QColor chosen = QColorDialog::getColor(initial, nullptr, QStringLiteral("Select Color"));
    if (!chosen.isValid()) {
        return QString();
    }
    return toHex(chosen);
}

void AppController::saveSettings(const QString& cHigh,
                                 const QString& cHighText,
                                 const QString& cMed,
                                 const QString& cMedText,
                                 const QString& cLow,
                                 const QString& cLowText,
                                 int refreshMin,
                                 bool batIcon,
                                 bool autoStart,
                                 bool lowPopupEnabled,
                                 int lowPopupLevel)
{
    auto parseOrKeep = [](const QString& hex, const QColor& fallback) -> QColor {
        QColor c(hex);
        if (c.isValid()) {
            c.setAlpha(255);
            return c;
        }
        return fallback;
    };

    m_settings.colorHigh = parseOrKeep(cHigh, m_settings.colorHigh);
    m_settings.colorHighText = parseOrKeep(cHighText, m_settings.colorHighText);
    m_settings.colorMed = parseOrKeep(cMed, m_settings.colorMed);
    m_settings.colorMedText = parseOrKeep(cMedText, m_settings.colorMedText);
    m_settings.colorLow = parseOrKeep(cLow, m_settings.colorLow);
    m_settings.colorLowText = parseOrKeep(cLowText, m_settings.colorLowText);
    m_settings.refreshMinutes = std::clamp(refreshMin, 1, 999);
    m_settings.batteryIcon = batIcon;
    m_settings.autostart = autoStart;
    m_settings.lowBatteryPopupEnabled = lowPopupEnabled;
    m_settings.lowBatteryPopupLevel = std::clamp(lowPopupLevel, 1, 99);

    m_settingsManager.save(m_settings);
    setupRefreshTimer();
    if (m_headsetConnected) {
        updateTrayVisuals(m_batteryLevel, m_lastProductName);
    }

    emit settingsChanged();
}

QVariantMap AppController::defaultSettings() const
{
    QVariantMap map;
    map.insert(QStringLiteral("colorHigh"), QStringLiteral("#0000FF"));
    map.insert(QStringLiteral("colorHighText"), QStringLiteral("#FFFFFF"));
    map.insert(QStringLiteral("colorMed"), QStringLiteral("#800080"));
    map.insert(QStringLiteral("colorMedText"), QStringLiteral("#FFFFFF"));
    map.insert(QStringLiteral("colorLow"), QStringLiteral("#CC0000"));
    map.insert(QStringLiteral("colorLowText"), QStringLiteral("#FFFFFF"));
    map.insert(QStringLiteral("refreshMinutes"), 5);
    map.insert(QStringLiteral("batteryIcon"), false);
    map.insert(QStringLiteral("autostart"), false);
    map.insert(QStringLiteral("lowBatteryPopupEnabled"), false);
    map.insert(QStringLiteral("lowBatteryPopupLevel"), 20);
    return map;
}

void AppController::openAboutUrl()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://github.com/auto94/Cloud2-Battery-Monitor")));
}
