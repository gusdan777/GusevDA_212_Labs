#include <iostream>
#include <memory>
#include <new>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#if defined(_WIN32) || defined(_WIN64)
    #define NOGDI
    #include <windows.h>
#endif

#include "Canvas.hpp"
#include "Exporter.hpp"
#include "FloodFill.hpp"
#include "RadialCircle.hpp"
#include "Shapes.hpp"

using namespace std;

// бросается, когда ввод закончился (Ctrl+D / Ctrl+Z)
struct EndOfInput {};

// ---------------- ввод данных ----------------

string read_line(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        throw EndOfInput();
    }
    return line;
}

// строку в число типа T (int, double ...)
template <typename T>
T parse_number(const string& s) {
    istringstream iss(s);
    T value{};
    // ошибка, если не число, или после числа остались лишние символы
    if (!(iss >> value) || !iss.eof()) {
        throw invalid_argument("Ожидалось число, а введено: \"" + s + "\"");
    }
    return value;
}

// читает строку и делит её на слова, проверяет что слов ровно count
vector<string> read_words(const string& prompt, int count) {
    string line = read_line(prompt);
    istringstream iss(line);
    vector<string> words;
    string w;
    while (iss >> w) {
        words.push_back(w);
    }
    int n = static_cast<int>(words.size());
    if (n != count) {
        throw invalid_argument("Нужно ввести значений: " + to_string(count));
    }
    return words;
}

// прочитать одно число типа T
template <typename T>
T read_number(const string& prompt) {
    return parse_number<T>(read_words(prompt, 1)[0]);
}

Color read_color(const string& prompt) {
    vector<string> w = read_words(prompt, 3);
    int v[3];
    for (size_t i = 0; i < 3; i++) {
        v[i] = parse_number<int>(w[i]);
        if (v[i] < 0 || v[i] > 255) {
            throw invalid_argument("Компонента цвета должна быть от 0 до 255");
        }
    }
    return Color::from_bytes(static_cast<uint8_t>(v[0]), static_cast<uint8_t>(v[1]), static_cast<uint8_t>(v[2]));
}

Point read_point(const string& prompt) {
    vector<string> w = read_words(prompt, 2);
    Point p;
    p.x = parse_number<int>(w[0]);
    p.y = parse_number<int>(w[1]);
    return p;
}

// флаг: 1 - да, 0 - нет
bool read_flag(const string& prompt) {
    int v = read_number<int>(prompt);
    if (v != 0 && v != 1) {
        throw invalid_argument("Нужно ввести 1 или 0");
    }
    return v == 1;
}

// холст 5000x5000 - это 25 млн пикселей по 16 байт, около 400 МБ памяти
// (и сотни мегабайт текста в P3); если памяти не хватит, будет bad_alloc
const int MAX_CANVAS_SIZE = 5000;

// создаёт холст, запрашивая размеры
Canvas read_canvas() {
    int w = read_number<int>("Ширина холста: ");
    int h = read_number<int>("Высота холста: ");
    if (w <= 0 || h <= 0) {
        throw invalid_argument("Размеры холста должны быть положительными");
    }
    if (w > MAX_CANVAS_SIZE || h > MAX_CANVAS_SIZE) {
        throw invalid_argument("Размеры холста не должны превышать " + to_string(MAX_CANVAS_SIZE));
    }
    Color bg = read_color("Цвет фона RGB (0..255 0..255 0..255): ");
    return Canvas(w, h, bg);
}

// спрашивает формат и имя файла, сохраняет изображение
void ask_and_save(const Canvas& canvas) {
    int format = read_number<int>("Формат файла (1 - PPM P3, 2 - PGM P2): ");
    unique_ptr<IPNMExporter> exporter;

    switch (format) {
        case 1:
            exporter = make_unique<P3Exporter>();
            break;
        case 2:
            exporter = make_unique<P2Exporter>();
            break;
        default:
            throw invalid_argument("Неизвестный формат файла");
    }

    string filename = read_line("Имя файла для сохранения: ");
    if (filename.empty()) {
        throw invalid_argument("Имя файла не может быть пустым");
    }

    save_image(canvas.get_image(), *exporter, filename);
    cout << "[Информация]: Данные успешно записаны в файл " << filename
         << " (размер: " << canvas.get_width() << "x" << canvas.get_height() << ")." << endl;
}

