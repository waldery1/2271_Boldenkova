#include <iostream>

class box {
protected:
    double length, widht, height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}
    virtual ~box() {}

    virtual double volume() {
        return length * widht * height;
    }

    void addr() {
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

class contents {
protected:
    double price;
    int fragility;
public:
    contents(double p, int f) : price(p), fragility(f) {}
    virtual ~contents() {}

    virtual double delivery_price() {
        return price * 0.1 + fragility * 50.0;
    }

    void addr() {
        std::cout << "price:     " << &price << std::endl;
        std::cout << "fragility: " << &fragility << std::endl;
    }
};

class package : public extbox, public contents {
public:
    package(double l, double w, double h, double t, double p, int f)
        : extbox(l, w, h, t), contents(p, f) {}

    double delivery_price() override {
        return contents::delivery_price() + volume() * 2.0;
    }

    void addr() {
        extbox::addr();
        contents::addr();
    }
};

int main() {
    package p_stack(10, 6, 4, 0.5, 1000, 2);
    package *p_heap = new package(10, 6, 4, 0.5, 1000, 2);

    std::cout << "=== Stack package ===" << std::endl;
    std::cout << "Object addr: " << &p_stack << std::endl;
    p_stack.addr();
    std::cout << "Size: " << sizeof(p_stack) << std::endl;

    std::cout << "=== Heap package ===" << std::endl;
    std::cout << "Object addr: " << p_heap << std::endl;
    p_heap->addr();

    box *pb = p_heap;
    extbox *pe = p_heap;
    contents *pc = p_heap;

    std::cout << "box*:      " << pb << std::endl;
    std::cout << "extbox*:   " << pe << std::endl;
    std::cout << "contents*: " << pc << std::endl;

    delete p_heap;
    return 0;
}
