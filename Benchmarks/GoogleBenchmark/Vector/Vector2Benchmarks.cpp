
#include <benchmark/benchmark.h>

#include <array>
#include <cstddef>
#include <cstdint>

#include "CosmoMath/Vector/Vector.h"
#include "VectorSIMD.h"
#include "SSE2/VectorSIMDSSE2.h"
#include "Scalar/VectorSIMDScalar.h"

/* ============================================================
 * Benchmark Configuration
 * ============================================================ */

static constexpr std::size_t kVectorInputCount = 1024;

/* ============================================================
 * Vector2 Benchmark Input Data
 * ============================================================ */

static std::array<CM_Vector2F32, kVectorInputCount> kVector2InputsF32;
static std::array<CM_Vector2F64, kVectorInputCount> kVector2InputsF64;

static void InitializeVector2BenchmarkInputs()
{
    for (std::size_t i = 0; i < kVectorInputCount; ++i)
    {
        const CM_Float32 x =
            static_cast<CM_Float32>(i * 0.25f - 99.875f);

        const CM_Float32 y =
            static_cast<CM_Float32>(i * 0.125f + 1.0f);

        kVector2InputsF32[i] = { x, y };

        kVector2InputsF64[i] = {
            static_cast<CM_Float64>(x),
            static_cast<CM_Float64>(y)
        };
    }
}

/* ============================================================
 * Vector2 Basic Arithmetic Benchmarks
 * ============================================================ */

static void BM_Vector2_AddF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_AddF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_AddF32_ScalarBackend(benchmark::State& state)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMDScalar_GetOperations();

    if (operations == nullptr || operations->addVector2F32 == nullptr)
    {
        state.SkipWithError("Scalar backend unavailable");
        return;
    }

    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = operations->addVector2F32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_AddF32_SSE2Backend(benchmark::State& state)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMDSSE2_GetOperations();

    if (operations == nullptr || operations->addVector2F32 == nullptr)
    {
        state.SkipWithError("SSE2 backend unavailable");
        return;
    }

    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = operations->addVector2F32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_AddF32_CachedDispatch(benchmark::State& state)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    if (operations == nullptr || operations->addVector2F32 == nullptr)
    {
        state.SkipWithError("Runtime dispatch unavailable");
        return;
    }

    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = operations->addVector2F32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_GetOperations(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_VectorSIMDOperations* operations =
            CM_VectorSIMD_GetOperations();

        benchmark::DoNotOptimize(operations);
    }
}

BENCHMARK(BM_Vector2_GetOperations);

