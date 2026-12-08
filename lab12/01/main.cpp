#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}
};

int main() {
    box b(2.0, 3.0, 4.0);
    std::cout << sizeof(b) << std::endl;
    return 0;
}
