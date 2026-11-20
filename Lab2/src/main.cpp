// Лабораторная работа: генератор SVG на C++17.
// Здесь только консольное меню и ввод/вывод. Логика заданий 1-3 лежит в
// shapes.cpp (Rect, Path), group.cpp (Group) и gradient_composition.cpp (вариант 1).
#include <cmath>
#include <iostream>
#include <memory>
#include <new>
#include <stdexcept>
#include <string>

#if defined(_WIN32) || defined(_WIN64)
    #define NOGDI          // иначе windows.h объявляет свои Polyline, Rectangle и т.д.
    #include <windows.h>
#endif

#include "document.h"
#include "gradient.h"
#include "group.h"
#include "shapes.h"
#include "gradient_composition.h"
#include "util.h"

using namespace std;

void printMenu() {
    cout << "\n=== Генератор векторной графики SVG (C++17) ===\n"
              << "1. Рисование трансформируемого прямоугольника (Rect)\n"
              << "2. Иерархическая группа вложенных объектов (Composite Pattern)\n"
              << "3. Генерация криволинейного контура Безье (Path)\n"
              << "4. Вариант 1 - Линейный многослойный градиент и кривые Безье\n"
              << "0. Выход из программы\n";
}

// ---------- Ввод и вывод (вся логика заданий лежит в shapes.cpp и group.cpp) ----------

// Запрашивает размеры холста (и, если нужно, viewBox) и передаёт их строителю
void readCanvas(SVGDocumentBuilder& builder, bool askViewBox) {
    double width = readNumber<double>("Ширина холста (px): ", 1, 10000);
    double height = readNumber<double>("Высота холста (px): ", 1, 10000);
    builder.setSize(width, height);

    if (askViewBox) {
        cout << "Параметры viewBox:\n";
        double minX = readNumber<double>("  min-x: ");
        double minY = readNumber<double>("  min-y: ");
        double vbW = readNumber<double>("  width: ", 0.001, 1e6);
        double vbH = readNumber<double>("  height: ", 0.001, 1e6);
        builder.setViewBox(minX, minY, vbW, vbH);
    }
}

// Собирает документ, проверяет, что он генерируется без ошибок,
// и только потом спрашивает имя файла и сохраняет.
void finishAndSave(SVGDocumentBuilder& builder) {
    SVGDocument doc = builder.build();

    // пробная генерация: ошибки render() ловим до запроса имени файла
    try {
        doc.render();
        cout << "[Успех]: изображение сгенерировано!\n";
    } catch (const logic_error& e) {   // invalid_argument тоже наследуется от logic_error
        cout << "[Ошибка]: генерация изображения не удалась: " << e.what() << "\n";
        return;
    }

    string filename = readFileName("Имя выходного файла: ");
    if (doc.save(filename)) {
        cout << "[Успех]: файл " << filename << " записан!\n";
    } else {
        cout << "[Ошибка]: не удалось записать файл " << filename << "\n";
    }
}

void drawTransformedRect() {
    cout << "\n--- Задание 1: трансформируемый прямоугольник ---\n";

    SVGDocumentBuilder builder;
    readCanvas(builder, true);

    double cx = readNumber<double>("Центр прямоугольника cx: ");
    double cy = readNumber<double>("Центр прямоугольника cy: ");
    double w = readNumber<double>("Ширина w: ", 0.001, 1e6);
    double h = readNumber<double>("Высота h: ", 0.001, 1e6);
    double rx = readNumber<double>("Радиус скругления rx: ", 0, 1e6);
    double ry = readNumber<double>("Радиус скругления ry: ", 0, 1e6);
    double angle = readNumber<double>("Угол поворота (градусы): ");
    double dx = readNumber<double>("Сдвиг dx: ");
    double dy = readNumber<double>("Сдвиг dy: ");
    // Transform::scale не принимает 0, поэтому переспрашиваем сразу здесь,
    // чтобы не терять весь остальной ввод
    double scale;
    while (true) {
        scale = readNumber<double>("Масштаб (не 0): ", -1000, 1000);
        if (fabs(scale) >= 1e-12) break;
        cout << "[Ошибка]: масштаб не может быть равен нулю.\n";
    }
    string fill = readColor("Цвет заливки (HEX): ");
    string stroke = readColor("Цвет контура (HEX): ");
    double strokeWidth = readNumber<double>("Толщина линии: ", 0, 1000);

    builder.addElement(createTransformedRect(cx, cy, w, h, rx, ry, angle, dx, dy, scale,
                                             fill, stroke, strokeWidth));
    finishAndSave(builder);
}

