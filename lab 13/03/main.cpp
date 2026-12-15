#include <iostream>
#include "extbox.h"

int main() {
    box b1(2, 3, 4);
    box *b2 = new box(5, 6, 7);

    extbox e1(10, 6, 4, 0.5);
    extbox *e2 = new extbox(8, 8, 8, 1.0);

    std::cout << "=== box stack ===" << std::endl;
    b1.addr();
    std::cout << "Volume: " << b1.volume() << ", Size: " << sizeof(b1) << std::endl;

    std::cout << "=== box heap ===" << std::endl;
    b2->addr();
    std::cout << "Volume: " << b2->volume() << ", Size: " << sizeof(*b2) << std::endl;

    std::cout << "=== extbox stack ===" << std::endl;
    e1.addr();
    std::cout << "Volume: " << e1.volume() << ", Size: " << sizeof(e1) << std::endl;

    std::cout << "=== extbox heap ===" << std::endl;
    e2->addr();
    std::cout << "Volume: " << e2->volume() << ", Size: " << sizeof(*e2) << std::endl;

    delete b2;
    delete e2;
    return 0;
}
