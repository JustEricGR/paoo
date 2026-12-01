#include "Buffer.hpp"

namespace memorie {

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

Buffer::Buffer(Buffer &&other) noexcept : m_size(other.m_size), m_data(other.m_data) {
    std::cout << "[Move constructor] Am mutat " << m_data << "\n";
    other.m_size = 0;
    other.m_data = nullptr;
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
    std::cout << "[Copy assignment] Am copiat din " << other.m_data << " in " << m_data << "\n";
    return *this;
}

Buffer &Buffer::operator=(Buffer &&other) noexcept {
    if (this == &other) {
        return *this;
    }
    delete[] m_data;
    m_size = other.m_size;
    m_data = other.m_data;
    other.m_size = 0;
    other.m_data = nullptr;
    std::cout << "[Move assignment] Am mutat " << m_data << "\n";
    return *this;
}

Buffer Buffer::operator+(const Buffer &other) const {
    int size = m_size < other.m_size ? m_size : other.m_size;
    Buffer result(size);
    for(int i=0;i<size;i++) {
        result.m_data[i] = m_data[i] + other.m_data[i];
    }
    return result;
}

int &Buffer::operator[](int index) {
    return m_data[index];
}

std::ostream &operator<<(std::ostream &out, const Buffer &b) {
    out << "Buffer [Dim: " << b.m_size << "] Valori: ";
    for (int i = 0; i < b.m_size; ++i) {
        out << b.m_data[i] << " ";
    }
    return out;
}

}
