#ifndef SMARTDEVICE_H
#define SMARTDEVICE_H

class SmartDevice {
private:
    static int deviceCount;
    char* name;
    char* type;
    bool status;
    int powerConsumption;
    mutable int usageCount;

public:
    SmartDevice(); // default constructor
    SmartDevice(const char* name, const char* type, int power);
    SmartDevice(const SmartDevice& other); // copy constructor
    ~SmartDevice();

    void togglePower();
    void showStatus() const;
    int getUsageCount() const;
    const char* getName() const;
    void setName(const char* newName);

    static int getDeviceCount();
};

#endif
