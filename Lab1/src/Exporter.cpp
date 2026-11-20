#include "Exporter.hpp"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <system_error>

void IPNMExporter::put_value(std::ostream& out, int value, int& line_len) {
    std::string s = std::to_string(value);
    int len = static_cast<int>(s.size());   // size() возвращает size_t

    // если число не помещается в текущую строку - переходим на новую
    if (line_len > 0 && line_len + 1 + len > 70) {
        out << '\n';
        line_len = 0;
    }
    if (line_len > 0) {
        out << ' ';
        line_len++;
    }
    out << s;
    line_len += len;
}

void P3Exporter::write(const Image& img, std::ostream& out) const {
    out << "P3\n" << img.get_width() << " " << img.get_height() << "\n255\n";
    // пиксели в памяти лежат строка за строкой, как и в файле,
    // поэтому идём по ним подряд; индекс i < total по построению
    const Color* p = img.data();
    size_t total = static_cast<size_t>(img.get_width()) * static_cast<size_t>(img.get_height());
    int line_len = 0;
    for (size_t i = 0; i < total; i++) {
        put_value(out, Color::to_byte(p[i].r), line_len);
        put_value(out, Color::to_byte(p[i].g), line_len);
        put_value(out, Color::to_byte(p[i].b), line_len);
    }
    out << '\n';
}

void P2Exporter::write(const Image& img, std::ostream& out) const {
    out << "P2\n" << img.get_width() << " " << img.get_height() << "\n255\n";
    const Color* p = img.data();
    size_t total = static_cast<size_t>(img.get_width()) * static_cast<size_t>(img.get_height());
    int line_len = 0;
    for (size_t i = 0; i < total; i++) {
        put_value(out, p[i].to_grayscale(), line_len);
    }
    out << '\n';
}

void save_image(const Image& img, const IPNMExporter& exporter,
                const std::string& filename) {
    // сначала пишем во временный файл, чтобы при ошибке записи
    // не остался оборванный файл с нужным именем
    std::string tmp_name = filename + ".tmp";

    std::ofstream file(tmp_name);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл " + filename);
    }
    exporter.write(img, file);
    file.close();   // close сбрасывает буфер, ошибка записи проявится здесь
    if (!file) {
        std::remove(tmp_name.c_str());
        throw std::runtime_error("Ошибка записи в файл " + filename);
    }

    // rename из <filesystem> заменяет существующий файл (в том числе на Windows),
    // поэтому старый файл заранее удалять не нужно: если переименование
    // не удастся, прежний файл останется на месте
    std::error_code ec;
    std::filesystem::rename(tmp_name, filename, ec);
    if (ec) {
        std::remove(tmp_name.c_str());
        throw std::runtime_error("Не удалось сохранить файл " + filename);
    }
}
