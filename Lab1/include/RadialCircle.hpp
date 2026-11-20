#pragma once
#include "Canvas.hpp"
#include "Color.hpp"
#include "Shapes.hpp"   // нужен IShape

// Функция Smoothstep: S(r) = 3r^2 - 2r^3, r берётся в диапазоне 0..1
float smoothstep(float r);

// Размытие Гаусса (ядро 3x3), которое применяется только у границы круга
class GaussianBlur {
public:
    // размывает пиксели, расстояние от которых до центра (cx, cy)
    // отличается от radius не больше, чем на width
    static void blur_ring(Canvas& canvas, int cx, int cy, int radius, int width);
};

// Круг с радиальным градиентом (вариант 3)
class RadialCircle : public IShape {
private:
    int cx;
    int cy;
    int radius;
    Color center_color;
    Color edge_color;
    int samples;      // подпикселей по каждой стороне пикселя (суперсэмплинг)
    int blur_width;   // ширина кольца размытия у границы, 0 - без размытия

public:
    RadialCircle(int cx, int cy, int radius, const Color& center_color,
                 const Color& edge_color, int samples, int blur_width);
    void draw(Canvas& canvas) const override;
};
