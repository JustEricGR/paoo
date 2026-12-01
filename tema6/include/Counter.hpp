#include <iostream>
#include <mutex>
#include <semaphore>
#include <string>

// Contor folosit de mai multe fire de executie.
// Mutex-ul il protejeaza ca doua fire sa nu il modifice in acelasi timp.
class Counter {
    private:
    int m_value;
    std::mutex m_mutex;

    public:
    Counter();
    ~Counter();

    void increment();
    int get();

};

// Semafor RAII: face acquire() in constructor si release() in destructor,
// la fel cum std::lock_guard face lock()/unlock() pentru un mutex.
class SemaphoreGuard {
    private:
    std::counting_semaphore<2> &m_sem;

    public:
    SemaphoreGuard(std::counting_semaphore<2> &sem);
    ~SemaphoreGuard();

    SemaphoreGuard(const SemaphoreGuard &other) = delete;
    SemaphoreGuard &operator=(const SemaphoreGuard &other) = delete;

};

// Afisare protejata de mutex, ca mesajele firelor sa nu se amestece
void log(const std::string &text);
