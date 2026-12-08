
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <time.h>
#include <math.h>
#include <stdint.h>

#include "CosmoMath/Vector/Vector.h"

#define CM_BENCH_ITERATIONS 1000000ULL
#define CM_BENCH_SAMPLES 7
#define CM_BENCH_WARMUP_ITERATIONS 10000ULL
#define CM_BENCH_INPUT_COUNT 1024
#define CM_BENCH_INPUT_MASK (CM_BENCH_INPUT_COUNT - 1)

static volatile double CM_BenchmarkSink = 0.0;

static CM_Vector2F32 CM_InputVector2F32[CM_BENCH_INPUT_COUNT];
static CM_Vector2F64 CM_InputVector2F64[CM_BENCH_INPUT_COUNT];

static CM_Vector3F32 CM_InputVector3F32[CM_BENCH_INPUT_COUNT];
static CM_Vector3F64 CM_InputVector3F64[CM_BENCH_INPUT_COUNT];

static CM_Vector4F32 CM_InputVector4F32[CM_BENCH_INPUT_COUNT];
static CM_Vector4F64 CM_InputVector4F64[CM_BENCH_INPUT_COUNT];

static double CM_GetTimeSeconds(void)
{
    struct timespec time;

    if (clock_gettime(CLOCK_MONOTONIC, &time) != 0)
    {
        return -1.0;
    }

    return (double)time.tv_sec +
           (double)time.tv_nsec * 1e-9;
}

static void CM_InitializeBenchmarkInputs(void)
{
    for (uint32_t i = 0; i < CM_BENCH_INPUT_COUNT; ++i)
    {
        float x = 1.0f + (float)(i % 97);
        float y = 2.0f + (float)(i % 89);
        float z = 3.0f + (float)(i % 83);
        float w = 4.0f + (float)(i % 79);

        CM_InputVector2F32[i] = (CM_Vector2F32)
        {
            .x = x,
            .y = y
        };

        CM_InputVector2F64[i] = (CM_Vector2F64)
        {
            .x = (double)x,
            .y = (double)y
        };

        CM_InputVector3F32[i] = (CM_Vector3F32)
        {
            .x = x,
            .y = y,
            .z = z
        };

        CM_InputVector3F64[i] = (CM_Vector3F64)
        {
            .x = (double)x,
            .y = (double)y,
            .z = (double)z
        };

        CM_InputVector4F32[i] = (CM_Vector4F32)
        {
            .x = x,
            .y = y,
            .z = z,
            .w = w
        };

        CM_InputVector4F64[i] = (CM_Vector4F64)
        {
            .x = (double)x,
            .y = (double)y,
            .z = (double)z,
            .w = (double)w
        };
    }
}

static void CM_SortSamples(double samples[], uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
    {
        for (uint32_t j = i + 1; j < count; ++j)
        {
            if (samples[j] < samples[i])
            {
                double temp = samples[i];
                samples[i] = samples[j];
                samples[j] = temp;
            }
        }
    }
}

static double CM_GetMedian(double samples[], uint32_t count)
{
    CM_SortSamples(samples, count);

    if (count == 0)
        return 0.0;

    if (count % 2 != 0)
        return samples[count / 2];

    return (samples[count / 2 - 1] +
            samples[count / 2]) * 0.5;
}

static void CM_PrintBenchmark(
    const char* name,
    double samples[],
    uint64_t iterations)
{
    double median = CM_GetMedian(samples, CM_BENCH_SAMPLES);

    if (median <= 0.0)
    {
        printf("%-30s | Benchmark timing failed\n", name);
        return;
    }

    double averageNs = (median * 1e9) / (double)iterations;
    double operationsPerSecond = (double)iterations / median;

    printf("%-30s | %12.2f ns | %15.2f ops/sec\n",
           name,
           averageNs,
           operationsPerSecond);
}


