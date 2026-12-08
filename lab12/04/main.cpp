#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
    static int count;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}

    void print_addresses() {
        std::cout << "length: " << &length << std::endl;
        std::cout << "widht:  " << &widht << std::endl;
        std::cout << "height: " << &height << std::endl;
        std::cout << "count:  " << &count << std::endl;
    }
};

int box::count = 0;

int main() {
    box *h = new box(1, 2, 3);
    static box s(4, 5, 6);
    box st(7, 8, 9);

    std::cout << "Heap:" << std::endl;
    h->print_addresses();

    std::cout << "Static:" << std::endl;
    s.print_addresses();

    std::cout << "Stack:" << std::endl;
    st.print_addresses();

    delete h;
    return 0;
}
