#include <iostream>
#include "include/Square.h"
#include "include/Trapezium.h"
#include <vector>

int main() {
    int n;
    std::cin >> n;
    Figure** figures = new Figure*[n];

    double s = 0;
    
    for (int i = 0; i < n; ++i) {
        char c;
        std::cin >> c;
        if (c == 'r') figures[i] = new Rectangle();
        else if (c == 's') figures[i] = new Square();
        else figures[i] = new Trapezium();
        std::cin >> (*figures[i]);

        s += static_cast<double>(*figures[i]);
        std::cout << static_cast<double>(*figures[i]) << std::endl;
        std::cout << (*figures[i]).get_centre().x << ' ' << (*figures[i]).get_centre().y << std::endl;
    }
    std::cout << s << std::endl;

    int ind;
    std::cin >> ind;

    for (int i = ind; i < n; ++i) {
        figures[i] = figures[i + 1];
    }
    return 0;
}