#include <benchmark/benchmark.h>

#include <array>
#include <cstddef>

#include "CosmoMath/Vector/Vector.h"

/* ============================================================
 * Benchmark Configuration
 * ============================================================ */

static constexpr std::size_t kVectorInputCount = 1024;
static constexpr std::size_t kVectorInputMask =
    kVectorInputCount - 1;

/* ============================================================
 * Vector3 Benchmark Input Data
 * ============================================================ */

static std::array<CM_Vector3F32, kVectorInputCount> kVector3InputsF32;
static std::array<CM_Vector3F64, kVectorInputCount> kVector3InputsF64;

/* ============================================================
 * Input Initialization
 * ============================================================ */

static void InitializeVector3BenchmarkInputs()
{
    for (std::size_t i = 0; i < kVectorInputCount; ++i)
    {
        const CM_Float32 x =
            static_cast<CM_Float32>(i * 0.25f - 99.875f);

        const CM_Float32 y =
            static_cast<CM_Float32>(i * 0.125f + 1.0f);

        const CM_Float32 z =
            static_cast<CM_Float32>(i * 0.0625f + 2.0f);

        kVector3InputsF32[i] = { x, y, z };

        kVector3InputsF64[i] = {
            static_cast<CM_Float64>(x),
            static_cast<CM_Float64>(y),
            static_cast<CM_Float64>(z)
        };
    }
}
/* ============================================================
 * Add Benchmarks
 * ============================================================ */

static void BM_Vector3_AddF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_AddF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_AddF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_AddF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Subtract Benchmarks
 * ============================================================ */

static void BM_Vector3_SubtractF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_SubtractF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_SubtractF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_SubtractF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Negate Benchmarks
 * ============================================================ */

