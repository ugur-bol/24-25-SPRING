#include "../include/SmartHome.h"
#include <iostream>
#include <cstring>

SmartHome::SmartHome(const char* name, int maxDevices_) : maxDevices{maxDevices_}, deviceIndex{0} 
{
    homeName = new char[strlen(name) + 1];
    strcpy(homeName, name);
    devices = new SmartDevice*[maxDevices];
}

SmartHome::~SmartHome() 
{
    delete[] homeName;
    for (int i = 0; i < deviceIndex; ++i) 
    {
        delete devices[i];
    }
    delete[] devices;
}

void SmartHome::addDevice(const SmartDevice& device) 
{
    if (deviceIndex >= maxDevices) 
    {
        std::cout << "Device limit reached. Cannot add more.\n";
        return;
    }
    devices[deviceIndex] = new SmartDevice{device};
    std::cout << "Added: " << devices[deviceIndex]->getName() << "\n";
    deviceIndex++;
}

bool SmartHome::removeDevice(const char* deviceName) 
{
    for (int i = 0; i < deviceIndex; ++i) 
    {
        if (strcmp(devices[i]->getName(), deviceName) == 0) 
        {
            delete devices[i];
            for (int j = i; j < deviceIndex - 1; ++j) 
            {
                devices[j] = devices[j + 1];
            }
            deviceIndex--;
            return true;
        }
    }
    return false;
}

void SmartHome::showDevices() const 
{
    std::cout << "Devices in " << homeName << ":\n";
    for (int i = 0; i < deviceIndex; ++i) 
    {
        devices[i]->showStatus();
        std::cout << "\n";
    }
}