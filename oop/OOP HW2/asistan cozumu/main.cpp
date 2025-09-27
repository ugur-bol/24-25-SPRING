#include "include/SmartHome.h"
#include "include/SmartDevice.h"
#include <iostream>

int main() {
    SmartHome myHome{"My Home", 5};

    SmartDevice device1{"Living Room Light 1", "Smart Light", 10};
    SmartDevice device2{device1};
    device2.setName("Living Room Light 2");
    SmartDevice device3{"Bedroom AC", "Smart Thermostat", 1500};
    SmartDevice device4{"Front Door Cam", "Security Camera", 5};

    myHome.addDevice(device1);
    myHome.addDevice(device2);
    myHome.addDevice(device3);
    myHome.addDevice(device4);

    std::cout << "\n--- All Devices ---\n";
    std::cout << "Device count: " << SmartDevice::getDeviceCount() << "\n";
    myHome.showDevices();

    std::cout << "\n--- Removing a Device ---\n";
    if (myHome.removeDevice("Living Room Light 2")) {
        std::cout << "Removed: Living Room Light 2\n";
    }

    std::cout << "Device count: " << SmartDevice::getDeviceCount() << "\n";
    myHome.showDevices();

    return 0;
}
