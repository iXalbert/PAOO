#include "SmartLight.hpp"
#include <iostream>
#include <algorithm>

namespace SmartHome {
namespace Devices {

SmartLight::SmartLight(const std::string& name, const char* firmwareTag, double baseWatts, int brightness)
    : BaseDevice(name, firmwareTag, baseWatts), m_brightness(std::clamp(brightness, 0, 100)) {}

SmartLight& SmartLight::operator=(const SmartLight& other) {
    if (this != &other) {
        BaseDevice::operator=(other); // Apelam explicit copy assignment-ul bazei!
        m_brightness = other.m_brightness;
    }
    return *this;
}

SmartLight& SmartLight::operator=(SmartLight&& other) noexcept {
    if (this != &other) {
        BaseDevice::operator=(std::move(other)); // Apelam explicit move assignment-ul bazei!
        m_brightness = other.m_brightness;
        other.m_brightness = 0;
    }
    return *this;
}

void SmartLight::setBrightness(int level) {
    m_brightness = std::clamp(level, 0, 100);
}

double SmartLight::getPowerConsumption() const {
    if (!m_isOn) return 0.0;
    return m_baseWatts * (m_brightness / 100.0);
}

std::string SmartLight::getStatus() const {
    return BaseDevice::getStatus() + " | Luminozitate: " + std::to_string(m_brightness) + "%";
}

void SmartLight::performDiagnostics() const {
    std::cout << "  [Diagnoza SmartLight] Testare LED-uri RGB pentru " << m_name
              << " la " << m_brightness << "%... OK.\n";
}

} // namespace Devices
} // namespace SmartHome