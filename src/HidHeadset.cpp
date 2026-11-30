#include "HidHeadset.h"

#include <hidapi.h>
#include <cwchar>
#include <string>

namespace {

constexpr unsigned short HEADSET_VENDOR_ID_KINGSTON = 2385;
constexpr unsigned short HEADSET_VENDOR_ID_HP = 1008;

constexpr unsigned short HEADSET_PRODUCT_ID_KINGSTON_CLOUD_II = 5912;
constexpr unsigned short HEADSET_PRODUCT_ID_HP_CLOUD_II = 395;
constexpr unsigned short HEADSET_PRODUCT_ID_HP_CLOUD_II_B = 1686;
constexpr unsigned short HEADSET_PRODUCT_ID_HP_CLOUD_II_CORE = 2453;
constexpr unsigned short HEADSET_PRODUCT_ID_HP_CLOUD_ALPHA = 2445;
constexpr unsigned short HEADSET_PRODUCT_ID_HP_CLOUD_STINGER_II = 3475;
constexpr unsigned short HEADSET_PRODUCT_ID_HP_CLOUD_III_S = 1726;
constexpr unsigned short HEADSET_PRODUCT_ID_HP_CLOUD_III_REV4106 = 3229;
constexpr unsigned short HEADSET_PRODUCT_ID_HP_CLOUD_III_REV4109 = 1463;

constexpr unsigned short VENDORS_ARRAY[] = {
    HEADSET_VENDOR_ID_KINGSTON,
    HEADSET_VENDOR_ID_HP,
    HEADSET_VENDOR_ID_HP,
    HEADSET_VENDOR_ID_HP,
    HEADSET_VENDOR_ID_HP,
    HEADSET_VENDOR_ID_HP,
    HEADSET_VENDOR_ID_HP,
    HEADSET_VENDOR_ID_HP,
    HEADSET_VENDOR_ID_HP
};

constexpr unsigned short PRODUCTS_ARRAY[] = {
    HEADSET_PRODUCT_ID_KINGSTON_CLOUD_II,
    HEADSET_PRODUCT_ID_HP_CLOUD_II,
    HEADSET_PRODUCT_ID_HP_CLOUD_II_CORE,
    HEADSET_PRODUCT_ID_HP_CLOUD_ALPHA,
    HEADSET_PRODUCT_ID_HP_CLOUD_II_B,
    HEADSET_PRODUCT_ID_HP_CLOUD_STINGER_II,
    HEADSET_PRODUCT_ID_HP_CLOUD_III_S,
    HEADSET_PRODUCT_ID_HP_CLOUD_III_REV4106,
    HEADSET_PRODUCT_ID_HP_CLOUD_III_REV4109
};

std::string getHeadsetDevicePath()
{
    struct hid_device_info* devices = nullptr;
    size_t idIndex = 0;
    constexpr size_t numSupportedDevices = sizeof(VENDORS_ARRAY) / sizeof(VENDORS_ARRAY[0]);

    // Loop through the supported device vendor and product IDs until we find a device.
    while (devices == nullptr && idIndex < numSupportedDevices) {
        devices = hid_enumerate(VENDORS_ARRAY[idIndex], PRODUCTS_ARRAY[idIndex]);
        idIndex++;
    }

    if (devices == nullptr) {
        // Fallback: find a supported headset by name, then re-enumerate by VID/PID
        struct hid_device_info* allDevices = hid_enumerate(0, 0);

        unsigned short foundVID = 0;
        unsigned short foundPID = 0;

        for (struct hid_device_info* current = allDevices; current != nullptr; current = current->next) {
            if ((current->vendor_id == HEADSET_VENDOR_ID_HP || current->vendor_id == HEADSET_VENDOR_ID_KINGSTON) &&
                current->product_string != nullptr &&
                (wcsstr(current->product_string, L"Cloud II Wireless") != nullptr ||
                 wcsstr(current->product_string, L"Cloud Stinger 2 Wireless") != nullptr ||
                 wcsstr(current->product_string, L"Cloud II Core") != nullptr ||
                 wcsstr(current->product_string, L"Cloud Alpha Wireless") != nullptr ||
                 wcsstr(current->product_string, L"Cloud III S Wireless") != nullptr ||
                 wcsstr(current->product_string, L"Cloud III Wireless") != nullptr)) {
                foundVID = current->vendor_id;
                foundPID = current->product_id;
                break;
            }
        }

        hid_free_enumeration(allDevices);

        if (foundVID == 0) {
            return "";
        }

        devices = hid_enumerate(foundVID, foundPID);
        if (devices == nullptr) {
            return "";
        }
    }

    std::string foundPath;

    // Special case for HyperX Cloud III S
    for (struct hid_device_info* current = devices;
         current != nullptr && current->vendor_id == HEADSET_VENDOR_ID_HP &&
         (current->product_id == HEADSET_PRODUCT_ID_HP_CLOUD_III_S ||
          (current->product_string != nullptr && wcsstr(current->product_string, L"Cloud III S Wireless") != nullptr));
         current = current->next) {
        if (current->usage_page == 448 && current->usage == 1) {
            foundPath = current->path;
            hid_free_enumeration(devices);
            return foundPath;
        }
    }

    // Special case for HyperX Cloud III Wireless
    for (struct hid_device_info* current = devices;
         current != nullptr && current->vendor_id == HEADSET_VENDOR_ID_HP &&
         (current->product_id == HEADSET_PRODUCT_ID_HP_CLOUD_III_REV4106 ||
          current->product_id == HEADSET_PRODUCT_ID_HP_CLOUD_III_REV4109 ||
          (current->product_string != nullptr && wcsstr(current->product_string, L"Cloud III Wireless") != nullptr));
         current = current->next) {
        if (current->usage_page == 65299 && current->usage == 1) {
            foundPath = current->path;
            hid_free_enumeration(devices);
            return foundPath;
        }
    }

    unsigned short highestUsage = 0;
    unsigned short highestUsagePage = 0;

    for (struct hid_device_info* current = devices; current != nullptr; current = current->next) {
        if (current->usage > highestUsage) {
            highestUsage = current->usage;
            highestUsagePage = current->usage_page;
            foundPath = current->path;
        } else if (current->usage == highestUsage && current->usage_page >= highestUsagePage) {
            highestUsagePage = current->usage_page;
            foundPath = current->path;
        }
    }

    hid_free_enumeration(devices);
    return foundPath;
}

int getBatteryLevel(hid_device* headsetDevice, const wchar_t* manufacturer, const wchar_t* productName)
{
    constexpr size_t WRITE_BUFFER_SIZE = 52;
    constexpr size_t DATA_BUFFER_SIZE = 20;

    unsigned char writeBuffer[WRITE_BUFFER_SIZE] = { 0 };
    int batteryByteInt = 7;

    if (wcsstr(manufacturer, L"HP") != nullptr) {
        if (wcsstr(productName, L"Cloud II Core") != nullptr) {
            writeBuffer[0] = 0x66;
            writeBuffer[1] = 0x89;
            batteryByteInt = 4;
        } else if (wcsstr(productName, L"Cloud II Wireless") != nullptr ||
                   wcsstr(productName, L"Cloud Stinger 2 Wireless") != nullptr) {
            writeBuffer[0] = 0x06;
            writeBuffer[1] = 0xff;
            writeBuffer[2] = 0xbb;
            writeBuffer[3] = 0x02;
        } else if (wcsstr(productName, L"Cloud Alpha Wireless") != nullptr) {
            writeBuffer[0] = 0x21;
            writeBuffer[1] = 0xbb;
            writeBuffer[2] = 0x0b;
            batteryByteInt = 3;
        } else if (wcsstr(productName, L"Cloud III S Wireless") != nullptr) {
            writeBuffer[0] = 0x0c;
            writeBuffer[1] = 0x02;
            writeBuffer[2] = 0x03;
            writeBuffer[3] = 0x01;
            writeBuffer[4] = 0x00;
            writeBuffer[5] = 0x06;
            batteryByteInt = 6;
        } else if (wcsstr(productName, L"Cloud III Wireless") != nullptr) {
            writeBuffer[0] = 0x66;
            writeBuffer[1] = 0x89;
            batteryByteInt = 4;
        }
    } else {
        constexpr size_t INPUT_BUFFER_SIZE = 160;
        unsigned char buffer[INPUT_BUFFER_SIZE] = { 0 };
        buffer[0] = 6;
        hid_get_input_report(headsetDevice, buffer, INPUT_BUFFER_SIZE);

        writeBuffer[0] = 0x06;
        writeBuffer[2] = 0x02;
        writeBuffer[4] = 0x9a;
        writeBuffer[7] = 0x68;
        writeBuffer[8] = 0x4a;
        writeBuffer[9] = 0x8e;
        writeBuffer[10] = 0x0a;
        writeBuffer[14] = 0xbb;
        writeBuffer[15] = 0x02;
    }

    hid_write(headsetDevice, writeBuffer, WRITE_BUFFER_SIZE);
    unsigned char dataBuffer[DATA_BUFFER_SIZE] = { 0 };
    hid_read_timeout(headsetDevice, dataBuffer, DATA_BUFFER_SIZE, 1000);

    const unsigned char battery = dataBuffer[batteryByteInt];
    if (battery > 100) {
        return 0;
    }

    return static_cast<int>(battery);
}

} // namespace

HeadsetSnapshot queryHeadsetSnapshot()
{
    HeadsetSnapshot snap;
    const std::string devicePath = getHeadsetDevicePath();
    if (devicePath.empty()) {
        return snap;
    }

    snap.deviceFound = true;
    hid_device* headsetDevice = hid_open_path(devicePath.c_str());
    if (headsetDevice == nullptr) {
        return snap;
    }

    snap.opened = true;

    wchar_t manufacturer[64] = { 0 };
    wchar_t productName[128] = { 0 };
    hid_get_manufacturer_string(headsetDevice, manufacturer, 64);
    hid_get_product_string(headsetDevice, productName, 128);

    snap.manufacturer = QString::fromWCharArray(manufacturer).trimmed();
    snap.productName = QString::fromWCharArray(productName).trimmed();
    snap.batteryLevel = getBatteryLevel(headsetDevice, manufacturer, productName);

    hid_close(headsetDevice);
    return snap;
}
