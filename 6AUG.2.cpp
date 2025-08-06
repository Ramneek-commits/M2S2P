#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
#include <vector>

using namespace std;
using namespace std::chrono;

// Fill a chunk of a vector with random values
void fillRandom(int* vec, size_t start, size_t end) {
    for (size_t i = start; i < end; ++i)
        vec[i] = rand() % 100;  // Simple random numbers between 0–99
}

// Add corresponding elements from v1 and v2, save to v3 (partial chunk)
void vectorAdd(int* v1, int* v2, int* v3, size_t start, size_t end) {
    for (size_t i = start; i < end; ++i)
        v3[i] = v1[i] + v2[i];
}

int main() {
    const size_t size = 100000000;  // Total elements
    const int num_threads = 8;      // Number of threads we'll use

    srand(time(0));  // Seed once before threads start

    // Allocate memory for three vectors
    int* v1 = new int[size];
    int* v2 = new int[size];
    int* v3 = new int[size];

    auto start = high_resolution_clock::now();  // Start timer

    vector<thread> threads;
    size_t chunk = size / num_threads;  // Size of work each thread gets

    // === Fill v1 in parallel ===
    for (int i = 0; i < num_threads; ++i) {
        size_t s = i * chunk;
        size_t e = (i == num_threads - 1) ? size : (i + 1) * chunk;  // Make sure last thread gets the rest
        threads.emplace_back(fillRandom, v1, s, e);
    }
    for (auto& t : threads) t.join();  // Wait for all fill threads

    threads.clear();  // Reuse thread vector

    // === Fill v2 in parallel ===
    for (int i = 0; i < num_threads; ++i) {
        size_t s = i * chunk;
        size_t e = (i == num_threads - 1) ? size : (i + 1) * chunk;
        threads.emplace_back(fillRandom, v2, s, e);
    }
    for (auto& t : threads) t.join();  // Wait again

    threads.clear();

    // === Add vectors in parallel ===
    for (int i = 0; i < num_threads; ++i) {
        size_t s = i * chunk;
        size_t e = (i == num_threads - 1) ? size : (i + 1) * chunk;
        threads.emplace_back(vectorAdd, v1, v2, v3, s, e);
    }
    for (auto& t : threads) t.join();  // Final wait for all threads

    auto stop = high_resolution_clock::now();  // Stop timer
    auto duration = duration_cast<milliseconds>(stop - start);  // Total time taken

    cout << "Parallel Time: " << duration.count() << " ms" << endl;

    // Clean up memory
    delete[] v1;
    delete[] v2;
    delete[] v3;

    return 0;
}
