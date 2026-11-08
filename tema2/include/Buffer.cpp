#include "Buffer.hpp"

// Item 4: membrii sunt initializati in lista de initializare,
// in aceeasi ordine in care sunt declarati in clasa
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

void Buffer::print() const {
    std::cout << "Buffer [Dim: " << m_size << "] Valori: ";
    for (int i = 0; i < m_size; ++i) {
        std::cout << m_data[i] << " ";
    }
    std::cout << "\n";
}
