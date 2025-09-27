#include <iostream>
#include <cstring>

class SmartDevice {
private:
    static int deviceCount;
    char* name;
    char* type;
    bool status;
    int powerConsumption;
    mutable int usageCount;

public:


    SmartDevice(const char* n, const char* t, int p) : status(false), powerConsumption(p), usageCount(0) {
        name = new char[strlen(n) + 1];
        strcpy(name, n);
        type = new char[strlen(t) + 1];
        strcpy(type, t);
        deviceCount++;
        std :: cout << " constr açğrıldı\n";
    }

    SmartDevice(const SmartDevice& other) {
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);
        type = new char[strlen(other.type) + 1];
        strcpy(type, other.type);
        status = other.status;
        powerConsumption = other.powerConsumption;
        usageCount = other.usageCount;
        deviceCount++;
        std :: cout << "copy constr açğrıldı\n";
    }

    ~SmartDevice() {
        delete[] name;
        delete[] type;
        deviceCount--;
    }

    void togglePower() {
        status = !status;
        std::cout << name << " is now " << (status ? "ON" : "OFF") << "\n";
    }

    void showStatus() const {
        usageCount++;
        std::cout << "Name: " << name << "\nType: " << type << "\nPower Consumption: " << powerConsumption << "W\nStatus: " << (status ? "ON" : "OFF") << "\n";
    }
    int getUsageCount() const {
        return usageCount;
    }
    char* getName() const {
        return name;
    }
    void setName(const char* newName) {
        delete[] name;
        name = new char[strlen(newName) + 1];
        strcpy(name, newName);
    }

    static inline int getDeviceCount() { return deviceCount; }
};

int SmartDevice::deviceCount = 0;

class SmartHome {
private:
    char* homeName;
    SmartDevice** devices;
    int deviceIndex;
    int maxDevices;

public:

    
    SmartHome(const char* hName, int maxDev) : deviceIndex(0), maxDevices(maxDev) {
        homeName = new char[strlen(hName) + 1];
        strcpy(homeName, hName);
        devices = new SmartDevice*[maxDevices];
    }

    ~SmartHome() {
        delete[] homeName;
        for (int i = 0; i < deviceIndex; i++) {
            delete devices[i];
        }
        
    }

    void addDevice(SmartDevice dev) {
        if (deviceIndex < maxDevices) {
            devices[deviceIndex] = new SmartDevice(dev);
            std::cout << "Added: " << dev.getName() << "\n";
            deviceIndex++;
        } else {
            std::cout << "Cannot add more devices!\n";
        }
    }
        
    bool removeDevice(const char* devName) {
        for (int i = 0; i < deviceIndex; i++) {
            if (strcmp(devices[i]->getName(), devName) == 0) {
                devices[i] = nullptr;
                for (int j = i; j < deviceIndex - 1; j++) {
                    devices[j] = devices[j + 1];
                }
                deviceIndex--;
                std::cout << "Removed: " << devName << "\n";
                return true;
            }
        }
        return false;
    }

    void showDevices() const {
        std::cout << "Devices in " << homeName << ":\n";
        for (int i = 0; i < deviceIndex; i++) {
            devices[i]->showStatus();
        }
    }
};

int main() {
    SmartHome myHome("My Home", 5);
    SmartDevice device1("Living Room Light 1", "Smart Light", 10);
    SmartDevice device2(device1);
    device2.setName("Living Room Light 2");
    SmartDevice device3("Bedroom AC", "Smart Thermostat", 1500);
    SmartDevice device4("Front Door Cam", "Security Camera", 5);

    myHome.showDevices();
    std::cout << " PORNOOOOOOO\n";
    myHome.addDevice(device2);
    myHome.addDevice(device3);
    myHome.addDevice(device4);

    std::cout << "\n--- All Devices ---\n";
    std::cout << "Device count: " << SmartDevice::getDeviceCount() << "\n";
    myHome.showDevices();
    

    std::cout << "\n--- Removing a Device ---\n";
    if (myHome.removeDevice("Living Room Light 2")) {
        std::cout << "Device removed successfully.\n";
    }

    std::cout << "Device count: " << SmartDevice::getDeviceCount() << "\n";
    myHome.showDevices();

    return 0;
}
