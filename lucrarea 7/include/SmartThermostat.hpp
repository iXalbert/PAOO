#ifndef SMART_THERMOSTAT_HPP
#define SMART_THERMOSTAT_HPP

#include "BaseDevice.hpp"

namespace SmartHome {
namespace Devices {

class SmartThermostat : public BaseDevice {
public:
    SmartThermostat(const std::string& name, const char* firmwareTag, double baseWatts, double targetTemp);
    ~SmartThermostat() override = default;

    SmartThermostat(const SmartThermostat& other) = default;
    SmartThermostat& operator=(const SmartThermostat& other);

    SmartThermostat(SmartThermostat&& other) noexcept = default;
    SmartThermostat& operator=(SmartThermostat&& other) noexcept;

    void setTargetTemperature(double temp);
    double getPowerConsumption() const override;
    std::string getStatus() const override;
    void performDiagnostics() const override;

private:
    double m_targetTemp;
};

} // namespace Devices
} // namespace SmartHome

#endif // SMART_THERMOSTAT_HPP