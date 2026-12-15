#include <iostream>
#include <vector>
#include <algorithm>

class box {
protected:
    double length, widht, height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}
    virtual ~box() {}

    virtual double volume() {
        return length * widht * height;
    }

    virtual void print() {
        std::cout << "Box: " << length << " x " << widht << " x " << height << " (V = " << volume() << ")" << std::endl;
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

    void print() override {
        std::cout << "Extbox: " << length << " x " << widht << " x " << height << ", t=" << thickness << " (V = " << volume() << ")" << std::endl;
    }
};

int main() {
    std::vector<box*> v;
    v.push_back(new box(5, 5, 5));
    v.push_back(new extbox(6, 6, 6, 1));
    v.push_back(new box(2, 3, 4));
    v.push_back(new extbox(10, 10, 10, 2));
    v.push_back(new box(1, 2, 3));
    v.push_back(new extbox(5, 5, 5, 0.5));
    v.push_back(new box(4, 4, 4));
    v.push_back(new extbox(8, 8, 8, 1));

    std::sort(v.begin(), v.end(), [](box *a, box *b) {
        return a->volume() < b->volume();
    });

    for (box *item : v) {
        item->print();
    }

    for (box *item : v) {
        delete item;
    }
    return 0;
}
