#include "Buffer.hpp"

Buffer::Buffer(int size) : m_size(size), m_data(new int[size]) {
    for(int i=0;i<m_size;i++) {
        m_data[i]=i;
    }
    std::cout << "[Constructor] S-a alocat memorie la adresa: " << m_data << "\n";
}

Buffer::~Buffer() {
    std::cout << "[Destructor] Se elibereaza memoria de la adresa: " << m_data << "\n";
    delete[] m_data;
}

Buffer::Buffer(const Buffer &other) : m_size(other.m_size), m_data(new int[other.m_size]) {
    for(int i=0;i<m_size;i++) {
        m_data[i]=other.m_data[i];
    }
    std::cout << "[Copy constructor] Copie adanca din " << other.m_data << " in " << m_data << "\n";
}

Buffer &Buffer::operator=(const Buffer &other) {
    if (this == &other) {
        return *this;
    }
    delete[] m_data;
    m_size = other.m_size;
    m_data = new int[m_size];
    for(int i=0;i<m_size;i++) {
        m_data[i]=other.m_data[i];
    }
    std::cout << "[operator=] Copie adanca din " << other.m_data << " in " << m_data << "\n";
    return *this;
}

void Buffer::print() const {
    std::cout << "Buffer [Dim: " << m_size << "] Valori: ";
    for (int i = 0; i < m_size; ++i) {
        std::cout << m_data[i] << " ";
    }
    std::cout << "\n";
}

Lock::Lock(std::mutex &m) : m_mutex(m) {
    m_mutex.lock();
    std::cout << "[Lock] mutex blocat\n";
}

Lock::~Lock() {
    m_mutex.unlock();
    std::cout << "[Lock] mutex deblocat\n";
}
