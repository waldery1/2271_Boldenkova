#pragma once
#include <iostream>

class box {
protected:
    double length, widht, height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}

    double volume() {
        return length * widht * height;
    }

    void addr() {
        std::cout << "Object: " << this << std::endl;
        std::cout << "length: " << &length << std::endl;
        std::cout << "widht:  " << &widht << std::endl;
        std::cout << "height: " << &height << std::endl;
    }

    void print() {
        std::cout << "Box: " << length << " x " << widht << " x " << height << std::endl;
    }
};