// ---------------- пункты меню ----------------

// 1. Прямоугольник и вложенные квадраты
void menu_rectangles() {
    cout << "--- Прямоугольник и вложенные квадраты ---" << endl;
    Canvas canvas = read_canvas();

    int kind = read_number<int>("Что рисуем (1 - прямоугольник, 2 - вложенные квадраты): ");

    vector<unique_ptr<IShape>> shapes;

    switch (kind) {
        case 1: {
            Point c = read_point("Центр (cx cy): ");
            int w = read_number<int>("Ширина W: ");
            int h = read_number<int>("Высота H: ");
            Color outline = read_color("Цвет контура RGB: ");
            int thickness = read_number<int>("Толщина линии: ");
            int filled = read_number<int>("Заливка (1 - да, 0 - нет): ");
            Color fill = outline;
            if (filled == 1) {
                fill = read_color("Цвет заливки RGB: ");
            }
            shapes.push_back(make_unique<Rectangle>(c.x, c.y, w, h, outline, fill, thickness, filled == 1));
            break;
        }
        case 2: {
            Point c = read_point("Центр (cx cy): ");
            int s = read_number<int>("Начальная сторона S: ");
            int n = read_number<int>("Количество квадратов N: ");
            int d = read_number<int>("Шаг уменьшения d: ");
            Color c_start = read_color("Начальный цвет RGB: ");
            Color c_end = read_color("Конечный цвет RGB: ");
            shapes.push_back(make_unique<NestedSquares>(c.x, c.y, s, n, d, c_start, c_end));
            break;
        }
        default:
            throw invalid_argument("Нужно выбрать 1 или 2");
    }

    for (const auto& sh : shapes) {
        sh->draw(canvas);
    }
    cout << "[Успех]: Объекты скомпонованы. Фигура отрисована." << endl;

    ask_and_save(canvas);
}

// 2. Отрезок
void menu_line() {
    cout << "--- Отрезок линии (Алгоритм Ву / Брезенхем) ---" << endl;
    Canvas canvas = read_canvas();

    Point a = read_point("Координаты точки A (x0 y0): ");
    Point b = read_point("Координаты точки B (x1 y1): ");
    int algo = read_number<int>("Выберите алгоритм (1 - Ву [Anti-Aliased], 2 - Брезенхем [Толщина]): ");

    LineAlgorithm algorithm = LineAlgorithm::Wu;
    int thickness = 1;

    switch (algo) {
        case 1:
            algorithm = LineAlgorithm::Wu;
            canvas.set_antialiasing(read_flag("Сглаживание (1 - да, 0 - нет): "));
            break;
        case 2:
            algorithm = LineAlgorithm::Thick;
            thickness = read_number<int>("Толщина линии: ");
            break;
        default:
            throw invalid_argument("Нужно выбрать 1 или 2");
    }
    Color color = read_color("Цвет линии RGB (0..255 0..255 0..255): ");

    LineSegment line(a.x, a.y, b.x, b.y, color, algorithm, thickness);
    line.draw(canvas);
    cout << "[Успех]: Отрезок отрисован." << endl;

    ask_and_save(canvas);
}

// рисует контур многоугольника, который будем закрашивать
void draw_polygon_for_fill(Canvas& canvas) {
    int n = read_number<int>("Количество вершин многоугольника (>= 3): ");
    if (n < 3 || n > 1000) {
        throw invalid_argument("Количество вершин должно быть от 3 до 1000");
    }
    cout << "Введите координаты вершин последовательно 1→2, 2→3,...\n";
    vector<Point> points;
    for (int i = 0; i < n; i++) {
        points.push_back(read_point("Вершина " + to_string(i + 1) + " (x y): "));
    }
    Color outline = read_color("Цвет контура RGB: ");
    int thickness = read_number<int>("Толщина контура: ");

    // filled = false, поэтому рисуется только контур
    Polygon polygon(points, outline, outline, thickness, false);
    polygon.draw(canvas);
}

