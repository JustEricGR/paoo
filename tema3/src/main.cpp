#include "Buffer.hpp"

int main(void) {
    std::cout << "--- Item 10: operator= returneaza *this ---\n";
    Buffer b1(3);
    Buffer b2(5);
    Buffer b3(7);
    b1 = b2 = b3;       // merge pentru ca operator= returneaza Buffer&
    b1.print();
    b2.print();

    std::cout << "\n--- Item 11: atribuire catre sine ---\n";
    b1 = b1;
    b1.print();

    std::cout << "\n--- Item 12: copiem toate partile obiectului ---\n";
    NamedBuffer n1(4, 1);
    NamedBuffer n2 = n1;    // copy constructor
    n2.print();

    NamedBuffer n3(2, 3);
    n3 = n1;                // operator=
    n3.print();

    return 0;

}
