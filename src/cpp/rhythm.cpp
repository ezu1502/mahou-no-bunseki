#include "dynamics.hpp"
#include "buntools.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <string>
#include <span>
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

using SampleSpan = std::span<const float>; 

std::vector<float> energy_onset_envelope(const SampleSpan samples, std::size_t window_size, std::size_t hop_size){
    REJECT_EMPTY;

    std::size_t len = samples.size();

    if (window_size == 0){
        buntools::invalid_argument("Window size must be positive!");
    }
    if (hop_size == 0){
        buntools::invalid_argument("Hop size must be positive!");
    }

    if (window_size > len){
        return {};
    }

    std::vector<float> rms = short_time_rms(samples, window_size, hop_size);

    if (rms.empty()){
        buntools::runtime_error("Short time rms is empty, somehow!");
    }

    std::vector<float> onsets(rms.size(), 0.0f);

    auto ReLU = [](float number) -> float {
        return std::max(0.0f, number);
    };

    for (std::size_t i = 1, N = rms.size(); i < N; i++){
        onsets[i] = ReLU(rms[i] - rms[i-1]);
    }

    return onsets;
}   

std::vector<std::size_t> peak_picking(const SampleSpan envelope, float threshold){
    REJECT_IF_EMPTY(envelope);

    std::vector<std::size_t> result;

    for (std::size_t index = 1, len = envelope.size(); index < len - 1; index++){
        if (
            envelope[index] >= threshold &&
            envelope[index] > envelope[index - 1]
            && envelope[index] >= envelope[index + 1]
        ){
            result.push_back(index);
        }
    }

    return result;
}

std::vector<float> autocorrelation(const SampleSpan signal){
    REJECT_IF_EMPTY(signal);

    std::size_t N = signal.size();

    std::vector<float> result;
    result.reserve(N);

    for (std::size_t k = 0; k < N; k++){
        double accumulator = 0.0;
        for (std::size_t n = 0; n < N - k; n++){
            accumulator += signal[n] * signal[n + k];
        }

        result.push_back(accumulator / (N - k));
    }

    return result;
}

float lag_bpm(const SampleSpan autocorrelation, double sample_rate, std::size_t hop_size){
    REJECT_IF_EMPTY(autocorrelation);

    if (sample_rate <= 0){
        buntools::invalid_argument("Sample_rate should be positive!");
    }

    if (hop_size <= 0){
        buntools::invalid_argument("Hop size should be positive!");
    }

    constexpr double MIN_BPM = 60.0;
    constexpr double MAX_BPM = 200.0;

    std::size_t N = autocorrelation.size();
    double envelope_rate = sample_rate / hop_size;

    float best_peak = 0.0f;
    std::size_t best_lag = 0;

    std::size_t min_lag = std::max(
        std::size_t{1},
        static_cast<std::size_t>(std::ceil(60 * envelope_rate / MAX_BPM))
    );
    std::size_t max_lag = std::floor(60 * envelope_rate / MIN_BPM);
    
    for (std::size_t k = min_lag; k < N - 1 && k <= max_lag; k++){
        if (
            autocorrelation[k] > autocorrelation[(k - 1)] &&
            autocorrelation[k] >= autocorrelation[k + 1]
        ){
            if (autocorrelation[k] > best_peak){
                best_peak = autocorrelation[k];
                best_lag = k;
            }
        }
        
    }

    if (best_peak == 0){
        return 0.0f;
    }

    return (60 * sample_rate) / (best_lag * hop_size);
}