#pragma once
#include "dynamics.hpp"

#include <vector>

std::vector<float> energy_onset_envelope(const SampleSpan samples, std::size_t window_size, std::size_t hop_size);
std::vector<std::size_t> peak_picking(const SampleSpan envelope, float threshold);

std::vector<float> autocorrelation(const SampleSpan signal);

float lag_bpm(const SampleSpan autocorrelation, double sample_rate, std::size_t hop_size);