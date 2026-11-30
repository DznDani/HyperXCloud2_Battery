#include "SettingsManager.h"

#include <QCoreApplication>
#include <QDir>
#include <pugixml.hpp>

#include <algorithm>
#include <cstdint>

#ifdef Q_OS_WIN
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace {

constexpr char XML_NODE_SETTINGS[] = "settings";
constexpr char XML_ELEM_SETTING[] = "setting";
constexpr char XML_ATTR_NAME[] = "name";

QColor argbIntToColor(int32_t value, const QColor& fallback)
{
    if (value == 0) {
        return fallback;
    }
    QColor c = QColor::fromRgba(static_cast<QRgb>(static_cast<uint32_t>(value)));
    c.setAlpha(255);
    return c;
}

int32_t colorToArgbInt(const QColor& color)
{
    QColor opaque = color;
    opaque.setAlpha(255);
    return static_cast<int32_t>(opaque.rgba());
}

void setOrAppendSetting(pugi::xml_node root, const char* key, const char* value)
{
    pugi::xml_node node = root.find_child_by_attribute(XML_ELEM_SETTING, XML_ATTR_NAME, key);
    if (!node) {
        node = root.append_child(XML_ELEM_SETTING);
        node.append_attribute(XML_ATTR_NAME).set_value(key);
    }
    node.text().set(value);
}

void setOrAppendSettingInt(pugi::xml_node root, const char* key, int value)
{
    pugi::xml_node node = root.find_child_by_attribute(XML_ELEM_SETTING, XML_ATTR_NAME, key);
    if (!node) {
        node = root.append_child(XML_ELEM_SETTING);
        node.append_attribute(XML_ATTR_NAME).set_value(key);
    }
    node.text().set(value);
}

void setOrAppendSettingBool(pugi::xml_node root, const char* key, bool value)
{
    pugi::xml_node node = root.find_child_by_attribute(XML_ELEM_SETTING, XML_ATTR_NAME, key);
    if (!node) {
        node = root.append_child(XML_ELEM_SETTING);
        node.append_attribute(XML_ATTR_NAME).set_value(key);
    }
    node.text().set(value);
}

} // namespace

SettingsManager::SettingsManager(const QString& settingsFilePath)
    : m_settingsFilePath(settingsFilePath)
{
}

AppSettings SettingsManager::defaults()
{
    return AppSettings{};
}

AppSettings SettingsManager::load() const
{
    AppSettings s = defaults();
    pugi::xml_document doc;
    const std::wstring widePath = QDir::toNativeSeparators(m_settingsFilePath).toStdWString();
    if (!doc.load_file(widePath.c_str())) {
        return s;
    }

    pugi::xml_node root = doc.child(XML_NODE_SETTINGS);
    if (!root) {
        return s;
    }

    auto readInt = [&](const char* key, int fallback) -> int {
        pugi::xml_node n = root.find_child_by_attribute(XML_ELEM_SETTING, XML_ATTR_NAME, key);
        return n ? n.text().as_int(fallback) : fallback;
    };

    auto readBool = [&](const char* key, bool fallback) -> bool {
        pugi::xml_node n = root.find_child_by_attribute(XML_ELEM_SETTING, XML_ATTR_NAME, key);
        return n ? n.text().as_bool(fallback) : fallback;
    };

    auto readColor = [&](const char* key, const QColor& fallback) -> QColor {
        pugi::xml_node n = root.find_child_by_attribute(XML_ELEM_SETTING, XML_ATTR_NAME, key);
        if (!n) {
            return fallback;
        }
        return argbIntToColor(static_cast<int32_t>(n.text().as_int(colorToArgbInt(fallback))), fallback);
    };

    s.colorHigh = readColor("colorHigh", s.colorHigh);
    s.colorHighText = readColor("colorHighText", s.colorHighText);
    s.colorMed = readColor("colorMed", s.colorMed);
    s.colorMedText = readColor("colorMedText", s.colorMedText);
    s.colorLow = readColor("colorLow", s.colorLow);
    s.colorLowText = readColor("colorLowText", s.colorLowText);

    s.refreshMinutes = std::clamp(readInt("refreshMinutes", s.refreshMinutes), 1, 999);
    s.batteryIcon = readBool("batteryIcon", s.batteryIcon);
    s.autostart = readBool("autostart", s.autostart);
    s.lowBatteryPopupEnabled = readBool("lowBatteryPopupEnabled", s.lowBatteryPopupEnabled);
    s.lowBatteryPopupLevel = std::clamp(readInt("lowBatteryPopupLevel", s.lowBatteryPopupLevel), 1, 99);

    return s;
}

bool SettingsManager::save(const AppSettings& settings) const
{
    pugi::xml_document doc;
    const std::wstring widePath = QDir::toNativeSeparators(m_settingsFilePath).toStdWString();
    doc.load_file(widePath.c_str());

    pugi::xml_node root = doc.child(XML_NODE_SETTINGS);
    if (!root) {
        root = doc.append_child(XML_NODE_SETTINGS);
        root.append_attribute("description").set_value("settings root");
    }

    setOrAppendSettingBool(root, "autostart", settings.autostart);
    setOrAppendSettingInt(root, "colorHigh", colorToArgbInt(settings.colorHigh));
    setOrAppendSettingInt(root, "colorHighText", colorToArgbInt(settings.colorHighText));
    setOrAppendSettingInt(root, "colorMed", colorToArgbInt(settings.colorMed));
    setOrAppendSettingInt(root, "colorMedText", colorToArgbInt(settings.colorMedText));
    setOrAppendSettingInt(root, "colorLow", colorToArgbInt(settings.colorLow));
    setOrAppendSettingInt(root, "colorLowText", colorToArgbInt(settings.colorLowText));
    setOrAppendSettingInt(root, "refreshMinutes", std::clamp(settings.refreshMinutes, 1, 999));
    setOrAppendSettingBool(root, "batteryIcon", settings.batteryIcon);
    setOrAppendSettingBool(root, "lowBatteryPopupEnabled", settings.lowBatteryPopupEnabled);
    setOrAppendSettingInt(root, "lowBatteryPopupLevel", std::clamp(settings.lowBatteryPopupLevel, 1, 99));

    const bool ok = doc.save_file(widePath.c_str());
    applyAutostartRegistry(settings.autostart);
    return ok;
}

void SettingsManager::applyAutostartRegistry(bool enabled) const
{
#ifdef Q_OS_WIN
    constexpr wchar_t APP_NAME[] = L"Cloud2BatteryMonitor";
    constexpr wchar_t REG_KEY_PATH[] = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Run";

    HKEY hKey = nullptr;
    const LONG openResult = RegOpenKeyExW(HKEY_CURRENT_USER, REG_KEY_PATH, 0, KEY_WRITE, &hKey);
    if (openResult != ERROR_SUCCESS || hKey == nullptr) {
        return;
    }

    if (enabled) {
        wchar_t exePath[MAX_PATH] = { 0 };
        const DWORD len = GetModuleFileNameW(nullptr, exePath, MAX_PATH);
        if (len > 0 && len < MAX_PATH) {
            const std::wstring value = L"\"" + std::wstring(exePath, len) + L"\" -hidden";
            const DWORD byteSize = static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t));
            RegSetValueExW(hKey, APP_NAME, 0, REG_SZ, reinterpret_cast<const BYTE*>(value.c_str()), byteSize);
        }
    } else {
        RegDeleteValueW(hKey, APP_NAME);
    }

    RegCloseKey(hKey);
#else
    Q_UNUSED(enabled);
#endif
}
