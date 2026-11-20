#include "Image.hpp"

#include <algorithm>
#include <stdexcept>

Image::Image(int width, int height, const Color& bg) {
    resize(width, height, bg);
}

int Image::get_width() const {
    return width;
}

int Image::get_height() const {
    return height;
}

bool Image::inside(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

Color& Image::at(int x, int y) {
    if (!inside(x, y)) {
        throw std::out_of_range("Координаты пикселя вне изображения");
    }
    size_t index = static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x);
    return pixels[index];
}

const Color& Image::at(int x, int y) const {
    if (!inside(x, y)) {
        throw std::out_of_range("Координаты пикселя вне изображения");
    }
    size_t index = static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x);
    return pixels[index];
}

void Image::clear(const Color& c) {
    std::fill(pixels.begin(), pixels.end(), c);
}

// сначала создаём новый вектор, и только потом меняем объект,
// поэтому при ошибке (например, нехватке памяти) старые данные не портятся
void Image::resize(int new_width, int new_height, const Color& bg) {
    if (new_width <= 0 || new_height <= 0) {
        throw std::invalid_argument("Размеры изображения должны быть положительными");
    }
    if (new_width > 10000 || new_height > 10000) {
        throw std::invalid_argument("Размеры изображения слишком большие");
    }
    std::vector<Color> tmp(static_cast<size_t>(new_width) * static_cast<size_t>(new_height), bg);

    // переносим общую часть старого изображения
    // (width и height здесь - это ещё старые размеры)
    int copy_w = std::min(width, new_width);
    int copy_h = std::min(height, new_height);
    for (int y = 0; y < copy_h; y++) {
        for (int x = 0; x < copy_w; x++) {
            size_t old_index = static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x);
            size_t new_index = static_cast<size_t>(y) * static_cast<size_t>(new_width) + static_cast<size_t>(x);
            tmp[new_index] = pixels[old_index];
        }
    }

    pixels.swap(tmp);
    width = new_width;
    height = new_height;
}

const Color* Image::data() const {
    return pixels.data();
}

Color* Image::data() {
    return pixels.data();
}
