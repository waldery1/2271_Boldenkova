#include <iostream>

class box {
public:
    double length, widht, height;
    box(double l, double w, double h) : length(l), widht(w), height(h) {}
};

int main() {
    box *x = new box(1, 1, 1);
    box *y = new box(5, 5, 5);

    *x = *y;
    std::cout << x->length << " " << y->length << std::endl;
    std::cout << x << " " << y << std::endl;

    box *z = new box(2, 2, 2);
    x = y;
    std::cout << x->length << " " << y->length << std::endl;
    std::cout << x << " " << y << std::endl;

    delete y;
    delete z;
    return 0;
}
