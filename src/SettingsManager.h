#pragma once

#include <QColor>
#include <QString>

struct AppSettings {
    QColor colorHigh = QColor(0x00, 0x00, 0xFF);
    QColor colorHighText = QColor(0xFF, 0xFF, 0xFF);
    QColor colorMed = QColor(0x80, 0x00, 0x80);
    QColor colorMedText = QColor(0xFF, 0xFF, 0xFF);
    QColor colorLow = QColor(0xCC, 0x00, 0x00);
    QColor colorLowText = QColor(0xFF, 0xFF, 0xFF);
    int refreshMinutes = 5;
    bool batteryIcon = false;
    bool autostart = false;
    bool lowBatteryPopupEnabled = false;
    int lowBatteryPopupLevel = 20;
};

class SettingsManager {
public:
    explicit SettingsManager(const QString& settingsFilePath);

    AppSettings load() const;
    bool save(const AppSettings& settings) const;
    static AppSettings defaults();

private:
    QString m_settingsFilePath;
    void applyAutostartRegistry(bool enabled) const;
};
