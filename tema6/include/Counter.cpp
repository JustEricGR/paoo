#include "Counter.hpp"

Counter::Counter() : m_value(0) {
    std::cout << "[Constructor] Counter creat\n";
}

Counter::~Counter() {
    std::cout << "[Destructor] Counter distrus\n";
}

void Counter::increment() {
    // mutex RAII: lock_guard blocheaza mutex-ul aici si il deblocheaza
    // automat la iesirea din functie
    std::lock_guard<std::mutex> lock(m_mutex);
    m_value++;
}

int Counter::get() {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_value;
}

SemaphoreGuard::SemaphoreGuard(std::counting_semaphore<2> &sem) : m_sem(sem) {
    m_sem.acquire();
}

SemaphoreGuard::~SemaphoreGuard() {
    m_sem.release();
}

std::mutex g_logMutex;

void log(const std::string &text) {
    std::lock_guard<std::mutex> lock(g_logMutex);
    std::cout << text << "\n";
}
