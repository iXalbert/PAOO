#include "BaseDevice.hpp"
#include <iostream>
#include <cstring>

namespace SmartHome {
namespace Devices {

BaseDevice::BaseDevice(const std::string& name, const char* firmwareTag, double baseWatts)
    : m_name(name), m_firmwareTag(nullptr), m_baseWatts(baseWatts), m_isOn(false) {
    if (firmwareTag) {
        m_firmwareTag = new char[std::strlen(firmwareTag) + 1];
        std::strcpy(m_firmwareTag, firmwareTag);
    }
}

BaseDevice::~BaseDevice() {
    delete[] m_firmwareTag;
}

// Copy Constructor
BaseDevice::BaseDevice(const BaseDevice& other)
    : m_name(other.m_name), m_firmwareTag(nullptr), m_baseWatts(other.m_baseWatts), m_isOn(other.m_isOn) {
    std::cout << "  [BaseDevice] Copy Constructor apelat pentru: " << m_name << "\n";
    if (other.m_firmwareTag) {
        m_firmwareTag = new char[std::strlen(other.m_firmwareTag) + 1];
        std::strcpy(m_firmwareTag, other.m_firmwareTag);
    }
}

// Copy Assignment Operator
BaseDevice& BaseDevice::operator=(const BaseDevice& other) {
    std::cout << "  [BaseDevice] Copy Assignment Operator (=) apelat pentru: " << other.m_name << "\n";
    if (this == &other) {
        return *this; // Protectie la self-assignment
    }

    // Alocam intai noua resursa (exception-safe)
    char* newTag = nullptr;
    if (other.m_firmwareTag) {
        newTag = new char[std::strlen(other.m_firmwareTag) + 1];
        std::strcpy(newTag, other.m_firmwareTag);
    }

    // Eliberam vechea resursa si copiem datele
    delete[] m_firmwareTag;
    m_firmwareTag = newTag;
    m_name = other.m_name;
    m_baseWatts = other.m_baseWatts;
    m_isOn = other.m_isOn;

    return *this;
}

// Move Constructor
BaseDevice::BaseDevice(BaseDevice&& other) noexcept
    : m_name(std::move(other.m_name)),
      m_firmwareTag(other.m_firmwareTag),
      m_baseWatts(other.m_baseWatts),
      m_isOn(other.m_isOn) {
    std::cout << "  [BaseDevice] Move Constructor apelat pentru: " << m_name << "\n";
    other.m_firmwareTag = nullptr;
    other.m_baseWatts = 0.0;
    other.m_isOn = false;
}

// Move Assignment Operator
BaseDevice& BaseDevice::operator=(BaseDevice&& other) noexcept {
    std::cout << "  [BaseDevice] Move Assignment Operator (=) apelat pentru: " << other.m_name << "\n";
    if (this == &other) {
        return *this;
    }

    delete[] m_firmwareTag;

    m_name = std::move(other.m_name);
    m_firmwareTag = other.m_firmwareTag;
    m_baseWatts = other.m_baseWatts;
    m_isOn = other.m_isOn;

    // Lasam obiectul sursa intr-o stare valida, dar goala
    other.m_firmwareTag = nullptr;
    other.m_baseWatts = 0.0;
    other.m_isOn = false;

    return *this;
}

void BaseDevice::turnOn() {
    m_isOn = true;
}

void BaseDevice::turnOff() {
    m_isOn = false;
}

double BaseDevice::getPowerConsumption() const {
    return m_isOn ? m_baseWatts : 0.0;
}

std::string BaseDevice::getStatus() const {
    return m_name + " [FW: " + getFirmwareTag() + "] -> " + (m_isOn ? "ON" : "OFF");
}

void BaseDevice::performDiagnostics() const {
    std::cout << "  [Diagnoza Generala] Verificare conexiune pentru " << m_name << "... OK.\n";
}

double BaseDevice::operator+(const BaseDevice& other) const {
    return this->getPowerConsumption() + other.getPowerConsumption();
}

bool BaseDevice::operator==(const BaseDevice& other) const {
    return (m_name == other.m_name) && (m_baseWatts == other.m_baseWatts);
}

std::ostream& operator<<(std::ostream& os, const BaseDevice& device) {
    os << device.getStatus() << " | Consum: " << device.getPowerConsumption() << "W";
    return os;
}

} // namespace Devices
} // namespace SmartHome