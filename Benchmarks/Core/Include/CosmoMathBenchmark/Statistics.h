
#ifndef COSMOMATH_BENCHMARK_STATISTICS_H
#define COSMOMATH_BENCHMARK_STATISTICS_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CM_BenchmarkStatistics
{
    double minimum;
    double maximum;
    double mean;
    double median;
    double standard_deviation;
} CM_BenchmarkStatistics;

/*
 * Calculates descriptive statistics from a sample array.
 *
 * samples must contain at least one finite value.
 * The input array is not modified.
 */
bool CM_BenchmarkStatistics_Calculate(
    const double* samples,
    size_t sample_count,
    CM_BenchmarkStatistics* result
);

#ifdef __cplusplus
}
#endif

#endif
