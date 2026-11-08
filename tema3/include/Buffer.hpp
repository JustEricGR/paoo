#include <iostream>

class Buffer {
    private:
    int m_size;
    int *m_data;

    public:
    Buffer(int size);//constructor
    ~Buffer();//destructor
    Buffer(const Buffer &other);//copy constructor
    Buffer &operator=(const Buffer &other);//copy assignment

    void print() const;

};

// Item 12: clasa derivata trebuie sa copieze si partea de Buffer
class NamedBuffer : public Buffer {
    private:
    int m_id;

    public:
    NamedBuffer(int size, int id);
    NamedBuffer(const NamedBuffer &other);
    NamedBuffer &operator=(const NamedBuffer &other);

    void print() const;

};
