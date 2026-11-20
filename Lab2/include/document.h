#pragma once
// SVGDocument — готовый документ, SVGDocumentBuilder — паттерн «Строитель».
#include <memory>
#include <string>
#include <vector>
#include "gradient.h"
#include "svg_element.h"

using namespace std;

struct ViewBox {
    double minX;
    double minY;
    double width;
    double height;
};

class SVGDocument {
public:
    SVGDocument(double width, double height, ViewBox viewBox,
                vector<unique_ptr<Gradient>> gradients,
                vector<unique_ptr<SVGElement>> defElements,
                vector<unique_ptr<SVGElement>> elements);

    string render() const;                       // весь файл одной строкой
    bool save(const string& filename) const;     // false, если файл не открылся

private:
    double width;
    double height;
    ViewBox viewBox;
    vector<unique_ptr<Gradient>> gradients;
    vector<unique_ptr<SVGElement>> defElements;   // шаблоны для <use>
    vector<unique_ptr<SVGElement>> elements;
};

class SVGDocumentBuilder {
public:
    SVGDocumentBuilder() = default;

    SVGDocumentBuilder& setSize(double width, double height);
    SVGDocumentBuilder& setViewBox(double minX, double minY, double width, double height);
    SVGDocumentBuilder& addGradient(unique_ptr<Gradient> gradient);
    SVGDocumentBuilder& addDefElement(unique_ptr<SVGElement> element);
    SVGDocumentBuilder& addElement(unique_ptr<SVGElement> element);

    // Собирает документ и очищает строителя для повторного использования.
    SVGDocument build();

private:
    double width = 800;
    double height = 600;
    bool hasViewBox = false;      // если не задан, будет "0 0 width height"
    ViewBox viewBox{0, 0, 800, 600};
    vector<unique_ptr<Gradient>> gradients;
    vector<unique_ptr<SVGElement>> defElements;
    vector<unique_ptr<SVGElement>> elements;
};
