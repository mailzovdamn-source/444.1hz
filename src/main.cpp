#include "Presets.h"
#include "SynthEngine.h"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>

namespace {

void writeU16(std::ofstream& file, std::uint16_t value) {
    file.put(static_cast<char>(value & 0xff));
    file.put(static_cast<char>((value >> 8) & 0xff));
}

void writeU32(std::ofstream& file, std::uint32_t value) {
    file.put(static_cast<char>(value & 0xff));
    file.put(static_cast<char>((value >> 8) & 0xff));
    file.put(static_cast<char>((value >> 16) & 0xff));
    file.put(static_cast<char>((value >> 24) & 0xff));
}

bool writeWav(const char* path, const std::vector<float>& audio, int sampleRate) {
    std::ofstream file(path, std::ios::binary);
    if (!file)
        return false;

    const auto dataBytes = static_cast<std::uint32_t>(audio.size() * sizeof(std::int16_t));
    file.write("RIFF", 4);
    writeU32(file, 36 + dataBytes);
    file.write("WAVEfmt ", 8);
    writeU32(file, 16);
    writeU16(file, 1);
    writeU16(file, 1);
    writeU32(file, static_cast<std::uint32_t>(sampleRate));
    writeU32(file, static_cast<std::uint32_t>(sampleRate * 2));
    writeU16(file, 2);
    writeU16(file, 16);
    file.write("data", 4);
    writeU32(file, dataBytes);

    for (const auto sample : audio) {
        const auto clipped = std::clamp(sample, -1.0f, 1.0f);
        const auto value = static_cast<std::int16_t>(clipped * 32767.0f);
        writeU16(file, static_cast<std::uint16_t>(value));
    }
    return static_cast<bool>(file);
}

} // namespace

int main() {
    constexpr int sampleRate = 48000;
    constexpr int seconds = 4;
    constexpr int blockSize = 256;
    const auto& presets = hz444::factoryPresets();

    hz444::SynthEngine synth;
    synth.prepare(sampleRate, blockSize);
    synth.setParameters(presets.front().parameters);

    std::vector<float> audio(static_cast<std::size_t>(sampleRate * seconds));
    std::vector<float> buffer(blockSize);
    float* outputs[] = {buffer.data()};

    synth.noteOn(60, 0.85f);
    int rendered = 0;
    while (rendered < static_cast<int>(audio.size())) {
        const auto block = std::min(blockSize, static_cast<int>(audio.size()) - rendered);
        synth.render(outputs, 1, block);
        std::copy_n(buffer.begin(), block, audio.begin() + rendered);
        rendered += block;
        if (rendered == sampleRate * 2)
            synth.noteOff(60);
    }

    if (!writeWav("4441hz_demo.wav", audio, sampleRate)) {
        std::cerr << "Could not write 4441hz_demo.wav\n";
        return 1;
    }

    std::cout << "Rendered 444.1 hz preset: " << presets.front().name << "\n";
    return 0;
}

