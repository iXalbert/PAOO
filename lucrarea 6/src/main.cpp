#include "ResourceRAII_Item13.hpp"
#include "CopyStrategies_Item14.hpp"
#include <iostream>

int main() {
    std::cout << "===============================================================\n";
    std::cout << "   EFFECTIVE C++: ITEM 13 & ITEM 14 (Resource Management)      \n";
    std::cout << "===============================================================\n";

    // Item 13: Demonstratie cu si fara RAII in conditii de exceptie
    Item13::demonstrateUnsafeRawPointer(true);
    Item13::demonstrateUniquePtrRAII(true);
    Item13::demonstrateSharedPtrRAII();

    // Item 14: Demonstratia celor 4 comportamente de copiere pentru clase RAII
    Item14::demonstrateAllCopyStrategies();

    std::cout << "\nProgram finalizat cu succes.\n";
    return 0;
}