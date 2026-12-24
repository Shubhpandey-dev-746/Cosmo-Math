
#ifndef COSMOMATH_BENCHMARK_RUNNER_H
#define COSMOMATH_BENCHMARK_RUNNER_H

#include "CosmoMathBenchmark/Benchmark.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Benchmark Runner API
 * ============================================================ */

/*
 * Executes a benchmark:
 * - Validates its descriptor and configuration.
 * - Executes warmup operations.
 * - Measures the requested samples.
 * - Calculates timing statistics.
 * - Produces the final benchmark result.
 *
 * The result is only modified on successful execution.
 */
CM_BenchmarkStatus CM_Benchmark_Run(
    const CM_BenchmarkDesc* benchmark,
    CM_BenchmarkResult* result
);

#ifdef __cplusplus
}
#endif

#endif
