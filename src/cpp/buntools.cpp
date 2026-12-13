#include "buntools.hpp"

#include <algorithm>
#include <miniaudio.h>
#include <string>
#include <vector>
#include <expected>
#include <stdexcept>
#include <iostream>
#include <span>

std::vector<std::vector<float>> buntools::slicer(std::span<const float> samples, std::size_t window_size, std::size_t hop_size){
    // terminar se conveniente. Caso contrário, apagar
}

std::expected<std::vector<float>, std::string> buntools::get_samples(const std::string& audio_path){
    ma_decoder_config config = ma_decoder_config_init(
        ma_format_f32,
        1,
        buntools::constants::STANDARD_SAMPLE_RATE
    );

    ma_decoder decoder;

    ma_result result = ma_decoder_init_file(
        audio_path.c_str(),
        &config,
        &decoder
    );

    if (result != MA_SUCCESS){
        return std::unexpected("Couldn't initialize ma_decoder!");
    }

    ma_uint64 frame_count;
    result = ma_decoder_get_length_in_pcm_frames(&decoder, &frame_count);

    if (result != MA_SUCCESS){
        ma_decoder_uninit(&decoder);
        return std::unexpected("Couldn't read frame_count from audio!");
    }

    std::vector<float> samples;

    if (frame_count > samples.max_size()) {
        ma_decoder_uninit(&decoder);
        return std::unexpected("Audio is too large!");
    }

    samples.resize(frame_count);

    ma_uint64 frames_read;

    result = ma_decoder_read_pcm_frames(
        &decoder,
        samples.data(),
        frame_count,
        &frames_read
    );

    if (result != MA_SUCCESS){
        ma_decoder_uninit(&decoder);
        return std::unexpected("Couldn't decode audio file!");
    }

    if (frames_read != frame_count){
        ma_decoder_uninit(&decoder);
        return std::unexpected("Couldn't read all audio frames correctly!");
    }

    
    ma_decoder_uninit(&decoder);
    
    return samples;
}

void display_error(const std::string& error_message){
    #ifdef BUNSEKI_VERBOSE
        std::cerr << "\n" << error_message << "\n";
    #endif
}

void buntools::invalid_argument(const std::string& error_message){
    display_error(error_message);
    throw std::invalid_argument(error_message);
}   

void buntools::runtime_error(const std::string& error_message){
    display_error(error_message);
    throw std::runtime_error(error_message);
}   

bool buntools::math::is_power_of_two(std::size_t number){
    return number != 0 && (number & (number - 1)) == 0;
}

std::size_t buntools::math::next_power_of_two(std::size_t number){
    if (is_power_of_two(number)){
        return number;
    }

    std::size_t i = 1;

    while (i < number){
        i *= 2;
    }

    return i;
}

std::size_t buntools::math::reverse_bits(std::size_t index, std::size_t bit_count){
    if (index == 0){
        return 0;
    }
    std::size_t result = 0;

    for (std::size_t i = 0; i < bit_count; i++){
        auto last_bit = 1 & index;
        index >>= 1;

        result <<= 1;
        result |= last_bit;
    }
}


template <typename T>
requires std::is_arithmetic_v<T>
T buntools::math::ReLU(T number){
    return std::max(static_cast<T>(0), number);
}




