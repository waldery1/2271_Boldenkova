#include <iostream>
#include "extbox.h"

int main() {
    box *x = new box(10, 6, 3);
    box *y = new extbox(10, 6, 3, 1);

    std::cout << "x volume: " << x->volume() << std::endl;
    std::cout << "y volume: " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
