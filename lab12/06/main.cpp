#include <iostream>

class rational {
private:
    long long nom;
    unsigned long long denom;
public:
    rational() : nom(0), denom(1) {}
    rational(long long n) : nom(n), denom(1) {}
    rational(long long n, unsigned long long d) : nom(n), denom(d) {}
    rational(const rational &r) : nom(r.nom), denom(r.denom) {}

    void print() {
        std::cout << nom << "/" << denom << std::endl;
    }
};

int main() {
    rational a;
    rational r = 3;
    rational b(-2, 3);
    rational t = r;

    a.print();
    r.print();
    b.print();
    t.print();
    return 0;
}
