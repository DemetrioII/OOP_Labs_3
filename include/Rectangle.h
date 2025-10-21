#pragma once
#include "../include/Figure.h"

class Rectangle : public Figure {

public:
    double width, height;
    
    Rectangle();
    Rectangle(const Point& p1, const Point& p2, const Point& p3, const Point& p4);

    explicit operator double() const override {
        return static_cast<double>(width * height);
    }

    Rectangle(const Rectangle& other) : Figure(other) {
        width = other.width;
        height = other.height;
    }

    Rectangle& operator=(const Rectangle& other) {
        if (this != &other) {
            Figure::operator=(other);
        }
        width = other.width;
        height = other.height;
        return *this;
    }

    Rectangle(Rectangle&& other) noexcept : Figure(std::move(other)) {
        width = other.width;
        height = other.height;
    }

    Rectangle& operator=(Rectangle&& other) noexcept {
        if (this != &other) {
            Figure::operator=(std::move(other));
        }
        return *this;
    }

    bool operator==(const Figure& other) const {
        if (const Rectangle* rect = dynamic_cast<const Rectangle*>(&other)) {
            return Figure::operator==(other);
        }
        return false;
    }

    ~Rectangle() override = default;
};