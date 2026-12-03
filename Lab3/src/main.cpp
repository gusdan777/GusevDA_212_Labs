#include <cctype>
#include <iostream>
#include <limits>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
    #include <windows.h>
#endif

#include "WavFile.hpp"

using namespace std;

// Исключение «ввод закончился» (Ctrl+D / Ctrl+Z)
struct EndOfInput {};

// ---------- Ввод ----------

// Читает число типа T из диапазона [minValue, maxValue].
// При ошибке ввода или выходе за диапазон спрашивает заново.
template <typename T>
T readNumber(const string& prompt,
             T minValue = numeric_limits<T>::lowest(),
             T maxValue = numeric_limits<T>::max()) {
    while (true) {
        cout << prompt;
        T x;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (x >= minValue && x <= maxValue) {
                return x;
            }
            cout << "[Ошибка]: значение должно быть от " << minValue
                 << " до " << maxValue << ".\n";
            continue;
        }
        if (cin.eof()) {
            throw EndOfInput();
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[Ошибка]: некорректный ввод, попробуйте ещё раз.\n";
    }
}

// Спрашивает имя файла для сохранения.
// Пустая строка (просто Enter) - берётся имя по умолчанию.
// Если пользователь не написал расширение, добавляем ".wav".
string readFileName(const string& defaultName) {
    while (true) {
        cout << "Имя файла для сохранения (Enter - " << defaultName << "): ";
        string name;
        if (!getline(cin, name)) {
            throw EndOfInput();
        }

        // убираем пробелы по краям
        size_t first = name.find_first_not_of(" \t\r");
        if (first == string::npos) {
            return defaultName;   // ввели пустую строку
        }
        size_t last = name.find_last_not_of(" \t\r");
        name = name.substr(first, last - first + 1);

        // символы, которые нельзя использовать в имени файла
        if (name.find_first_of("\\/:*?\"<>|") != string::npos) {
            cout << "[Ошибка]: в имени нельзя использовать символы \\ / : * ? \" < > |\n";
            continue;
        }

        // проверяем, заканчивается ли имя на ".wav" (регистр не важен)
        const string ending = ".wav";
        bool hasWav = name.size() >= ending.size();
        if (hasWav) {
            size_t start = name.size() - ending.size();
            for (size_t i = 0; i < ending.size(); i++) {
                if (tolower(static_cast<unsigned char>(name[start + i])) != ending[i]) {
                    hasWav = false;
                }
            }
        }
        if (!hasWav) {
            name += ending;
        }
        return name;
    }
}

// ---------- Меню ----------

void printMenu() {
    cout << "\n=== WAV-аудио (C++17) ===\n"
         << "1. Создать синусоиду (input.wav)\n"
         << "2. Изменить громкость (input.wav -> output.wav)\n"
         << "3. Квантование «Робот» (input.wav -> output.wav)\n"
         << "0. Выход из программы\n";
}

// ---------- Задания ----------

void taskSine() {
    cout << "\n--- Задание 1: синусоида ---\n";

    double freq = readNumber<double>("Частота (Гц): ", 0.001, 1000000);
    double seconds = readNumber<double>("Длительность (с): ", 0.001, 3600);
    double amp = readNumber<double>("Амплитуда: ", 0, 10);

    vector<int16_t> data = make_sine(freq, seconds, amp, 44100);
    if (data.empty()) {
        cout << "[Ошибка]: синусоида не создана.\n";
        return;
    }
    cout << "[Успех]: синусоида сгенерирована (" << data.size() << " семплов).\n";

    string filename = readFileName("input.wav");
    if (write_wav(filename, data, 44100)) {
        cout << "[Успех]: файл " << filename << " записан!\n";
    } else {
        cout << "[Ошибка]: не удалось записать файл " << filename << "\n";
    }
}

void taskVolume() {
    cout << "\n--- Задание 2: изменение громкости ---\n";

    vector<int16_t> data;
    uint32_t rate = 0;
    if (!read_wav("input.wav", data, rate)) {
        cout << "[Ошибка]: не удалось прочитать файл input.wav\n";
        return;
    }
    cout << "[Успех]: input.wav прочитан (" << data.size() << " семплов, "
         << rate << " Гц).\n";

    double k = readNumber<double>("Множитель громкости: ", 0, 100);
    change_volume(data, k);

    string filename = readFileName("output.wav");
    if (write_wav(filename, data, rate)) {
        cout << "[Успех]: файл " << filename << " записан!\n";
    } else {
        cout << "[Ошибка]: не удалось записать файл " << filename << "\n";
    }
}

void taskRobot() {
    cout << "\n--- Вариант 3: «Робот» (квантование) ---\n";

    vector<int16_t> data;
    uint32_t rate = 0;
    if (!read_wav("input.wav", data, rate)) {
        cout << "[Ошибка]: не удалось прочитать файл input.wav\n";
        return;
    }
    cout << "[Успех]: input.wav прочитан (" << data.size() << " семплов, "
         << rate << " Гц).\n";

    int step = readNumber<int>("Шаг квантования (целое > 0): ", 1, 65536);
    if (!robot_quantize(data, step)) {
        cout << "[Ошибка]: квантование не выполнено.\n";
        return;
    }
    cout << "[Успех]: квантование выполнено!\n";

    string filename = readFileName("output.wav");
    if (write_wav(filename, data, rate)) {
        cout << "[Успех]: файл " << filename << " записан!\n";
    } else {
        cout << "[Ошибка]: не удалось записать файл " << filename << "\n";
    }
}

// ---------- main ----------

int main() {
    #ifdef _WIN32
        SetConsoleCP(CP_UTF8);        // ввод в UTF-8
        SetConsoleOutputCP(CP_UTF8);  // вывод в UTF-8
    #endif
    bool running = true;

    while (running) {
        printMenu();
        try {
            int choice = readNumber<int>("Выберите пункт меню: ", 0, 3);

            switch (choice) {
                case 1: taskSine(); break;
                case 2: taskVolume(); break;
                case 3: taskRobot(); break;
                case 0:
                    cout << "Выход из программы. Завершение работы.\n";
                    running = false;   // break выходит только из switch, поэтому флаг
                    break;
            }
        } catch (const EndOfInput&) {
            cout << "\nВвод завершён. Выход из программы.\n";
            running = false;
        } catch (const bad_alloc&) {
            cout << "[Ошибка памяти]: не хватило памяти, уменьшите длительность\n";
        } catch (const exception& e) {
            cout << "[Неизвестная ошибка]: " << e.what() << "\n";
        }
    }
    return 0;
}