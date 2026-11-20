#pragma once
// Group — паттерн «Компоновщик» (Composite).
// Группа сама является SVGElement, поэтому может содержать другие группы.
#include <memory>
#include <vector>
#include "svg_element.h"

using namespace std;

class Group : public SVGElement {
public:
    Group() = default;
    Group(const Group& other);   // глубокое копирование детей через clone()

    // Группа забирает владение ребёнком. Возвращает указатель на него (без владения),
    // чтобы после добавления можно было что-то ещё настроить.
    SVGElement* add(unique_ptr<SVGElement> child);

    size_t size() const { return children.size(); }

    string render(size_t indent = 0) const override;
    unique_ptr<SVGElement> clone() const override;

private:
    vector<unique_ptr<SVGElement>> children;
};

// ---------- Задание 2 ----------
// Строит N вложенных групп. На каждом уровне: квадрат, круг и группа следующего уровня.
// У уровня своя трансформация translate + scale, у корневой группы - общие сдвиг и поворот.
// Сцена по умолчанию стоит в центре холста, dx и dy - смещение от центра.
unique_ptr<Group> createNestedGroups(int levels, double canvasWidth, double canvasHeight,
                                          double scaleStep, double shiftStep,
                                          double dx, double dy, double angleDeg);
