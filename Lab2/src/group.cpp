#include "group.h"
#include "shapes.h"
#include "util.h"

#include <algorithm>

#include <stdexcept>

using namespace std;

Group::Group(const Group& other) : SVGElement(other) {
    for (const auto& child : other.children) {
        children.push_back(child->clone());
    }
}

SVGElement* Group::add(unique_ptr<SVGElement> child) {
    if (!child) throw invalid_argument("Нельзя добавить пустой указатель в группу");
    children.push_back(move(child));
    return children.back().get();
}

string Group::render(size_t indent) const {
    string result;
    if (children.empty()) {
        result = makeIndent(indent) + "<g" + commonAttributes() + "/>\n";
        return result;
    }

    result = makeIndent(indent) + "<g" + commonAttributes() + ">\n";
    for (const auto& child : children) {
        result += child->render(indent + 1);   // полиморфный вызов
    }
    result += makeIndent(indent) + "</g>\n";
    return result;
}

unique_ptr<SVGElement> Group::clone() const {
    return make_unique<Group>(*this);
}

unique_ptr<Group> createNestedGroups(int levels, double canvasWidth, double canvasHeight,
                                          double scaleStep, double shiftStep,
                                          double dx, double dy, double angleDeg) {
    if (levels < 2) throw invalid_argument("Количество уровней должно быть >= 2");
    if (canvasWidth <= 0 || canvasHeight <= 0) {
        throw invalid_argument("Размеры холста должны быть > 0");
    }
    requireFinite(scaleStep, "Шаг масштабирования");
    requireFinite(shiftStep, "Шаг сдвига");
    requireFinite(dx, "dx");
    requireFinite(dy, "dy");
    requireFinite(angleDeg, "Угол");
    if (scaleStep <= 0) throw invalid_argument("Шаг масштабирования должен быть > 0");

    // Сторона самого большого квадрата - треть меньшей стороны холста
    double side = min(canvasWidth, canvasHeight) / 3;

    // Цвета уровней идут по кругу
    const string fills[] = {"#3B82F6", "#F59E0B", "#10B981", "#EF4444"};
    const int fillCount = 4;

    // Собираем изнутри наружу: сначала самый глубокий уровень,
    // потом оборачиваем его в группу уровнем выше и так далее.
    unique_ptr<Group> inner;   // пока пустой
    for (int level = levels - 1; level >= 0; level--) {
        auto group = make_unique<Group>();
        group->transform().translate(shiftStep, shiftStep).scale(scaleStep);

        auto square = make_unique<Rect>(0, 0, side, side);
        square->setFill(fills[level % fillCount]);
        square->setStroke("black");
        square->setStrokeWidth(1.5);
        square->setOpacity(0.8);
        group->add(move(square));

        auto circle = make_unique<Circle>(0, 0, side / 4);
        circle->setFill("white");
        circle->setStroke("black");
        group->add(move(circle));

        if (inner) {
            group->add(move(inner));
        }
        inner = move(group);
    }

    // Главная группа: общий сдвиг и поворот для всей сцены
    auto root = make_unique<Group>();
    // Фигуры строятся вокруг (0, 0), поэтому сначала переносим начало координат
    // в центр холста, а dx, dy - это уже смещение от центра
    root->transform().translate(canvasWidth / 2 + dx, canvasHeight / 2 + dy).rotate(angleDeg);
    root->setId("root");
    root->add(move(inner));
    return root;
}
