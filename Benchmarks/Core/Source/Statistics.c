
#include "CosmoMathBenchmark/Statistics.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>

/* ============================================================
 * Internal Helpers
 * ============================================================ */

static int CM_BenchmarkStatistics_Compare(
    const void* left,
    const void* right)
{
    const double a = *(const double*)left;
    const double b = *(const double*)right;

    if (a < b)
        return -1;

    if (a > b)
        return 1;

    return 0;
}

/* ============================================================
 * Statistics API
 * ============================================================ */

bool CM_BenchmarkStatistics_Calculate(
    const double* samples,
    size_t sample_count,
    CM_BenchmarkStatistics* result)
{
    if (samples == NULL ||
        result == NULL ||
        sample_count == 0 ||
        sample_count > SIZE_MAX / sizeof(double))
    {
        return false;
    }

    double* sorted_samples =
        (double*)malloc(sample_count * sizeof(double));

    if (sorted_samples == NULL)
        return false;

    double scale = 0.0;
    double minimum = samples[0];
    double maximum = samples[0];

    /* Validate inputs and find the normalization scale. */

    for (size_t i = 0; i < sample_count; ++i)
    {
        if (!isfinite(samples[i]))
        {
            free(sorted_samples);
            return false;
        }

        sorted_samples[i] = samples[i];

        const double absolute_value = fabs(samples[i]);

        if (absolute_value > scale)
            scale = absolute_value;

        if (samples[i] < minimum)
            minimum = samples[i];

        if (samples[i] > maximum)
            maximum = samples[i];
    }

    qsort(
        sorted_samples,
        sample_count,
        sizeof(double),
        CM_BenchmarkStatistics_Compare
    );

    /* Mean and population variance using normalized values. */

    double normalized_sum = 0.0;

    if (scale > 0.0)
    {
        for (size_t i = 0; i < sample_count; ++i)
        {
            normalized_sum += samples[i] / scale;
        }
    }

    double normalized_mean =
        normalized_sum / (double)sample_count;

    /* Protect against small rounding excursions. */

    if (normalized_mean > 1.0)
        normalized_mean = 1.0;

    if (normalized_mean < -1.0)
        normalized_mean = -1.0;

    const double mean = normalized_mean * scale;

    /* Median */

    double median;

    if (sample_count % 2 == 0)
    {
        const size_t middle = sample_count / 2;

        median =
            sorted_samples[middle - 1] * 0.5 +
            sorted_samples[middle] * 0.5;
    }
    else
    {
        median = sorted_samples[sample_count / 2];
    }

    /* Population standard deviation */

    double normalized_squared_deviation_sum = 0.0;

    if (scale > 0.0)
    {
        for (size_t i = 0; i < sample_count; ++i)
        {
            const double normalized_value =
                samples[i] / scale;

            const double deviation =
                normalized_value - normalized_mean;

            normalized_squared_deviation_sum +=
                deviation * deviation;
        }
    }

    const double normalized_variance =
        normalized_squared_deviation_sum /
        (double)sample_count;

    const double standard_deviation =
        scale * sqrt(normalized_variance);

    free(sorted_samples);

    if (!isfinite(mean) ||
        !isfinite(median) ||
        !isfinite(standard_deviation))
    {
        return false;
    }

    CM_BenchmarkStatistics calculated;

    calculated.minimum = minimum;
    calculated.maximum = maximum;
    calculated.mean = mean;
    calculated.median = median;
    calculated.standard_deviation = standard_deviation;

    *result = calculated;

    return true;
}
