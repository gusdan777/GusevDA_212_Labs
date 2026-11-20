#pragma once
#include "Canvas.hpp"
#include "Color.hpp"

// Нерекурсивная заливка области со стеком
class FloodFill {
public:
    // возвращает количество закрашенных пикселей
    static int fill(Canvas& canvas, int x_seed, int y_seed,
                    const Color& fill_color, double tolerance);
};
