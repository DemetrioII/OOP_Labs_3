#include "../include/Figure.h"

Point::Point() : x(0.0), y(0.0) {}

Figure::Figure() {
    for (int i = 0; i < 4; ++i) {
        p[i] = Point();
    }
}

Figure::Figure(const Point& _p1, const Point& _p2, const Point& _p3, const Point& _p4) {
    p[0].x = _p1.x; p[0].y = _p1.y;
    p[1].x = _p2.x; p[1].y = _p2.y;
    p[2].x = _p3.x; p[2].y = _p3.y;
    p[3].x = _p4.x; p[3].y = _p4.y;
}

std::istream& operator>>(std::istream& in, Figure& figure) {
    in >> figure.p[0].x >> figure.p[0].y;
    in >> figure.p[1].x >> figure.p[1].y;
    in >> figure.p[2].x >> figure.p[2].y;
    in >> figure.p[3].x >> figure.p[3].y;

    return in;
}

std::ostream& operator<<(std::ostream& out, const Figure& figure) {
    out << figure.p[0].x << ' ' << figure.p[0].y << std::endl;
    out << figure.p[1].x << ' ' << figure.p[1].y << std::endl;
    out << figure.p[2].x << ' ' << figure.p[2].y << std::endl;
    out << figure.p[3].x << ' ' << figure.p[3].y << std::endl;

    return out;
}

Point Figure::get_centre() {
    Point c;
    c.x = (p[0].x + p[1].x + p[2].x + p[3].x) / 4;
    c.y = (p[0].y + p[1].y + p[2].y + p[3].y) / 4;

    return c;
}
