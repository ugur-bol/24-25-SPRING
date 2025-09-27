#include<iostream>
using namespace std;

class SmartDevice{

    private:
    static int deviceCount;
    char* name; // bu char* ne anlama geliyor amk sifir idea bunu bi aciklayalim
    char* type;
    bool status;
    int powerConsumption;
    mutable int usageCount; // mutable int const olanlarda bile degisebilen demekmis bu okay

    public:

    SmartDevice() {
        name = new char[strlen("Default Device") + 1]; // burada +1 string sonuna c++ da klasik lazim olan bosluk icindir onun disinda da strlen uzunluk olcer ve new anahtar kelimesiyle de yer ayirir
        strcpy(name, "Default Device"); // burda da tam olarak strcpy ile ayrilan yere input olarak alinan name yerlestirilir
        
        type = new char[strlen("Unknown") + 1];
        strcpy(type, "Unknown");
        
        status = false; // OFF
        powerConsumption = 0;
        usageCount = 0;
        deviceCount++;
        cout<<"bu default constuructor"<<endl;
    }

    SmartDevice(const char* deviceName, const char* deviceType, int power) { // burda da iste direkt cihazi olusturabiliyoruz 
        name = new char[strlen(deviceName) + 1];
        strcpy(name, deviceName);
        
        type = new char[strlen(deviceType) + 1];
        strcpy(type, deviceType);
        
        status = false; // OFF
        powerConsumption = power;
        usageCount = 0;
        deviceCount++;
    }

    SmartDevice(const SmartDevice& other) { // klasik copy constructor referans aldigi object in aynisini olusturuyor ama farkli bir memory alaninda
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);
        
        type = new char[strlen(other.type) + 1];
        strcpy(type, other.type);
        
        status = other.status;
        powerConsumption = other.powerConsumption;
        usageCount = other.usageCount;
        deviceCount++;
    }

    ~SmartDevice(){ // bu da klasik destructor 
        delete[] name; // bunlar new ile ayrildigi icin silinmesi lazimmis digerleri otomatik silinirmis
        delete[] type;
        deviceCount--;
    }

    void togglePower() {
        status = !status;
        std::cout << name << " is now " << (status ? "ON" : "OFF") << std::endl;
    }

    void showStatus() const {
        std::cout << "Name: " << name << std::endl;
        std::cout << "Type: " << type << std::endl;
        std::cout << "Power Consumption: " << powerConsumption << "W" << std::endl;
        std::cout << "Status: " << (status ? "ON" : "OFF") << std::endl;
        usageCount++;
    }

    int getUsageCount() const {
        return usageCount;
    }

    static int getDeviceCount() {
        return deviceCount;
    }

    const char* getName() const {
        return name;
    }

    void setName(const char* newName) {
        delete[] name;
        name = new char[strlen(newName) + 1];
        strcpy(name, newName);
    }
};
int SmartDevice::deviceCount = 0; // bunu initialize etmek gerekmis

class SmartHome{
    private:
    char* homeName; //char* tek bir pointer, dinamik olarak ayrılmış karakter dizisinin başlangıç adresini gösteriyor
    SmartDevice** devices; // İlk yıldız (SmartDevice*) SmartDevice nesnesine işaret eden pointer, İkinci yıldız (SmartDevice**) bu pointerların dizisini tutan pointer, Yani devices aslında bir dizi pointera işaret eden bir pointer
    int deviceIndex;
    int maxDevices;

    public:

    SmartHome(char* homeName, int maxDevices, ){
        homeName = new char[strlen(name) + 1];
        strcpy(homeName, name);
        maxDevices = maxDevices;
        devices = new SmartDevice*[maxDevices]; // maxdevice sayisi kadar bellekte yer ayirtiyor
        deviceIndex = 0;
    }

    ~SmartHome(){
        delete[] homeName;
        delete[] devices;
    }

    void addDevice(const SmartDevice& device) {
        if (deviceIndex < maxDevices) {
            devices[deviceIndex] = new SmartDevice(device);
            std::cout << "Added: " << device.getName() << std::endl;
            deviceIndex++;
        } else {
            std::cout << "Cannot add more devices. Maximum limit reached." << std::endl;
        }
    }

    bool removeDevice(const char* deviceName) {
        for (int i = 0; i < deviceIndex; i++) {
            if (strcmp(devices[i]->getName(), deviceName) == 0) {
                // Free memory for the removed device
                delete devices[i];
                
                // Shift all devices after this one back by one position
                for (int j = i; j < deviceIndex - 1; j++) {
                    devices[j] = devices[j + 1];
                }
                
                deviceIndex--;
                return true;
            }
        }
        return false;
    }

    void showDevices() const {
        std::cout << "Devices in " << homeName << ":" << std::endl;
        for (int i = 0; i < deviceIndex; i++) {
            devices[i]->showStatus();
            if (i < deviceIndex - 1) {
                std::cout << std::endl;
            }
        }
    }

};

    

    

      
    