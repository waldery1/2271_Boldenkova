#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}

    double volume() {
        return length * widht * height;
    }

    double area() {
        return 2 * (length * widht + length * height + widht * height);
    }
};

int main() {
    box *x = new box(2.0, 3.0, 4.0);
    box *y = new box(1.0, 5.0, 2.0);

    std::cout << "x volume: " << x->volume() << ", area: " << x->area() << std::endl;
    std::cout << "y volume: " << y->volume() << ", area: " << y->area() << std::endl;

    delete x;
    delete y;

    return 0;
}