#define CM_RUN_BENCHMARK(name, expression)                  \
    do                                                      \
    {                                                       \
        double samples[CM_BENCH_SAMPLES] = {0.0};           \
        uint32_t completedSamples = 0;                      \
                                                            \
        for (uint32_t sample = 0;                           \
             sample < CM_BENCH_SAMPLES; ++sample)           \
        {                                                   \
            double warmupSum = 0.0;                         \
                                                            \
            for (uint64_t i = 0;                            \
                 i < CM_BENCH_WARMUP_ITERATIONS; ++i)       \
            {                                               \
                warmupSum += (expression);                  \
            }                                               \
                                                            \
            CM_BenchmarkSink = warmupSum;                   \
            double resultSum = 0.0;                         \
            double start = CM_GetTimeSeconds();             \
                                                            \
            if (start < 0.0)                                \
            {                                               \
                printf("%-30s | Timer start failed\n", name);\
                break;                                      \
            }                                               \
                                                            \
            for (uint64_t i = 0;                            \
                 i < CM_BENCH_ITERATIONS; ++i)              \
            {                                               \
                resultSum += (expression);                  \
            }                                               \
                                                            \
            double end = CM_GetTimeSeconds();               \
                                                            \
            if (end < 0.0 || end < start)                   \
            {                                               \
                printf("%-30s | Timer measurement failed\n", name); \
                break;                                      \
            }                                               \
                                                            \
            CM_BenchmarkSink = resultSum;                   \
            samples[sample] = end - start;                  \
            completedSamples++;                            \
        }                                                   \
                                                            \
        if (completedSamples != CM_BENCH_SAMPLES)           \
        {                                                   \
            printf("%-30s | Incomplete benchmark samples\n", name); \
        }                                                   \
        else                                                \
        {                                                   \
            CM_PrintBenchmark(                              \
                name, samples, CM_BENCH_ITERATIONS);        \
        }                                                   \
                                                            \
    } while (0)

static double CM_BenchVector2LengthFastF32(CM_Vector2F32 value)
{
    return sqrtf(
        (value.x * value.x) +
        (value.y * value.y)
    );
}

static double CM_BenchVector2LengthFastF64(CM_Vector2F64 value)
{
    return sqrt(
        (value.x * value.x) +
        (value.y * value.y)
    );
}

static double CM_BenchVector2LengthScaledF32(CM_Vector2F32 value)
{
    float x = fabsf(value.x);
    float y = fabsf(value.y);

    float maxValue = fmaxf(x, y);

    if (maxValue == 0.0f)
        return 0.0;

    if (!isfinite(maxValue))
        return hypotf(value.x, value.y);

    x /= maxValue;
    y /= maxValue;

    return (double)(maxValue * sqrtf(x * x + y * y));
}

static double CM_BenchVector2LengthScaledF64(CM_Vector2F64 value)
{
    double x = fabs(value.x);
    double y = fabs(value.y);

    double maxValue = fmax(x, y);

    if (maxValue == 0.0)
        return 0.0;

    if (!isfinite(maxValue))
        return hypot(value.x, value.y);

    x /= maxValue;
    y /= maxValue;

    return maxValue * sqrt(x * x + y * y);
}

static double CM_BenchVector2NormalizeF32(CM_Vector2F32 value)
{
    CM_Vector2F32 result = CM_Vector2_NormalizeF32(value);

    return (double)result.x + result.y;
}


/* Vector2 F32 */

