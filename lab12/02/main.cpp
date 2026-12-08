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
    box b(2.0, 3.0, 4.0);
    std::cout << "Volume: " << b.volume() << std::endl;
    std::cout << "Area: " << b.area() << std::endl;
    std::cout << "Size: " << sizeof(b) << std::endl;
    return 0;
}
