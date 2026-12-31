#include "FlatArray.hpp"
#include <iostream>

int main() {
    Flat<int, 3> f(3, 2, 2);

    f(0, 0, 0) = 1;
    f(1, 1, 1) = 2;
    f(2, 0, 0) = 3;
    f(2, 1, 1) = 3;

    for (int i = 0; i < 3; i ++) {
        for (int j = 0; j < 2; j ++) {
            for (int k = 0; k < 2; k ++) {
                std::cout << f(i, j, k) << ' ';
            }
            std::cout << '\n';
        }
        std::cout << '\n';
    }

    return 0;
}