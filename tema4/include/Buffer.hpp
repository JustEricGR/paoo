#include <iostream>
#include <mutex>

// Item 13: Buffer este un obiect care gestioneaza o resursa (memoria).
// Resursa e luata in constructor si eliberata in destructor (RAII).
class Buffer {
    private:
    int m_size;
    int *m_data;

    public:
    Buffer(int size);//constructor
    ~Buffer();//destructor

    // Item 14: la copiere facem copie adanca (fiecare Buffer are memoria lui)
    Buffer(const Buffer &other);
    Buffer &operator=(const Buffer &other);

    void print() const;

};

// Item 14: Lock blocheaza un mutex in constructor si il deblocheaza in destructor.
// Copierea unui Lock nu are sens, asa ca o interzicem.
class Lock {
    private:
    std::mutex &m_mutex;

    public:
    Lock(std::mutex &m);
    ~Lock();

    Lock(const Lock &other) = delete;
    Lock &operator=(const Lock &other) = delete;

};
