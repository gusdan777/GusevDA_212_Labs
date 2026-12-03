#include "WavFile.hpp"

#include <cmath>
#include <cstring>
#include <fstream>
#include <iostream>

const double PI = 3.14159265358979323846;

int16_t clamp_sample(double value) {
    if (value > 32767.0) {
        return 32767;
    }
    if (value < -32768.0) {
        return -32768;
    }
    return static_cast<int16_t>(std::lround(value));
}

bool read_wav(const std::string& path, std::vector<int16_t>& data, uint32_t& rate) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для чтения: " << path << std::endl;
        return false;
    }

    WavHeader header;
    file.read(reinterpret_cast<char*>(&header), sizeof(WavHeader));
    if (file.gcount() != static_cast<std::streamsize>(sizeof(WavHeader))) {
        std::cerr << "Файл слишком короткий, заголовок WAV неполный!" << std::endl;
        return false;
    }

    // Проверяем метки и параметры формата
    if (std::memcmp(header.chunkId, "RIFF", 4) != 0 ||
        std::memcmp(header.format, "WAVE", 4) != 0 ||
        std::memcmp(header.subchunk1Id, "fmt ", 4) != 0 ||
        std::memcmp(header.subchunk2Id, "data", 4) != 0) {
        std::cerr << "Это не WAV-файл с 44-байтным заголовком!" << std::endl;
        return false;
    }
    if (header.subchunk1Size != 16 || header.audioFormat != 1 ||
        header.numChannels != 1 || header.bitsPerSample != 16) {
        std::cerr << "Поддерживается только 16-битный моно PCM WAV-файл!" << std::endl;
        return false;
    }
    if (header.sampleRate == 0) {
        std::cerr << "Частота дискретизации в файле равна нулю!" << std::endl;
        return false;
    }

    // Узнаём реальный размер файла, чтобы не читать больше, чем есть
    file.seekg(0, std::ios::end);
    std::streamoff fileSize = file.tellg();
    if (fileSize < static_cast<std::streamoff>(sizeof(WavHeader)) + header.subchunk2Size) {
        std::cerr << "Данные в файле обрезаны!" << std::endl;
        return false;
    }
    file.seekg(sizeof(WavHeader), std::ios::beg);

    rate = header.sampleRate;
    size_t numSamples = header.subchunk2Size / sizeof(int16_t);
    data.resize(numSamples);
    if (numSamples > 0) {
        file.read(reinterpret_cast<char*>(data.data()), numSamples * sizeof(int16_t));
    }
    return static_cast<bool>(file);
}

bool write_wav(const std::string& path, const std::vector<int16_t>& data, uint32_t rate) {
    // chunkSize = 36 + размер данных, поэтому данных должно быть не больше этого предела
    if (rate == 0 || data.size() > (0xFFFFFFFFu - 36) / sizeof(int16_t)) {
        std::cerr << "Неверная частота или слишком большой размер данных!" << std::endl;
        return false;
    }

    std::ofstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для записи: " << path << std::endl;
        return false;
    }

    WavHeader header;
    std::memcpy(header.chunkId, "RIFF", 4);
    std::memcpy(header.format, "WAVE", 4);
    std::memcpy(header.subchunk1Id, "fmt ", 4);
    std::memcpy(header.subchunk2Id, "data", 4);
    header.subchunk1Size = 16;
    header.audioFormat = 1;
    header.numChannels = 1;
    header.sampleRate = rate;
    header.bitsPerSample = 16;
    header.byteRate = rate * header.numChannels * (header.bitsPerSample / 8);
    header.blockAlign = header.numChannels * (header.bitsPerSample / 8);
    header.subchunk2Size = static_cast<uint32_t>(data.size() * sizeof(int16_t));
    header.chunkSize = 36 + header.subchunk2Size;

    file.write(reinterpret_cast<const char*>(&header), sizeof(WavHeader));
    if (!data.empty()) {
        file.write(reinterpret_cast<const char*>(data.data()), header.subchunk2Size);
    }
    if (!file) {
        std::cerr << "Не удалось записать файл полностью!" << std::endl;
        return false;
    }
    return true;
}

std::vector<int16_t> make_sine(double freq, double seconds, double amp, uint32_t rate) {
    std::vector<int16_t> data;

    // Записано через "!(x > 0)", чтобы NaN тоже считался ошибкой
    if (!(freq > 0.0) || !(seconds > 0.0) || !std::isfinite(amp) || rate == 0) {
        std::cerr << "Частота и длительность должны быть положительными, амплитуда - числом!" << std::endl;
        return data;
    }
    if (freq >= rate / 2.0) {
        std::cerr << "Частота должна быть меньше половины частоты дискретизации (теорема Котельникова)!" << std::endl;
        return data;
    }
    if (seconds * rate > 100000000.0) {
        std::cerr << "Слишком длинный сигнал!" << std::endl;
        return data;
    }

    size_t numSamples = static_cast<size_t>(std::lround(seconds * rate));
    data.resize(numSamples);
    for (size_t i = 0; i < numSamples; i++) {
        double phase = 2.0 * PI * freq * static_cast<double>(i) / rate;
        data[i] = clamp_sample(32767.0 * amp * std::sin(phase));
    }
    return data;
}

void change_volume(std::vector<int16_t>& data, double k) {
    for (size_t i = 0; i < data.size(); i++) {
        data[i] = clamp_sample(data[i] * k);
    }
}

bool robot_quantize(std::vector<int16_t>& data, int step) {
    if (step <= 0) {
        std::cerr << "Шаг квантования должен быть положительным!" << std::endl;
        return false;
    }
    for (size_t i = 0; i < data.size(); i++) {
        // Округляем до ближайшего кратного step (long long, чтобы не было переполнения)
        long long q = std::llround(static_cast<double>(data[i]) / step) * step;
        data[i] = clamp_sample(static_cast<double>(q));
    }
    return true;
}
