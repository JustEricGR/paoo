#include <iostream>

class Buffer {
    private:
    int m_size;
    int *m_data;

    public:
    Buffer(int size);//constructor
    ~Buffer();//desturctor
    Buffer(const Buffer &other);//copy constructor
    Buffer(Buffer &&other) noexcept;//move constructor

    void print() const;

};