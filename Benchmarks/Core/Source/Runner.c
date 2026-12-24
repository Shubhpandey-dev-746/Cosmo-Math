
#include "CosmoMathBenchmark/Runner.h"

#include "CosmoMathBenchmark/Timer.h"
#include "CosmoMathBenchmark/Statistics.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>

/* ============================================================
 * Benchmark Runner
 * ============================================================ */

CM_BenchmarkStatus CM_Benchmark_Run(
    const CM_BenchmarkDesc* benchmark,
    CM_BenchmarkResult* result)
{
    /* --------------------------------------------------------
     * Validate Arguments
     * -------------------------------------------------------- */

    if (benchmark == NULL ||
        result == NULL ||
        benchmark->name == NULL ||
        benchmark->function == NULL)
    {
        return CM_BENCHMARK_INVALID_ARGUMENT;
    }

    const CM_BenchmarkConfig config = benchmark->config;

    if (config.iterations == 0 ||
        config.sample_count == 0 ||
        config.sample_count > SIZE_MAX / sizeof(double))
    {
        return CM_BENCHMARK_INVALID_CONFIG;
    }

    /* --------------------------------------------------------
     * Allocate Sample Storage
     * -------------------------------------------------------- */

    double* samples =
        (double*)malloc(
            (size_t)config.sample_count * sizeof(double));

    if (samples == NULL)
        return CM_BENCHMARK_EXECUTION_FAILURE;

    /* --------------------------------------------------------
     * Warmup
     * -------------------------------------------------------- */

    if (config.warmup_iterations > 0)
    {
        double warmup_checksum = 0.0;

        CM_BenchmarkStatus status =
            benchmark->function(
                benchmark->context,
                config.warmup_iterations,
                &warmup_checksum
            );

        if (status != CM_BENCHMARK_SUCCESS ||
            !isfinite(warmup_checksum))
        {
            free(samples);
            return CM_BENCHMARK_EXECUTION_FAILURE;
        }
    }

    /* --------------------------------------------------------
     * Measured Samples
     * -------------------------------------------------------- */

    double total_elapsed_seconds = 0.0;
    double final_checksum = 0.0;

    for (uint32_t i = 0; i < config.sample_count; ++i)
    {
        CM_BenchmarkTimer timer;

        CM_BenchmarkTimer_Init(&timer);

        if (!CM_BenchmarkTimer_Start(&timer))
        {
            free(samples);
            return CM_BENCHMARK_TIMER_FAILURE;
        }

        double checksum = 0.0;

        CM_BenchmarkStatus status =
            benchmark->function(
                benchmark->context,
                config.iterations,
                &checksum
            );

        if (status != CM_BENCHMARK_SUCCESS ||
            !isfinite(checksum))
        {
            free(samples);
            return CM_BENCHMARK_EXECUTION_FAILURE;
        }

        if (!CM_BenchmarkTimer_Stop(&timer))
        {
            free(samples);
            return CM_BENCHMARK_TIMER_FAILURE;
        }

        const double elapsed_seconds =
            CM_BenchmarkTimer_GetElapsedSeconds(&timer);

        if (!isfinite(elapsed_seconds) ||
            elapsed_seconds <= 0.0)
        {
            free(samples);
            return CM_BENCHMARK_TIMER_FAILURE;
        }

        /* Convert sample duration to nanoseconds/op. */

        const double nanoseconds_per_operation =
            (elapsed_seconds * 1000000000.0) /
            (double)config.iterations;

        if (!isfinite(nanoseconds_per_operation) ||
            nanoseconds_per_operation <= 0.0)
        {
            free(samples);
            return CM_BENCHMARK_EXECUTION_FAILURE;
        }

        samples[i] = nanoseconds_per_operation;

        total_elapsed_seconds += elapsed_seconds;
        final_checksum = checksum;

        if (!isfinite(total_elapsed_seconds))
        {
            free(samples);
            return CM_BENCHMARK_EXECUTION_FAILURE;
        }
    }

    /* --------------------------------------------------------
     * Calculate Statistics
     * -------------------------------------------------------- */

    CM_BenchmarkStatistics statistics;

    if (!CM_BenchmarkStatistics_Calculate(
            samples,
            config.sample_count,
            &statistics))
    {
        free(samples);
        return CM_BENCHMARK_EXECUTION_FAILURE;
    }

    free(samples);

    /* --------------------------------------------------------
     * Calculate Throughput
     * -------------------------------------------------------- */

    const double operations_per_second =
        1000000000.0 / statistics.median;

    if (!isfinite(operations_per_second) ||
        operations_per_second <= 0.0)
    {
        return CM_BENCHMARK_EXECUTION_FAILURE;
    }

    /* --------------------------------------------------------
     * Build Result
     * -------------------------------------------------------- */

    CM_BenchmarkResult calculated_result;

    calculated_result.median_ns_per_operation =
        statistics.median;

    calculated_result.mean_ns_per_operation =
        statistics.mean;

    calculated_result.min_ns_per_operation =
        statistics.minimum;

    calculated_result.max_ns_per_operation =
        statistics.maximum;

    calculated_result.standard_deviation_ns =
        statistics.standard_deviation;

    calculated_result.operations_per_second =
        operations_per_second;

    calculated_result.total_elapsed_seconds =
        total_elapsed_seconds;

    calculated_result.checksum =
        final_checksum;

    calculated_result.iterations =
        config.iterations;

    calculated_result.sample_count =
        config.sample_count;

    *result = calculated_result;

    return CM_BENCHMARK_SUCCESS;
}