static void CM_BenchmarkVector2F32(void)
{
    CM_RUN_BENCHMARK(
        "Vector2 F32 Length",
        CM_Vector2_LengthF32(
            CM_InputVector2F32[i & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector2 F32 Length (sqrt)",
        CM_BenchVector2LengthFastF32(
            CM_InputVector2F32[i & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector2 F32 Length (scaled)",
        CM_BenchVector2LengthScaledF32(
            CM_InputVector2F32[i & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector2 F32 Distance",
        CM_Vector2_DistanceF32(
            CM_InputVector2F32[i & CM_BENCH_INPUT_MASK],
            CM_InputVector2F32[(i + 1) & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector2 F32 Normalize",
        CM_BenchVector2NormalizeF32(
            CM_InputVector2F32[i & CM_BENCH_INPUT_MASK]
        )
    );
}

static double CM_BenchVector2NormalizeF64(CM_Vector2F64 value)
{
    CM_Vector2F64 result = CM_Vector2_NormalizeF64(value);

    return result.x + result.y;
}

/* Vector2 F64 */

static void CM_BenchmarkVector2F64(void)
{
    CM_RUN_BENCHMARK(
        "Vector2 F64 Length",
        CM_Vector2_LengthF64(
            CM_InputVector2F64[i & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector2 F64 Length (sqrt)",
        CM_BenchVector2LengthFastF64(
            CM_InputVector2F64[i & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector2 F64 Length (scaled)",
        CM_BenchVector2LengthScaledF64(
            CM_InputVector2F64[i & CM_BENCH_INPUT_MASK]
        )
    );
    
    CM_RUN_BENCHMARK(
        "Vector2 F64 Distance",
        CM_Vector2_DistanceF64(
            CM_InputVector2F64[i & CM_BENCH_INPUT_MASK],
            CM_InputVector2F64[(i + 1) & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector2 F64 Normalize",
        CM_BenchVector2NormalizeF64(
            CM_InputVector2F64[i & CM_BENCH_INPUT_MASK]
        )
    );
}

static double CM_BenchVector3NormalizeF32(CM_Vector3F32 value)
{
    CM_Vector3F32 result = CM_Vector3_NormalizeF32(value);

    return (double)result.x + result.y + result.z;
}

/* Vector3 F32 */

static void CM_BenchmarkVector3F32(void)
{
    CM_RUN_BENCHMARK(
        "Vector3 F32 Length",
        CM_Vector3_LengthF32(
            CM_InputVector3F32[i & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector3 F32 Distance",
        CM_Vector3_DistanceF32(
            CM_InputVector3F32[i & CM_BENCH_INPUT_MASK],
            CM_InputVector3F32[(i + 1) & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector3 F32 Normalize",
        CM_BenchVector3NormalizeF32(
            CM_InputVector3F32[i & CM_BENCH_INPUT_MASK]
        )
    );
}

static double CM_BenchVector3NormalizeF64(CM_Vector3F64 value)
{
    CM_Vector3F64 result = CM_Vector3_NormalizeF64(value);

    return result.x + result.y + result.z;
}

/* Vector3 F64 */

static void CM_BenchmarkVector3F64(void)
{
    CM_RUN_BENCHMARK(
        "Vector3 F64 Length",
        CM_Vector3_LengthF64(
            CM_InputVector3F64[i & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector3 F64 Distance",
        CM_Vector3_DistanceF64(
            CM_InputVector3F64[i & CM_BENCH_INPUT_MASK],
            CM_InputVector3F64[(i + 1) & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector3 F64 Normalize",
        CM_BenchVector3NormalizeF64(
            CM_InputVector3F64[i & CM_BENCH_INPUT_MASK]
        )
    );
}

static double CM_BenchVector4NormalizeF32(CM_Vector4F32 value)
{
    CM_Vector4F32 result = CM_Vector4_NormalizeF32(value);

    return (double)result.x + result.y +
           result.z + result.w;
}

/* Vector4 F32 */

static void CM_BenchmarkVector4F32(void)
{
    CM_RUN_BENCHMARK(
        "Vector4 F32 Length",
        CM_Vector4_LengthF32(
            CM_InputVector4F32[i & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector4 F32 Distance",
        CM_Vector4_DistanceF32(
            CM_InputVector4F32[i & CM_BENCH_INPUT_MASK],
            CM_InputVector4F32[(i + 1) & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector4 F32 Normalize",
        CM_BenchVector4NormalizeF32(
            CM_InputVector4F32[i & CM_BENCH_INPUT_MASK]
        )
    );
}

static double CM_BenchVector4NormalizeF64(CM_Vector4F64 value)
{
    CM_Vector4F64 result = CM_Vector4_NormalizeF64(value);

    return result.x + result.y + result.z + result.w;
}

/* Vector4 F64 */

static void CM_BenchmarkVector4F64(void)
{
    CM_RUN_BENCHMARK(
        "Vector4 F64 Length",
        CM_Vector4_LengthF64(
            CM_InputVector4F64[i & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector4 F64 Distance",
        CM_Vector4_DistanceF64(
            CM_InputVector4F64[i & CM_BENCH_INPUT_MASK],
            CM_InputVector4F64[(i + 1) & CM_BENCH_INPUT_MASK]
        )
    );

    CM_RUN_BENCHMARK(
        "Vector4 F64 Normalize",
        CM_BenchVector4NormalizeF64(
            CM_InputVector4F64[i & CM_BENCH_INPUT_MASK]
        )
    );
}

/* Main */

int main(void)
{
    printf("\n");
    printf("============================================\n");
    printf("          CosmoMath Benchmark\n");
    printf("============================================\n");

    printf("Iterations per operation: %llu\n\n",
           (unsigned long long)CM_BENCH_ITERATIONS);

    CM_InitializeBenchmarkInputs();

    CM_BenchmarkVector2F32();
    CM_BenchmarkVector2F64();

    CM_BenchmarkVector3F32();
    CM_BenchmarkVector3F64();

    CM_BenchmarkVector4F32();
    CM_BenchmarkVector4F64();

    printf("\nBenchmark sink: %.6f\n", CM_BenchmarkSink);
    printf("============================================\n");

    return 0;
}
