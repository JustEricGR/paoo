#include "Buffer.hpp"
#include <cstdlib>

Buffer::Buffer(int size) : m_size(size) {
    m_data=(int*)malloc(m_size*sizeof(int));

    for(int i=0;i<m_size;i++) {
        m_data[i]=i;
    }
    std::cout << "[Constructor] S-a alocat memorie cu malloc la adresa: " << m_data << "\n";
}

Buffer::~Buffer()  {
    std::cout << "[Destructor] Se elibereaza memoria cu free de la adresa: " << m_data << "\n";
    free(m_data);
}

Buffer::Buffer(const Buffer &other) : m_size(other.m_size) {
    m_data=(int*)malloc(m_size*sizeof(int));
    for(int i=0;i<m_size;i++) {
        m_data[i]=other.m_data[i];
    }
    std::cout<<"Am copiat toate elementele din "<<other.m_data<<" in "<<m_data;
}

Buffer::Buffer(Buffer &&other) noexcept : m_size(other.m_size), m_data(other.m_data) {
    std::cout<<"Am mutat toate elementele din "<<other.m_data<<" in "<<m_data;
    other.m_size=0;
    other.m_data=nullptr;
}

void Buffer::print() const {
    std::cout << "Buffer [Dim: " << m_size << "] Valori: ";
    for (size_t i = 0; i < m_size; ++i) {
        std::cout << m_data[i] << " ";
    }
    std::cout << "\n";
}