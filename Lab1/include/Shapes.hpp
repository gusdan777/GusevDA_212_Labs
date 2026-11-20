#pragma once
#include <vector>

#include "Canvas.hpp"
#include "Color.hpp"

struct Point {
    int x;
    int y;
};

// Абстрактный класс фигуры
class IShape {
public:
    virtual ~IShape() = default;
    virtual void draw(Canvas& canvas) const = 0;
};

// Прямоугольник
class Rectangle : public IShape {
private:
    int cx;
    int cy;
    int w;
    int h;
    Color outline;
    Color fill;
    int thickness;
    bool filled;

public:
    Rectangle(int cx, int cy, int w, int h, const Color& outline,
              const Color& fill, int thickness, bool filled);
    void draw(Canvas& canvas) const override;
};

// Вложенные квадраты
class NestedSquares : public IShape {
private:
    int cx;
    int cy;
    int size;      // S
    int count;     // N
    int step;      // d
    Color start;
    Color end;

public:
    NestedSquares(int cx, int cy, int size, int count, int step,
                  const Color& start, const Color& end);
    void draw(Canvas& canvas) const override;
};

// Отрезок: алгоритм Ву или толстая линия
enum class LineAlgorithm { Wu, Thick };

class LineSegment : public IShape {
private:
    int x0;
    int y0;
    int x1;
    int y1;
    Color color;
    LineAlgorithm algo;
    int thickness;

    void draw_wu(Canvas& canvas) const;
    void draw_thick(Canvas& canvas) const;

public:
    LineSegment(int x0, int y0, int x1, int y1, const Color& color,
                LineAlgorithm algo, int thickness = 1);
    void draw(Canvas& canvas) const override;
};

// Многоугольник
class Polygon : public IShape {
private:
    std::vector<Point> points;
    Color outline;
    Color fill;
    int thickness;
    bool filled;

public:
    Polygon(const std::vector<Point>& points, const Color& outline,
            const Color& fill, int thickness, bool filled);
    void draw(Canvas& canvas) const override;
};
