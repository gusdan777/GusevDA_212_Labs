#include "shapes.h"
#include "util.h"

#include <algorithm>
#include <sstream>
#include <stdexcept>

using namespace std;

// ======================= Rect =======================

Rect::Rect(double cx, double cy, double w, double h, double rx, double ry) {
    requireFinite(cx, "cx");
    requireFinite(cy, "cy");
    requireFinite(w, "Ширина");
    requireFinite(h, "Высота");
    requireFinite(rx, "rx");
    requireFinite(ry, "ry");
    if (w <= 0 || h <= 0) throw invalid_argument("Ширина и высота должны быть > 0");
    if (rx < 0 || ry < 0) throw invalid_argument("rx и ry не могут быть отрицательными");
    this->cx = cx;
    this->cy = cy;
    this->w = w;
    this->h = h;
    this->rx = rx;
    this->ry = ry;
}

Rect& Rect::rotateAroundCenter(double angleDeg) {
    transform().rotate(angleDeg, cx, cy);
    return *this;
}

Rect& Rect::scaleAroundCenter(double s) {
    // цепочка применяется справа налево: сначала центр переносится в (0, 0),
    // потом масштаб, потом центр возвращается на место
    transform().translate(cx, cy).scale(s).translate(-cx, -cy);
    return *this;
}

string Rect::render(size_t indent) const {
    // левый верхний угол по центру и размерам
    double x = cx - w / 2;
    double y = cy - h / 2;

    ostringstream out;
    out << makeIndent(indent) << "<rect x=\"" << num(x) << "\" y=\"" << num(y)
        << "\" width=\"" << num(w) << "\" height=\"" << num(h) << "\"";
    if (rx > 0) out << " rx=\"" << num(rx) << "\"";
    if (ry > 0) out << " ry=\"" << num(ry) << "\"";
    out << commonAttributes() << "/>\n";
    return out.str();
}

unique_ptr<SVGElement> Rect::clone() const {
    return make_unique<Rect>(*this);
}

// ======================= Circle =======================

Circle::Circle(double cx, double cy, double r) {
    requireFinite(cx, "cx");
    requireFinite(cy, "cy");
    requireFinite(r, "Радиус");
    if (r <= 0) throw invalid_argument("Радиус должен быть > 0");
    this->cx = cx;
    this->cy = cy;
    this->r = r;
}

string Circle::render(size_t indent) const {
    ostringstream out;
    out << makeIndent(indent) << "<circle cx=\"" << num(cx) << "\" cy=\"" << num(cy)
        << "\" r=\"" << num(r) << "\"" << commonAttributes() << "/>\n";
    return out.str();
}

unique_ptr<SVGElement> Circle::clone() const {
    return make_unique<Circle>(*this);
}

// ======================= Line =======================

Line::Line(double x1, double y1, double x2, double y2) {
    requireFinite(x1, "x1");
    requireFinite(y1, "y1");
    requireFinite(x2, "x2");
    requireFinite(y2, "y2");
    this->x1 = x1;
    this->y1 = y1;
    this->x2 = x2;
    this->y2 = y2;
}

string Line::render(size_t indent) const {
    ostringstream out;
    out << makeIndent(indent) << "<line x1=\"" << num(x1) << "\" y1=\"" << num(y1)
        << "\" x2=\"" << num(x2) << "\" y2=\"" << num(y2) << "\""
        << commonAttributes() << "/>\n";
    return out.str();
}

unique_ptr<SVGElement> Line::clone() const {
    return make_unique<Line>(*this);
}

// ======================= Polyline =======================

Polyline& Polyline::addPoint(double x, double y) {
    requireFinite(x, "x");
    requireFinite(y, "y");
    points.push_back({x, y});
    return *this;
}

string Polyline::render(size_t indent) const {
    if (points.size() < 2) {
        throw logic_error("В Polyline должно быть минимум 2 точки");
    }
    ostringstream out;
    out << makeIndent(indent) << "<polyline points=\"";
    for (size_t i = 0; i < points.size(); i++) {
        if (i > 0) out << " ";
        out << num(points[i].x) << "," << num(points[i].y);
    }
    out << "\"" << commonAttributes() << "/>\n";
    return out.str();
}

unique_ptr<SVGElement> Polyline::clone() const {
    return make_unique<Polyline>(*this);
}

// ======================= Path =======================

void Path::requireStarted(const string& commandName) const {
    if (!started) {
        throw logic_error("Команда " + commandName + " невозможна: путь не начат (нужен moveTo)");
    }
}

Path& Path::moveTo(double x, double y) {
    requireFinite(x, "x");
    requireFinite(y, "y");
    if (!d.empty()) d += " ";
    d += "M " + num(x) + " " + num(y);
    started = true;
    return *this;
}

Path& Path::lineTo(double x, double y) {
    requireStarted("lineTo");
    requireFinite(x, "x");
    requireFinite(y, "y");
    d += " L " + num(x) + " " + num(y);
    return *this;
}

