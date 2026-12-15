#pragma once
#include <iostream>
#include "box.h"

class extbox : public box {
protected:
    double thickness;
public:
    extbox(double l, double w, double h, double t) : box(l, w, h), thickness(t) {}

    double volume() {
        return (length - 2 * thickness) * (widht - 2 * thickness) * (height - 2 * thickness);
    }

    void addr() {
        box::addr();
        std::cout << "thickness: " << &thickness << std::endl;
    }

    void print() {
        box::print();
        std::cout << "Thickness: " << thickness << std::endl;
    }
};
