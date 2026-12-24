
#include "CosmoMathBenchmark/Benchmark.h"

/* ============================================================
 * Benchmark Configuration
 * ============================================================ */

CM_BenchmarkConfig CM_Benchmark_DefaultConfig(void)
{
    CM_BenchmarkConfig config;

    config.iterations = 1000000;
    config.warmup_iterations = 10000;
    config.sample_count = 11;

    return config;
}

/* ============================================================
 * Benchmark Status
 * ============================================================ */

const char* CM_Benchmark_GetStatusString(
    CM_BenchmarkStatus status)
{
    switch (status)
    {
        case CM_BENCHMARK_SUCCESS:
            return "Success";

        case CM_BENCHMARK_INVALID_ARGUMENT:
            return "Invalid argument";

        case CM_BENCHMARK_INVALID_CONFIG:
            return "Invalid configuration";

        case CM_BENCHMARK_TIMER_FAILURE:
            return "Timer failure";

        case CM_BENCHMARK_EXECUTION_FAILURE:
            return "Execution failure";

        default:
            return "Unknown benchmark status";
    }
}