void drawNestedGroups() {
    cout << "\n--- Задание 2: вложенные группы (Composite) ---\n";

    SVGDocumentBuilder builder;
    double width = readNumber<double>("Ширина холста (px): ", 1, 10000);
    double height = readNumber<double>("Высота холста (px): ", 1, 10000);
    builder.setSize(width, height);

    int n = readNumber<int>("Количество уровней вложенности N (>= 2): ", 2, 20);
    double scaleStep = readNumber<double>("Шаг масштабирования (0.1 ... 1): ", 0.1, 1);
    double shiftStep = readNumber<double>("Шаг сдвига каждого уровня: ", -1000, 1000);
    double dx = readNumber<double>("Сдвиг главной группы dx (от центра холста): ");
    double dy = readNumber<double>("Сдвиг главной группы dy (от центра холста): ");
    double angle = readNumber<double>("Поворот главной группы (градусы): ");

    builder.addElement(createNestedGroups(n, width, height, scaleStep, shiftStep, dx, dy, angle));
    finishAndSave(builder);
}

void drawBezierPath() {
    cout << "\n--- Задание 3: контур Безье (Path) ---\n";

    SVGDocumentBuilder builder;
    readCanvas(builder, false);

    cout << "Начальная точка пути:\n";
    double x0 = readNumber<double>("  x0: ");
    double y0 = readNumber<double>("  y0: ");
    cout << "Кубическая кривая Безье (две управляющие и конечная точка):\n";
    double x1 = readNumber<double>("  x1: ");
    double y1 = readNumber<double>("  y1: ");
    double x2 = readNumber<double>("  x2: ");
    double y2 = readNumber<double>("  y2: ");
    double x3 = readNumber<double>("  x3: ");
    double y3 = readNumber<double>("  y3: ");
    bool closed = readNumber<int>("Замкнуть контур? (1 - да, 0 - нет): ", 0, 1) == 1;

    string fill = readColor("Цвет заливки (HEX): ");
    string stroke = readColor("Цвет контура (HEX): ");
    double strokeWidth = readNumber<double>("Толщина линии: ", 0, 1000);

    // Стиль линии: переспрашиваем, пока не введут допустимое значение.
    // Для dasharray пустая строка допустима - это сплошная линия.
    string dash;
    while (true) {
        dash = readOptionalLine("stroke-dasharray (например 5 3, Enter - сплошная линия): ");
        if (dash.empty() || Path::isValidDashArray(dash)) break;
        cout << "[Ошибка]: допустимы только числа через пробел (минимум одно число).\n";
    }

    string cap;
    do {
        cap = readLine("stroke-linecap (butt/round/square): ");
        if (!Path::isValidLineCap(cap)) cout << "[Ошибка]: butt, round или square.\n";
    } while (!Path::isValidLineCap(cap));

    string join;
    do {
        join = readLine("stroke-linejoin (miter/round/bevel): ");
        if (!Path::isValidLineJoin(join)) cout << "[Ошибка]: miter, round или bevel.\n";
    } while (!Path::isValidLineJoin(join));

    builder.addElement(createBezierPath(x0, y0, x1, y1, x2, y2, x3, y3, closed,
                                        fill, stroke, strokeWidth, dash, cap, join));
    finishAndSave(builder);
}

