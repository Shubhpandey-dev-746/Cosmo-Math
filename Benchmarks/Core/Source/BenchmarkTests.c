
#include "CosmoMathBenchmark/Benchmark.h"

#include <stdio.h>
#include <string.h>

#define CHECK(condition, code) \
    do { if (!(condition)) return (code); } while (0)

int main(void)
{
    /* Default configuration */

    const CM_BenchmarkConfig config =
        CM_Benchmark_DefaultConfig();

    CHECK(config.iterations == 1000000, 1);
    CHECK(config.warmup_iterations == 10000, 2);
    CHECK(config.sample_count == 11, 3);

    /* Status strings */

    CHECK(strcmp(
        CM_Benchmark_GetStatusString(CM_BENCHMARK_SUCCESS),
        "Success") == 0, 4);

    CHECK(strcmp(
        CM_Benchmark_GetStatusString(CM_BENCHMARK_INVALID_ARGUMENT),
        "Invalid argument") == 0, 5);

    CHECK(strcmp(
        CM_Benchmark_GetStatusString(CM_BENCHMARK_INVALID_CONFIG),
        "Invalid configuration") == 0, 6);

    CHECK(strcmp(
        CM_Benchmark_GetStatusString(CM_BENCHMARK_TIMER_FAILURE),
        "Timer failure") == 0, 7);

    CHECK(strcmp(
        CM_Benchmark_GetStatusString(CM_BENCHMARK_EXECUTION_FAILURE),
        "Execution failure") == 0, 8);

    CHECK(strcmp(
        CM_Benchmark_GetStatusString((CM_BenchmarkStatus)-1),
        "Unknown benchmark status") == 0, 9);

    printf("Benchmark configuration tests passed.\n");

    return 0;
}
