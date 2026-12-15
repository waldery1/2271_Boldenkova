#include <iostream>

class box {
protected:
    double length, widht, height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}

    virtual double volume() {
        return length * widht * height;
    }

    void addr() {
        std::cout << "Object: " << this << std::endl;
        std::cout << "length: " << &length << std::endl;
        std::cout << "widht:  " << &widht << std::endl;
        std::cout << "height: " << &height << std::endl;
    }
};

class extbox : public box {
protected:
    double thickness;
public:
    extbox(double l, double w, double h, double t) : box(l, w, h), thickness(t) {}

    double volume() override {
        return (length - 2 * thickness) * (widht - 2 * thickness) * (height - 2 * thickness);
    }

    void addr() {
        box::addr();
        std::cout << "thickness: " << &thickness << std::endl;
    }
};

int main() {
    box *x = new box(10, 6, 3);
    box *y = new extbox(10, 6, 3, 1);

    x->addr();
    std::cout << "Size box: " << sizeof(*x) << std::endl;

    y->addr();
    std::cout << "Size extbox: " << sizeof(extbox) << std::endl;

    std::cout << "x volume: " << x->volume() << std::endl;
    std::cout << "y volume: " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
