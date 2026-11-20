#pragma once
// Вспомогательные функции: форматирование чисел, проверка цветов, безопасный ввод.
#include <cmath>
#include <iostream>
#include <string>
#include <type_traits>

using namespace std;

// бросается, когда ввод закончился (Ctrl+D / Ctrl+Z)
struct EndOfInput {};


// ---------- Форматирование ----------
string num(double v);           // число -> строка без лишних нулей (2.5, а не 2.500000)
string makeIndent(size_t level);    // отступ: 2 пробела на уровень

// ---------- Проверки ----------
bool isValidColor(const string& s);  // #RGB, #RRGGBB, имя, rgb(r,g,b)
bool isValidPaint(const string& s);  // цвет или url(#id)
bool isValidId(const string& s);     // буквы, цифры, _ - .
void requireFinite(double v, const string& name); // кидает invalid_argument для nan/inf

// ---------- Безопасный ввод с консоли ----------
// Вспомогательные функции (определены в util.cpp), нужны шаблону readNumber
bool restOfLineIsEmpty();   // true, если после числа в строке только пробелы
void clearBadInput();       // сбрасывает ошибку cin и выбрасывает остаток строки
void throwIfEof();          // бросает EndOfInput, если ввод закончился

// Один шаблон на int и double. Вызов: readNumber<int>("...", 0, 4)
// или readNumber<double>("...", 0.001, 1e6). Тип T указываем явно.
template <typename T>
T readNumber(const string& prompt,
             T minV = static_cast<T>(-1000000000),
             T maxV = static_cast<T>(1000000000)) {
    static_assert(is_integral_v<T> || is_floating_point_v<T>,
                  "readNumber работает только с числовыми типами");

    // для целых и дробных чуть разные тексты ошибок
    const string typeName = is_integral_v<T> ? "целое число" : "число";

    while (true) {
        cout << prompt;
        T value;
        if (!(cin >> value)) {
            throwIfEof();
            cout << "[Ошибка]: нужно ввести " << typeName << ".\n";
            clearBadInput();
            continue;
        }
        if (!restOfLineIsEmpty()) {
            cout << "[Ошибка]: нужно ввести " << typeName << " без лишних символов.\n";
            continue;
        }
        if (!isfinite(value) || value < minV || value > maxV) {
            cout << "[Ошибка]: значение должно быть от " << num(static_cast<double>(minV))
                 << " до " << num(static_cast<double>(maxV)) << ".\n";
            continue;
        }
        return value;
    }
}

string readLine(const string& prompt);          // пустую строку не принимает
string readOptionalLine(const string& prompt);  // пустая строка разрешена
string readColor(const string& prompt, bool allowUrl = false);
string readFileName(const string& prompt);
