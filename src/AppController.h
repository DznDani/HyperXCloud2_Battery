#pragma once

#include "HidHeadset.h"
#include "SettingsManager.h"

#include <QIcon>
#include <QObject>
#include <QString>
#include <QVariantMap>

#include <atomic>
#include <thread>

class QAction;
class QEvent;
class QMenu;
class QQmlApplicationEngine;
class QSystemTrayIcon;
class QTimer;
class QWindow;

struct FontFamilies {
    QString display = QStringLiteral("Space Grotesk");
    QString ui = QStringLiteral("Geist");
    QString mono = QStringLiteral("Space Mono");
};

class AppController : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString statusText READ statusText NOTIFY monitorChanged)
    Q_PROPERTY(QString deviceSubtitle READ deviceSubtitle NOTIFY monitorChanged)
    Q_PROPERTY(bool headsetConnected READ headsetConnected NOTIFY monitorChanged)
    Q_PROPERTY(bool headsetActive READ headsetActive NOTIFY monitorChanged)
    Q_PROPERTY(int batteryLevel READ batteryLevel NOTIFY monitorChanged)
    Q_PROPERTY(bool polling READ polling NOTIFY pollingChanged)

    Q_PROPERTY(int activeTab READ activeTab WRITE setActiveTab NOTIFY activeTabChanged)

    Q_PROPERTY(QString colorHigh READ colorHigh NOTIFY settingsChanged)
    Q_PROPERTY(QString colorHighText READ colorHighText NOTIFY settingsChanged)
    Q_PROPERTY(QString colorMed READ colorMed NOTIFY settingsChanged)
    Q_PROPERTY(QString colorMedText READ colorMedText NOTIFY settingsChanged)
    Q_PROPERTY(QString colorLow READ colorLow NOTIFY settingsChanged)
    Q_PROPERTY(QString colorLowText READ colorLowText NOTIFY settingsChanged)
    Q_PROPERTY(int refreshMinutes READ refreshMinutes NOTIFY settingsChanged)
    Q_PROPERTY(bool batteryIcon READ batteryIcon NOTIFY settingsChanged)
    Q_PROPERTY(bool autostart READ autostart NOTIFY settingsChanged)
    Q_PROPERTY(bool lowBatteryPopupEnabled READ lowBatteryPopupEnabled NOTIFY settingsChanged)
    Q_PROPERTY(int lowBatteryPopupLevel READ lowBatteryPopupLevel NOTIFY settingsChanged)

    Q_PROPERTY(QString fontDisplay READ fontDisplay CONSTANT)
    Q_PROPERTY(QString fontUi READ fontUi CONSTANT)
    Q_PROPERTY(QString fontMono READ fontMono CONSTANT)

public:
    explicit AppController(const FontFamilies& fonts, QObject* parent = nullptr);
    ~AppController() override;

    QString statusText() const { return m_statusText; }
    QString deviceSubtitle() const { return m_deviceSubtitle; }
    bool headsetConnected() const { return m_headsetConnected; }
    bool headsetActive() const { return m_headsetActive; }
    int batteryLevel() const { return m_batteryLevel; }
    bool polling() const { return m_polling; }

    int activeTab() const { return m_activeTab; }
    void setActiveTab(int tab);

    QString colorHigh() const;
    QString colorHighText() const;
    QString colorMed() const;
    QString colorMedText() const;
    QString colorLow() const;
    QString colorLowText() const;
    int refreshMinutes() const { return m_settings.refreshMinutes; }
    bool batteryIcon() const { return m_settings.batteryIcon; }
    bool autostart() const { return m_settings.autostart; }
    bool lowBatteryPopupEnabled() const { return m_settings.lowBatteryPopupEnabled; }
    int lowBatteryPopupLevel() const { return m_settings.lowBatteryPopupLevel; }

    QString fontDisplay() const { return m_fonts.display; }
    QString fontUi() const { return m_fonts.ui; }
    QString fontMono() const { return m_fonts.mono; }

    void showWindow(int tabIndex = 0);

    Q_INVOKABLE void refreshNow();
    Q_INVOKABLE QString pickColor(const QString& currentHex);
    Q_INVOKABLE void saveSettings(const QString& cHigh,
                                  const QString& cHighText,
                                  const QString& cMed,
                                  const QString& cMedText,
                                  const QString& cLow,
                                  const QString& cLowText,
                                  int refreshMin,
                                  bool batIcon,
                                  bool autoStart,
                                  bool lowPopupEnabled,
                                  int lowPopupLevel);
    Q_INVOKABLE QVariantMap defaultSettings() const;
    Q_INVOKABLE void openAboutUrl();
    Q_INVOKABLE void requestHideToTray();
    Q_INVOKABLE void requestQuit();

signals:
    void monitorChanged();
    void pollingChanged();
    void activeTabChanged();
    void settingsChanged();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    void destroyUi();

private:
    void setupTray();
    void setupRefreshTimer();
    void applySnapshot(const HeadsetSnapshot& snap);
    void updateTrayVisuals(int batteryLevel, const QString& productName);
    static QString toHex(const QColor& color);

    FontFamilies m_fonts;
    SettingsManager m_settingsManager;
    AppSettings m_settings;

    QString m_statusText = QStringLiteral("No headset device detected.");
    QString m_deviceSubtitle = QStringLiteral("Connect USB dongle and refresh");
    bool m_headsetConnected = false;
    bool m_headsetActive = false;
    int m_batteryLevel = 0;
    QString m_lastProductName;
    bool m_lowBatteryPopupShown = false;

    bool m_polling = false;
    std::atomic<bool> m_pollInFlight{false};
    std::thread m_pollThread;

    int m_activeTab = 0;
    bool m_tearingDownUi = false;

    QQmlApplicationEngine* m_engine = nullptr;
    QWindow* m_window = nullptr;

    QSystemTrayIcon* m_trayIcon = nullptr;
    QMenu* m_trayMenu = nullptr;
    QIcon m_offlineIcon;
    QTimer* m_refreshTimer = nullptr;
};
