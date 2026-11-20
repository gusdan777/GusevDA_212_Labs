#include "Shapes.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

// ограничения: чтобы не было переполнения int и слишком долгих вычислений
const int MAX_COORD = 1000000;    // координаты центров и вершин
const int MAX_SIZE = 1000000;     // ширина, высота, сторона, шаг
const int MAX_THICKNESS = 100;    // толщина линий
const int MAX_COUNT = 1000;       // количество вложенных квадратов

// координата вне допустимого диапазона?
// std::abs не используем: abs(INT_MIN) - неопределённое поведение
static bool coord_out_of_range(int v) {
    return v < -MAX_COORD || v > MAX_COORD;
}

// ---------------------------------------------------------------
// Rectangle
// ---------------------------------------------------------------
Rectangle::Rectangle(int cx, int cy, int w, int h, const Color& outline,
                     const Color& fill, int thickness, bool filled) {
    if (w <= 0 || h <= 0) {
        throw std::invalid_argument("Ширина и высота прямоугольника должны быть > 0");
    }
    if (w > MAX_SIZE || h > MAX_SIZE) {
        throw std::invalid_argument("Размеры прямоугольника слишком большие");
    }
    if (coord_out_of_range(cx) || coord_out_of_range(cy)) {
        throw std::invalid_argument("Координаты центра слишком большие");
    }
    if (thickness < 1 || thickness > MAX_THICKNESS) {
        throw std::invalid_argument("Толщина линии должна быть от 1 до 100");
    }
    this->cx = cx;
    this->cy = cy;
    this->w = w;
    this->h = h;
    this->outline = outline;
    this->fill = fill;
    this->thickness = thickness;
    this->filled = filled;
}

void Rectangle::draw(Canvas& canvas) const {
    Color old_pen = canvas.get_pen();   // запоминаем перо, потом вернём

    int xmin = cx - w / 2;
    int ymin = cy - h / 2;
    int xmax = xmin + w - 1;
    int ymax = ymin + h - 1;

    // идём только по той части, которая попадает на холст
    int y_start = std::max(ymin, 0);
    int y_end = std::min(ymax, canvas.get_height() - 1);
    int x_start = std::max(xmin, 0);
    int x_end = std::min(xmax, canvas.get_width() - 1);

    for (int y = y_start; y <= y_end; y++) {
        for (int x = x_start; x <= x_end; x++) {
            bool border = (x < xmin + thickness) || (x > xmax - thickness) ||
                          (y < ymin + thickness) || (y > ymax - thickness);
            if (border) {
                canvas.set_pen(outline);
                canvas.draw_pixel(x, y);
            } else if (filled) {
                canvas.set_pen(fill);
                canvas.draw_pixel(x, y);
            }
        }
    }

    canvas.set_pen(old_pen);
}

// ---------------------------------------------------------------
// NestedSquares
// ---------------------------------------------------------------
NestedSquares::NestedSquares(int cx, int cy, int size, int count, int step,
                             const Color& start, const Color& end) {
    if (size <= 0) {
        throw std::invalid_argument("Размер квадрата должен быть > 0");
    }
    if (count <= 0) {
        throw std::invalid_argument("Количество квадратов должно быть > 0");
    }
    if (step < 0) {
        throw std::invalid_argument("Шаг уменьшения не может быть отрицательным");
    }
    if (size > MAX_SIZE || step > MAX_SIZE) {
        throw std::invalid_argument("Размер или шаг слишком большой");
    }
    if (count > MAX_COUNT) {
        throw std::invalid_argument("Количество квадратов не должно превышать 1000");
    }
    if (coord_out_of_range(cx) || coord_out_of_range(cy)) {
        throw std::invalid_argument("Координаты центра слишком большие");
    }
    this->cx = cx;
    this->cy = cy;
    this->size = size;
    this->count = count;
    this->step = step;
    this->start = start;
    this->end = end;
}

void NestedSquares::draw(Canvas& canvas) const {
    for (int i = 0; i < count; i++) {
        // считаем в long long, чтобы 2 * i * step не переполнило int
        long long s_long = static_cast<long long>(size) - 2LL * i * step;
        if (s_long <= 0) {
            break;
        }
        int s = static_cast<int>(s_long);   // здесь 0 < s <= size, поэтому влезает в int

        float t = 0.0f;
        if (count > 1) {
            t = static_cast<float>(i) / static_cast<float>(count - 1);
        }
        Color c = start.lerp(end, t);

        Rectangle square(cx, cy, s, s, c, c, 1, true);
        square.draw(canvas);
    }
}

