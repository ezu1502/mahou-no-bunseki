#pragma once

#include <vector>
#include <span>

using SampleVec = std::vector<float>;
using SampleSpan = std::span<const float>; // * Vectors são convertidos em spans ao serem passados pra funçõesque recebem span

float rms(const SampleSpan samples);

float p2p_amplitude(const SampleSpan samples);
float peak_amplitude(const SampleSpan samples);

float min_amplitude(const SampleSpan samples);
float max_amplitude(const SampleSpan samples);
float mean_amplitude(const SampleSpan samples);

float crest_factor(const SampleSpan samples);

float dc_offset(const SampleSpan samples);
float mean_absolute_amplitude(const SampleSpan samples);

float mean_deviation(const SampleSpan samples);
float variance(const SampleSpan samples);
float standard_deviation(const SampleSpan samples);

float peak_dbfs(const SampleSpan samples);
float rms_dbfs(const SampleSpan samples);

float silence_ratio(const SampleSpan samples, const float threshold);


// * SHORT TIME FUNCTIONS

std::vector<float> short_time_dynamic(
    const SampleSpan samples,
    std::size_t window_size,
    std::size_t hop_size,
    float (*dynamic_function)(SampleSpan)
);

std::vector<float> short_time_rms(const SampleSpan samples, std::size_t window_size, std::size_t hop_size);

std::vector<float> short_time_mean_absolute_amplitude(const SampleSpan samples, std::size_t window_size, std::size_t hop_size);
