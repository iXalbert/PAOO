#ifndef BASE_DEVICE_HPP
#define BASE_DEVICE_HPP

#include "IDevice.hpp"
#include <string>
#include <ostream>

namespace SmartHome {
namespace Devices {

class BaseDevice : public Interfaces::IDevice {
public:
    BaseDevice(const std::string& name, const char* firmwareTag, double baseWatts);
    virtual ~BaseDevice(); // Destructor virtual obligatoriu pentru polimorfism

    // Copy Constructor & Copy Assignment Operator
    BaseDevice(const BaseDevice& other);
    BaseDevice& operator=(const BaseDevice& other);

    // Move Constructor & Move Assignment Operator
    BaseDevice(BaseDevice&& other) noexcept;
    BaseDevice& operator=(BaseDevice&& other) noexcept;

    // Implementari virtuale de baza
    void turnOn() override;
    void turnOff() override;
    double getPowerConsumption() const override;
    std::string getStatus() const override;

    // Functie virtuala specifica clasei de baza (poate fi suprascrisa in subclase)
    virtual void performDiagnostics() const;

    // Supraincarcare operatori suplimentari
    double operator+(const BaseDevice& other) const;
    bool operator==(const BaseDevice& other) const;
    friend std::ostream& operator<<(std::ostream& os, const BaseDevice& device);

    std::string getName() const { return m_name; }
    const char* getFirmwareTag() const { return m_firmwareTag ? m_firmwareTag : "N/A"; }

protected:
    std::string m_name;
    char* m_firmwareTag; // Resursa alocata dinamic (demonstreaza copy & move assignment)
    double m_baseWatts;
    bool m_isOn;
};

} // namespace Devices
} // namespace SmartHome

#endif // BASE_DEVICE_HPP