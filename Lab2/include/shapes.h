#pragma once
// Графические примитивы: Rect, Circle, Line, Polyline, Path.
#include <string>
#include <vector>
#include "svg_element.h"

using namespace std;

struct Point {
    double x;
    double y;
};

// ---------- Rect ----------
// Прямоугольник задаётся ЦЕНТРОМ (cx, cy), а не левым верхним углом.
class Rect : public SVGElement {
public:
    Rect(double cx, double cy, double w, double h, double rx = 0, double ry = 0);

    // Поворот вокруг собственного центра: transform="rotate(angle, cx, cy)"
    Rect& rotateAroundCenter(double angleDeg);

    // Масштаб относительно собственного центра. Простой scale(s) масштабирует
    // от точки (0, 0) и уводит фигуру с места, поэтому делаем
    // translate(cx, cy) scale(s) translate(-cx, -cy)
    Rect& scaleAroundCenter(double s);

    string render(size_t indent = 0) const override;
    unique_ptr<SVGElement> clone() const override;

private:
    double cx, cy, w, h, rx, ry;
};

// ---------- Circle ----------
class Circle : public SVGElement {
public:
    Circle(double cx, double cy, double r);

    string render(size_t indent = 0) const override;
    unique_ptr<SVGElement> clone() const override;

private:
    double cx, cy, r;
};

// ---------- Line ----------
class Line : public SVGElement {
public:
    Line(double x1, double y1, double x2, double y2);

    string render(size_t indent = 0) const override;
    unique_ptr<SVGElement> clone() const override;

private:
    double x1, y1, x2, y2;
};

// ---------- Polyline ----------
class Polyline : public SVGElement {
public:
    Polyline() = default;

    Polyline& addPoint(double x, double y);

    string render(size_t indent = 0) const override;   // нужно минимум 2 точки
    unique_ptr<SVGElement> clone() const override;

private:
    vector<Point> points;
};

// ---------- Path ----------
// Команды добавляются цепочкой: Path p; p.moveTo(0,0).lineTo(10,10).closePath();
class Path : public SVGElement {
public:
    Path() = default;

    Path& moveTo(double x, double y);
    Path& lineTo(double x, double y);
    Path& cubicTo(double x1, double y1, double x2, double y2, double x3, double y3);
    Path& quadTo(double x1, double y1, double x2, double y2);
    Path& closePath();

    // Стиль линии. Сначала вызывайте методы Path, потом базовые (setFill и т.д.),
    // потому что базовые возвращают SVGElement&.
    Path& setDashArray(const string& dash);       // например "5 3"
    Path& setLineCap(const string& cap);          // butt / round / square
    Path& setLineJoin(const string& join);        // miter / round / bevel

    // Проверки значений стиля (без исключений). Нужны, чтобы main мог
    // переспросить пользователя, не создавая объект.
    static bool isValidDashArray(const string& dash);
    static bool isValidLineCap(const string& cap);
    static bool isValidLineJoin(const string& join);

    string render(size_t indent = 0) const override;
    unique_ptr<SVGElement> clone() const override;

private:
    void requireStarted(const string& commandName) const;

    string d;           // содержимое атрибута d
    bool started = false;    // был ли вызван moveTo
    string dashArray;
    string lineCap;
    string lineJoin;
};

// ---------- Задание 1 ----------
// Создаёт прямоугольник и применяет translate -> rotate(вокруг центра) -> scale.
unique_ptr<Rect> createTransformedRect(double cx, double cy, double w, double h,
                                            double rx, double ry,
                                            double angleDeg, double dx, double dy, double scale,
                                            const string& fill, const string& stroke,
                                            double strokeWidth);

// ---------- Задание 3 ----------
// Контур: moveTo -> lineTo -> cubicTo -> quadTo (назад к началу) -> [closePath].
unique_ptr<Path> createBezierPath(double x0, double y0,
                                       double x1, double y1, double x2, double y2,
                                       double x3, double y3, bool closed,
                                       const string& fill, const string& stroke,
                                       double strokeWidth,
                                       const string& dashArray,     // "" - сплошная линия
                                       const string& lineCap,
                                       const string& lineJoin);
