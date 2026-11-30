#include "AppController.h"

#include <hidapi.h>

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFontDatabase>
#include <QIcon>
#include <QQuickStyle>

namespace {

QString loadEmbeddedFontFamily(const QString& qrcPath, const QString& fallback)
{
    const int id = QFontDatabase::addApplicationFont(qrcPath);
    if (id >= 0) {
        const QStringList families = QFontDatabase::applicationFontFamilies(id);
        if (!families.isEmpty()) {
            return families.constFirst();
        }
    }
    return fallback;
}

} // namespace

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("HyperX Cloud II Battery Monitor"));
    app.setOrganizationName(QStringLiteral("HyperXCloud2BatteryMonitor"));
    app.setQuitOnLastWindowClosed(false);
    QQuickStyle::setStyle(QStringLiteral("Basic"));

    // Keep working directory next to executable so settings.xml and icons/ resolve reliably
    QDir::setCurrent(QCoreApplication::applicationDirPath());

    const QString appIconPath = QCoreApplication::applicationDirPath() + QStringLiteral("/icons/headset_icon_dark.ico");
    if (QFile::exists(appIconPath)) {
        app.setWindowIcon(QIcon(appIconPath));
    }

    FontFamilies fonts;
    fonts.display = loadEmbeddedFontFamily(
        QStringLiteral(":/qt/qml/HyperX/assets/fonts/SpaceGrotesk-Bold.ttf"),
        QStringLiteral("Space Grotesk"));
    loadEmbeddedFontFamily(
        QStringLiteral(":/qt/qml/HyperX/assets/fonts/Geist-Regular.ttf"),
        QStringLiteral("Geist"));
    fonts.ui = loadEmbeddedFontFamily(
        QStringLiteral(":/qt/qml/HyperX/assets/fonts/Geist-SemiBold.ttf"),
        QStringLiteral("Geist"));
    loadEmbeddedFontFamily(
        QStringLiteral(":/qt/qml/HyperX/assets/fonts/SpaceMono-Regular.ttf"),
        QStringLiteral("Space Mono"));
    fonts.mono = loadEmbeddedFontFamily(
        QStringLiteral(":/qt/qml/HyperX/assets/fonts/SpaceMono-Bold.ttf"),
        QStringLiteral("Space Mono"));

    hid_init();

    bool startHidden = false;
    const QStringList args = app.arguments();
    for (int i = 1; i < args.size(); ++i) {
        if (args.at(i) == QStringLiteral("-hidden")) {
            startHidden = true;
            break;
        }
    }

    int exitCode = 0;
    {
        AppController controller(fonts);
        if (!startHidden) {
            controller.showWindow(0);
        }
        controller.refreshNow();
        exitCode = app.exec();
    }

    hid_exit();
    return exitCode;
}
