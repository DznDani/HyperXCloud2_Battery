#include "TrayIconGenerator.h"

#include <QCoreApplication>
#include <QFile>
#include <QFont>
#include <QPainter>
#include <QPen>
#include <QPixmap>

namespace {

QPixmap renderNumericPixmap(int size, int batteryLevel, const QColor& bg, const QColor& fg)
{
    QPixmap pm(size, size);
    pm.fill(bg);

    QPainter painter(&pm);
    painter.setRenderHint(QPainter::TextAntialiasing, size > 16);

    const int scale = size / 16;
    int pxSize = 11;
    if (batteryLevel == 100) {
        pxSize = 9;
    } else if (batteryLevel < 10) {
        pxSize = 13;
    }

    QFont font(QStringLiteral("Tahoma"));
    font.setPixelSize(pxSize * scale);
    font.setBold(false);
    painter.setFont(font);
    painter.setPen(fg);

    painter.drawText(QRect(0, 0, size, size), Qt::AlignCenter, QString::number(batteryLevel));
    return pm;
}

QPixmap renderBatteryPixmap(int size, int batteryLevel, const QColor& fill, const QColor& outline)
{
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);

    QPainter painter(&pm);
    painter.setRenderHint(QPainter::Antialiasing, false);

    const int s = size / 16;
    const int fillHeight = ((batteryLevel / 10) * 10) / 10;

    // Outline of battery body + top cap
    QPen pen(outline);
    pen.setWidth(s);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(2 * s, 3 * s, 11 * s, 12 * s);
    painter.fillRect(6 * s, 0, 4 * s, 2 * s, outline);

    // Fill inside level
    painter.fillRect(3 * s, (14 - fillHeight) * s, 10 * s, (fillHeight + 1) * s, fill);
    return pm;
}

} // namespace

QIcon createNumericTrayIcon(int batteryLevel, const QColor& bg, const QColor& fg)
{
    QIcon icon;
    icon.addPixmap(renderNumericPixmap(16, batteryLevel, bg, fg));
    icon.addPixmap(renderNumericPixmap(32, batteryLevel, bg, fg));
    return icon;
}

QIcon createBatteryTrayIcon(int batteryLevel, const QColor& fill, const QColor& outline)
{
    QIcon icon;
    icon.addPixmap(renderBatteryPixmap(16, batteryLevel, fill, outline));
    icon.addPixmap(renderBatteryPixmap(32, batteryLevel, fill, outline));
    return icon;
}

QIcon loadOfflineTrayIcon()
{
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString lightPath = appDir + QStringLiteral("/icons/headset_icon_light.ico");
    if (QFile::exists(lightPath)) {
        QIcon ico(lightPath);
        if (!ico.isNull()) {
            return ico;
        }
    }

    const QString darkPath = appDir + QStringLiteral("/icons/headset_icon_dark.ico");
    if (QFile::exists(darkPath)) {
        QIcon ico(darkPath);
        if (!ico.isNull()) {
            return ico;
        }
    }

    // Safe fallback icon if icon files are missing
    return createNumericTrayIcon(0, QColor(0x16, 0x28, 0xFF), QColor(0xFF, 0xFF, 0xFF));
}
