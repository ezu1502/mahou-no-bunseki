#include "buntools.hpp"

#include <cmath>
#include <complex>
#include <span>
#include <vector>
#include <utility>

#define REJECT_EMPTY \
    if (samples.empty()){ \
        buntools::invalid_argument("Samples cannot be empty!"); \
    }

using SampleVec = std::vector<float>;
using SampleSpan = std::span<const float>; // * Vectors são convertidos em spans ao serem passados pra funções que recebem span
using Complex = std::complex<float>;
using ComplexVec = std::vector<Complex>;
using ComplexSpan = std::span<const Complex>;

ComplexVec dft(const SampleSpan samples){
    REJECT_EMPTY;

    std::size_t len = samples.size();

    ComplexVec result;
    result.reserve(len);

    for (std::size_t k = 0; k < len; k++){
        float real = 0.0f;
        float imaginary = 0.0f;

        for (std::size_t n = 0; n < len; n++){
            double exponent = (2.0f * buntools::constants::PI * k * n) / len;

            float rl = std::cos(exponent);
            float im = -std::sin(exponent);

            real += samples[n] * rl;
            imaginary += samples[n] * im;
        }
        
        result.emplace_back(real, imaginary);
    }

    return result;
}


ComplexVec prepare_for_fft(SampleSpan samples){
    REJECT_EMPTY;

    ComplexVec result;
    result.reserve(samples.size());

    for (const auto s : samples){
        result.emplace_back(s, 0.0f);
    }

    if (!buntools::math::is_power_of_two(result.size())){
        result.resize(buntools::math::next_power_of_two(result.size()));
    }
    return result;
}

ComplexVec fft(const SampleSpan samples){
    ComplexVec vec = prepare_for_fft(samples); // Já rejeita empty

    std::size_t N = vec.size();

    std::size_t bit_count = static_cast<std::size_t>(std::round(std::log2(N)));

    
    for (std::size_t i = 0; i < N; i++){
        std::size_t reversed = buntools::math::reverse_bits(i, bit_count);
        
        if (reversed > i){
            std::swap(vec[i], vec[reversed]);
        }
    }

    // Butterflies

    for (std::size_t L = 2; L <= N; L*=2){
        for (std::size_t base = 0; base < N; base += L){
            for (std::size_t j = 0; j < L / 2; j++){
                double angle = 2 * buntools::constants::PI * j / L;

                Complex twiddle(std::cos(angle), -std::sin(angle));

                Complex u = vec[base + j];
                Complex v = vec[base + j + L / 2];

                vec[base + j] = u + twiddle * v;
                vec[base + j + L / 2] = u - twiddle * v;
            }
        }
    }

    return vec;
}

std::vector<float> magnitude_spectrum(ComplexSpan samples){
    REJECT_EMPTY;

    std::vector<float> result;
    result.reserve(samples.size());

    for (std::size_t k = 0, len = samples.size(); k < len; k++){
        float real = samples[k].real();
        float imag = samples[k].imag();

        result.push_back(std::sqrt(real * real + imag * imag));
    }

    return result;
}

std::vector<float> phase_spectrum(ComplexSpan samples){
    REJECT_EMPTY;

    std::vector<float> result;
    result.reserve(samples.size());

    for (std::size_t k = 0, len = samples.size(); k < len; k++){
        float real = samples[k].real();
        float imag = samples[k].imag();

        if (real == 0.0f && imag == 0.0f){
            result.push_back(0.0f);
            continue;
        }

        result.push_back(std::atan2(imag, real));
    }

    return result;
}

// * WINDOWS

void hann_window_in_place(SampleVec& samples){
    REJECT_EMPTY;

    std::size_t len = samples.size();
    if (len == 1){
        return;
    }

    float general_angle = (2 * buntools::constants::PI) / (len - 1);

    for (std::size_t n = 0; n < len; n++){
        float angle = general_angle * n;

        float wn = (1 - std::cos(angle)) / 2;
        
        samples[n] *= wn;
    }
}

SampleVec hann_window(SampleVec samples){
    REJECT_EMPTY;

    hann_window_in_place(samples);

    return samples;
}

void hamming_window_in_place(SampleVec& samples){
    REJECT_EMPTY;

    std::size_t len = samples.size();
    if (len == 1){
        return;
    }
    float general_angle = (2 * buntools::constants::PI) / (len - 1);

    for (std::size_t n = 0; n < len; n++){
        float angle = general_angle * n;

        float wn = 0.54 - 0.46 * std::cos(angle);
        
        samples[n] *= wn;
    }
}

SampleVec hamming_window(SampleVec samples){
    REJECT_EMPTY;

    hamming_window_in_place(samples);

    return samples;
}

void blackman_window_in_place(SampleVec& samples){
    REJECT_EMPTY;

    std::size_t len = samples.size();
    if (len == 1){
        return;
    }
    float general_angle = (2 * buntools::constants::PI) / (len - 1);

    for (std::size_t n = 0; n < len; n++){
        float angle = general_angle * n;

        float wn = 0.42 - (std::cos(angle) / 2) + 0.08 * std::cos(2 * angle);
        
        samples[n] *= wn;
    }
}

SampleVec blackman_window(SampleVec samples){
    REJECT_EMPTY;

    blackman_window_in_place(samples);

    return samples;
}



#undef REJECT_EMPTY