void drawGradientComposition() {
    cout << "\n--- Вариант 1: линейный многослойный градиент ---\n";

    SVGDocumentBuilder builder;
    double width = readNumber<double>("Ширина холста (px): ", 1, 10000);
    double height = readNumber<double>("Высота холста (px): ", 1, 10000);
    builder.setSize(width, height);

    // id градиента: переспрашиваем, пока не введут допустимый
    string id;
    while (true) {
        id = readLine("Введите ID градиента: ");
        if (isValidId(id)) break;
        cout << "[Ошибка]: id начинается с буквы или _, дальше буквы, цифры, _ - .\n";
    }

    // Направление градиента -> координаты (x1, y1, x2, y2) в процентах
    double x1 = 0, y1 = 0, x2 = 100, y2 = 100;
    while (true) {
        string dir = readLine("Угол наклона градиента (horizontal / vertical / diagonal): ");
        if (dir == "horizontal") { x2 = 100; y2 = 0; break; }
        if (dir == "vertical")   { x2 = 0;   y2 = 100; break; }
        if (dir == "diagonal")   { x2 = 100; y2 = 100; break; }
        cout << "[Ошибка]: введите horizontal, vertical или diagonal.\n";
    }

    int stopCount = readNumber<int>("Количество остановок цвета (min 3): ", 3, 10);
    auto gradient = make_unique<LinearGradient>(id, x1, y1, x2, y2);
    for (int i = 1; i <= stopCount; i++) {
        bool added = false;
        while (!added) {
            cout << "  Stop " << i << ":\n";
            double offset = readNumber<double>("    Положение (0.0 - 1.0): ", 0, 1);
            string color = readColor("    Цвет (HEX): ");
            double opacity = readNumber<double>("    Прозрачность (0.0 - 1.0): ", 0, 1);
            try {
                gradient->addStop(offset, color, opacity);
                added = true;
            } catch (const invalid_argument& e) {
                // например, offset меньше предыдущего - просим ввести заново
                cout << "[Ошибка]: " << e.what() << "\n";
            }
        }
    }

    // Матрица преобразования: проверяем определитель, чтобы она не была вырожденной
    double a, b, c, d, e, f;
    while (true) {
        cout << "Введите параметры аффинной матрицы:\n";
        a = readNumber<double>("  a: ");
        b = readNumber<double>("  b: ");
        c = readNumber<double>("  c: ");
        d = readNumber<double>("  d: ");
        e = readNumber<double>("  e: ");
        f = readNumber<double>("  f: ");
        if (fabs(a * d - b * c) >= 1e-12) break;
        cout << "[Ошибка]: матрица вырожденная (a*d - b*c = 0), введите заново.\n";
    }

    builder.addGradient(move(gradient));
    builder.addElement(createGradientComposition(width, height, id, a, b, c, d, e, f));
    finishAndSave(builder);
}

int main() {
    #if defined(_WIN32) || defined(_WIN64)
        SetConsoleCP(CP_UTF8);        // ввод в UTF-8
        SetConsoleOutputCP(CP_UTF8);  // вывод в UTF-8
    #endif
    bool running = true;

    while (running) {
        printMenu();
        try {
            int choice = readNumber<int>("Выберите пункт меню: ", 0, 4);

            switch (choice) {
                case 1: drawTransformedRect(); break;
                case 2: drawNestedGroups(); break;
                case 3: drawBezierPath(); break;
                case 4: drawGradientComposition(); break;
                case 0:
                    cout << "Выход из программы. Завершение работы.\n";
                    running = false;   // break выходит только из switch, поэтому флаг
                    break;
            }
        } catch (const EndOfInput&) {
            // конец ввода (Ctrl+D / Ctrl+Z)
            cout << "\nВвод завершён. Выход из программы.\n";
            running = false;
        } catch (const invalid_argument& e) {
            // ошибка в данных - сообщаем и возвращаемся в меню
            cout << "[Ошибка]: " << e.what() << "\n";
        } catch (const logic_error& e) {
            cout << "[Ошибка]: " << e.what() << "\n";
        } catch (const bad_alloc&) {
            cout << "[Ошибка памяти]: не хватило памяти, уменьшите размер холста\n";
        } catch (const exception& e) {
            cout << "[Неизвестная ошибка]: " << e.what() << "\n";
        }
    }
    return 0;
}
