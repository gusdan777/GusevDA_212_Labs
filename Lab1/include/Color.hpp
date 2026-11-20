#pragma once
#include <cstdint>

// Цвет: каналы хранятся как float от 0.0 до 1.0
struct Color {
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    float a = 1.0f;

    Color() = default;
    Color(float red, float green, float blue, float alpha = 1.0f);

    // создание цвета из байтов 0..255
    static Color from_bytes(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255);

    // перевод float (0..1) в байт (0..255) с ограничением диапазона
    static uint8_t to_byte(float v);

    uint8_t to_grayscale() const;                       // Y = 0.299R + 0.587G + 0.114B
    Color lerp(const Color& target, float t) const;     // линейная интерполяция
    Color blend(const Color& src) const;                // src рисуется поверх this

    // операторы считают только RGB, альфа берётся у левого операнда.
    // Результат не обрезается до 0..1: промежуточные значения (разность,
    // сумма для свёртки) могут выходить за диапазон, обрезка делается
    // один раз при переводе в байт (to_byte)
    Color operator+(const Color& other) const;
    Color operator-(const Color& other) const;
    Color operator*(float k) const;
};

// Евклидово расстояние между цветами в шкале 0..255
double color_distance(const Color& c1, const Color& c2);
