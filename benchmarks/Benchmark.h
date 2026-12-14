#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "../src/Alert.h"

struct Result
{
    double loadingTime;
    double insertionTime;
    double removalTime;
    double peekTime;
    double totalTime;
    double memory;
};

void runBenchmark();

#endif