#include "util.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <vector>

using namespace std;


// ---------- Форматирование ----------

string num(double v) {
    if (fabs(v) < 1e-9) return "0";   // чтобы не получилось "-0"
    ostringstream oss;
    oss << fixed << setprecision(4) << v;
    string s = oss.str();
    // убираем нули в конце: 2.5000 -> 2.5, 3.0000 -> 3
    while (s.back() == '0') s.pop_back();
    if (s.back() == '.') s.pop_back();
    return s;
}

string makeIndent(size_t level) {
    return string(level * 2, ' ');
}

// ---------- Проверки ----------

static bool isHexColor(const string& s) {
    if (s.size() != 4 && s.size() != 7) return false;
    if (s[0] != '#') return false;
    for (size_t i = 1; i < s.size(); i++) {
        if (!isxdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    return true;
}

static bool isRgbFunction(const string& s) {
    // ожидаем вид rgb(r,g,b), где каждое число от 0 до 255
    if (s.size() < 10) return false;
    if (s.compare(0, 4, "rgb(") != 0 || s.back() != ')') return false;

    istringstream ss(s.substr(4, s.size() - 5));
    for (int i = 0; i < 3; i++) {
        int v;
        if (!(ss >> v)) return false;
        if (v < 0 || v > 255) return false;
        if (i < 2) {
            char comma;
            if (!(ss >> comma) || comma != ',') return false;
        }
    }
    ss >> ws;
    return ss.eof();   // после третьего числа ничего лишнего
}

bool isValidColor(const string& s) {
    static const vector<string> names = {
        "none", "transparent", "currentColor",
        "black", "white", "red", "green", "blue", "yellow", "orange",
        "purple", "gray", "grey", "cyan", "magenta", "pink", "brown"
    };
    if (find(names.begin(), names.end(), s) != names.end()) return true;
    return isHexColor(s) || isRgbFunction(s);
}

bool isValidId(const string& s) {
    if (s.empty()) return false;
    if (!(isalpha(static_cast<unsigned char>(s[0])) || s[0] == '_')) return false;
    for (char c : s) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (!(isalnum(uc) || c == '_' || c == '-' || c == '.')) return false;
    }
    return true;
}

bool isValidPaint(const string& s) {
    if (isValidColor(s)) return true;
    // url(#id)
    if (s.size() > 6 && s.compare(0, 5, "url(#") == 0 && s.back() == ')') {
        return isValidId(s.substr(5, s.size() - 6));
    }
    return false;
}

void requireFinite(double v, const string& name) {
    if (!isfinite(v)) {
        throw invalid_argument(name + " должно быть конечным числом");
    }
}

// ---------- Ввод ----------

// Считывает остаток строки после cin >> x. Возвращает true, если там только пробелы.
// (не static, потому что используется в шаблоне readNumber из util.h)
bool restOfLineIsEmpty() {
    string rest;
    getline(cin, rest);
    for (char c : rest) {
        if (!isspace(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

void clearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void throwIfEof() {
    if (cin.eof()) throw EndOfInput();
}

string readOptionalLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        throw EndOfInput();
    }
    // обрезаем пробелы по краям; если остались одни пробелы, вернётся ""
    size_t first = line.find_first_not_of(" \t\r");
    if (first == string::npos) return "";
    size_t last = line.find_last_not_of(" \t\r");
    return line.substr(first, last - first + 1);
}

string readLine(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            throw EndOfInput();
        }
        // обрезаем пробелы по краям
        size_t first = line.find_first_not_of(" \t\r");
        if (first == string::npos) {
            cout << "[Ошибка]: строка не должна быть пустой.\n";
            continue;
        }
        size_t last = line.find_last_not_of(" \t\r");
        return line.substr(first, last - first + 1);
    }
}

string readColor(const string& prompt, bool allowUrl) {
    while (true) {
        string s = readLine(prompt);
        if (isValidColor(s) || (allowUrl && isValidPaint(s))) return s;
        cout << "[Ошибка]: цвет вводится в формате HEX: #RGB или #RRGGBB (например, #3B82F6)";
        if (allowUrl) cout << " или url(#id)";
        cout << ".\n";
    }
}

string readFileName(const string& prompt) {
    while (true) {
        string name = readLine(prompt);
        if (name.find_first_of("\\/:*?\"<>|") != string::npos) {
            cout << "[Ошибка]: в имени файла есть недопустимые символы.\n";
            continue;
        }
        if (name.size() < 4 || name.compare(name.size() - 4, 4, ".svg") != 0) {
            name += ".svg";
        }
        return name;
    }
}
