#include "ResourceRAII_Item13.hpp"
#include <iostream>
#include <stdexcept>

namespace Item13 {

DatabaseConnection::DatabaseConnection(const std::string& dbName)
    : m_dbName(dbName) {
    std::cout << "  [DB] Conexiune deschisa catre: " << m_dbName << "\n";
}

DatabaseConnection::~DatabaseConnection() {
    std::cout << "  [DB] Conexiune inchisa si eliberata: " << m_dbName << "\n";
}

void DatabaseConnection::executeQuery(const std::string& query) const {
    std::cout << "  [DB -> " << m_dbName << "] Executie: " << query << "\n";
}

DatabaseConnection* createRawConnection(const std::string& dbName) {
    return new DatabaseConnection(dbName);
}

// PROBLEMA: Daca apare o exceptie sau un return prematur, 'delete' nu se mai apeleaza -> MEMORY LEAK!
void demonstrateUnsafeRawPointer(bool simulateError) {
    std::cout << "\n--- [Item 13] Varianta GRESITA (Raw Pointer fara RAII) ---\n";
    DatabaseConnection* conn = createRawConnection("UsersDB_Unsafe");

    try {
        conn->executeQuery("SELECT * FROM users;");
        if (simulateError) {
            throw std::runtime_error("Eroare de retea in timpul interogarii!");
        }
        delete conn; // Nu se va executa niciodata daca se arunca exceptia!
    } catch (const std::exception& e) {
        std::cout << "  [EROARE PRINSĂ] " << e.what() << "\n";
        std::cout << "  [ATENTIE] Destructorul pentru UsersDB_Unsafe NU a fost apelat (Resource Leak)!\n";
    }
}

// SOLUTIA 1: std::unique_ptr (proprietate exclusiva, eliberare garantata la iesirea din scope)
void demonstrateUniquePtrRAII(bool simulateError) {
    std::cout << "\n--- [Item 13] Varianta CORECTA 1 (std::unique_ptr) ---\n";
    try {
        std::unique_ptr<DatabaseConnection> conn(createRawConnection("OrdersDB_Unique"));
        conn->executeQuery("INSERT INTO orders VALUES (101);");

        if (simulateError) {
            throw std::runtime_error("Timeout la serverul de comenzi!");
        }
    } catch (const std::exception& e) {
        std::cout << "  [EROARE PRINSĂ] " << e.what() << "\n";
        std::cout << "  [OK] Resursa a fost deja eliberata automat inainte de catch!\n";
    }
}

// SOLUTIA 2: std::shared_ptr (proprietate partajata prin reference counting)
void demonstrateSharedPtrRAII() {
    std::cout << "\n--- [Item 13] Varianta CORECTA 2 (std::shared_ptr) ---\n";
    std::shared_ptr<DatabaseConnection> conn1 = std::make_shared<DatabaseConnection>("AnalyticsDB_Shared");
    {
        std::shared_ptr<DatabaseConnection> conn2 = conn1; // Contorul de referinte devine 2
        std::cout << "  [INFO] Referinte active: " << conn1.use_count() << "\n";
        conn2->executeQuery("UPDATE stats SET views = views + 1;");
    } // conn2 iese din scope, contorul scade la 1 (resursa NU se distruge inca)

    std::cout << "  [INFO] Dupa iesirea lui conn2, referinte active: " << conn1.use_count() << "\n";
    // Cand conn1 iese din functie, contorul devine 0 si conexiunea se inchide automat
}

} // namespace Item13