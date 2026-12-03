#pragma once

#include <cstdint>
#include <string>
#include <vector>

// Заголовок WAV (44 байта). pack(1) отключает выравнивание полей.
#pragma pack(push, 1)
struct WavHeader {
    char     chunkId[4];      // "RIFF"
    uint32_t chunkSize;       // 36 + subchunk2Size
    char     format[4];       // "WAVE"
    char     subchunk1Id[4];  // "fmt "
    uint32_t subchunk1Size;   // 16 для PCM
    uint16_t audioFormat;     // 1 = PCM
    uint16_t numChannels;     // 1 = моно
    uint32_t sampleRate;      // 44100
    uint32_t byteRate;        // sampleRate * numChannels * bitsPerSample / 8
    uint16_t blockAlign;      // numChannels * bitsPerSample / 8
    uint16_t bitsPerSample;   // 16
    char     subchunk2Id[4];  // "data"
    uint32_t subchunk2Size;   // число семплов * 2
};
#pragma pack(pop)

// Ограничивает значение диапазоном int16_t и округляет его
int16_t clamp_sample(double value);

// Чтение и запись WAV. Возвращают false, если что-то пошло не так
bool read_wav(const std::string& path, std::vector<int16_t>& data, uint32_t& rate);
bool write_wav(const std::string& path, const std::vector<int16_t>& data, uint32_t rate);

// Задание 1: синусоида. При неверных параметрах возвращает пустой вектор
std::vector<int16_t> make_sine(double freq, double seconds, double amp, uint32_t rate = 44100);

// Задание 2: изменение громкости
void change_volume(std::vector<int16_t>& data, double k);

// Вариант 3: «Робот» (квантование). step должен быть > 0
bool robot_quantize(std::vector<int16_t>& data, int step);
