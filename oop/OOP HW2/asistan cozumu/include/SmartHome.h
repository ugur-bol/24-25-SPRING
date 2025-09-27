#ifndef SMARTHOME_H
#define SMARTHOME_H

#include "SmartDevice.h"

class SmartHome {
private:
    char* homeName;
    SmartDevice** devices;
    int maxDevices;
    int deviceIndex;

public:
    SmartHome(const char* name, int maxDevices);
    ~SmartHome();

    void addDevice(const SmartDevice& device);
    bool removeDevice(const char* deviceName);
    void showDevices() const;
};

#endif