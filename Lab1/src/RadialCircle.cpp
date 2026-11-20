#include "RadialCircle.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <stdexcept>

// ограничения, чтобы не было переполнения int и слишком долгих вычислений
const int MAX_CIRCLE_COORD = 1000000;
const int MAX_CIRCLE_RADIUS = 1000000;
const int MAX_SAMPLES = 8;
const int MAX_BLUR_WIDTH = 50;

// координата вне допустимого диапазона? (без std::abs: abs(INT_MIN) - UB)
static bool coord_out_of_range(int v) {
    return v < -MAX_CIRCLE_COORD || v > MAX_CIRCLE_COORD;
}

// ---------------------------------------------------------------
// Smoothstep
// ---------------------------------------------------------------
float smoothstep(float r) {
    r = std::min(1.0f, std::max(0.0f, r));   // clamp
    return r * r * (3.0f - 2.0f * r);         // 3r^2 - 2r^3
}

// ---------------------------------------------------------------
// GaussianBlur
// ---------------------------------------------------------------
void GaussianBlur::blur_ring(Canvas& canvas, int cx, int cy, int radius, int width) {
    if (width <= 0) {
        return;
    }

    const int kernel[3][3] = {{1, 2, 1}, {2, 4, 2}, {1, 2, 1}};
    const float kernel_sum = 16.0f;

    int w = canvas.get_width();
    int h = canvas.get_height();
    int outer = radius + width;

    // прямоугольник вокруг кольца (+1 пиксель, потому что ядро берёт соседей)
    int x_from = std::max(cx - outer - 1, 0);
    int x_to = std::min(cx + outer + 1, w - 1);
    int y_from = std::max(cy - outer - 1, 0);
    int y_to = std::min(cy + outer + 1, h - 1);
    if (x_from > x_to || y_from > y_to) {
        return;   // кольцо целиком за холстом
    }

    // копия исходных пикселей: свёртку нельзя делать "на месте",
    // иначе уже размытые пиксели будут влиять на соседей
    Image source(x_to - x_from + 1, y_to - y_from + 1);
    for (int y = y_from; y <= y_to; y++) {
        for (int x = x_from; x <= x_to; x++) {
            source.at(x - x_from, y - y_from) = canvas.get_pixel(x, y);
        }
    }

    double inner_r = radius - width;
    double outer_r = outer;

    for (int y = y_from; y <= y_to; y++) {
        for (int x = x_from; x <= x_to; x++) {
            double dx = x - cx;
            double dy = y - cy;
            double d = std::sqrt(dx * dx + dy * dy);
            if (d < inner_r || d > outer_r) {
                continue;   // пиксель не в кольце у границы
            }

            Color sum(0.0f, 0.0f, 0.0f);   // сумма пикселей с весами ядра
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    // у края холста берём ближайший пиксель внутри холста
                    int nx = std::min(std::max(x + kx, 0), w - 1);
                    int ny = std::min(std::max(y + ky, 0), h - 1);
                    const Color& c = source.at(nx - x_from, ny - y_from);
                    float k = static_cast<float>(kernel[ky + 1][kx + 1]);
                    sum = sum + c * k;
                }
            }
            canvas.set_pixel(x, y, sum * (1.0f / kernel_sum));
        }
    }
}

// ---------------------------------------------------------------
// RadialCircle
// ---------------------------------------------------------------
RadialCircle::RadialCircle(int cx, int cy, int radius, const Color& center_color,
                           const Color& edge_color, int samples, int blur_width) {
    if (radius <= 0) {
        throw std::invalid_argument("Радиус круга должен быть > 0");
    }
    if (radius > MAX_CIRCLE_RADIUS) {
        throw std::invalid_argument("Радиус круга слишком большой");
    }
    if (coord_out_of_range(cx) || coord_out_of_range(cy)) {
        throw std::invalid_argument("Координаты центра слишком большие");
    }
    if (samples < 1 || samples > MAX_SAMPLES) {
        throw std::invalid_argument("Суперсэмплинг должен быть от 1 до 8");
    }
    if (blur_width < 0 || blur_width > MAX_BLUR_WIDTH) {
        throw std::invalid_argument("Ширина размытия должна быть от 0 до 50");
    }
    this->cx = cx;
    this->cy = cy;
    this->radius = radius;
    this->center_color = center_color;
    this->edge_color = edge_color;
    this->samples = samples;
    this->blur_width = blur_width;
}

void RadialCircle::draw(Canvas& canvas) const {
    // идём только по той части квадрата вокруг круга, которая попадает на холст
    int x_start = std::max(cx - radius - 1, 0);
    int x_end = std::min(cx + radius + 1, canvas.get_width() - 1);
    int y_start = std::max(cy - radius - 1, 0);
    int y_end = std::min(cy + radius + 1, canvas.get_height() - 1);

    int total = samples * samples;   // подпикселей в одном пикселе

    Color old_pen = canvas.get_pen();   // запоминаем перо, потом вернём

    for (int y = y_start; y <= y_end; y++) {
        for (int x = x_start; x <= x_end; x++) {
            Color sum(0.0f, 0.0f, 0.0f);   // сумма цветов подпикселей внутри круга
            int inside = 0;   // сколько подпикселей попало в круг

            for (int sy = 0; sy < samples; sy++) {
                for (int sx = 0; sx < samples; sx++) {
                    // центр подпикселя; пиксель (x, y) занимает [x - 0.5, x + 0.5]
                    double px = x - 0.5 + (sx + 0.5) / samples;
                    double py = y - 0.5 + (sy + 0.5) / samples;
                    double dx = px - cx;
                    double dy = py - cy;
                    double d = std::sqrt(dx * dx + dy * dy);
                    if (d > radius) {
                        continue;
                    }

                    // r = d / R (clamp делается внутри smoothstep)
                    float r = static_cast<float>(d / radius);
                    // C = C_center * (1 - S) + C_edge * S
                    Color c = center_color.lerp(edge_color, smoothstep(r));
                    sum = sum + c;
                    inside++;
                }
            }

            if (inside == 0) {
                continue;   // пиксель целиком вне круга
            }

            // средний цвет внутренних подпикселей и доля покрытия пикселя
            float n = static_cast<float>(inside);
            Color avg = sum * (1.0f / n);
            float coverage = n / static_cast<float>(total);
            canvas.set_pen(avg);   // у каждого пикселя свой цвет
            canvas.draw_pixel_aa(x, y, coverage);
        }
    }

    canvas.set_pen(old_pen);

    // размытие Гаусса на границе круга
    GaussianBlur::blur_ring(canvas, cx, cy, radius, blur_width);
}
