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
    std::cout << "[Copy constructor] Am copiat din " << other.m_data << " in " << m_data << "\n";
}

Buffer &Buffer::operator=(const Buffer &other) {
    // Item 11: daca e atribuire catre sine, nu facem nimic
    if (this == &other) {
        std::cout << "[operator=] Atribuire catre sine, nu fac nimic\n";
        return *this;
    }

    delete[] m_data;
    m_size = other.m_size;
    m_data = new int[m_size];
    for(int i=0;i<m_size;i++) {
        m_data[i]=other.m_data[i];
    }
    std::cout << "[operator=] Am copiat din " << other.m_data << " in " << m_data << "\n";

    // Item 10: returnam referinta la *this
    return *this;
}

void Buffer::print() const {
    std::cout << "Buffer [Dim: " << m_size << "] Valori: ";
    for (int i = 0; i < m_size; ++i) {
        std::cout << m_data[i] << " ";
    }
    std::cout << "\n";
}

NamedBuffer::NamedBuffer(int size, int id) : Buffer(size), m_id(id) {}

// Item 12: copiem si partea de baza (Buffer), nu doar m_id
NamedBuffer::NamedBuffer(const NamedBuffer &other) : Buffer(other), m_id(other.m_id) {}

NamedBuffer &NamedBuffer::operator=(const NamedBuffer &other) {
    if (this == &other) {
        return *this;
    }
    Buffer::operator=(other);   // Item 12: atribuim si partea de baza
    m_id = other.m_id;
    return *this;
}

void NamedBuffer::print() const {
    std::cout << "NamedBuffer id " << m_id << " -> ";
    Buffer::print();
}
