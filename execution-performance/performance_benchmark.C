
#include "TStopwatch.h"
#include "TRandom2.h"
#include <iostream>

void performance_benchmark()
{
    // STEP 1: Define the number of iterations
    const long long iterations = 1000000000LL;

    // STEP 2: Initialize the random number generator
    TRandom2 rng(10);

    // STEP 3: Initialize the accumulator
    double sum = 0.0;

    // STEP 4: Start measuring execution time
    TStopwatch timer;
    timer.Start();

    // STEP 5: Generate and accumulate random numbers
    for (long long i = 0; i < iterations; ++i)
    {
        sum += rng.Rndm();
    }

    // STEP 6: Stop the stopwatch
    timer.Stop();

    // STEP 7: Display results
    std::cout << "Iterations: " << iterations << std::endl;
    std::cout << "Random number sum: " << sum << std::endl;

    // STEP 8: Display execution time
    timer.Print();
}
