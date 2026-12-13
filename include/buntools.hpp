#pragma once

#include <algorithm>
#include <vector>
#include <expected>
#include <string>
#include <numbers>
#include <span>
#include <type_traits>

namespace buntools {
    std::expected<std::vector<float>, std::string> get_samples(const std::string& audio_path);
    
    void invalid_argument(const std::string& error_message);
    void runtime_error(const std::string& error_message);

    std::vector<std::vector<float>> slicer(
        std::span<const float> samples,
        std::size_t window_size,
        std::size_t hop_size
    );
}

namespace buntools::constants {
    constexpr int STANDARD_SAMPLE_RATE = 44100;

    constexpr int STANDARD_WINDOW_SIZE = 2048;
    constexpr int STANDARD_HOP_SIZE = 512;

    constexpr double PI = std::numbers::pi;
}

namespace buntools::math {
    bool is_power_of_two(std::size_t number);
    std::size_t next_power_of_two(std::size_t number);

    std::size_t reverse_bits(std::size_t index, std::size_t bit_count);

    template <typename T>
    requires std::is_arithmetic_v<T>
    T ReLU(T number);
}