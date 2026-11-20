#pragma once
#include <vector>

#include "Color.hpp"

// Буфер пикселей
class Image {
private:
    int width = 0;
    int height = 0;
    std::vector<Color> pixels;   // пиксель (x, y) лежит в pixels[y * width + x]

public:
    Image() = default;   // пустое изображение 0x0
    Image(int width, int height, const Color& bg = Color(1.0f, 1.0f, 1.0f));

    int get_width() const;
    int get_height() const;
    bool inside(int x, int y) const;

    // доступ к пикселю с проверкой границ (out_of_range)
    Color& at(int x, int y);
    const Color& at(int x, int y) const;

    void clear(const Color& c);
    // меняет размер: общая часть старого изображения сохраняется,
    // новые пиксели заполняются цветом bg
    void resize(int new_width, int new_height, const Color& bg = Color(1.0f, 1.0f, 1.0f));

    // указатель на сырые данные (пиксели идут подряд, строка за строкой)
    const Color* data() const;
    Color* data();
};
