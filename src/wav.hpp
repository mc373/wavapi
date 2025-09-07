#pragma once
#include <vector>
#include <cstdint>
#include <sstream>

inline std::string pcm_float_to_wav(const std::vector<float>& pcm,
                                    int sample_rate = 22050) {
    std::ostringstream s;
    auto write = [&s](auto v) { s.write(reinterpret_cast<const char*>(&v), sizeof(v)); };
    uint32_t file_size = 36 + pcm.size() * sizeof(float);
    s << "RIFF"; write(file_size); s << "WAVE";
    s << "fmt "; write(uint32_t(16)); write(uint16_t(3)); // IEEE_FLOAT
    write(uint16_t(1)); write(uint32_t(sample_rate));
    write(uint32_t(sample_rate * sizeof(float)));
    write(uint16_t(sizeof(float))); write(uint16_t(32));
    s << "data"; write(uint32_t(pcm.size() * sizeof(float)));
    s.write(reinterpret_cast<const char*>(pcm.data()), pcm.size() * sizeof(float));
    return s.str();
}