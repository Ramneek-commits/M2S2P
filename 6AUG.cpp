#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;
using namespace std::chrono;

// This function fills the array with random numbers (0 to 99)
void randomVector(int vector[], int size)
{
    for (int i = 0; i < size; i++)
    {
        vector[i] = rand() % 100;
    }
}

int main() {
    unsigned long size = 100000000;  // Working with 100 million elements

    srand(time(0));  // Seed the random number generator once

    // Allocate memory for the three vectors
    int* v1 = (int*)malloc(size * sizeof(int));
    int* v2 = (int*)malloc(size * sizeof(int));
    int* v3 = (int*)malloc(size * sizeof(int));

    auto start = high_resolution_clock::now();  // Start tracking time

    // Fill v1 and v2 with random numbers
    randomVector(v1, size);
    randomVector(v2, size);

    // Add each pair of elements from v1 and v2, store in v3
    for (int i = 0; i < size; i++)
    {
        v3[i] = v1[i] + v2[i];
    }

    auto stop = high_resolution_clock::now();  // Stop tracking time
    auto duration = duration_cast<microseconds>(stop - start);  // Calculate how long it took

    cout << "Sequential Time: " << duration.count() / 1000 << " ms" << endl;

    return 0;
}
