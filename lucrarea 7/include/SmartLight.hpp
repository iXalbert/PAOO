#ifndef SMART_LIGHT_HPP
#define SMART_LIGHT_HPP

#include "BaseDevice.hpp"

namespace SmartHome {
namespace Devices {

class SmartLight : public BaseDevice {
public:
    SmartLight(const std::string& name, const char* firmwareTag, double baseWatts, int brightness);
    ~SmartLight() override = default;

    // Copy & Move assignment apelate si in subclasa (delegare catre clasa de baza)
    SmartLight(const SmartLight& other) = default;
    SmartLight& operator=(const SmartLight& other);

    SmartLight(SmartLight&& other) noexcept = default;
    SmartLight& operator=(SmartLight&& other) noexcept;

    void setBrightness(int level);
    double getPowerConsumption() const override;
    std::string getStatus() const override;
    void performDiagnostics() const override;

private:
    int m_brightness; // Procentaj 0 - 100
};

} // namespace Devices
} // namespace SmartHome

#endif // SMART_LIGHT_HPP