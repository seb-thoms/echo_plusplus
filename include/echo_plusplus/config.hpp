#pragma once

#include<cstddef>
#include<cstdint>

namespace echo_plusplus {

    struct Config
    {
        // Audio settings
        static constexpr size_t SAMPLE_RATE = 16000;
        static constexpr size_t CHUNK_LENGTH = 30;  // seconds
        static constexpr size_t N_FFT = 400;
        static constexpr size_t HOP_LENGTH = 160;
        static constexpr size_t N_MELS = 80;
        
        // Model settings
        static constexpr size_t MAX_SEQ_LENGTH = 448;
        
        // Performance settings
        size_t num_threads = 4;
        bool use_metal = true;
        bool enable_profiling = false;
    };
    
}