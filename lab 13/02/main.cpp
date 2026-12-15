#include <iostream>
#include "extbox.h"

int main() {
    extbox eb(10.0, 6.0, 4.0, 0.5);
    eb.print();
    std::cout << "Inner volume: " << eb.volume() << std::endl;
    eb.addr();
    return 0;
}
