#include "Buffer.hpp"
#include "Shape.hpp"
#include <utility>

int main(void) {
    std::cout << "--- 1. Supraincarcarea operatorilor ---\n";
    memorie::Buffer b1(3);
    memorie::Buffer b2(5);

    b2 = b1;                    // copy assignment
    std::cout << b2 << "\n";

    memorie::Buffer b3(4);
    b3 = std::move(b1);         // move assignment
    std::cout << b3 << "\n";

    b2[0] = 10;                 // operator[]
    memorie::Buffer b4 = b2 + b3;   // operator+
    std::cout << b4 << "\n";

    std::cout << "\n--- 2. Mostenire, functii virtuale si pur virtuale, interfete ---\n";
    forme::Shape *shapes[2];
    shapes[0] = new forme::Circle(2);
    shapes[1] = new forme::Rectangle(3, 4);

    for (int i = 0; i < 2; i++) {
        shapes[i]->print();     // se apeleaza functia din subclasa
    }

    forme::IPrintable *p = shapes[1];   // folosim obiectul prin interfata
    p->print();

    for (int i = 0; i < 2; i++) {
        delete shapes[i];       // destructorul virtual apeleaza si destructorul subclasei
    }

    std::cout << "\n--- 3. Namespaces ---\n";
    std::cout << "Buffer e in namespace-ul memorie, formele in namespace-ul forme\n";

    std::cout << "\n--- Sfarsit main ---\n";
    return 0;

}
