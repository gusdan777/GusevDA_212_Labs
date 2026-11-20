#include "transform.h"
#include "util.h"

#include <cmath>
#include <stdexcept>

using namespace std;

Transform& Transform::translate(double dx, double dy) {
    requireFinite(dx, "dx");
    requireFinite(dy, "dy");
    parts.push_back("translate(" + num(dx) + ", " + num(dy) + ")");
    return *this;
}

Transform& Transform::rotate(double angleDeg) {
    requireFinite(angleDeg, "Угол");
    parts.push_back("rotate(" + num(angleDeg) + ")");
    return *this;
}

Transform& Transform::rotate(double angleDeg, double cx, double cy) {
    requireFinite(angleDeg, "Угол");
    requireFinite(cx, "cx");
    requireFinite(cy, "cy");
    parts.push_back("rotate(" + num(angleDeg) + ", " +
                     num(cx) + ", " + num(cy) + ")");
    return *this;
}

Transform& Transform::scale(double s) {
    return scale(s, s);
}

Transform& Transform::scale(double sx, double sy) {
    requireFinite(sx, "sx");
    requireFinite(sy, "sy");
    if (fabs(sx) < 1e-12 || fabs(sy) < 1e-12) {
        throw invalid_argument("Масштаб не может быть равен нулю");
    }
    parts.push_back("scale(" + num(sx) + ", " + num(sy) + ")");
    return *this;
}

Transform& Transform::matrix(double a, double b, double c, double d, double e, double f) {
    requireFinite(a, "a"); requireFinite(b, "b");
    requireFinite(c, "c"); requireFinite(d, "d");
    requireFinite(e, "e"); requireFinite(f, "f");

    // Определитель a*d - b*c не должен быть нулём,
    // иначе матрица вырожденная и фигура схлопнется в линию или точку.
    double det = a * d - b * c;
    if (fabs(det) < 1e-12) {
        throw invalid_argument("Матрица вырожденная (a*d - b*c = 0)");
    }
    parts.push_back("matrix(" + num(a) + ", " + num(b) + ", " +
                     num(c) + ", " + num(d) + ", " +
                     num(e) + ", " + num(f) + ")");
    return *this;
}

bool Transform::empty() const {
    return parts.empty();
}

string Transform::toString() const {
    string result;
    for (size_t i = 0; i < parts.size(); i++) {
        if (i > 0) result += " ";
        result += parts[i];
    }
    return result;
}
