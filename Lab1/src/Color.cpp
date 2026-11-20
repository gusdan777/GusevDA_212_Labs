#include "Color.hpp"

#include <algorithm>
#include <cmath>

Color::Color(float red, float green, float blue, float alpha) {
    r = red;
    g = green;
    b = blue;
    a = alpha;
}

Color Color::from_bytes(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha) {
    return Color(static_cast<float>(red) / 255.0f,
                 static_cast<float>(green) / 255.0f,
                 static_cast<float>(blue) / 255.0f,
                 static_cast<float>(alpha) / 255.0f);
}

uint8_t Color::to_byte(float v) {
    v = std::min(1.0f, std::max(0.0f, v));
    return static_cast<uint8_t>(std::round(v * 255.0f));
}

uint8_t Color::to_grayscale() const {
    float y = 0.299f * r + 0.587f * g + 0.114f * b;
    return to_byte(y);
}

// this * (1 - t) + target * t
Color Color::lerp(const Color& target, float t) const {
    return Color(r * (1.0f - t) + target.r * t,
                 g * (1.0f - t) + target.g * t,
                 b * (1.0f - t) + target.b * t,
                 a * (1.0f - t) + target.a * t);
}

// альфа-смешивание: this - фон, src - рисуемый цвет
Color Color::blend(const Color& src) const {
    return Color(r * (1.0f - src.a) + src.r * src.a,
                 g * (1.0f - src.a) + src.g * src.a,
                 b * (1.0f - src.a) + src.b * src.a,
                 1.0f);
}

Color Color::operator+(const Color& other) const {
    return Color(r + other.r, g + other.g, b + other.b, a);
}

Color Color::operator-(const Color& other) const {
    return Color(r - other.r, g - other.g, b - other.b, a);
}

Color Color::operator*(float k) const {
    return Color(r * k, g * k, b * k, a);
}

double color_distance(const Color& c1, const Color& c2) {
    Color diff = c1 - c2;
    double dr = diff.r * 255.0;
    double dg = diff.g * 255.0;
    double db = diff.b * 255.0;
    return std::sqrt(dr * dr + dg * dg + db * db);
}
