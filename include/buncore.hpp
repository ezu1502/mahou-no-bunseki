#pragma once

#include "dynamics.hpp"
#include "spectrum.hpp"
#include "rhythm.hpp"

namespace dynamics {
    using ::rms;

    using ::p2p_amplitude;
    using ::peak_amplitude;

    using ::min_amplitude;
    using ::max_amplitude;
    using ::mean_amplitude;

    using ::crest_factor;
    using ::dc_offset;

    using ::mean_absolute_amplitude;

    using ::mean_deviation;
    using ::variance;
    using ::standard_deviation;

    using ::peak_dbfs;
    using ::rms_dbfs;

    using ::silence_ratio;

    using ::short_time_dynamic;
    using ::short_time_rms;
    using ::short_time_mean_absolute_amplitude;
} 

namespace spectrum {
    using ::hann_window_in_place;
    using ::hamming_window_in_place;
    using ::blackman_window_in_place;

    using ::hann_window;
    using ::hamming_window;
    using ::blackman_window;

    using ::dft;
    using ::prepare_for_fft;
    using ::fft;
    using ::stft;

    using ::magnitude_spectrum;
    using ::phase_spectrum;
    
    using ::frequency_to_pitch_class;
    
    using ::chroma_from_fft;
    using ::mean_chroma;
    using ::chroma_variance;

    using ::spectral_centroid;
    using ::spectral_flux;
}

namespace rhythm {
    using ::energy_onset_envelope;
    using ::peak_picking;
    
    using ::autocorrelation;
    using ::lag_bpm;
}


namespace buncore {
    namespace dynamics = ::dynamics;
    namespace spectrum = ::spectrum;
    namespace rhythm = ::rhythm;
}