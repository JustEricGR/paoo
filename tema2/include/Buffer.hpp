#include <iostream>

// Item 5: pentru Point compilatorul genereaza singur constructorul,
// copy constructorul, operator= si destructorul.
class Point {
    public:
    int x;
    int y;
};

class Buffer {
    private:
    int m_size;
    int *m_data;

    public:
    Buffer(int size);//constructor
    ~Buffer();//destructor

    // Item 6: nu vrem ca Buffer sa poata fi copiat
    Buffer(const Buffer &other) = delete;
    Buffer &operator=(const Buffer &other) = delete;

    void print() const;

};
