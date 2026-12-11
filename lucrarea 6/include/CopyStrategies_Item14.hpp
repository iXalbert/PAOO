#ifndef COPY_STRATEGIES_ITEM14_HPP
#define COPY_STRATEGIES_ITEM14_HPP

#include <string>
#include <memory>
#include <cstring>

namespace Item14 {

// Simulare API C-style pentru un Mutex de sistem
struct RawMutex {
    std::string name;
    bool isLocked;
};

void lockMutex(RawMutex* m);
void unlockMutex(RawMutex* m);

// ============================================================================
// STRATEGIA 1: Interzicerea copierii (Prohibit Copying)
// Potrivita cand nu are sens sa existe doua copii ale aceleiasi resurse (ex: un Lock)
// ============================================================================
class ScopedMutexLock {
public:
    explicit ScopedMutexLock(RawMutex* m);
    ~ScopedMutexLock();

    // Interzicem explicit copierea si atribuirea
    ScopedMutexLock(const ScopedMutexLock&) = delete;
    ScopedMutexLock& operator=(const ScopedMutexLock&) = delete;

private:
    RawMutex* m_mutexPtr;
};

// ============================================================================
// STRATEGIA 2: Reference-Counting cu Custom Deleter
// Resursa este eliberata doar cand ultimul obiect care o detine este distrus
// ============================================================================
class SharedMutexLock {
public:
    explicit SharedMutexLock(RawMutex* m);
    // Nu avem nevoie de destructor explicit! std::shared_ptr apeleaza custom deleter-ul.

private:
    std::shared_ptr<RawMutex> m_mutexPtr;
};

// ============================================================================
// STRATEGIA 3: Deep Copy (Copierea resursei subiacente)
// Fiecare obiect isi gestioneaza propria zona de memorie alocata dinamic
// ============================================================================
class NetworkPacketBuffer {
public:
    explicit NetworkPacketBuffer(const char* payload);
    ~NetworkPacketBuffer();

    // Copy Constructor & Copy Assignment realizeaza Deep Copy
    NetworkPacketBuffer(const NetworkPacketBuffer& other);
    NetworkPacketBuffer& operator=(const NetworkPacketBuffer& other);

    void setByte(std::size_t index, char value);
    const char* data() const { return m_buffer; }

private:
    std::size_t m_size;
    char* m_buffer;
};

// ============================================================================
// STRATEGIA 4: Transferul proprietatii (Move Semantics)
// Doar un singur obiect detine resursa la un moment dat, dar proprietatea poate fi mutata
// ============================================================================
class SocketHandle {
public:
    explicit SocketHandle(int descriptor);
    ~SocketHandle();

    // Copierea este interzisa
    SocketHandle(const SocketHandle&) = delete;
    SocketHandle& operator=(const SocketHandle&) = delete;

    // Mutarea este permisa (transfera descriptorul si invalideaza sursa)
    SocketHandle(SocketHandle&& other) noexcept;
    SocketHandle& operator=(SocketHandle&& other) noexcept;

    int getDescriptor() const { return m_fd; }

private:
    int m_fd;
};

// Functie demonstrativa pentru toate cele 4 strategii
void demonstrateAllCopyStrategies();

} // namespace Item14

#endif // COPY_STRATEGIES_ITEM14_HPP