static void BM_Vector2_AddF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_AddF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_SubtractF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_SubtractF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_SubtractF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_SubtractF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_NegateF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result =
            CM_Vector2_NegateF32(kVector2InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_NegateF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result =
            CM_Vector2_NegateF64(kVector2InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_MultiplyScalarF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result =
            CM_Vector2_MultiplyScalarF32(
                kVector2InputsF32[index], 2.5f);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_MultiplyScalarF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result =
            CM_Vector2_MultiplyScalarF64(
                kVector2InputsF64[index], 2.5);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_MultiplyF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_MultiplyF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_MultiplyF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_MultiplyF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_DivideScalarF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result =
            CM_Vector2_DivideScalarF32(
                kVector2InputsF32[index], 2.5f);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_DivideScalarF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result =
            CM_Vector2_DivideScalarF64(
                kVector2InputsF64[index], 2.5);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_DivideF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_DivideF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_DivideF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_DivideF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Dot and Cross Benchmarks
 * ============================================================ */

static void BM_Vector2_DotF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 result = CM_Vector2_DotF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_DotF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 result = CM_Vector2_DotF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_CrossF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 result = CM_Vector2_CrossF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_CrossF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 result = CM_Vector2_CrossF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Magnitude Benchmarks
 * ============================================================ */

static void BM_Vector2_LengthSquaredF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 result =
            CM_Vector2_LengthSquaredF32(kVector2InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_LengthSquaredF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 result =
            CM_Vector2_LengthSquaredF64(kVector2InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_LengthF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 result =
            CM_Vector2_LengthF32(kVector2InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_LengthF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 result =
            CM_Vector2_LengthF64(kVector2InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_DistanceF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 result = CM_Vector2_DistanceF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_DistanceF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 result = CM_Vector2_DistanceF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_NormalizeF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result =
            CM_Vector2_NormalizeF32(kVector2InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_NormalizeF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result =
            CM_Vector2_NormalizeF64(kVector2InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Comparison Benchmarks
 * ============================================================ */

static void BM_Vector2_EqualsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const bool result = CM_Vector2_EqualsF32(
            kVector2InputsF32[index],
            kVector2InputsF32[index]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_EqualsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const bool result = CM_Vector2_EqualsF64(
            kVector2InputsF64[index],
            kVector2InputsF64[index]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_NotEqualsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const bool result = CM_Vector2_NotEqualsF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_NotEqualsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const bool result = CM_Vector2_NotEqualsF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_ApproximatelyEqualsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const bool result = CM_Vector2_ApproximatelyEqualsF32(
            kVector2InputsF32[index],
            kVector2InputsF32[index],
            0.0001f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_ApproximatelyEqualsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const bool result = CM_Vector2_ApproximatelyEqualsF64(
            kVector2InputsF64[index],
            kVector2InputsF64[index],
            0.0001
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_ApproximatelyNotEqualsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const bool result = CM_Vector2_ApproximatelyNotEqualsF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount],
            0.0001f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_ApproximatelyNotEqualsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const bool result = CM_Vector2_ApproximatelyNotEqualsF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount],
            0.0001
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Interpolation Benchmarks
 * ============================================================ */

static void BM_Vector2_LerpF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_LerpF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount],
            0.35f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_LerpF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_LerpF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount],
            0.35
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Nlerp Benchmarks
 * ============================================================ */

static void BM_Vector2_NlerpF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_NlerpF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount],
            0.35f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_NlerpF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_NlerpF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount],
            0.35
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_SlerpF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_SlerpF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount],
            0.35f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_SlerpF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_SlerpF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount],
            0.35
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Reflection Benchmarks
 * ============================================================ */

static void BM_Vector2_ReflectF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_ReflectF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_ReflectF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_ReflectF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Projection Benchmarks
 * ============================================================ */

static void BM_Vector2_ProjectF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_ProjectF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_ProjectF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_ProjectF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Angle Benchmarks
 * ============================================================ */

static void BM_Vector2_AngleBetweenF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 result = CM_Vector2_AngleBetweenF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_AngleBetweenF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 result = CM_Vector2_AngleBetweenF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_SignedAngleF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 result = CM_Vector2_SignedAngleF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_SignedAngleF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 result = CM_Vector2_SignedAngleF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Perpendicular Benchmarks
 * ============================================================ */

static void BM_Vector2_PerpendicularF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result =
            CM_Vector2_PerpendicularF32(kVector2InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_PerpendicularF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result =
            CM_Vector2_PerpendicularF64(kVector2InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Rotation Benchmarks
 * ============================================================ */

static void BM_Vector2_RotateF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_RotateF32(
            kVector2InputsF32[index],
            0.78539816339f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_RotateF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_RotateF64(
            kVector2InputsF64[index],
            0.7853981633974483
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Min / Max Benchmarks
 * ============================================================ */

static void BM_Vector2_MinF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_MinF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_MinF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_MinF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_MaxF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_MaxF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_MaxF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_MaxF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Clamp Benchmarks
 * ============================================================ */

static void BM_Vector2_ClampF32(benchmark::State& state)
{
    std::size_t index = 0;

    const CM_Vector2F32 min = { -50.0f, -50.0f };
    const CM_Vector2F32 max = { 150.0f, 150.0f };

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_ClampF32(
            kVector2InputsF32[index], min, max
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_ClampF64(benchmark::State& state)
{
    std::size_t index = 0;

    const CM_Vector2F64 min = { -50.0, -50.0 };
    const CM_Vector2F64 max = { 150.0, 150.0 };

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_ClampF64(
            kVector2InputsF64[index], min, max
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Abs / Sign Benchmarks
 * ============================================================ */

static void BM_Vector2_AbsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result =
            CM_Vector2_AbsF32(kVector2InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_AbsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result =
            CM_Vector2_AbsF64(kVector2InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_SignF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result =
            CM_Vector2_SignF32(kVector2InputsF32[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_SignF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result =
            CM_Vector2_SignF64(kVector2InputsF64[index]);

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Movement Benchmarks
 * ============================================================ */

static void BM_Vector2_MoveTowardsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_MoveTowardsF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount],
            2.5f
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_MoveTowardsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_MoveTowardsF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount],
            2.5
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_ClampMagnitudeF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result =
            CM_Vector2_ClampMagnitudeF32(
                kVector2InputsF32[index], 100.0f
            );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_ClampMagnitudeF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result =
            CM_Vector2_ClampMagnitudeF64(
                kVector2InputsF64[index], 100.0
            );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_DirectionF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_DirectionF32(
            kVector2InputsF32[index],
            kVector2InputsF32[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

static void BM_Vector2_DirectionF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_DirectionF64(
            kVector2InputsF64[index],
            kVector2InputsF64[(index + 1) % kVectorInputCount]
        );

        benchmark::DoNotOptimize(result);
        index = (index + 1) % kVectorInputCount;
    }
}

/* ============================================================
 * Vector2 Constant Benchmarks
 * ============================================================ */

static void BM_Vector2_ZeroF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_ZeroF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_ZeroF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_ZeroF64();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_OneF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_OneF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_OneF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_OneF64();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_UnitX_F32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_UnitXF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_UnitX_F64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_UnitXF64();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_UnitY_F32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_UnitYF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_UnitY_F64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_UnitYF64();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_NegativeUnitX_F32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_NegativeUnitXF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_NegativeUnitX_F64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_NegativeUnitXF64();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_NegativeUnitY_F32(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F32 result = CM_Vector2_NegativeUnitYF32();
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Vector2_NegativeUnitY_F64(benchmark::State& state)
{
    for (auto _ : state)
    {
        const CM_Vector2F64 result = CM_Vector2_NegativeUnitYF64();
        benchmark::DoNotOptimize(result);
    }
}

/* ============================================================
 * Vector2 Benchmark Registration
 * ============================================================ */

BENCHMARK(BM_Vector2_AddF32);
BENCHMARK(BM_Vector2_AddF32_ScalarBackend);
BENCHMARK(BM_Vector2_AddF32_SSE2Backend);
BENCHMARK(BM_Vector2_AddF32_CachedDispatch);
BENCHMARK(BM_Vector2_AddF64);

BENCHMARK(BM_Vector2_SubtractF32);
BENCHMARK(BM_Vector2_SubtractF64);

BENCHMARK(BM_Vector2_NegateF32);
BENCHMARK(BM_Vector2_NegateF64);

BENCHMARK(BM_Vector2_MultiplyScalarF32);
BENCHMARK(BM_Vector2_MultiplyScalarF64);

BENCHMARK(BM_Vector2_MultiplyF32);
BENCHMARK(BM_Vector2_MultiplyF64);

BENCHMARK(BM_Vector2_DivideScalarF32);
BENCHMARK(BM_Vector2_DivideScalarF64);

BENCHMARK(BM_Vector2_DivideF32);
BENCHMARK(BM_Vector2_DivideF64);

BENCHMARK(BM_Vector2_DotF32);
BENCHMARK(BM_Vector2_DotF64);

BENCHMARK(BM_Vector2_CrossF32);
BENCHMARK(BM_Vector2_CrossF64);

BENCHMARK(BM_Vector2_LengthSquaredF32);
BENCHMARK(BM_Vector2_LengthSquaredF64);

BENCHMARK(BM_Vector2_LengthF32);
BENCHMARK(BM_Vector2_LengthF64);

BENCHMARK(BM_Vector2_DistanceF32);
BENCHMARK(BM_Vector2_DistanceF64);

BENCHMARK(BM_Vector2_NormalizeF32);
BENCHMARK(BM_Vector2_NormalizeF64);

BENCHMARK(BM_Vector2_EqualsF32);
BENCHMARK(BM_Vector2_EqualsF64);

BENCHMARK(BM_Vector2_NotEqualsF32);
BENCHMARK(BM_Vector2_NotEqualsF64);

BENCHMARK(BM_Vector2_ApproximatelyEqualsF32);
BENCHMARK(BM_Vector2_ApproximatelyEqualsF64);

BENCHMARK(BM_Vector2_ApproximatelyNotEqualsF32);
BENCHMARK(BM_Vector2_ApproximatelyNotEqualsF64);

BENCHMARK(BM_Vector2_LerpF32);
BENCHMARK(BM_Vector2_LerpF64);

BENCHMARK(BM_Vector2_NlerpF32);
BENCHMARK(BM_Vector2_NlerpF64);

BENCHMARK(BM_Vector2_SlerpF32);
BENCHMARK(BM_Vector2_SlerpF64);

BENCHMARK(BM_Vector2_ReflectF32);
BENCHMARK(BM_Vector2_ReflectF64);

BENCHMARK(BM_Vector2_ProjectF32);
BENCHMARK(BM_Vector2_ProjectF64);

BENCHMARK(BM_Vector2_AngleBetweenF32);
BENCHMARK(BM_Vector2_AngleBetweenF64);

BENCHMARK(BM_Vector2_SignedAngleF32);
BENCHMARK(BM_Vector2_SignedAngleF64);

BENCHMARK(BM_Vector2_PerpendicularF32);
BENCHMARK(BM_Vector2_PerpendicularF64);

BENCHMARK(BM_Vector2_RotateF32);
BENCHMARK(BM_Vector2_RotateF64);

BENCHMARK(BM_Vector2_MinF32);
BENCHMARK(BM_Vector2_MinF64);

BENCHMARK(BM_Vector2_MaxF32);
BENCHMARK(BM_Vector2_MaxF64);

BENCHMARK(BM_Vector2_ClampF32);
BENCHMARK(BM_Vector2_ClampF64);

BENCHMARK(BM_Vector2_AbsF32);
BENCHMARK(BM_Vector2_AbsF64);

BENCHMARK(BM_Vector2_SignF32);
BENCHMARK(BM_Vector2_SignF64);

BENCHMARK(BM_Vector2_MoveTowardsF32);
BENCHMARK(BM_Vector2_MoveTowardsF64);

BENCHMARK(BM_Vector2_ClampMagnitudeF32);
BENCHMARK(BM_Vector2_ClampMagnitudeF64);

BENCHMARK(BM_Vector2_DirectionF32);
BENCHMARK(BM_Vector2_DirectionF64);

BENCHMARK(BM_Vector2_ZeroF32);
BENCHMARK(BM_Vector2_ZeroF64);

BENCHMARK(BM_Vector2_OneF32);
BENCHMARK(BM_Vector2_OneF64);

BENCHMARK(BM_Vector2_UnitX_F32);
BENCHMARK(BM_Vector2_UnitX_F64);
BENCHMARK(BM_Vector2_UnitY_F32);
BENCHMARK(BM_Vector2_UnitY_F64);

BENCHMARK(BM_Vector2_NegativeUnitX_F32);
BENCHMARK(BM_Vector2_NegativeUnitX_F64);

BENCHMARK(BM_Vector2_NegativeUnitY_F32);
BENCHMARK(BM_Vector2_NegativeUnitY_F64);

/* ============================================================
 * Vector2 Benchmark Entry Point
 * ============================================================ */

int main(int argc, char** argv)
{
    InitializeVector2BenchmarkInputs();

    benchmark::Initialize(&argc, argv);

    if (benchmark::ReportUnrecognizedArguments(argc, argv))
    {
        return 1;
    }

    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();

    return 0;
}
