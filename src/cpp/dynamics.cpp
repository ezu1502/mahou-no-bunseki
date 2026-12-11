#include <vector>
#include <cmath>
#include <cstddef>
#include <span>

#include "buntools.hpp"

#define REJECT_EMPTY \
    if (samples.empty()){ \
        buntools::invalid_argument("Samples cannot be empty!"); \
    }


using SampleVec = std::vector<float>;
using SampleSpan = std::span<const float>; // * Vectors são convertidos em spans ao serem passados pra funçõesque recebem span

float rms(const SampleSpan samples){
    REJECT_EMPTY;

    double result = 0.0f;

    for (const float sample : samples){
        result += sample * sample;
    }
    
    result /= samples.size();

    return std::sqrt(result);
}

float p2p_amplitude(const SampleSpan samples){
    REJECT_EMPTY;

    float minimum = samples[0];
    float maximum = samples[0];

    for (const float sample : samples){
        if (sample < minimum){
            minimum = sample;
        }

        if (sample > maximum){
            maximum = sample;
        }
    }

    return maximum - minimum;
}

float peak_amplitude(const SampleSpan samples){
    REJECT_EMPTY;

    float maximum = std::abs(samples[0]);

    for (const float sample : samples){
        auto absolute = std::abs(sample);
        if (absolute > maximum){
            maximum = absolute;
        }
    }

    return maximum;
}

float min_amplitude(const SampleSpan samples){
    REJECT_EMPTY;

    float minimum = samples[0];

    for (const float sample : samples){
        if (sample < minimum){
            minimum = sample;
        }
    }

    return minimum;
}

float max_amplitude(const SampleSpan samples){
    REJECT_EMPTY;

    float maximum = samples[0];

    for (const float sample : samples){
        if (sample > maximum){
            maximum = sample;
        }
    }

    return maximum;
}

float crest_factor(const SampleSpan samples){
    float rms_value = rms(samples);
    return rms_value == 0.0f ? 0.0f : peak_amplitude(samples) / rms_value;
}

float mean_amplitude(const SampleSpan samples){
    REJECT_EMPTY;

    double result = 0.0f;

    for (const float sample : samples){
        result += sample;
    }

    return result / samples.size();
}

float dc_offset(const SampleSpan samples){
    return mean_amplitude(samples);
}

float mean_absolute_amplitude(const SampleSpan samples){
    REJECT_EMPTY;

    double result = 0.0f;

    for (const float sample : samples){
        result += std::abs(sample);
    }

    return result / samples.size();
}

float mean_deviation(const SampleSpan samples){
    double mean = mean_amplitude(samples); // Já rejeita empty

    double deviation = 0.0f;

    for (const float sample : samples){
        deviation += std::abs(sample - mean);
    }

    return deviation / samples.size();
}

float variance(const SampleSpan samples){
    double mean = mean_amplitude(samples); // Já rejeita empty

    double result = 0.0f;

    for (const float sample : samples){
        auto partial_deviation = sample - mean;
        result += partial_deviation * partial_deviation;
    }

    return result / samples.size();
}

float standard_deviation(const SampleSpan samples){
    return std::sqrt(variance(samples)); // Já rejeita empty
}

float peak_dbfs(const SampleSpan samples){
    float peak = peak_amplitude(samples); // Já rejeita empty

    return peak == 0 ? 0.0f : 20.0f * std::log10(peak);
}

float rms_dbfs(const SampleSpan samples){
    float rms_value = rms(samples); // Já rejeita empty

    return rms_value == 0 ? 0.0f : 20.0f * std::log10(rms_value);
}

float silence_ratio(const SampleSpan samples, const float threshold){
    REJECT_EMPTY;

    if (threshold < 0 || threshold > 1){
        buntools::invalid_argument("Threshold should be within the interval [0, 1]");
    }

    std::size_t silent_samples = 0;

    for (const float sample : samples){
        if (std::abs(sample) < threshold){
            silent_samples++;
        }
    }

    return static_cast<float>(silent_samples) / samples.size();
}


// * SHORT TIME FUNCTIONS

std::vector<float> short_time_dynamic(
    const SampleSpan samples,
    std::size_t window_size,
    std::size_t hop_size,
    float (*dynamic_function)(SampleSpan)
){
    REJECT_EMPTY;

    if (hop_size == 0){
        buntools::invalid_argument("Hop size must be greater than zero!");
    }
    if (window_size == 0){
        buntools::invalid_argument("Window size must be greater than zero!");
    }
    if (window_size > samples.size()){
        buntools::invalid_argument("Window size cannot exceed samples.size()!");
    }

    if (dynamic_function == nullptr){
        buntools::invalid_argument("Dynamic function cannot be null!");
    }

    std::vector<float> result;

    for (std::size_t i = 0, len = samples.size(); i <= len - window_size; i += hop_size){
        std::span<const float> window(
            samples.data() + i,
            window_size
        );

        result.push_back(dynamic_function(window));
    }  
    
    return result;
}

std::vector<float> short_time_rms(const SampleSpan samples, std::size_t window_size, std::size_t hop_size){
    return short_time_dynamic(
        samples,
        window_size,
        hop_size,
        rms
    );
}

std::vector<float> short_time_mean_absolute_amplitude(const SampleSpan samples, std::size_t window_size, std::size_t hop_size){
    return short_time_dynamic(
        samples,
        window_size,
        hop_size,
        mean_absolute_amplitude
    );
}


#undef REJECT_EMPTY