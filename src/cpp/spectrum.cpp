#include "buntools.hpp"
#include "spectrum.hpp"

#include <array>
#include <cmath>
#include <complex>
#include <format>
#include <span>
#include <string>
#include <utility>
#include <vector>

#define REJECT_EMPTY \
    do { \
        if (samples.empty()){ \
            buntools::invalid_argument("Samples cannot be empty!"); \
        } \
    } while (false)

#define REJECT_IF_EMPTY(name) \
    do { \
        if (name.empty()){ \
            buntools::invalid_argument(std::format("{} cannot be empty!", #name)); \
        } \
    } while (false)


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

SampleVec hann_window(SampleSpan samples){
    REJECT_EMPTY;

    SampleVec s(samples.begin(), samples.end());
    hann_window_in_place(s);

    return s;
}

SampleVec hamming_window(SampleSpan samples){
    REJECT_EMPTY;

    SampleVec s(samples.begin(), samples.end());
    hamming_window_in_place(s);

    return s;
}

SampleVec blackman_window(SampleSpan samples){
    REJECT_EMPTY;

    SampleVec s(samples.begin(), samples.end());
    blackman_window_in_place(s);

    return s;
}

// * Transforms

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

std::vector<ComplexVec> stft(const SampleSpan samples, std::size_t window_size, std::size_t hop_size){
    REJECT_EMPTY;

    if (window_size == 0){
        buntools::invalid_argument("Window size must be positive!");
    }

    if (window_size > samples.size()){
        return {};
    }

    if (hop_size == 0){
        buntools::invalid_argument("Hop size must be positive!");
    }

    std::size_t len = samples.size();

    std::vector<ComplexVec> result;
    result.reserve(((len - window_size) / hop_size) + 1);

    for (std::size_t i = 0; i <= len - window_size; i += hop_size){
        std::span<const float> window(
            samples.begin() + i,
            window_size
        );

        SampleVec windowed = hann_window(window);
        ComplexVec window_fft = fft(windowed);
        result.push_back(window_fft);
    }

    return result;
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

int frequency_to_pitch_class(float frequency){
    if (frequency <= 0){
        buntools::invalid_argument("Frequency must be positive!");
    }

    double key = 69 + 12 * std::log2(frequency / 440);

    int pitch = static_cast<int>(std::round(key));

    return (pitch % 12 + 12) % 12;
}

std::array<float, 12> chroma_from_fft(ComplexSpan spectrum, double sample_rate){
    if (spectrum.empty()){
        buntools::invalid_argument("spectrum cannot be empty!");
    }

    if (sample_rate <= 0){
        buntools::invalid_argument("Sample_rate must be positive!");
    }
    std::array<float, 12> result{};
    std::size_t len = spectrum.size();

    for (std::size_t i = 1; i <= len / 2; i++){
        Complex bin = spectrum[i];

        double frequency_i = static_cast<double>(i) * sample_rate / len;

        int pitch_class = frequency_to_pitch_class(frequency_i);

        float power = (bin.real() * bin.real()) + (bin.imag() * bin.imag());

        result[pitch_class] += power;
    }

    double result_total = 0.0f;

    for (const auto pitch_class : result){
        result_total += pitch_class;
    }

    if (result_total == 0){
        return result;
    }

    for (std::size_t i = 0; i < 12; i++){
        result[i] /= result_total;
    }

    return result;
}

std::array<float, 12> mean_chroma(const std::vector<ComplexVec>& stft, double sample_rate){
    if (stft.empty()){
        buntools::invalid_argument("spectrum cannot be empty!");
    }

    std::array<double, 12> double_result{};

    for (const ComplexVec& window : stft){
        std::array<float, 12> chroma = chroma_from_fft(window, sample_rate);

        for (std::size_t i = 0; i < 12; i++){
            double_result[i] += chroma[i]; 
        }
    }
    
    std::array<float, 12> result{};

    for (std::size_t i = 0; i < 12; i++){
        result[i] = static_cast<float>(double_result[i] / stft.size());
    }

    return result;
}

std::array<float, 12> chroma_variance(const std::vector<ComplexVec>& stft, double sample_rate){
    if (stft.empty()){
        buntools::invalid_argument("spectrum cannot be empty!");
    }
    using ChromaArray = std::array<float, 12>;

    std::array<double, 12> double_result{};

    std::vector<ChromaArray> chroma_frames;
    chroma_frames.reserve(stft.size());

    for (const ComplexVec& window : stft){
        ChromaArray chroma = chroma_from_fft(window, sample_rate);

        for (std::size_t i = 0; i < 12; i++){
            double_result[i] += chroma[i]; 
        }

        chroma_frames.push_back(chroma);
    }

    for (std::size_t i = 0; i < 12; i++){
        double_result[i] /= stft.size();
    }

    std::array<double, 12> accumulator{};

    for (const ChromaArray& chroma : chroma_frames){
        for (std::size_t i = 0; i < 12; i++){
            double deviance = chroma[i] - double_result[i];

            accumulator[i] += deviance * deviance;
        }
    }

    ChromaArray result{};

    for (std::size_t i = 0; i < 12; i++){
        result[i] = static_cast<float>(accumulator[i] / stft.size());
    }

    return result;
}

float spectral_centroid(ComplexSpan spectrum, double sample_rate){
    if (spectrum.empty()){
        buntools::invalid_argument("Spectrum cannot be empty!");
    } 

    std::size_t len = spectrum.size();

    double freqs = 0.0;
    double magnitudes = 0.0;

    auto bin_frequency = [sample_rate, len](std::size_t index) -> double {
        return static_cast<double>(index) * sample_rate / len;
    };

    for (std::size_t k = 0; k <= len / 2; k++){
        double magnitude = std::abs(spectrum[k]);

        freqs += bin_frequency(k) * magnitude;
        magnitudes += magnitude;
    }

    if (magnitudes == 0.0){
        return 0.0f;
    }

    return freqs / magnitudes;
}

std::vector<float> spectral_flux(const std::vector<ComplexVec>& stft){
    REJECT_IF_EMPTY(stft);

    std::size_t len = stft.size();

    std::vector<float> result(len, 0.0f);

    for (std::size_t t = 1; t < len; t++){        
        double accumulator = 0.0;

        for (std::size_t k = 0, K = stft[t].size(); k < K; k++){
            double partial = std::abs(stft[t][k]) - std::abs(stft[t - 1][k]);
            accumulator += buntools::math::ReLU(partial);
        }

        result[t] = static_cast<float>(accumulator);
    }

    return result;
}
#undef REJECT_EMPTY


/*
 * TODO:
 *
 * [x] Fix STFT temporary lifetime when passing hann_window() to fft().
 * [ ] Fix chroma_from_fft() out-of-bounds access for small spectra.
 * [ ] Review chroma bin frequency calculation when zero-padding is applied.
 * [ ] Review potential integer overflows in FFT loop increments and size calculations.
 * [x] Standardize window function APIs to accept SampleSpan.
 * [ ] Consider using std::countr_zero() instead of log2() for FFT bit count.
 * [ ] Document symmetric vs. periodic window conventions.
 * [ ] Document FFT normalization convention (currently unnormalized).
 * [ ] Consider window gain compensation.
 * [ ] Consider implementing Power Spectral Density (PSD).
 * [ ] Review chroma energy weighting and normalization.
 *
 * TESTS:
 *
 * [ ] Compare FFT results against DFT for small inputs.
 * [ ] Test FFT with power-of-two and non-power-of-two input sizes.
 * [ ] Test zero-padding behavior.
 * [ ] Test window functions with edge cases (size 1 and 2).
 * [ ] Test STFT with different window_size / hop_size combinations.
 * [ ] Test STFT when window_size > samples.size().
 * [ ] Test chroma with small spectra and Nyquist bins.
 */