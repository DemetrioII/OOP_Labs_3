#include "../include/Trapezium.h"
#include <cmath>

double distance(const Point& p1, const Point& p2) {
    return std::sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

Trapezium::Trapezium() : Figure() {}

Trapezium::Trapezium(const Point& p1, const Point& p2, const Point& p3, const Point& p4) : Figure(p1, p2, p3, p4) {
    double base1 = distance(p[0], p[1]);
    double base2 = distance(p[2], p[3]);
    median = (base1 + base2) / 2.0;

    height = std::abs(p[0].y - p[2].y);
}
