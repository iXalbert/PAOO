#ifndef IDEVICE_HPP
#define IDEVICE_HPP

#include <string>

namespace SmartHome {
namespace Interfaces {

// Interfata (clasa pur abstracta - contine doar functii pur virtuale si destructor virtual)
class IDevice {
public:
    virtual ~IDevice() = default;

    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual double getPowerConsumption() const = 0;
    virtual std::string getStatus() const = 0;
};

} // namespace Interfaces
} // namespace SmartHome

#endif // IDEVICE_HPP