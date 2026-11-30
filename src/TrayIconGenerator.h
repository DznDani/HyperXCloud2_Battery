#pragma once

#include <QColor>
#include <QIcon>

QIcon createNumericTrayIcon(int batteryLevel, const QColor& bg, const QColor& fg);
QIcon createBatteryTrayIcon(int batteryLevel, const QColor& fill, const QColor& outline);
QIcon loadOfflineTrayIcon();
