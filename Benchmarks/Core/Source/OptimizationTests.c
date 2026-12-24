
#include "CosmoMathBenchmark/Optimization.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CHECK(condition, code) \
    do { if (!(condition)) return (code); } while (0)

int main(void)
{
    /* Integer value */

    int32_t integer_value = 42;

    CM_Benchmark_DoNotOptimize(
        &integer_value,
        sizeof(integer_value)
    );

    CHECK(integer_value == 42, 1);

    /* Floating-point value */

    double floating_value = 123.456;

    CM_Benchmark_DoNotOptimize(
        &floating_value,
        sizeof(floating_value)
    );

    CHECK(floating_value == 123.456, 2);

    /* Structure value */

    struct TestData
    {
        int32_t first;
        double second;
    };

    struct TestData data = { 10, 20.5 };

    CM_Benchmark_DoNotOptimize(
        &data,
        sizeof(data)
    );

    CHECK(data.first == 10, 3);
    CHECK(data.second == 20.5, 4);

    /* Compiler memory barrier */

    int32_t memory_value = 10;

    CM_Benchmark_ClobberMemory();

    memory_value = 20;

    CM_Benchmark_ClobberMemory();

    CHECK(memory_value == 20, 5);

    /* Invalid arguments */

    CM_Benchmark_DoNotOptimize(NULL, 0);
    CM_Benchmark_DoNotOptimize(&integer_value, 0);
    CM_Benchmark_ClobberMemory();

    printf("Benchmark optimization tests passed.\n");

    return 0;
}
