#ifndef RESOURCE_RAII_ITEM13_HPP
#define RESOURCE_RAII_ITEM13_HPP

#include <string>
#include <memory>

namespace Item13 {

// Simuleaza o resursa externa (ex: o conexiune la baza de date)
class DatabaseConnection {
public:
    explicit DatabaseConnection(const std::string& dbName);
    ~DatabaseConnection();

    void executeQuery(const std::string& query) const;
    std::string getName() const { return m_dbName; }

private:
    std::string m_dbName;
};

// Functie factory care returneaza un pointer brut (periculos daca nu e gestionat prin RAII)
DatabaseConnection* createRawConnection(const std::string& dbName);

// Demonstratii pentru Item 13
void demonstrateUnsafeRawPointer(bool simulateError);
void demonstrateUniquePtrRAII(bool simulateError);
void demonstrateSharedPtrRAII();

} // namespace Item13

#endif // RESOURCE_RAII_ITEM13_HPP