#include <iostream>

int main() {
    int a = 5, b = 3;
    int *p = &a;
    int &r = b;
    *p = r * 2;
    int c = a & b;
    std::cout << *p << ' ' << c << std::endl;
    return 0;
}
