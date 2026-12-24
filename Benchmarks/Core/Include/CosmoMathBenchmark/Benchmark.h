
#ifndef COSMOMATH_BENCHMARK_H
#define COSMOMATH_BENCHMARK_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Benchmark Status
 * ============================================================ */

typedef enum CM_BenchmarkStatus
{
    CM_BENCHMARK_SUCCESS = 0,
    CM_BENCHMARK_INVALID_ARGUMENT,
    CM_BENCHMARK_INVALID_CONFIG,
    CM_BENCHMARK_TIMER_FAILURE,
    CM_BENCHMARK_EXECUTION_FAILURE
} CM_BenchmarkStatus;


/* ============================================================
 * Benchmark Configuration
 * ============================================================ */

typedef struct CM_BenchmarkConfig
{
    uint64_t iterations;
    uint64_t warmup_iterations;
    uint32_t sample_count;
} CM_BenchmarkConfig;


/* ============================================================
 * Benchmark Callback
 *
 * Executes the requested number of operations.
 * Returns execution status and writes the accumulated
 * result checksum through the output parameter.
 */

typedef CM_BenchmarkStatus (*CM_BenchmarkFunction)(
    void* context,
    uint64_t iterations,
    double* checksum
);

/* ============================================================
 * Benchmark Descriptor
 * ============================================================ */

typedef struct CM_BenchmarkDesc
{
    const char* name;
    CM_BenchmarkFunction function;
    void* context;
    CM_BenchmarkConfig config;
} CM_BenchmarkDesc;


/* ============================================================
 * Benchmark Result
 * ============================================================ */

typedef struct CM_BenchmarkResult
{
    double median_ns_per_operation;
    double mean_ns_per_operation;

    double min_ns_per_operation;
    double max_ns_per_operation;

    double standard_deviation_ns;

    double operations_per_second;

    /* Sum of elapsed time across all measured samples. */
    double total_elapsed_seconds;

    double checksum;

    uint64_t iterations;
    uint32_t sample_count;
} CM_BenchmarkResult;


/* ============================================================
 * Benchmark Configuration API
 * ============================================================ */

CM_BenchmarkConfig CM_Benchmark_DefaultConfig(void);


/* ============================================================
 * Status Information
 * ============================================================ */

const char* CM_Benchmark_GetStatusString(
    CM_BenchmarkStatus status
);

#ifdef __cplusplus
}
#endif

#endif /* COSMOMATH_BENCHMARK_H */
