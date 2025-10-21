#pragma once
#include <iostream>

class Point {
public:
    double x, y;

    Point();

    Point(double _x, double _y) : x(_x), y(_y) {}

    Point(const Point& other) : x(other.x), y(other.y) {}

    Point& operator=(const Point& other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
        }
        return *this;
    }

    Point(Point&& other) noexcept : x(std::move(other.x)), y(std::move(other.y)) {}

    Point& operator=(Point&& other) noexcept {
        if (this != &other) {
            x = std::move(other.x);
            y = std::move(other.y);
        }
        return *this;
    }

    bool operator==(const Point& other) const {
        return std::abs(x - other.x) < 0.001 && std::abs(y - other.y) < 0.001;
    }
    
    bool operator!=(const Point& other) const {
        return !((*this) == other);
    }

    ~Point() = default;
};

class Figure {
    friend std::ostream& operator<<(std::ostream&, const Figure& figure);

    friend std::istream& operator>>(std::istream&, Figure& figure);
public:
    Point p[4] {};

    Figure();
    Figure(const Point& _p1, const Point& _p2, const Point& _p3, const Point& _p4);

    Figure(const Figure& other) {
        for (int i = 0; i < 4; ++i) {
            p[i] = other.p[i];
        }
    }

    Figure& operator=(const Figure& other) {
        if (this != &other) {
            for (int i = 0; i < 4; ++i) {
                p[i] = other.p[i];
            }
        }
        return *this;
    }

    Figure(Figure&& other) noexcept {
        for (int i = 0; i < 4; ++i) {
            p[i] = std::move(other.p[i]);
        }
    }

    Figure& operator=(Figure&& other) noexcept {
        if (this != &other) {
            for (int i = 0; i < 4; ++i) {
                p[i] = std::move(other.p[i]);
            }
        }
        return *this;
    }

    bool operator==(const Figure& other) const {
        for (int i = 0; i < 4; ++i) {
            if (p[i] != other.p[i]) {
                return false;
            }
        }

        return true;
    }

    Point get_centre();

    virtual explicit operator double() const {
        return 0.0f;
    }

    virtual ~Figure() {};
};