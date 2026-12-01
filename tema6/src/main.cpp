#include "Counter.hpp"
#include <chrono>
#include <memory>
#include <thread>
#include <vector>

// Semafor care lasa doar 2 fire sa lucreze in acelasi timp
std::counting_semaphore<2> g_sem(2);

void worker(int id, std::shared_ptr<Counter> counter) {
    SemaphoreGuard guard(g_sem);   // semafor RAII
    log("Firul " + std::to_string(id) + " a intrat (max 2 in acelasi timp)");

    for (int i = 0; i < 1000; i++) {
        counter->increment();      // mutex RAII in interiorul lui increment()
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    log("Firul " + std::to_string(id) + " a iesit");
}   // aici guard elibereaza semaforul

int main(void) {
    std::cout << "--- 1. Pointeri RAII (smart pointers) ---\n";
    {
        std::unique_ptr<Counter> u = std::make_unique<Counter>();
        u->increment();
        std::cout << "unique_ptr: valoare = " << u->get() << "\n";
    }   // unique_ptr sterge singur obiectul aici
    std::cout << "unique_ptr a eliberat memoria la iesirea din bloc\n";

    std::shared_ptr<Counter> counter = std::make_shared<Counter>();

    std::cout << "\n--- 2. Fire de executie, semafoare si mutex-uri RAII ---\n";
    std::vector<std::thread> threads;
    for (int i = 1; i <= 5; i++) {
        threads.push_back(std::thread(worker, i, counter));   // fiecare fir primeste o copie a shared_ptr
    }

    for (auto &t : threads) {
        t.join();
    }

    std::cout << "\nValoare finala: " << counter->get() << " (asteptat 5000)\n";
    std::cout << "Proprietari ai contorului: " << counter.use_count() << "\n";

    std::cout << "\n--- Sfarsit main ---\n";
    return 0;

}
