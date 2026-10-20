#include "Buffer.hpp"
#include <utility>

int main(void) {
    std::cout << "--- 1. Creare obiect b1 ---\n";
    Buffer b1(10);
    b1.print();

    std::cout << "\n--- 2. Test Copy Constructor ---\n";
    Buffer b2=b1;
    b2.print();

    std::cout << "\n--- 3. Test Move Constructor ---\n";
    Buffer b3 = std::move(b1);
    b3.print();

    return 0;

}