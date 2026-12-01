#include <iostream>

namespace memorie {

class Buffer {
    private:
    int m_size;
    int *m_data;

    public:
    Buffer(int size);//constructor
    ~Buffer();//destructor
    Buffer(const Buffer &other);//copy constructor
    Buffer(Buffer &&other) noexcept;//move constructor

    // supraincarcarea operatorilor
    Buffer &operator=(const Buffer &other);//copy assignment
    Buffer &operator=(Buffer &&other) noexcept;//move assignment
    Buffer operator+(const Buffer &other) const;//aduna element cu element
    int &operator[](int index);//acces la un element

    friend std::ostream &operator<<(std::ostream &out, const Buffer &b);//afisare

};

}
