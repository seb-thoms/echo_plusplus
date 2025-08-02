#include <chrono>
#include <cstdint>
#include <iostream>

int main() {
    std::cout << "Echo++ Engine v0.1.0\n";
    std::cout << "High-performance Whisper inference for macOS\n";
    std::cout << "Build: " << __DATE__ << " " << __TIME__ << "\n\n";

    // Quick timing test - use int64_t to avoid overflow
    auto start = std::chrono::high_resolution_clock::now();
    volatile int64_t sum = 0;
    for (int64_t i = 0; i < 1000000; ++i) {
        sum += i;
    }
    auto end = std::chrono::high_resolution_clock::now();

    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "Simple benchmark: " << duration.count() << " microseconds\n";

    // Basic audio system check
    std::cout << "\nAudio System Status:\n";
#ifdef HAVE_PORTAUDIO
    std::cout << "✓ PortAudio support enabled\n";
#else
    std::cout << "✗ PortAudio support disabled\n";
#endif

#ifdef HAVE_METAL
    std::cout << "✓ Metal acceleration enabled\n";
#else
    std::cout << "✗ Metal acceleration disabled\n";
#endif

#ifdef HAVE_ONNXRUNTIME
    std::cout << "✓ ONNX Runtime enabled\n";
#else
    std::cout << "✗ ONNX Runtime disabled\n";
#endif

    return 0;
}