Path& Path::cubicTo(double x1, double y1, double x2, double y2, double x3, double y3) {
    requireStarted("cubicTo");
    requireFinite(x1, "x1"); requireFinite(y1, "y1");
    requireFinite(x2, "x2"); requireFinite(y2, "y2");
    requireFinite(x3, "x3"); requireFinite(y3, "y3");
    d += " C " + num(x1) + " " + num(y1) + ", " +
          num(x2) + " " + num(y2) + ", " +
          num(x3) + " " + num(y3);
    return *this;
}

Path& Path::quadTo(double x1, double y1, double x2, double y2) {
    requireStarted("quadTo");
    requireFinite(x1, "x1"); requireFinite(y1, "y1");
    requireFinite(x2, "x2"); requireFinite(y2, "y2");
    d += " Q " + num(x1) + " " + num(y1) + ", " +
          num(x2) + " " + num(y2);
    return *this;
}

Path& Path::closePath() {
    requireStarted("closePath");
    d += " Z";
    return *this;
}

bool Path::isValidDashArray(const string& dash) {
    // разрешаем только цифры, точку, пробел и запятую,
    // и хотя бы одна цифра должна быть (иначе "..." или "," тоже проходили бы)
    if (dash.find_first_not_of("0123456789., ") != string::npos) return false;
    return dash.find_first_of("0123456789") != string::npos;
}

bool Path::isValidLineCap(const string& cap) {
    return cap == "butt" || cap == "round" || cap == "square";
}

bool Path::isValidLineJoin(const string& join) {
    return join == "miter" || join == "round" || join == "bevel";
}

Path& Path::setDashArray(const string& dash) {
    if (!isValidDashArray(dash)) {
        throw invalid_argument("stroke-dasharray: допустимы только числа через пробел");
    }
    dashArray = dash;
    return *this;
}

Path& Path::setLineCap(const string& cap) {
    if (!isValidLineCap(cap)) {
        throw invalid_argument("stroke-linecap: butt, round или square");
    }
    lineCap = cap;
    return *this;
}

Path& Path::setLineJoin(const string& join) {
    if (!isValidLineJoin(join)) {
        throw invalid_argument("stroke-linejoin: miter, round или bevel");
    }
    lineJoin = join;
    return *this;
}

string Path::render(size_t indent) const {
    if (!started) throw logic_error("Path пустой: нет ни одной команды");

    ostringstream out;
    out << makeIndent(indent) << "<path d=\"" << d << "\"" << commonAttributes();
    if (!dashArray.empty()) out << " stroke-dasharray=\"" << dashArray << "\"";
    if (!lineCap.empty())   out << " stroke-linecap=\"" << lineCap << "\"";
    if (!lineJoin.empty())  out << " stroke-linejoin=\"" << lineJoin << "\"";
    out << "/>\n";
    return out.str();
}

unique_ptr<SVGElement> Path::clone() const {
    return make_unique<Path>(*this);
}

// ======================= Задание 1 =======================

unique_ptr<Rect> createTransformedRect(double cx, double cy, double w, double h,
                                            double rx, double ry,
                                            double angleDeg, double dx, double dy, double scale,
                                            const string& fill, const string& stroke,
                                            double strokeWidth) {
    auto rect = make_unique<Rect>(cx, cy, w, h, rx, ry);

    // Порядок как в задании: translate -> rotate -> scale
    rect->transform().translate(dx, dy);
    rect->rotateAroundCenter(angleDeg);      // rotate(angle, cx, cy)
    rect->scaleAroundCenter(scale);

    rect->setFill(fill);
    rect->setStroke(stroke);
    rect->setStrokeWidth(strokeWidth);
    return rect;
}

// ======================= Задание 3 =======================

unique_ptr<Path> createBezierPath(double x0, double y0,
                                       double x1, double y1, double x2, double y2,
                                       double x3, double y3, bool closed,
                                       const string& fill, const string& stroke,
                                       double strokeWidth,
                                       const string& dashArray,
                                       const string& lineCap,
                                       const string& lineJoin) {
    auto path = make_unique<Path>();

    // Сначала методы Path (они возвращают Path&), потом базовые setFill и т.д.
    path->moveTo(x0, y0);
    path->lineTo(x0 + 100, y0);                 // отрезок вправо
    path->cubicTo(x1, y1, x2, y2, x3, y3);      // кубическая кривая
    // квадратичная кривая возвращает нас к началу
    path->quadTo((x3 + x0) / 2, max(y0, y3) + 100, x0, y0);
    if (closed) {
        path->closePath();
    }

    // пустая строка - сплошная линия, штрихи не нужны
    if (!dashArray.empty()) {
        path->setDashArray(dashArray);
    }
    path->setLineCap(lineCap);
    path->setLineJoin(lineJoin);

    path->setFill(fill);
    path->setStroke(stroke);
    path->setStrokeWidth(strokeWidth);
    return path;
}
