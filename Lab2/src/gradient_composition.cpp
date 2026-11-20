#include "gradient_composition.h"
#include "shapes.h"
#include "util.h"

#include <algorithm>
#include <stdexcept>

using namespace std;

// Заливка, контур и прозрачность одинаково настраиваются у всех контуров,
// поэтому вынесено в отдельную функцию.
static void styleContour(Path& path, const string& gradientId,
                         const string& stroke, double strokeWidth, double opacity) {
    path.setFill("url(#" + gradientId + ")");
    path.setStroke(stroke);
    path.setStrokeWidth(strokeWidth);
    path.setOpacity(opacity);
}

unique_ptr<Group> createGradientComposition(double canvasWidth, double canvasHeight,
                                                 const string& gradientId,
                                                 double a, double b, double c,
                                                 double d, double e, double f) {
    if (canvasWidth <= 0 || canvasHeight <= 0) {
        throw invalid_argument("Размеры холста должны быть > 0");
    }
    if (!isValidId(gradientId)) {
        throw invalid_argument("Некорректный id градиента: \"" + gradientId + "\"");
    }

    // Центр холста и единица длины: все точки считаем через неё,
    // тогда рисунок подстраивается под любой размер холста.
    double cx = canvasWidth / 2;
    double u = min(canvasWidth, canvasHeight) / 6;
    double cy = canvasHeight / 2 - u / 2;

    auto group = make_unique<Group>();
    group->setId("composition");
    // Матрица аффинного преобразования на всю композицию
    // (matrix() сама проверяет, что определитель не равен нулю)
    group->transform().matrix(a, b, c, d, e, f);

    // 1. Большая капля в центре (две кубические кривые)
    auto drop = make_unique<Path>();
    drop->moveTo(cx, cy - 2 * u);
    drop->cubicTo(cx + 1.5 * u, cy - 0.2 * u, cx + 1.2 * u, cy + 1.8 * u, cx, cy + 1.8 * u);
    drop->cubicTo(cx - 1.2 * u, cy + 1.8 * u, cx - 1.5 * u, cy - 0.2 * u, cx, cy - 2 * u);
    drop->closePath();
    styleContour(*drop, gradientId, "#1E293B", 2.5, 1.0);
    group->add(move(drop));

    // 2. Левый лепесток-волна (две квадратичные кривые), пересекает каплю
    auto leftLeaf = make_unique<Path>();
    leftLeaf->moveTo(cx - 2.5 * u, cy);
    leftLeaf->quadTo(cx - 1.5 * u, cy - 2 * u, cx, cy - 0.5 * u);
    leftLeaf->quadTo(cx - 1.5 * u, cy + u, cx - 2.5 * u, cy);
    leftLeaf->closePath();
    styleContour(*leftLeaf, gradientId, "#334155", 1.5, 0.85);
    group->add(move(leftLeaf));

    // 3. Правый лепесток - зеркальный
    auto rightLeaf = make_unique<Path>();
    rightLeaf->moveTo(cx + 2.5 * u, cy);
    rightLeaf->quadTo(cx + 1.5 * u, cy - 2 * u, cx, cy - 0.5 * u);
    rightLeaf->quadTo(cx + 1.5 * u, cy + u, cx + 2.5 * u, cy);
    rightLeaf->closePath();
    styleContour(*rightLeaf, gradientId, "#334155", 1.5, 0.85);
    group->add(move(rightLeaf));

    // 4. Маленькая капля внутри большой (вложенный контур)
    auto smallDrop = make_unique<Path>();
    smallDrop->moveTo(cx, cy - u);
    smallDrop->cubicTo(cx + 0.75 * u, cy - 0.1 * u, cx + 0.6 * u, cy + 0.9 * u, cx, cy + 0.9 * u);
    smallDrop->cubicTo(cx - 0.6 * u, cy + 0.9 * u, cx - 0.75 * u, cy - 0.1 * u, cx, cy - u);
    smallDrop->closePath();
    styleContour(*smallDrop, gradientId, "#0F172A", 1.5, 0.7);
    group->add(move(smallDrop));

    // 5. Волна внизу (кубические кривые + прямые линии)
    auto wave = make_unique<Path>();
    wave->moveTo(cx - 3 * u, cy + 2.2 * u);
    wave->cubicTo(cx - 2 * u, cy + 1.2 * u, cx - u, cy + 3.2 * u, cx, cy + 2.2 * u);
    wave->cubicTo(cx + u, cy + 1.2 * u, cx + 2 * u, cy + 3.2 * u, cx + 3 * u, cy + 2.2 * u);
    wave->lineTo(cx + 3 * u, cy + 3 * u);
    wave->lineTo(cx - 3 * u, cy + 3 * u);
    wave->closePath();
    styleContour(*wave, gradientId, "#1E293B", 2, 0.9);
    group->add(move(wave));

    return group;
}
