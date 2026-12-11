#include "SmartThermostat.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>

namespace SmartHome {
namespace Devices {

SmartThermostat::SmartThermostat(const std::string& name, const char* firmwareTag, double baseWatts, double targetTemp)
    : BaseDevice(name, firmwareTag, baseWatts), m_targetTemp(targetTemp) {}

SmartThermostat& SmartThermostat::operator=(const SmartThermostat& other) {
    if (this != &other) {
        BaseDevice::operator=(other);
        m_targetTemp = other.m_targetTemp;
    }
    return *this;
}

SmartThermostat& SmartThermostat::operator=(SmartThermostat&& other) noexcept {
    if (this != &other) {
        BaseDevice::operator=(std::move(other));
        m_targetTemp = other.m_targetTemp;
        other.m_targetTemp = 0.0;
    }
    return *this;
}

void SmartThermostat::setTargetTemperature(double temp) {
    m_targetTemp = temp;
}

double SmartThermostat::getPowerConsumption() const {
    if (!m_isOn) return 0.0;
    // Consumul creste proportional daca temperatura tinta depaseste 21.0 grade
    double extraLoad = (m_targetTemp > 21.0) ? (m_targetTemp - 21.0) * 15.0 : 0.0;
    return m_baseWatts + extraLoad;
}

std::string SmartThermostat::getStatus() const {
    std::ostringstream oss;
    oss << BaseDevice::getStatus() << " | Temp Tinta: " << std::fixed << std::setprecision(1) << m_targetTemp << " C";
    return oss.str();
}

void SmartThermostat::performDiagnostics() const {
    std::cout << "  [Diagnoza Termostat] Calibrare senzor NTC pentru " << m_name
              << " (" << m_targetTemp << " C)... OK.\n";
}

} // namespace Devices
} // namespace SmartHome