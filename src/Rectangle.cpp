#include "../include/Rectangle.h"
#include <cmath>

Rectangle::Rectangle() {}

Rectangle::Rectangle(const Point& p1, const Point& p2, const Point& p3, const Point& p4) : Figure(p1, p2, p3, p4) {
    width = std::sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
    height = std::sqrt((p3.x - p2.x) * (p3.x - p2.x) + (p3.y - p2.y) * (p3.y - p2.y));
}
