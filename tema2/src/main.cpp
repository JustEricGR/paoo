#include "Buffer.hpp"

int main(void) {
    std::cout << "--- Item 4: initializare inainte de folosire ---\n";
    int x = 0;          // variabilele built-in le initializam noi
    Point p = {0, 0};
    std::cout << "x = " << x << ", p = (" << p.x << ", " << p.y << ")\n";

    Buffer b1(5);       // Buffer se initializeaza in constructor
    b1.print();

    std::cout << "\n--- Item 5: functii generate de compilator ---\n";
    Point p1 = {1, 2};
    Point p2 = p1;      // copy constructor generat
    Point p3;
    p3 = p1;            // operator= generat
    std::cout << "p2 = (" << p2.x << ", " << p2.y << "), p3 = (" << p3.x << ", " << p3.y << ")\n";

    std::cout << "\n--- Item 6: interzicem copierea pentru Buffer ---\n";
    // Buffer b2 = b1;  // eroare: copy constructor sters (= delete)
    // Buffer b3(3);
    // b3 = b1;         // eroare: operator= sters (= delete)
    std::cout << "Buffer nu poate fi copiat\n";

    return 0;

}
