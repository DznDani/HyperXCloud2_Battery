#pragma once

#include <QString>

struct HeadsetSnapshot {
    bool deviceFound = false;
    bool opened = false;
    int batteryLevel = 0;
    QString manufacturer;
    QString productName;
};

HeadsetSnapshot queryHeadsetSnapshot();
