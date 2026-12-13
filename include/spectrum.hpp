#pragma once

#include "buntools.hpp"

#include <complex>
#include <span>
#include <vector>
#include <array>

using SampleVec = std::vector<float>;
using SampleSpan = std::span<const float>; // * Vectors são convertidos em spans ao serem passados pra funções que recebem span
using Complex = std::complex<float>;
using ComplexVec = std::vector<Complex>;
using ComplexSpan = std::span<const Complex>;

void hann_window_in_place(SampleVec& samples);
void hamming_window_in_place(SampleVec& samples);
void blackman_window_in_place(SampleVec& samples);

SampleVec hann_window(SampleSpan samples);
SampleVec hamming_window(SampleSpan samples);
SampleVec blackman_window(SampleSpan samples);

// * Transforms

ComplexVec dft(const SampleSpan samples);

ComplexVec prepare_for_fft(SampleSpan samples);
ComplexVec fft(const SampleSpan samples);

std::vector<ComplexVec> stft(const SampleSpan samples, std::size_t window_size, std::size_t hop_size);

std::vector<float> magnitude_spectrum(ComplexSpan samples);
std::vector<float> phase_spectrum(ComplexSpan samples);

int frequency_to_pitch_class(float frequency);

std::array<float, 12> chroma_from_fft(ComplexSpan spectrum, double sample_rate);
std::array<float, 12> mean_chroma(const std::vector<ComplexVec>& stft, double sample_rate);
std::array<float, 12> chroma_variance(const std::vector<ComplexVec>& stft, double sample_rate);

float spectral_centroid(ComplexSpan spectrum, double sample_rate);

std::vector<float> spectral_flux(const std::vector<ComplexVec>& stft);