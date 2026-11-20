#include "document.h"
#include "util.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

// ======================= SVGDocument =======================

SVGDocument::SVGDocument(double width, double height, ViewBox viewBox,
                         vector<unique_ptr<Gradient>> gradients,
                         vector<unique_ptr<SVGElement>> defElements,
                         vector<unique_ptr<SVGElement>> elements) {
    this->width = width;
    this->height = height;
    this->viewBox = viewBox;
    this->gradients = move(gradients);
    this->defElements = move(defElements);
    this->elements = move(elements);
}

string SVGDocument::render() const {
    ostringstream out;
    out << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << num(width)
        << "\" height=\"" << num(height) << "\" viewBox=\""
        << num(viewBox.minX) << " " << num(viewBox.minY) << " "
        << num(viewBox.width) << " " << num(viewBox.height) << "\">\n";

    // секция <defs> нужна только если в ней что-то есть
    if (!gradients.empty() || !defElements.empty()) {
        out << makeIndent(1) << "<defs>\n";
        for (const auto& g : gradients)    out << g->render(2);
        for (const auto& e : defElements)  out << e->render(2);
        out << makeIndent(1) << "</defs>\n";
    }

    for (const auto& e : elements) out << e->render(1);

    out << "</svg>\n";
    return out.str();
}

bool SVGDocument::save(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) return false;
    file << render();
    return file.good();
}

// ======================= SVGDocumentBuilder =======================

SVGDocumentBuilder& SVGDocumentBuilder::setSize(double width, double height) {
    requireFinite(width, "Ширина холста");
    requireFinite(height, "Высота холста");
    if (width <= 0 || height <= 0) {
        throw invalid_argument("Размеры холста должны быть > 0");
    }
    this->width = width;
    this->height = height;
    return *this;
}

SVGDocumentBuilder& SVGDocumentBuilder::setViewBox(double minX, double minY,
                                                   double width, double height) {
    requireFinite(minX, "min-x");
    requireFinite(minY, "min-y");
    requireFinite(width, "Ширина viewBox");
    requireFinite(height, "Высота viewBox");
    if (width <= 0 || height <= 0) {
        throw invalid_argument("Размеры viewBox должны быть > 0");
    }
    viewBox = {minX, minY, width, height};
    hasViewBox = true;
    return *this;
}

SVGDocumentBuilder& SVGDocumentBuilder::addGradient(unique_ptr<Gradient> gradient) {
    if (!gradient) throw invalid_argument("Пустой указатель на градиент");
    for (const auto& g : gradients) {
        if (g->getId() == gradient->getId()) {
            throw invalid_argument("Градиент с id \"" + gradient->getId() + "\" уже есть");
        }
    }
    gradients.push_back(move(gradient));
    return *this;
}

SVGDocumentBuilder& SVGDocumentBuilder::addDefElement(unique_ptr<SVGElement> element) {
    if (!element) throw invalid_argument("Пустой указатель на элемент");
    defElements.push_back(move(element));
    return *this;
}

SVGDocumentBuilder& SVGDocumentBuilder::addElement(unique_ptr<SVGElement> element) {
    if (!element) throw invalid_argument("Пустой указатель на элемент");
    elements.push_back(move(element));
    return *this;
}

SVGDocument SVGDocumentBuilder::build() {
    ViewBox vb = hasViewBox ? viewBox : ViewBox{0, 0, width, height};

    SVGDocument doc(width, height, vb,
                    move(gradients), move(defElements), move(elements));

    // после move векторы в "неопределённом" состоянии — очищаем явно
    gradients.clear();
    defElements.clear();
    elements.clear();
    hasViewBox = false;
    return doc;
}
