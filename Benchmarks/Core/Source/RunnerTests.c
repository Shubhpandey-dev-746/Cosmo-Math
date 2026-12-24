
#include "CosmoMathBenchmark/Runner.h"

#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include <stdint.h>

#define CHECK(condition, code) \
    do { if (!(condition)) return (code); } while (0)

/* ============================================================
 * Test Context
 * ============================================================ */

typedef struct TestContext
{
    uint32_t call_count;
    bool should_fail;
    bool invalid_checksum;
} TestContext;


/* ============================================================
 * Test Callback
 * ============================================================ */

static CM_BenchmarkStatus TestBenchmarkFunction(
    void* context,
    uint64_t iterations,
    double* checksum)
{
    if (context == NULL || checksum == NULL || iterations == 0)
        return CM_BENCHMARK_INVALID_ARGUMENT;

    TestContext* test_context = (TestContext*)context;

    test_context->call_count++;

    if (test_context->should_fail)
        return CM_BENCHMARK_EXECUTION_FAILURE;

    volatile double value = 0.0;

    for (uint64_t i = 0; i < iterations; ++i)
        value += (double)(i % 17);

    *checksum = test_context->invalid_checksum
        ? NAN
        : value;

    return CM_BENCHMARK_SUCCESS;
}


/* ============================================================
 * Tests
 * ============================================================ */

int main(void)
{
    TestContext context = { 0 };

    CM_BenchmarkDesc benchmark = {
        "Runner Test",
        TestBenchmarkFunction,
        &context,
        {
            100000,
            1000,
            5
        }
    };

    CM_BenchmarkResult result = { 0 };

    /* Successful execution */

    CHECK(
        CM_Benchmark_Run(&benchmark, &result) ==
            CM_BENCHMARK_SUCCESS, 1);

    CHECK(context.call_count == 6, 2);

    CHECK(result.iterations == 100000, 3);
    CHECK(result.sample_count == 5, 4);

    CHECK(isfinite(result.median_ns_per_operation), 5);
    CHECK(isfinite(result.mean_ns_per_operation), 6);
    CHECK(isfinite(result.min_ns_per_operation), 7);
    CHECK(isfinite(result.max_ns_per_operation), 8);
    CHECK(isfinite(result.standard_deviation_ns), 9);

    CHECK(result.median_ns_per_operation > 0.0, 10);
    CHECK(result.operations_per_second > 0.0, 11);
    CHECK(result.total_elapsed_seconds > 0.0, 12);
    CHECK(isfinite(result.checksum), 13);

    CHECK(
        result.min_ns_per_operation <=
        result.median_ns_per_operation, 14);

    CHECK(
        result.median_ns_per_operation <=
        result.max_ns_per_operation, 15);

    /* Invalid arguments */

    CHECK(
        CM_Benchmark_Run(NULL, &result) ==
            CM_BENCHMARK_INVALID_ARGUMENT, 16);

    CHECK(
        CM_Benchmark_Run(&benchmark, NULL) ==
            CM_BENCHMARK_INVALID_ARGUMENT, 17);

    CM_BenchmarkDesc invalid_name = benchmark;
    invalid_name.name = NULL;

    CHECK(
        CM_Benchmark_Run(&invalid_name, &result) ==
            CM_BENCHMARK_INVALID_ARGUMENT, 18);

    CM_BenchmarkDesc invalid_function = benchmark;
    invalid_function.function = NULL;

    CHECK(
        CM_Benchmark_Run(&invalid_function, &result) ==
            CM_BENCHMARK_INVALID_ARGUMENT, 19);

    /* Invalid configuration */

    CM_BenchmarkDesc invalid_config = benchmark;
    invalid_config.config.iterations = 0;

    CHECK(
        CM_Benchmark_Run(&invalid_config, &result) ==
            CM_BENCHMARK_INVALID_CONFIG, 20);

    invalid_config = benchmark;
    invalid_config.config.sample_count = 0;

    CHECK(
        CM_Benchmark_Run(&invalid_config, &result) ==
            CM_BENCHMARK_INVALID_CONFIG, 21);

    /* Callback failure */

    context.should_fail = true;
    context.call_count = 0;

    CHECK(
        CM_Benchmark_Run(&benchmark, &result) ==
            CM_BENCHMARK_EXECUTION_FAILURE, 22);

    CHECK(context.call_count == 1, 23);

    /* Invalid callback checksum */

    context.should_fail = false;
    context.invalid_checksum = true;
    context.call_count = 0;

    CHECK(
        CM_Benchmark_Run(&benchmark, &result) ==
            CM_BENCHMARK_EXECUTION_FAILURE, 24);

    CHECK(context.call_count == 1, 25);

    printf("Benchmark runner tests passed.\n");

    return 0;
}
