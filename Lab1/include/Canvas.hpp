#pragma once
#include "Color.hpp"
#include "Image.hpp"

// Холст: обёртка над Image с безопасным рисованием (отсечение по границам),
// пером и режимом сглаживания
class Canvas {
private:
    Image image;
    Color pen;                  // цвет пера (по умолчанию чёрный)
    bool antialiasing = true;   // режим сглаживания (по умолчанию включён)

public:
    Canvas(int width, int height, const Color& bg = Color(1.0f, 1.0f, 1.0f));

    int get_width() const;
    int get_height() const;
    bool inside(int x, int y) const;

    void set_pen(const Color& pen);
    Color get_pen() const;
    void clear(const Color& c);

    // режим сглаживания: влияет на draw_pixel_aa (и значит на алгоритм Ву и круг)
    void set_antialiasing(bool on);
    bool get_antialiasing() const;

    // если пиксель за границей - ничего не делаем (clipping)
    void set_pixel(int x, int y, const Color& c);

    // рисуем цвет c с покрытием coverage (0..1) поверх фона (альфа-смешивание)
    void blend_pixel(int x, int y, const Color& c, float coverage);

    // рисуют цветом пера (см. set_pen)
    void draw_pixel(int x, int y);

    // рисует пером с покрытием 0..1:
    // сглаживание включено - альфа-смешивание с фоном,
    // выключено - пиксель закрашивается целиком, если покрытие >= 0.5
    void draw_pixel_aa(int x, int y, float coverage);

    // читать можно только внутри холста, иначе out_of_range
    Color get_pixel(int x, int y) const;

    const Image& get_image() const;
};
