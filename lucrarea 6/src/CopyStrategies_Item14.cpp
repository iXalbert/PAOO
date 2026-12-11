#include "CopyStrategies_Item14.hpp"
#include <iostream>
#include <utility>

namespace Item14 {

void lockMutex(RawMutex* m) {
    if (m) {
        m->isLocked = true;
        std::cout << "  [MUTEX] Blocat: " << m->name << "\n";
    }
}

void unlockMutex(RawMutex* m) {
    if (m) {
        m->isLocked = false;
        std::cout << "  [MUTEX] Deblocat: " << m->name << "\n";
    }
}

// --- Strategia 1: Prohibit Copying ---
ScopedMutexLock::ScopedMutexLock(RawMutex* m) : m_mutexPtr(m) {
    lockMutex(m_mutexPtr);
}

ScopedMutexLock::~ScopedMutexLock() {
    unlockMutex(m_mutexPtr);
}

// --- Strategia 2: Reference-Counting ---
SharedMutexLock::SharedMutexLock(RawMutex* m)
    : m_mutexPtr(m, unlockMutex) // Folosim unlockMutex ca Custom Deleter in loc de delete!
{
    lockMutex(m_mutexPtr.get());
}

// --- Strategia 3: Deep Copy ---
NetworkPacketBuffer::NetworkPacketBuffer(const char* payload) {
    m_size = std::strlen(payload) + 1;
    m_buffer = new char[m_size];
    std::memcpy(m_buffer, payload, m_size);
    std::cout << "  [BUFFER] Alocat (" << static_cast<void*>(m_buffer) << "): \"" << m_buffer << "\"\n";
}

NetworkPacketBuffer::~NetworkPacketBuffer() {
    std::cout << "  [BUFFER] Eliberat (" << static_cast<void*>(m_buffer) << ")\n";
    delete[] m_buffer;
}

NetworkPacketBuffer::NetworkPacketBuffer(const NetworkPacketBuffer& other)
    : m_size(other.m_size), m_buffer(new char[other.m_size]) {
    std::memcpy(m_buffer, other.m_buffer, m_size);
    std::cout << "  [BUFFER] Deep Copy Constructor (" << static_cast<void*>(m_buffer) << ")\n";
}

NetworkPacketBuffer& NetworkPacketBuffer::operator=(const NetworkPacketBuffer& other) {
    if (this != &other) { // Protectie la self-assignment (Item 11)
        char* newBuffer = new char[other.m_size]; // Exception-safe allocation
        std::memcpy(newBuffer, other.m_buffer, other.m_size);

        delete[] m_buffer;
        m_buffer = newBuffer;
        m_size = other.m_size;
        std::cout << "  [BUFFER] Deep Copy Assignment (" << static_cast<void*>(m_buffer) << ")\n";
    }
    return *this;
}

void NetworkPacketBuffer::setByte(std::size_t index, char value) {
    if (index < m_size - 1) {
        m_buffer[index] = value;
    }
}

// --- Strategia 4: Transfer Ownership ---
SocketHandle::SocketHandle(int descriptor) : m_fd(descriptor) {
    std::cout << "  [SOCKET] Deschis descriptor: " << m_fd << "\n";
}

SocketHandle::~SocketHandle() {
    if (m_fd != -1) {
        std::cout << "  [SOCKET] Inchis descriptor: " << m_fd << "\n";
    } else {
        std::cout << "  [SOCKET] Destructor apelat pe un handle gol (mutat)\n";
    }
}

SocketHandle::SocketHandle(SocketHandle&& other) noexcept : m_fd(other.m_fd) {
    other.m_fd = -1; // Invalidam sursa ca sa nu inchida socket-ul la distrugere
    std::cout << "  [SOCKET] Move Constructor -> proprietate transferata pentru fd: " << m_fd << "\n";
}

SocketHandle& SocketHandle::operator=(SocketHandle&& other) noexcept {
    if (this != &other) {
        if (m_fd != -1) {
            std::cout << "  [SOCKET] Inchidere fd vechi inainte de mutare: " << m_fd << "\n";
        }
        m_fd = other.m_fd;
        other.m_fd = -1;
        std::cout << "  [SOCKET] Move Assignment -> proprietate transferata pentru fd: " << m_fd << "\n";
    }
    return *this;
}

// --- Functie de testare ---
void demonstrateAllCopyStrategies() {
    std::cout << "\n================ ITEM 14: STRATEGII DE COPIERE ================\n";

    // 1. Prohibit copying
    std::cout << "\n1. Strategia 1: Interzicerea copierii (ScopedMutexLock)\n";
    RawMutex m1{"GlobalConfigMutex", false};
    {
        ScopedMutexLock lock1(&m1);
        // ScopedMutexLock lock2 = lock1; // EROARE DE COMPILARE! Exact ce ne dorim.
    }

    // 2. Reference counting
    std::cout << "\n2. Strategia 2: Reference Counting cu Custom Deleter (SharedMutexLock)\n";
    RawMutex m2{"CacheAccessMutex", false};
    {
        SharedMutexLock sLock1(&m2);
        {
            SharedMutexLock sLock2 = sLock1; // Permis! Ambele impart acelasi mutex.
            std::cout << "  [INFO] sLock2 a fost creat prin copiere. Mutex-ul ramane blocat.\n";
        } // sLock2 iese din scope, dar m2 NU se deblocheaza inca!
        std::cout << "  [INFO] sLock2 a iesit din scope. Mutex-ul este inca blocat: "
                  << (m2.isLocked ? "DA" : "NU") << "\n";
    } // Abia acum cand si sLock1 iese din scope se apeleaza unlockMutex!

    // 3. Deep Copy
    std::cout << "\n3. Strategia 3: Deep Copy (NetworkPacketBuffer)\n";
    {
        NetworkPacketBuffer pkt1("HELLO_SERVER");
        NetworkPacketBuffer pkt2 = pkt1; // Deep copy
        pkt2.setByte(0, 'X');            // Modificam doar copia

        std::cout << "  [VERIFICARE] pkt1: " << pkt1.data() << " | pkt2: " << pkt2.data() << "\n";
    }

    // 4. Transfer Ownership
    std::cout << "\n4. Strategia 4: Transferul proprietatii (SocketHandle)\n";
    {
        SocketHandle sock1(42);
        SocketHandle sock2 = std::move(sock1); // Transferam proprietatea
        std::cout << "  [VERIFICARE] sock1 fd: " << sock1.getDescriptor()
                  << " | sock2 fd: " << sock2.getDescriptor() << "\n";
    }
}

} // namespace Item14