#pragma once

#include <vector>
#include <expected>
#include <string>

namespace buntools {
    std::expected<std::vector<float>, std::string> get_samples(const std::string& audio_path);
    
    void invalid_argument(const std::string& error_message);
    void runtime_error(const std::string& error_message);
}

namespace buntools::constants {
    constexpr int STANDARD_SAMPLE_RATE = 44100;

    constexpr int STANDARD_WINDOW_SIZE = 2048;
    constexpr int STANDARD_HOP_SIZE = 512;
}