// ---------------------------------------------------------------
// LineSegment
// ---------------------------------------------------------------
LineSegment::LineSegment(int x0, int y0, int x1, int y1, const Color& color,
                         LineAlgorithm algo, int thickness) {
    if (coord_out_of_range(x0) || coord_out_of_range(y0) ||
        coord_out_of_range(x1) || coord_out_of_range(y1)) {
        throw std::invalid_argument("Координаты отрезка слишком большие");
    }
    if (thickness < 1 || thickness > MAX_THICKNESS) {
        throw std::invalid_argument("Толщина линии должна быть от 1 до 100");
    }
    this->x0 = x0;
    this->y0 = y0;
    this->x1 = x1;
    this->y1 = y1;
    this->color = color;
    this->algo = algo;
    this->thickness = thickness;
}

// Алгоритм Ву
void LineSegment::draw_wu(Canvas& canvas) const {
    Color old_pen = canvas.get_pen();   // запоминаем перо, потом вернём
    canvas.set_pen(color);

    double xa = x0;
    double ya = y0;
    double xb = x1;
    double yb = y1;

    // если линия крутая, меняем местами x и y
    bool steep = std::fabs(yb - ya) > std::fabs(xb - xa);
    if (steep) {
        std::swap(xa, ya);
        std::swap(xb, yb);
    }
    // идём слева направо
    if (xa > xb) {
        std::swap(xa, xb);
        std::swap(ya, yb);
    }

    double dx = xb - xa;
    double dy = yb - ya;
    double gradient = 0.0;
    if (std::fabs(dx) > 1e-9) {
        gradient = dy / dx;
    }

    // ограничиваем диапазон x размерами холста (отсечение)
    int limit = canvas.get_width() - 1;
    if (steep) {
        limit = canvas.get_height() - 1;
    }
    int x_start = std::max(0, static_cast<int>(std::round(xa)));
    int x_end = std::min(limit, static_cast<int>(std::round(xb)));

    for (int x = x_start; x <= x_end; x++) {
        double y = ya + gradient * (x - xa);

        if (!canvas.get_antialiasing()) {
            // без сглаживания: один ближайший пиксель
            int y_near = static_cast<int>(std::floor(y + 0.5));
            if (steep) {
                canvas.draw_pixel(y_near, x);
            } else {
                canvas.draw_pixel(x, y_near);
            }
            continue;
        }

        int y_int = static_cast<int>(std::floor(y));
        float f = static_cast<float>(y - y_int);   // дробная часть

        // два соседних пикселя: (1 - f) и f
        if (steep) {
            canvas.draw_pixel_aa(y_int, x, 1.0f - f);
            canvas.draw_pixel_aa(y_int + 1, x, f);
        } else {
            canvas.draw_pixel_aa(x, y_int, 1.0f - f);
            canvas.draw_pixel_aa(x, y_int + 1, f);
        }
    }

    canvas.set_pen(old_pen);
}

// Толстая линия: идём вдоль центральной линии и в каждой точке рисуем профиль
// вдоль нормали (шаг профиля 0.5 пикселя).
// Центральная линия считается в вещественных числах: шаг по главной оси
// (той, где отрезок длиннее) равен 0.5 пикселя. Точки расположены чаще, чем
// пиксели, поэтому внутри линии не остаётся дырок при любом наклоне
// (при шаге 1 по целым точкам Брезенхема на диагоналях между профилями
// остаются непокрашенные пиксели).
// Для толщины 1 шаг равен 1 пикселю, чтобы тонкая линия не стала шире
void LineSegment::draw_thick(Canvas& canvas) const {
    Color old_pen = canvas.get_pen();   // запоминаем перо, потом вернём
    canvas.set_pen(color);

    double dxl = x1 - x0;
    double dyl = y1 - y0;
    double len = std::sqrt(dxl * dxl + dyl * dyl);

    double nx = 1.0;   // нормаль (для вырожденного отрезка - любая)
    double ny = 0.0;
    if (len > 1e-9) {
        nx = -dyl / len;
        ny = dxl / len;
    }
    double half = (thickness - 1) / 2.0;

    // профиль рисуем, только если центр линии не дальше этого запаса от холста:
    // иначе все пиксели профиля всё равно окажутся вне холста
    int margin = static_cast<int>(std::ceil(half)) + 1;
    int w = canvas.get_width();
    int h = canvas.get_height();

    // сколько шагов по главной оси на один пиксель
    int per_pixel = 1;
    if (thickness > 1) {
        per_pixel = 2;
    }
    int steps = static_cast<int>(std::max(std::fabs(dxl), std::fabs(dyl))) * per_pixel;

    for (int i = 0; i <= steps; i++) {
        double t = 0.0;   // доля пройденного пути от A к B (при steps = 0 отрезок - точка)
        if (steps > 0) {
            t = static_cast<double>(i) / steps;
        }
        double cx = x0 + dxl * t;   // точка на центральной линии
        double cy = y0 + dyl * t;

        bool near_canvas = cx >= -margin && cx < w + margin &&
                           cy >= -margin && cy < h + margin;
        if (!near_canvas) {
            continue;
        }

        // профиль поперёк линии
        for (double k = -half; k <= half + 1e-9; k += 0.5) {
            int px = static_cast<int>(std::round(cx + nx * k));
            int py = static_cast<int>(std::round(cy + ny * k));
            canvas.draw_pixel(px, py);
        }
    }

    canvas.set_pen(old_pen);
}

