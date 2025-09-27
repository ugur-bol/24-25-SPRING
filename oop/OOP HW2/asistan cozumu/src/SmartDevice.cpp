#include "../include/SmartDevice.h"
#include <iostream>
#include <cstring>

int SmartDevice::deviceCount = 0;

SmartDevice::SmartDevice() : name{new char[13]}, type{new char[12]}, status{false}, powerConsumption{0}, usageCount{0} 
{
    strcpy(name, "DefaultDevice");
    strcpy(type, "DefaultType");
    deviceCount++;
}

SmartDevice::SmartDevice(const char* name_, const char* type_, int power) : status(false), powerConsumption{power}, usageCount{0} 
{
    name = new char[strlen(name_) + 1];
    strcpy(name, name_);
    type = new char[strlen(type_) + 1];
    strcpy(type, type_);
    deviceCount++;
}

SmartDevice::SmartDevice(const SmartDevice& other) : status{other.status}, powerConsumption{other.powerConsumption}, usageCount{other.usageCount} 
{
    name = new char[strlen(other.name) + 1];
    strcpy(name, other.name);
    type = new char[strlen(other.type) + 1];
    strcpy(type, other.type);
    deviceCount++;
}

SmartDevice::~SmartDevice() 
{
    delete[] name;
    delete[] type;
    deviceCount--;
}

void SmartDevice::togglePower() 
{
    status = !status;
    std::cout << name << " turned " << (status ? "ON" : "OFF") << "\n";
}

void SmartDevice::showStatus() const 
{
    std::cout << "Name: " << name << "\n";
    std::cout << "Type: " << type << "\n";
    std::cout << "Power Consumption: " << powerConsumption << "W\n";
    std::cout << "Status: " << (status ? "ON" : "OFF") << "\n";
    usageCount++;  // allow modification in const method
}

int SmartDevice::getUsageCount() const 
{
    return usageCount;
}

const char* SmartDevice::getName() const 
{
    return name;
}

void SmartDevice::setName(const char* newName) 
{
    delete[] name;
    name = new char[strlen(newName) + 1];
    strcpy(name, newName);
}

int SmartDevice::getDeviceCount() 
{
    return deviceCount;
}