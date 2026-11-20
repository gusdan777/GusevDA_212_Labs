#pragma once
#include <ostream>
#include <string>

#include "Image.hpp"

// Интерфейс экспорта
class IPNMExporter {
public:
    virtual ~IPNMExporter() = default;
    virtual void write(const Image& img, std::ostream& out) const = 0;

protected:
    // выводит число так, чтобы строка не была длиннее 70 символов
    static void put_value(std::ostream& out, int value, int& line_len);
};

// PPM P3 - цветное изображение
class P3Exporter : public IPNMExporter {
public:
    void write(const Image& img, std::ostream& out) const override;
};

// PGM P2 - полутоновое изображение
class P2Exporter : public IPNMExporter {
public:
    void write(const Image& img, std::ostream& out) const override;
};

// запись в файл через временный файл (runtime_error, если файл не открылся
// или запись не удалась; оборванный файл не остаётся)
void save_image(const Image& img, const IPNMExporter& exporter,
                const std::string& filename);
