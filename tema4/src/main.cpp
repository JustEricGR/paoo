#include "Buffer.hpp"
#include <memory>
#include <stdexcept>

// Item 13: chiar daca functia iese cu o exceptie, unique_ptr elibereaza memoria
void functieCuEroare() {
    std::unique_ptr<Buffer> p(new Buffer(3));
    p->print();
    throw std::runtime_error("eroare");
    // fara unique_ptr (cu new/delete simplu) aici am avea memory leak
}

int main(void) {
    std::cout << "--- Item 13: obiecte care gestioneaza resurse ---\n";
    try {
        functieCuEroare();
    } catch (const std::exception &e) {
        std::cout << "Am prins exceptia: " << e.what() << " (memoria a fost deja eliberata)\n";
    }

    std::cout << "\n--- Item 14: comportamentul la copiere ---\n";

    std::cout << "1. Copierea interzisa (Lock):\n";
    std::mutex m;
    {
        Lock l1(m);
        // Lock l2 = l1;   // eroare: copierea e interzisa
    }

    std::cout << "\n2. Copie adanca (Buffer):\n";
    Buffer b1(4);
    Buffer b2 = b1;
    b2.print();

    std::cout << "\n3. Numararea referintelor (shared_ptr):\n";
    std::shared_ptr<Buffer> s1 = std::make_shared<Buffer>(2);
    {
        std::shared_ptr<Buffer> s2 = s1;   // nu se copiaza Buffer-ul, doar pointerul
        std::cout << "Numar de proprietari: " << s1.use_count() << "\n";
    }
    std::cout << "Numar de proprietari: " << s1.use_count() << "\n";

    std::cout << "\n4. Transferul proprietatii (unique_ptr):\n";
    std::unique_ptr<Buffer> u1 = std::make_unique<Buffer>(5);
    std::unique_ptr<Buffer> u2 = std::move(u1);   // u1 nu mai detine nimic
    std::cout << "u1 este " << (u1 ? "plin" : "gol") << ", u2 este " << (u2 ? "plin" : "gol") << "\n";

    std::cout << "\n--- Sfarsit main, se apeleaza destructorii ---\n";
    return 0;

}
