#include <iostream>
#include <vector>

class box {
protected:
    double length, widht, height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}
    virtual ~box() {}
};

class extbox : public box {
protected:
    double thickness;
public:
    extbox(double l, double w, double h, double t) : box(l, w, h), thickness(t) {}
};

class contents {
protected:
    double price;
    int fragility;
public:
    contents(double p, int f) : price(p), fragility(f) {}
    virtual ~contents() {}
};

class package : public extbox, public contents {
public:
    package(double l, double w, double h, double t, double p, int f)
        : extbox(l, w, h, t), contents(p, f) {}
};

int main() {
    std::vector<box*> v;
    v.push_back(new box(1, 2, 3));
    v.push_back(new extbox(4, 5, 6, 1));
    v.push_back(new package(7, 8, 9, 1, 500, 1));
    v.push_back(new box(2, 2, 2));
    v.push_back(new package(3, 3, 3, 0.5, 200, 0));

    int count_box = 0;
    int count_extbox = 0;
    int count_package = 0;

    for (box *item : v) {
        if (dynamic_cast<package*>(item) != nullptr) {
            count_package++;
        } else if (dynamic_cast<extbox*>(item) != nullptr) {
            count_extbox++;
        } else {
            count_box++;
        }
    }

    std::cout << "box:     " << count_box << std::endl;
    std::cout << "extbox:  " << count_extbox << std::endl;
    std::cout << "package: " << count_package << std::endl;

    for (box *item : v) {
        delete item;
    }
    return 0;
}
