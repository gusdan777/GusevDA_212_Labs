#pragma once
// Абстрактный базовый класс всех SVG-элементов.
#include <memory>
#include <optional>
#include <string>
#include "transform.h"

using namespace std;

class SVGElement {
public:
    virtual ~SVGElement() = default;   // виртуальный деструктор: удаляем через базовый указатель

    // Превращает элемент в текст SVG. indent — уровень вложенности.
    // Результат заканчивается переводом строки.
    virtual string render(size_t indent = 0) const = 0;

    // Глубокая копия объекта (нужна, т.к. unique_ptr копировать нельзя)
    virtual unique_ptr<SVGElement> clone() const = 0;

    // Сеттеры с проверкой. Возвращают *this, чтобы можно было писать цепочкой.
    SVGElement& setId(const string& id);
    SVGElement& setClass(const string& cls);
    SVGElement& setFill(const string& fill);
    SVGElement& setStroke(const string& stroke);
    SVGElement& setStrokeWidth(double width);
    SVGElement& setOpacity(double opacity);

    Transform& transform() { return transformation; }
    const Transform& transform() const { return transformation; }

protected:
    SVGElement() = default;
    SVGElement(const SVGElement&) = default;
    SVGElement& operator=(const SVGElement&) = default;

    // Собирает строку общих атрибутов: ' id="..." fill="..." ...' (с пробелом в начале)
    string commonAttributes() const;

private:
    string id;
    string cls;
    string fill;
    string stroke;
    optional<double> strokeWidth;
    optional<double> opacity;
    Transform transformation;
};
