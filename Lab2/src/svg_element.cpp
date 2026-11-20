#include "svg_element.h"
#include "util.h"

#include <stdexcept>

using namespace std;

SVGElement& SVGElement::setId(const string& id) {
    if (!isValidId(id)) {
        throw invalid_argument("Некорректный id: \"" + id + "\"");
    }
    this->id = id;
    return *this;
}

SVGElement& SVGElement::setClass(const string& cls) {
    // допускаем несколько классов через пробел, поэтому проверяем только
    // запрещённые для XML-атрибута символы " < > &
    if (cls.empty()) throw invalid_argument("Пустое имя класса");
    for (char c : cls) {
        if (c == '"' || c == '<' || c == '>' || c == '&') {
            throw invalid_argument("Недопустимый символ в имени класса");
        }
    }
    this->cls = cls;
    return *this;
}

SVGElement& SVGElement::setFill(const string& fill) {
    if (!isValidPaint(fill)) {
        throw invalid_argument("Некорректный цвет заливки: \"" + fill + "\"");
    }
    this->fill = fill;
    return *this;
}

SVGElement& SVGElement::setStroke(const string& stroke) {
    if (!isValidPaint(stroke)) {
        throw invalid_argument("Некорректный цвет контура: \"" + stroke + "\"");
    }
    this->stroke = stroke;
    return *this;
}

SVGElement& SVGElement::setStrokeWidth(double width) {
    requireFinite(width, "Толщина линии");
    if (width < 0) throw invalid_argument("Толщина линии не может быть отрицательной");
    this->strokeWidth = width;
    return *this;
}

SVGElement& SVGElement::setOpacity(double opacity) {
    requireFinite(opacity, "Прозрачность");
    if (opacity < 0 || opacity > 1) {
        throw invalid_argument("Прозрачность должна быть в диапазоне [0, 1]");
    }
    this->opacity = opacity;
    return *this;
}

string SVGElement::commonAttributes() const {
    string s;
    if (!id.empty())      s += " id=\"" + id + "\"";
    if (!cls.empty())   s += " class=\"" + cls + "\"";
    if (!fill.empty())    s += " fill=\"" + fill + "\"";
    if (!stroke.empty())  s += " stroke=\"" + stroke + "\"";
    if (strokeWidth)      s += " stroke-width=\"" + num(*strokeWidth) + "\"";
    if (opacity)          s += " opacity=\"" + num(*opacity) + "\"";
    if (!transformation.empty()) s += " transform=\"" + transformation.toString() + "\"";
    return s;
}
