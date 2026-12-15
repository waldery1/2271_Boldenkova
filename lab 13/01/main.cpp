#include <iostream>
#include "box.h"

int main() {
    box b(2.0, 3.0, 4.0);
    b.print();
    std::cout << "Volume: " << b.volume() << std::endl;
    b.addr();
    std::cout << "Size: " << sizeof(b) << std::endl;
    return 0;
}
