#include "gradient.h"
#include "util.h"

#include <sstream>
#include <stdexcept>

using namespace std;

// ======================= Gradient =======================

void Gradient::setId(const string& id) {
    if (!isValidId(id)) {
        throw invalid_argument("Некорректный id градиента: \"" + id + "\"");
    }
    this->id = id;
}

void Gradient::addStop(double offset, const string& color, double opacity) {
    requireFinite(offset, "offset");
    requireFinite(opacity, "opacity");
    if (offset < 0 || offset > 1) {
        throw invalid_argument("offset должен быть в диапазоне [0, 1]");
    }
    if (!stops.empty() && offset < stops.back().offset) {
        throw invalid_argument("offset не может быть меньше предыдущего");
    }
    // для stop-color значение none в SVG 1.1 недопустимо
    if (color == "none") {
        throw invalid_argument("Цвет остановки не может быть none");
    }
    if (!isValidColor(color)) {
        throw invalid_argument("Некорректный цвет остановки: \"" + color + "\"");
    }
    if (opacity < 0 || opacity > 1) {
        throw invalid_argument("opacity должна быть в диапазоне [0, 1]");
    }
    stops.push_back({offset, color, opacity});
}

string Gradient::renderStops(size_t indent) const {
    ostringstream out;
    for (const auto& st : stops) {
        out << makeIndent(indent) << "<stop offset=\"" << num(st.offset)
            << "\" stop-color=\"" << st.color
            << "\" stop-opacity=\"" << num(st.opacity) << "\"/>\n";
    }
    return out.str();
}

// ======================= LinearGradient =======================

LinearGradient::LinearGradient(const string& id, double x1, double y1, double x2, double y2) {
    requireFinite(x1, "x1");
    requireFinite(y1, "y1");
    requireFinite(x2, "x2");
    requireFinite(y2, "y2");
    setId(id);
    this->x1 = x1;
    this->y1 = y1;
    this->x2 = x2;
    this->y2 = y2;
}

string LinearGradient::render(size_t indent) const {
    if (stops.size() < 2) {
        throw logic_error("В градиенте должно быть минимум 2 остановки");
    }
    ostringstream out;
    out << makeIndent(indent) << "<linearGradient id=\"" << id << "\""
        << " x1=\"" << num(x1) << "%\" y1=\"" << num(y1) << "%\""
        << " x2=\"" << num(x2) << "%\" y2=\"" << num(y2) << "%\">\n"
        << renderStops(indent + 1)
        << makeIndent(indent) << "</linearGradient>\n";
    return out.str();
}

// ======================= RadialGradient =======================

RadialGradient::RadialGradient(const string& id, double cx, double cy, double r,
                               double fx, double fy) {
    requireFinite(cx, "cx");
    requireFinite(cy, "cy");
    requireFinite(r, "r");
    requireFinite(fx, "fx");
    requireFinite(fy, "fy");
    if (r <= 0) throw invalid_argument("Радиус градиента должен быть > 0");
    setId(id);
    this->cx = cx;
    this->cy = cy;
    this->r = r;
    this->fx = fx;
    this->fy = fy;
}

string RadialGradient::render(size_t indent) const {
    if (stops.size() < 2) {
        throw logic_error("В градиенте должно быть минимум 2 остановки");
    }
    ostringstream out;
    out << makeIndent(indent) << "<radialGradient id=\"" << id << "\""
        << " cx=\"" << num(cx) << "%\" cy=\"" << num(cy) << "%\""
        << " r=\"" << num(r) << "%\""
        << " fx=\"" << num(fx) << "%\" fy=\"" << num(fy) << "%\">\n"
        << renderStops(indent + 1)
        << makeIndent(indent) << "</radialGradient>\n";
    return out.str();
}