void LineSegment::draw(Canvas& canvas) const {
    if (algo == LineAlgorithm::Wu) {
        draw_wu(canvas);
    } else {
        draw_thick(canvas);
    }
}

// ---------------------------------------------------------------
// Polygon
// ---------------------------------------------------------------
Polygon::Polygon(const std::vector<Point>& points, const Color& outline,
                 const Color& fill, int thickness, bool filled) {
    if (points.size() < 3) {
        throw std::invalid_argument("У многоугольника должно быть минимум 3 вершины");
    }
    for (size_t i = 0; i < points.size(); i++) {
        if (coord_out_of_range(points[i].x) || coord_out_of_range(points[i].y)) {
            throw std::invalid_argument("Координаты вершины слишком большие");
        }
    }
    if (thickness < 1 || thickness > MAX_THICKNESS) {
        throw std::invalid_argument("Толщина линии должна быть от 1 до 100");
    }
    this->points = points;
    this->outline = outline;
    this->fill = fill;
    this->thickness = thickness;
    this->filled = filled;
}

void Polygon::draw(Canvas& canvas) const {
    size_t n = points.size();

    // заливка построчным методом (чётно-нечётное правило)
    if (filled) {
        Color old_pen = canvas.get_pen();   // запоминаем перо, потом вернём
        canvas.set_pen(fill);

        int ymin = points[0].y;
        int ymax = points[0].y;
        for (size_t i = 0; i < n; i++) {
            ymin = std::min(ymin, points[i].y);
            ymax = std::max(ymax, points[i].y);
        }
        ymin = std::max(ymin, 0);
        ymax = std::min(ymax, canvas.get_height() - 1);

        for (int y = ymin; y <= ymax; y++) {
            double yy = y + 0.5;
            std::vector<double> xs;   // пересечения строки с рёбрами

            for (size_t i = 0; i < n; i++) {
                size_t next = i + 1;  // следующая вершина (после последней - первая)
                if (next == n) {
                    next = 0;
                }
                Point a = points[i];
                Point b = points[next];
                if (a.y == b.y) {
                    continue;   // горизонтальные рёбра пропускаем
                }
                if ((a.y <= yy && b.y > yy) || (b.y <= yy && a.y > yy)) {
                    double x = a.x + (yy - a.y) * (b.x - a.x) / static_cast<double>(b.y - a.y);
                    xs.push_back(x);
                }
            }
            std::sort(xs.begin(), xs.end());

            size_t m = xs.size();
            for (size_t i = 0; i + 1 < m; i += 2) {
                int x_from = static_cast<int>(std::round(xs[i]));
                int x_to = static_cast<int>(std::round(xs[i + 1]));
                x_from = std::max(x_from, 0);
                x_to = std::min(x_to, canvas.get_width() - 1);
                for (int x = x_from; x <= x_to; x++) {
                    canvas.draw_pixel(x, y);
                }
            }
        }

        canvas.set_pen(old_pen);
    }

    // контур
    for (size_t i = 0; i < n; i++) {
        size_t next = i + 1;
        if (next == n) {
            next = 0;
        }
        Point a = points[i];
        Point b = points[next];
        LineSegment edge(a.x, a.y, b.x, b.y, outline, LineAlgorithm::Thick, thickness);
        edge.draw(canvas);
    }
}