static void BM_Vector3_NegateF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_NegateF32(
            kVector3InputsF32[index]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_NegateF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_NegateF64(
            kVector3InputsF64[index]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Multiply Scalar Benchmarks
 * ============================================================ */

static void BM_Vector3_MultiplyScalarF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_MultiplyScalarF32(
            kVector3InputsF32[index],
            2.5f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_MultiplyScalarF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_MultiplyScalarF64(
            kVector3InputsF64[index],
            2.5
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Component-wise Multiply Benchmarks
 * ============================================================ */

static void BM_Vector3_MultiplyF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_MultiplyF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_MultiplyF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_MultiplyF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Divide Scalar Benchmarks
 * ============================================================ */

static void BM_Vector3_DivideScalarF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_DivideScalarF32(
            kVector3InputsF32[index],
            2.5f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_DivideScalarF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_DivideScalarF64(
            kVector3InputsF64[index],
            2.5
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Component-wise Divide Benchmarks
 * ============================================================ */

static void BM_Vector3_DivideF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_DivideF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_DivideF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_DivideF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Dot Benchmarks
 * ============================================================ */

static void BM_Vector3_DotF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_DotF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_DotF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_DotF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Cross Benchmarks
 * ============================================================ */

static void BM_Vector3_CrossF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_CrossF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_CrossF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_CrossF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Length Squared Benchmarks
 * ============================================================ */

static void BM_Vector3_LengthSquaredF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result =
            CM_Vector3_LengthSquaredF32(kVector3InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_LengthSquaredF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result =
            CM_Vector3_LengthSquaredF64(kVector3InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Length Benchmarks
 * ============================================================ */

static void BM_Vector3_LengthF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result =
            CM_Vector3_LengthF32(kVector3InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_LengthF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result =
            CM_Vector3_LengthF64(kVector3InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Distance Benchmarks
 * ============================================================ */

static void BM_Vector3_DistanceF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_DistanceF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_DistanceF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_DistanceF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Normalize Benchmarks
 * ============================================================ */

static void BM_Vector3_NormalizeF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result =
            CM_Vector3_NormalizeF32(kVector3InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_NormalizeF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result =
            CM_Vector3_NormalizeF64(kVector3InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Equals Benchmarks
 * ============================================================ */

static void BM_Vector3_EqualsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_EqualsF32(
            kVector3InputsF32[index],
            kVector3InputsF32[index]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_EqualsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_EqualsF64(
            kVector3InputsF64[index],
            kVector3InputsF64[index]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Not Equals Benchmarks
 * ============================================================ */

static void BM_Vector3_NotEqualsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_NotEqualsF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_NotEqualsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_NotEqualsF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Approximately Equals Benchmarks
 * ============================================================ */

static void BM_Vector3_ApproximatelyEqualsF32(
    benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ApproximatelyEqualsF32(
            kVector3InputsF32[index],
            kVector3InputsF32[index],
            0.0001f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_ApproximatelyEqualsF64(
    benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ApproximatelyEqualsF64(
            kVector3InputsF64[index],
            kVector3InputsF64[index],
            0.0001
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Approximately Not Equals Benchmarks
 * ============================================================ */

static void BM_Vector3_ApproximatelyNotEqualsF32(
    benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ApproximatelyNotEqualsF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount],
            0.0001f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_ApproximatelyNotEqualsF64(
    benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ApproximatelyNotEqualsF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount],
            0.0001
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}


/* ============================================================
 * Lerp Benchmarks
 * ============================================================ */

static void BM_Vector3_LerpF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_LerpF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount],
            0.35f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_LerpF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_LerpF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount],
            0.35
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Nlerp Benchmarks
 * ============================================================ */

static void BM_Vector3_NlerpF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_NlerpF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount],
            0.35f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_NlerpF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_NlerpF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount],
            0.35
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Slerp Benchmarks
 * ============================================================ */

static void BM_Vector3_SlerpF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_SlerpF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount],
            0.35f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_SlerpF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_SlerpF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount],
            0.35
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Reflect Benchmarks
 * ============================================================ */

static void BM_Vector3_ReflectF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ReflectF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_ReflectF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ReflectF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Project Benchmarks
 * ============================================================ */

static void BM_Vector3_ProjectF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ProjectF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_ProjectF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ProjectF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Angle Between Benchmarks
 * ============================================================ */

static void BM_Vector3_AngleBetweenF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_AngleBetweenF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_AngleBetweenF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_AngleBetweenF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Min Benchmarks
 * ============================================================ */

static void BM_Vector3_MinF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_MinF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_MinF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_MinF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Max Benchmarks
 * ============================================================ */

static void BM_Vector3_MaxF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_MaxF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_MaxF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_MaxF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Clamp Benchmarks
 * ============================================================ */

static void BM_Vector3_ClampF32(benchmark::State& state)
{
    std::size_t index = 0;

    const CM_Vector3F32 min = { -50.0f, -50.0f, -50.0f };
    const CM_Vector3F32 max = { 150.0f, 150.0f, 150.0f };

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ClampF32(
            kVector3InputsF32[index],
            min,
            max
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_ClampF64(benchmark::State& state)
{
    std::size_t index = 0;

    const CM_Vector3F64 min = { -50.0, -50.0, -50.0 };
    const CM_Vector3F64 max = { 150.0, 150.0, 150.0 };

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ClampF64(
            kVector3InputsF64[index],
            min,
            max
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Abs Benchmarks
 * ============================================================ */

static void BM_Vector3_AbsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result =
            CM_Vector3_AbsF32(kVector3InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_AbsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result =
            CM_Vector3_AbsF64(kVector3InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Sign Benchmarks
 * ============================================================ */

static void BM_Vector3_SignF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result =
            CM_Vector3_SignF32(kVector3InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_SignF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result =
            CM_Vector3_SignF64(kVector3InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Move Towards Benchmarks
 * ============================================================ */

static void BM_Vector3_MoveTowardsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_MoveTowardsF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount],
            2.5f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_MoveTowardsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_MoveTowardsF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount],
            2.5
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Clamp Magnitude Benchmarks
 * ============================================================ */

static void BM_Vector3_ClampMagnitudeF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ClampMagnitudeF32(
            kVector3InputsF32[index],
            100.0f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_ClampMagnitudeF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_ClampMagnitudeF64(
            kVector3InputsF64[index],
            100.0
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Direction Benchmarks
 * ============================================================ */

static void BM_Vector3_DirectionF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_DirectionF32(
            kVector3InputsF32[index],
            kVector3InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector3_DirectionF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const auto result = CM_Vector3_DirectionF64(
            kVector3InputsF64[index],
            kVector3InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Zero Benchmarks
 * ============================================================ */

static void BM_Vector3_ZeroF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_ZeroF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_ZeroF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_ZeroF64();
        benchmark::DoNotOptimize(result);
    }
}

/* ============================================================
 * One Benchmarks
 * ============================================================ */

static void BM_Vector3_OneF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_OneF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_OneF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_OneF64();
        benchmark::DoNotOptimize(result);
    }
}

/* ============================================================
 * Unit Axis Benchmarks
 * ============================================================ */

static void BM_Vector3_UnitXF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_UnitXF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_UnitXF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_UnitXF64();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_UnitYF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_UnitYF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_UnitYF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_UnitYF64();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_UnitZF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_UnitZF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_UnitZF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_UnitZF64();
        benchmark::DoNotOptimize(result);
    }
}

/* ============================================================
 * Negative Unit Axis Benchmarks
 * ============================================================ */

static void BM_Vector3_NegativeUnitXF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_NegativeUnitXF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_NegativeUnitXF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_NegativeUnitXF64();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_NegativeUnitYF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_NegativeUnitYF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_NegativeUnitYF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_NegativeUnitYF64();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_NegativeUnitZF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_NegativeUnitZF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector3_NegativeUnitZF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const auto result = CM_Vector3_NegativeUnitZF64();
        benchmark::DoNotOptimize(result);
    }
}

/* ============================================================
 * Benchmark Registration
 * ============================================================ */

// Add
BENCHMARK(BM_Vector3_AddF32);
BENCHMARK(BM_Vector3_AddF64);

// Subtract
BENCHMARK(BM_Vector3_SubtractF32);
BENCHMARK(BM_Vector3_SubtractF64);

// Negate
BENCHMARK(BM_Vector3_NegateF32);
BENCHMARK(BM_Vector3_NegateF64);

// Multiply
BENCHMARK(BM_Vector3_MultiplyScalarF32);
BENCHMARK(BM_Vector3_MultiplyScalarF64);
BENCHMARK(BM_Vector3_MultiplyF32);
BENCHMARK(BM_Vector3_MultiplyF64);

// Divide
BENCHMARK(BM_Vector3_DivideScalarF32);
BENCHMARK(BM_Vector3_DivideScalarF64);
BENCHMARK(BM_Vector3_DivideF32);
BENCHMARK(BM_Vector3_DivideF64);

// Dot and Cross
BENCHMARK(BM_Vector3_DotF32);
BENCHMARK(BM_Vector3_DotF64);
BENCHMARK(BM_Vector3_CrossF32);
BENCHMARK(BM_Vector3_CrossF64);

// Geometry
BENCHMARK(BM_Vector3_LengthSquaredF32);
BENCHMARK(BM_Vector3_LengthSquaredF64);
BENCHMARK(BM_Vector3_LengthF32);
BENCHMARK(BM_Vector3_LengthF64);
BENCHMARK(BM_Vector3_DistanceF32);
BENCHMARK(BM_Vector3_DistanceF64);
BENCHMARK(BM_Vector3_NormalizeF32);
BENCHMARK(BM_Vector3_NormalizeF64);

// Comparison
BENCHMARK(BM_Vector3_EqualsF32);
BENCHMARK(BM_Vector3_EqualsF64);
BENCHMARK(BM_Vector3_NotEqualsF32);
BENCHMARK(BM_Vector3_NotEqualsF64);
BENCHMARK(BM_Vector3_ApproximatelyEqualsF32);
BENCHMARK(BM_Vector3_ApproximatelyEqualsF64);
BENCHMARK(BM_Vector3_ApproximatelyNotEqualsF32);
BENCHMARK(BM_Vector3_ApproximatelyNotEqualsF64);

// Interpolation
BENCHMARK(BM_Vector3_LerpF32);
BENCHMARK(BM_Vector3_LerpF64);
BENCHMARK(BM_Vector3_NlerpF32);
BENCHMARK(BM_Vector3_NlerpF64);
BENCHMARK(BM_Vector3_SlerpF32);
BENCHMARK(BM_Vector3_SlerpF64);

// Projection and Angles
BENCHMARK(BM_Vector3_ReflectF32);
BENCHMARK(BM_Vector3_ReflectF64);
BENCHMARK(BM_Vector3_ProjectF32);
BENCHMARK(BM_Vector3_ProjectF64);
BENCHMARK(BM_Vector3_AngleBetweenF32);
BENCHMARK(BM_Vector3_AngleBetweenF64);

// Component Operations
BENCHMARK(BM_Vector3_MinF32);
BENCHMARK(BM_Vector3_MinF64);
BENCHMARK(BM_Vector3_MaxF32);
BENCHMARK(BM_Vector3_MaxF64);
BENCHMARK(BM_Vector3_ClampF32);
BENCHMARK(BM_Vector3_ClampF64);
BENCHMARK(BM_Vector3_AbsF32);
BENCHMARK(BM_Vector3_AbsF64);
BENCHMARK(BM_Vector3_SignF32);
BENCHMARK(BM_Vector3_SignF64);

// Movement
BENCHMARK(BM_Vector3_MoveTowardsF32);
BENCHMARK(BM_Vector3_MoveTowardsF64);
BENCHMARK(BM_Vector3_ClampMagnitudeF32);
BENCHMARK(BM_Vector3_ClampMagnitudeF64);
BENCHMARK(BM_Vector3_DirectionF32);
BENCHMARK(BM_Vector3_DirectionF64);

// Constants
BENCHMARK(BM_Vector3_ZeroF32);
BENCHMARK(BM_Vector3_ZeroF64);
BENCHMARK(BM_Vector3_OneF32);
BENCHMARK(BM_Vector3_OneF64);

BENCHMARK(BM_Vector3_UnitXF32);
BENCHMARK(BM_Vector3_UnitXF64);
BENCHMARK(BM_Vector3_UnitYF32);
BENCHMARK(BM_Vector3_UnitYF64);
BENCHMARK(BM_Vector3_UnitZF32);
BENCHMARK(BM_Vector3_UnitZF64);

BENCHMARK(BM_Vector3_NegativeUnitXF32);
BENCHMARK(BM_Vector3_NegativeUnitXF64);
BENCHMARK(BM_Vector3_NegativeUnitYF32);
BENCHMARK(BM_Vector3_NegativeUnitYF64);
BENCHMARK(BM_Vector3_NegativeUnitZF32);
BENCHMARK(BM_Vector3_NegativeUnitZF64);

/* ============================================================
 * Benchmark Entry Point
 * ============================================================ */

int main(int argc, char** argv)
{
    InitializeVector3BenchmarkInputs();

    benchmark::Initialize(&argc, argv);

    if (benchmark::ReportUnrecognizedArguments(argc, argv))
    {
        return 1;
    }

    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();

    return 0;
}
