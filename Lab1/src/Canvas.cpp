#include "Canvas.hpp"

Canvas::Canvas(int width, int height, const Color& bg) {
    image.resize(width, height, bg);
}

int Canvas::get_width() const {
    return image.get_width();
}

int Canvas::get_height() const {
    return image.get_height();
}

bool Canvas::inside(int x, int y) const {
    return image.inside(x, y);
}

void Canvas::set_pen(const Color& pen) {
    this->pen = pen;
}

Color Canvas::get_pen() const {
    return pen;
}

void Canvas::clear(const Color& c) {
    image.clear(c);
}

void Canvas::set_antialiasing(bool on) {
    antialiasing = on;
}

bool Canvas::get_antialiasing() const {
    return antialiasing;
}

void Canvas::set_pixel(int x, int y, const Color& c) {
    if (!image.inside(x, y)) {
        return;
    }
    image.at(x, y) = c;
}

void Canvas::blend_pixel(int x, int y, const Color& c, float coverage) {
    if (!image.inside(x, y)) {
        return;
    }
    Color src = c;
    src.a = c.a * coverage;
    Color& bg = image.at(x, y);
    bg = bg.blend(src);
}

void Canvas::draw_pixel(int x, int y) {
    set_pixel(x, y, pen);
}

void Canvas::draw_pixel_aa(int x, int y, float coverage) {
    if (antialiasing) {
        blend_pixel(x, y, pen, coverage);
    } else if (coverage >= 0.5f) {
        set_pixel(x, y, pen);   // без сглаживания пиксель закрашен целиком или не закрашен
    }
}

Color Canvas::get_pixel(int x, int y) const {
    return image.at(x, y);
}

const Image& Canvas::get_image() const {
    return image;
}
