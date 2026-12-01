#include <iostream>

int g1[128];
int g2[128];

int main() {
    static int s1[128];
    static int s2[128];

    int st1[128];
    int st2[128];

    int *h1 = new int[128];
    int *h2 = new int[128];

    std::cout << "Global 1: " << &g1[0] << " - " << &g1[127] << std::endl;
    std::cout << "Global 2: " << &g2[0] << " - " << &g2[127] << std::endl;

    std::cout << "Static 1: " << &s1[0] << " - " << &s1[127] << std::endl;
    std::cout << "Static 2: " << &s2[0] << " - " << &s2[127] << std::endl;

    std::cout << "Stack 1:  " << &st1[0] << " - " << &st1[127] << std::endl;
    std::cout << "Stack 2:  " << &st2[0] << " - " << &st2[127] << std::endl;

    std::cout << "Heap 1:   " << &h1[0] << " - " << &h1[127] << std::endl;
    std::cout << "Heap 2:   " << &h2[0] << " - " << &h2[127] << std::endl;

    delete[] h1;
    delete[] h2;

    return 0;
}
