#include "Rectangle.h"

class Square : public Rectangle {

public:
    Square();
    Square(const Point& p1, const Point& p2, const Point& p3, const Point& p4);

    Square& operator=(const Square& other) {
        if (this != &other) {
            Rectangle::operator=(other);
        }
        return *this;
    }

    Square(Square&& other) noexcept : Rectangle(std::move(other)) {}

    Square& operator=(Square&& other) noexcept {
        if (this != &other) {
            Rectangle::operator=(std::move(other));
        }
        return *this;
    }

    ~Square() override = default;
};