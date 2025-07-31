#include<iostream>
#include<chrono>

int main() {

    std::cout << "Echo++ Engine v0.1.0\n";
    std::cout << "High-performance Whisper inference for macOS\n";

    std::cout << "Build: " << __DATE__ << " " << __TIME__ << "\n\n";

    auto start = std::chrono::high_resolution_clock::now();

    volatile int sum = 0;

    for (int i = 0; i < 1000000; ++i) {
        sum += i;
    }

    auto end = std::chrono::high_resolution_clock::now();

    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    std::cout << "Simple benchmark: "<< duration.count() << " microseconds\n";

    return 0;
}