// 3. Заливка области
void menu_flood_fill() {
    cout << "--- Алгоритм заливки области (Flood Fill) ---" << endl;
    Canvas canvas = read_canvas();

    // сначала рисуем контур многоугольника, потом заливаем внутри него
    draw_polygon_for_fill(canvas);

    Point seed = read_point("Затравочная точка (x y): ");
    Color fill = read_color("Цвет заливки RGB: ");
    double eps = read_number<double>("Допуск по цвету (0 - точное совпадение): ");

    int count = FloodFill::fill(canvas, seed.x, seed.y, fill, eps);
    cout << "[Успех]: Закрашено пикселей: " << count << endl;

    ask_and_save(canvas);
}

// 4. Вариант 3: круг с радиальным градиентом, суперсэмплингом и размытием Гаусса
void menu_radial_circle() {
    cout << "--- Круг: Smoothstep, суперсэмплинг, размытие Гаусса ---" << endl;
    Canvas canvas = read_canvas();

    Point c = read_point("Центр круга (cx cy): ");
    int radius = read_number<int>("Радиус R: ");
    Color center_color = read_color("Цвет в центре RGB: ");
    Color edge_color = read_color("Цвет на краю RGB: ");
    int samples = read_number<int>("Суперсэмплинг (подпикселей по стороне, 1..8): ");
    int blur = read_number<int>("Ширина размытия у границы в пикселях (0 - без размытия): ");
    canvas.set_antialiasing(read_flag("Сглаживание края (1 - да, 0 - нет): "));

    RadialCircle circle(c.x, c.y, radius, center_color, edge_color, samples, blur);
    circle.draw(canvas);
    cout << "[Успех]: Круг отрисован." << endl;

    ask_and_save(canvas);
}

void print_menu() {
    cout << "\n=== Графический генератор Netpbm (C++17 Engine) ===" << endl;
    cout << "1. Отрисовка прямоугольника и вложенных квадратов" << endl;
    cout << "2. Отрезок: алгоритм Ву (Anti-Aliased) / Толстый Брезенхем" << endl;
    cout << "3. Алгоритм заливки области (Flood Fill)" << endl;
    cout << "4. Вариант 3: Круг со Smoothstep и размытием Гаусса" << endl;
    cout << "0. Выход из программы" << endl;
}

int main() {
    #if defined(_WIN32) || defined(_WIN64)
        SetConsoleCP(CP_UTF8);        // ввод в UTF-8
        SetConsoleOutputCP(CP_UTF8);  // вывод в UTF-8
    #endif
    bool running = true;

    while (running) {
        print_menu();
        try {
            int choice = read_number<int>("Выберите пункт меню: ");

            switch (choice) {
                case 0:
                    cout << "Выход из системы... Завершение работы." << endl;
                    running = false;   // break выходит только из switch, поэтому флаг
                    break;
                case 1:
                    menu_rectangles();
                    break;
                case 2:
                    menu_line();
                    break;
                case 3:
                    menu_flood_fill();
                    break;
                case 4:
                    menu_radial_circle();
                    break;
                default:
                    throw invalid_argument("Нет такого пункта меню");
            }
        } catch (const EndOfInput&) {
            cout << "\nВвод завершён. Выход из программы." << endl;
            running = false;
        } catch (const invalid_argument& e) {
            cout << "[Ошибка ввода]: " << e.what() << endl;
        } catch (const out_of_range& e) {
            cout << "[Ошибка диапазона]: " << e.what() << endl;
        } catch (const runtime_error& e) {
            cout << "[Ошибка выполнения]: " << e.what() << endl;
        } catch (const bad_alloc&) {
            cout << "[Ошибка памяти]: не хватило памяти, уменьшите размер холста" << endl;
        } catch (const exception& e) {
            cout << "[Неизвестная ошибка]: " << e.what() << endl;
        }
    }
    return 0;
}
