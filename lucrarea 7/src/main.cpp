#include "SmartLight.hpp"
#include "SmartThermostat.hpp"
#include <iostream>
#include <vector>
#include <memory>

using namespace SmartHome::Devices;
using SmartHome::Interfaces::IDevice;

int main() {
    std::cout << "=========================================================\n";
    std::cout << "   DEMO LABORATOR PAOO: Operatori, Polimorfism, Namespace\n";
    std::cout << "=========================================================\n";

    // 1. Demonstratie Copy & Move Assignment Operators
    std::cout << "\n--- 1. Supraincarcarea Operatorilor (Copy & Move Assignment) ---\n";
    SmartLight livingLight("Lampa Living", "v1.2.0", 20.0, 80);
    livingLight.turnOn();

    SmartLight bedroomLight("Lampa Dormitor", "v1.0.0", 15.0, 50);
    std::cout << "Inainte de copy assignment:\n  " << bedroomLight << "\n";

    // Copy Assignment (=)
    bedroomLight = livingLight;
    std::cout << "Dupa copy assignment (bedroom = living):\n  " << bedroomLight << "\n";

    // Move Assignment (=)
    SmartLight officeLight("Lampa Birou", "v2.0.1", 25.0, 100);
    officeLight.turnOn();
    bedroomLight = std::move(officeLight);
    std::cout << "Dupa move assignment (bedroom = std::move(office)):\n";
    std::cout << "  Destinatie: " << bedroomLight << "\n";
    std::cout << "  Sursa (mutata): " << officeLight << "\n";

    // Operatori + si ==
    SmartThermostat mainThermo("Termostat Hol", "v3.1.4", 50.0, 23.5);
    mainThermo.turnOn();

    std::cout << "\n--- 2. Operatori aritmetici si relationali (+, ==, <<) ---\n";
    std::cout << "Dispozitiv 1: " << bedroomLight << "\n";
    std::cout << "Dispozitiv 2: " << mainThermo << "\n";
    std::cout << "Consum total combinat (operator+): " << (bedroomLight + mainThermo) << "W\n";
    std::cout << "Sunt identice? (operator==): " << (bedroomLight == livingLight ? "DA" : "NU") << "\n";

    // 3. Polimorfism prin Interfata IDevice si Clasa de Baza BaseDevice
    std::cout << "\n--- 3. Polimorfism, Interfete si Functii Virtuale ---\n";
    std::vector<std::unique_ptr<BaseDevice>> smartHomeSystem;
    smartHomeSystem.push_back(std::make_unique<SmartLight>("Spoturi Bucatarie", "v1.5", 30.0, 75));
    smartHomeSystem.push_back(std::make_unique<SmartThermostat>("Termostat Etaj", "v3.2", 45.0, 22.0));

    for (const auto& device : smartHomeSystem) {
        // Apel polimorfic prin interfata / clasa de baza
        IDevice* ifacePtr = device.get();
        ifacePtr->turnOn();
        std::cout << "  Status (IDevice): " << ifacePtr->getStatus()
                  << " | Consum: " << ifacePtr->getPowerConsumption() << "W\n";
        device->performDiagnostics();
    }

    return 0;
}