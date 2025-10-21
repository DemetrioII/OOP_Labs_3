#include "Figure.h"

class Trapezium : public Figure {
    
    double median;
    double height;
public:
    Trapezium();

    Trapezium(const Point& p1, const Point& p2, const Point& p3, const Point& p4);

    explicit operator double () const override {
        return static_cast<double>(median * height);
    }

    Trapezium& operator=(const Trapezium& other) {
        if (this != &other) {
            Figure::operator=(other);
        }
        return *this;
    }

    Trapezium(Trapezium&& other) noexcept : Figure(std::move(other)) {}

    Trapezium& operator=(Trapezium&& other) noexcept {
        if (this != &other) {
            Figure::operator=(std::move(other));
        }
        return *this;
    }

    bool operator==(const Figure& other) const {
        if (const Trapezium* trap = dynamic_cast<const Trapezium*>(&other)) {
            return Figure::operator==(other);
        }
        return false;
    }

    ~Trapezium() override = default;
};