
#include <benchmark/benchmark.h>

#include <array>
#include <cstdint>
#include <cstddef>
#include <limits>

#include "CosmoMath/Scalar/Scalar.h"

/* ============================================================
 * Benchmark Input Data
 * ============================================================ */

// Normal finite inputs for arithmetic benchmarks.
static std::array<CM_Float32, 8> kScalarFiniteInputsF32;
static std::array<CM_Float64, 8> kScalarFiniteInputsF64;

// Special floating-point inputs for classification benchmarks.
static std::array<CM_Float32, 8> kScalarSpecialInputsF32;
static std::array<CM_Float64, 8> kScalarSpecialInputsF64;

/* ============================================================
 * Min Edge-Case Benchmark Inputs
 * ============================================================ */

static const CM_Float32 kMinEqualF32[2] = { 5.0f, 5.0f };
static const CM_Float64 kMinEqualF64[2] = { 5.0, 5.0 };

static const CM_Float32 kMinSignedZeroF32[2] = { 0.0f, -0.0f };
static const CM_Float64 kMinSignedZeroF64[2] = { 0.0, -0.0 };

static const CM_Float32 kMinNaNF32[2] = {
    std::numeric_limits<CM_Float32>::quiet_NaN(), 5.0f
};

static const CM_Float64 kMinNaNF64[2] = {
    std::numeric_limits<CM_Float64>::quiet_NaN(), 5.0
};

/* ============================================================
 * Max Edge-Case Benchmark Inputs
 * ============================================================ */

static const CM_Float32 kMaxEqualF32[2] = { 5.0f, 5.0f };
static const CM_Float64 kMaxEqualF64[2] = { 5.0, 5.0 };

static const CM_Float32 kMaxSignedZeroF32[2] = { 0.0f, -0.0f };
static const CM_Float64 kMaxSignedZeroF64[2] = { 0.0, -0.0 };

static const CM_Float32 kMaxNaNF32[2] = {
    std::numeric_limits<CM_Float32>::quiet_NaN(), 5.0f
};

static const CM_Float64 kMaxNaNF64[2] = {
    std::numeric_limits<CM_Float64>::quiet_NaN(), 5.0
};

static void InitializeScalarBenchmarkInputs()
{
    for (std::size_t i = 0; i < 8; ++i)
    {
        const CM_Float32 value =
            static_cast<CM_Float32>(i * 5.25f - 18.0f);

        kScalarFiniteInputsF32[i] = value;
        kScalarFiniteInputsF64[i] =
            static_cast<CM_Float64>(value);
    }

    kScalarSpecialInputsF32 = kScalarFiniteInputsF32;
    kScalarSpecialInputsF64 = kScalarFiniteInputsF64;

    kScalarSpecialInputsF32[2] = 0.0f;
    kScalarSpecialInputsF32[3] = -0.0f;

    kScalarSpecialInputsF64[2] = 0.0;
    kScalarSpecialInputsF64[3] = -0.0;

    kScalarSpecialInputsF32[4] =
        std::numeric_limits<CM_Float32>::infinity();

    kScalarSpecialInputsF32[5] =
        -std::numeric_limits<CM_Float32>::infinity();

    kScalarSpecialInputsF32[6] =
        std::numeric_limits<CM_Float32>::quiet_NaN();

    kScalarSpecialInputsF64[4] =
        std::numeric_limits<CM_Float64>::infinity();

    kScalarSpecialInputsF64[5] =
        -std::numeric_limits<CM_Float64>::infinity();

    kScalarSpecialInputsF64[6] =
        std::numeric_limits<CM_Float64>::quiet_NaN();
}

static void BM_Scalar_MinEqualF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_MinF32(
            kMinEqualF32[0],
            kMinEqualF32[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MinEqualF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_MinF64(
            kMinEqualF64[0],
            kMinEqualF64[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MaxEqualF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_MaxF32(
            kMaxEqualF32[0],
            kMaxEqualF32[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MaxEqualF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_MaxF64(
            kMaxEqualF64[0],
            kMaxEqualF64[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MinSignedZeroF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_MinF32(
            kMinSignedZeroF32[0],
            kMinSignedZeroF32[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MinSignedZeroF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_MinF64(
            kMinSignedZeroF64[0],
            kMinSignedZeroF64[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MaxSignedZeroF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_MaxF32(
            kMaxSignedZeroF32[0],
            kMaxSignedZeroF32[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MaxSignedZeroF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_MaxF64(
            kMaxSignedZeroF64[0],
            kMaxSignedZeroF64[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MinNaNF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_MinF32(
            kMinNaNF32[0],
            kMinNaNF32[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MinNaNF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_MinF64(
            kMinNaNF64[0],
            kMinNaNF64[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MaxNaNF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_MaxF32(
            kMaxNaNF32[0],
            kMaxNaNF32[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MaxNaNF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_MaxF64(
            kMaxNaNF64[0],
            kMaxNaNF64[1]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MinNaNSecondF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_MinF32(
            kMinNaNF32[1],
            kMinNaNF32[0]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MinNaNSecondF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_MinF64(
            kMinNaNF64[1],
            kMinNaNF64[0]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MaxNaNSecondF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_MaxF32(
            kMaxNaNF32[1],
            kMaxNaNF32[0]
        );

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_MaxNaNSecondF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_MaxF64(
            kMaxNaNF64[1],
            kMaxNaNF64[0]
        );

        benchmark::DoNotOptimize(result);
    }
}

/* ============================================================
 * Min
 * ============================================================ */


static void BM_Scalar_MinF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 a = kScalarFiniteInputsF32[index];
        const CM_Float32 b = kScalarFiniteInputsF32[(index + 1) % kScalarFiniteInputsF32.size()];

        CM_Float32 result = CM_Scalar_MinF32(a, b);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarFiniteInputsF32.size();
    }
}

static void BM_Scalar_MinF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 a = kScalarFiniteInputsF64[index];
        const CM_Float64 b = kScalarFiniteInputsF64[(index + 1) % kScalarFiniteInputsF64.size()];

        CM_Float64 result = CM_Scalar_MinF64(a, b);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarFiniteInputsF64.size();
    }
}


/* ============================================================
 * Max
 * ============================================================ */


static void BM_Scalar_MaxF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 a = kScalarFiniteInputsF32[index];
        const CM_Float32 b = kScalarFiniteInputsF32[(index + 1) % kScalarFiniteInputsF32.size()];

        CM_Float32 result = CM_Scalar_MaxF32(a, b);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarFiniteInputsF32.size();
    }
}

static void BM_Scalar_MaxF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 a = kScalarFiniteInputsF64[index];
        const CM_Float64 b = kScalarFiniteInputsF64[(index + 1) % kScalarFiniteInputsF64.size()];

        CM_Float64 result = CM_Scalar_MaxF64(a, b);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarFiniteInputsF64.size();
    }
}

/* ============================================================
 * Clamp
 * ============================================================ */


static void BM_Scalar_ClampF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        CM_Float32 value = kScalarFiniteInputsF32[index];

        benchmark::DoNotOptimize(value);

        CM_Float32 result = CM_Scalar_ClampF32(value, -10.0f, 10.0f);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarFiniteInputsF32.size();
    }
}

static void BM_Scalar_ClampF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        CM_Float64 value = kScalarFiniteInputsF64[index];

        benchmark::DoNotOptimize(value);

        CM_Float64 result = CM_Scalar_ClampF64(value, -10.0, 10.0);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarFiniteInputsF64.size();
    }
}

static const CM_Float32 kClampAboveMaxF32 = 15.0f;
static const CM_Float64 kClampAboveMaxF64 = 15.0;

static void BM_Scalar_ClampAboveMaxF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            kClampAboveMaxF32, -10.0f, 10.0f);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampAboveMaxF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            kClampAboveMaxF64, -10.0, 10.0);

        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kClampEqualBoundsF32 = 5.0f;
static const CM_Float64 kClampEqualBoundsF64 = 5.0;

static void BM_Scalar_ClampEqualBoundsF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            8.0f, kClampEqualBoundsF32, kClampEqualBoundsF32);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampEqualBoundsF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            8.0, kClampEqualBoundsF64, kClampEqualBoundsF64);

        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kClampInvalidMinF32 = 10.0f;
static const CM_Float32 kClampInvalidMaxF32 = -10.0f;

static const CM_Float64 kClampInvalidMinF64 = 10.0;
static const CM_Float64 kClampInvalidMaxF64 = -10.0;

static void BM_Scalar_ClampInvalidRangeF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            5.0f, kClampInvalidMinF32, kClampInvalidMaxF32);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampInvalidRangeF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            5.0, kClampInvalidMinF64, kClampInvalidMaxF64);

        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kClampNaNF32 = std::numeric_limits<CM_Float32>::quiet_NaN();

static const CM_Float64 kClampNaNF64 = std::numeric_limits<CM_Float64>::quiet_NaN();

static void BM_Scalar_ClampNaNF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            kClampNaNF32, -10.0f, 10.0f);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampNaNF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            kClampNaNF64, -10.0, 10.0);

        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kClampPositiveInfF32 = std::numeric_limits<CM_Float32>::infinity();

static const CM_Float64 kClampPositiveInfF64 = std::numeric_limits<CM_Float64>::infinity();

static void BM_Scalar_ClampPositiveInfF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            kClampPositiveInfF32, -10.0f, 10.0f);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampPositiveInfF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            kClampPositiveInfF64, -10.0, 10.0);

        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kClampNegativeInfF32 = -std::numeric_limits<CM_Float32>::infinity();

static const CM_Float64 kClampNegativeInfF64 = -std::numeric_limits<CM_Float64>::infinity();

static void BM_Scalar_ClampNegativeInfF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            kClampNegativeInfF32, -10.0f, 10.0f);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampNegativeInfF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            kClampNegativeInfF64, -10.0, 10.0);

        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kClampInRangeF32 = 5.0f;
static const CM_Float64 kClampInRangeF64 = 5.0;

static void BM_Scalar_ClampInRangeF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            kClampInRangeF32, -10.0f, 10.0f);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampInRangeF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            kClampInRangeF64, -10.0, 10.0);

        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kClampBelowMinF32 = -15.0f;
static const CM_Float64 kClampBelowMinF64 = -15.0;

static void BM_Scalar_ClampBelowMinF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            kClampBelowMinF32, -10.0f, 10.0f);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampBelowMinF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            kClampBelowMinF64, -10.0, 10.0);

        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kClampInfiniteMinF32 = -std::numeric_limits<CM_Float32>::infinity();

static const CM_Float32 kClampInfiniteMaxF32 = std::numeric_limits<CM_Float32>::infinity();

static const CM_Float64 kClampInfiniteMinF64 = -std::numeric_limits<CM_Float64>::infinity();

static const CM_Float64 kClampInfiniteMaxF64 = std::numeric_limits<CM_Float64>::infinity();

static void BM_Scalar_ClampInfiniteBoundsF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            5.0f,
            kClampInfiniteMinF32,
            kClampInfiniteMaxF32);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampInfiniteBoundsF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            5.0,
            kClampInfiniteMinF64,
            kClampInfiniteMaxF64);

        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kClampPositiveInfInputF32 = std::numeric_limits<CM_Float32>::infinity();

static const CM_Float64 kClampPositiveInfInputF64 = std::numeric_limits<CM_Float64>::infinity();

static void BM_Scalar_ClampPositiveInfInputInfiniteBoundsF32(
    benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            kClampPositiveInfInputF32,
            kClampInfiniteMinF32,
            kClampInfiniteMaxF32);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampPositiveInfInputInfiniteBoundsF64(
    benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            kClampPositiveInfInputF64,
            kClampInfiniteMinF64,
            kClampInfiniteMaxF64);

        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kClampNegativeInfInputF32 = -std::numeric_limits<CM_Float32>::infinity();

static const CM_Float64 kClampNegativeInfInputF64 = -std::numeric_limits<CM_Float64>::infinity();

static void BM_Scalar_ClampNegativeInfInputInfiniteBoundsF32(
    benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_ClampF32(
            kClampNegativeInfInputF32,
            kClampInfiniteMinF32,
            kClampInfiniteMaxF32);

        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_ClampNegativeInfInputInfiniteBoundsF64(
    benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_ClampF64(
            kClampNegativeInfInputF64,
            kClampInfiniteMinF64,
            kClampInfiniteMaxF64);

        benchmark::DoNotOptimize(result);
    }
}

/* ============================================================
 * Absolute Value
 * ============================================================ */

static void BM_Scalar_AbsF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        CM_Float32 value = kScalarFiniteInputsF32[index];

        benchmark::DoNotOptimize(value);

        CM_Float32 result = CM_Scalar_AbsF32(value);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarFiniteInputsF32.size();
    }
}

static void BM_Scalar_AbsF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        CM_Float64 value = kScalarFiniteInputsF64[index];

        benchmark::DoNotOptimize(value);

        CM_Float64 result = CM_Scalar_AbsF64(value);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarFiniteInputsF64.size();
    }
}

static const CM_Float32 kAbsPositiveF32 = 15.5f;
static const CM_Float32 kAbsNegativeF32 = -15.5f;

static const CM_Float64 kAbsPositiveF64 = 15.5;
static const CM_Float64 kAbsNegativeF64 = -15.5;

static void BM_Scalar_AbsPositiveF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_AbsF32(kAbsPositiveF32);
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_AbsNegativeF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_AbsF32(kAbsNegativeF32);
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_AbsPositiveF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_AbsF64(kAbsPositiveF64);
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_AbsNegativeF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_AbsF64(kAbsNegativeF64);
        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kAbsPositiveZeroF32 = 0.0f;
static const CM_Float32 kAbsNegativeZeroF32 = -0.0f;

static const CM_Float64 kAbsPositiveZeroF64 = 0.0;
static const CM_Float64 kAbsNegativeZeroF64 = -0.0;

static void BM_Scalar_AbsPositiveZeroF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_AbsF32(kAbsPositiveZeroF32);
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_AbsNegativeZeroF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_AbsF32(kAbsNegativeZeroF32);
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_AbsPositiveZeroF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_AbsF64(kAbsPositiveZeroF64);
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_AbsNegativeZeroF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_AbsF64(kAbsNegativeZeroF64);
        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kAbsPositiveInfF32 =
    std::numeric_limits<CM_Float32>::infinity();

static const CM_Float32 kAbsNegativeInfF32 =
    -std::numeric_limits<CM_Float32>::infinity();

static const CM_Float64 kAbsPositiveInfF64 =
    std::numeric_limits<CM_Float64>::infinity();

static const CM_Float64 kAbsNegativeInfF64 =
    -std::numeric_limits<CM_Float64>::infinity();

static void BM_Scalar_AbsPositiveInfF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_AbsF32(kAbsPositiveInfF32);
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_AbsNegativeInfF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_AbsF32(kAbsNegativeInfF32);
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_AbsPositiveInfF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_AbsF64(kAbsPositiveInfF64);
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_AbsNegativeInfF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_AbsF64(kAbsNegativeInfF64);
        benchmark::DoNotOptimize(result);
    }
}

static const CM_Float32 kAbsNaNF32 = std::numeric_limits<CM_Float32>::quiet_NaN();

static const CM_Float64 kAbsNaNF64 = std::numeric_limits<CM_Float64>::quiet_NaN();

static void BM_Scalar_AbsNaNF32(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float32 result = CM_Scalar_AbsF32(kAbsNaNF32);
        benchmark::DoNotOptimize(result);
    }
}

static void BM_Scalar_AbsNaNF64(benchmark::State& state)
{
    for (auto _ : state)
    {
        CM_Float64 result = CM_Scalar_AbsF64(kAbsNaNF64);
        benchmark::DoNotOptimize(result);
    }
}

/* ============================================================
 * Linear Interpolation
 * ============================================================ */


static void BM_Scalar_LerpF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        CM_Float32 a = kScalarFiniteInputsF32[index];
        CM_Float32 b = kScalarFiniteInputsF32[(index + 2) % kScalarFiniteInputsF32.size()];
        CM_Float32 t = (index % 4) * 0.5f - 0.5f;

        CM_Float32 result = CM_Scalar_LerpF32(a, b, t);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarFiniteInputsF32.size();
    }
}

static void BM_Scalar_LerpF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        CM_Float64 a = kScalarFiniteInputsF64[index];
        CM_Float64 b = kScalarFiniteInputsF64[(index + 2) % kScalarFiniteInputsF64.size()];
        CM_Float64 t = (index % 4) * 0.5 - 0.5;

        CM_Float64 result = CM_Scalar_LerpF64(a, b, t);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarFiniteInputsF64.size();
    }
}

static void BM_Scalar_LerpF32_SameSign(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 a = kScalarFiniteInputsF32[index];
        const CM_Float32 b = kScalarFiniteInputsF32[(index + 2) % 4];

        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(b);

        const CM_Float32 result = CM_Scalar_LerpF32(a, b, 0.5f);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % 4;
    }
}

static void BM_Scalar_LerpF32_OppositeSign(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float32 a = kScalarFiniteInputsF32[index + 4];
        const CM_Float32 b = kScalarFiniteInputsF32[index];

        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(b);

        const CM_Float32 result = CM_Scalar_LerpF32(a, b, 0.5f);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % 4;
    }
}

static void BM_Scalar_LerpF64_SameSign(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 a = kScalarFiniteInputsF64[index];
        const CM_Float64 b = kScalarFiniteInputsF64[(index + 2) % 4];

        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(b);

        const CM_Float64 result = CM_Scalar_LerpF64(a, b, 0.5);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % 4;

    }
}

static void BM_Scalar_LerpF64_OppositeSign(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        const CM_Float64 a = kScalarFiniteInputsF64[index + 4];
        const CM_Float64 b = kScalarFiniteInputsF64[index];

        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(b);

        const CM_Float64 result = CM_Scalar_LerpF64(a, b, 0.5);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % 4;
    }
}

/* ============================================================
 * Is Finite
 * ============================================================ */


static void BM_Scalar_IsFiniteF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        CM_Float32 value = kScalarSpecialInputsF32[index];

        benchmark::DoNotOptimize(value);

        bool result = CM_Scalar_IsFiniteF32(value);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarSpecialInputsF32.size();
    }
}

static void BM_Scalar_IsFiniteF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        CM_Float64 value = kScalarSpecialInputsF64[index];

        benchmark::DoNotOptimize(value);

        bool result = CM_Scalar_IsFiniteF64(value);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarSpecialInputsF64.size();
    }
}

/* ============================================================
 * Is NaN
 * ============================================================ */


static void BM_Scalar_IsNaNF32(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        CM_Float32 value = kScalarSpecialInputsF32[index];

        benchmark::DoNotOptimize(value);

        bool result = CM_Scalar_IsNaNF32(value);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarSpecialInputsF32.size();
    }
}

static void BM_Scalar_IsNaNF64(benchmark::State& state)
{
    std::size_t index = 0;

    for (auto _ : state)
    {
        CM_Float64 value = kScalarSpecialInputsF64[index];

        benchmark::DoNotOptimize(value);

        bool result = CM_Scalar_IsNaNF64(value);

        benchmark::DoNotOptimize(result);

        index = (index + 1) % kScalarSpecialInputsF64.size();
    }
}

/* ============================================================
 * Benchmark Registration
 * ============================================================ */

BENCHMARK(BM_Scalar_MinEqualF32);
BENCHMARK(BM_Scalar_MinEqualF64);

BENCHMARK(BM_Scalar_MaxEqualF32);
BENCHMARK(BM_Scalar_MaxEqualF64);

BENCHMARK(BM_Scalar_MinSignedZeroF32);
BENCHMARK(BM_Scalar_MinSignedZeroF64);

BENCHMARK(BM_Scalar_MaxSignedZeroF32);
BENCHMARK(BM_Scalar_MaxSignedZeroF64);

BENCHMARK(BM_Scalar_MinNaNF32);
BENCHMARK(BM_Scalar_MinNaNF64);

BENCHMARK(BM_Scalar_MaxNaNF32);
BENCHMARK(BM_Scalar_MaxNaNF64);

BENCHMARK(BM_Scalar_MinNaNSecondF32);
BENCHMARK(BM_Scalar_MinNaNSecondF64);

BENCHMARK(BM_Scalar_MaxNaNSecondF32);
BENCHMARK(BM_Scalar_MaxNaNSecondF64);

BENCHMARK(BM_Scalar_MinF32);
BENCHMARK(BM_Scalar_MinF64);

BENCHMARK(BM_Scalar_MaxF32);
BENCHMARK(BM_Scalar_MaxF64);

BENCHMARK(BM_Scalar_ClampF32);
BENCHMARK(BM_Scalar_ClampF64);

BENCHMARK(BM_Scalar_ClampInRangeF32);
BENCHMARK(BM_Scalar_ClampInRangeF64);

BENCHMARK(BM_Scalar_ClampBelowMinF32);
BENCHMARK(BM_Scalar_ClampBelowMinF64);

BENCHMARK(BM_Scalar_ClampAboveMaxF32);
BENCHMARK(BM_Scalar_ClampAboveMaxF64);

BENCHMARK(BM_Scalar_ClampEqualBoundsF32);
BENCHMARK(BM_Scalar_ClampEqualBoundsF64);

BENCHMARK(BM_Scalar_ClampInvalidRangeF32);
BENCHMARK(BM_Scalar_ClampInvalidRangeF64);

BENCHMARK(BM_Scalar_ClampNaNF32);
BENCHMARK(BM_Scalar_ClampNaNF64);

BENCHMARK(BM_Scalar_ClampPositiveInfF32);
BENCHMARK(BM_Scalar_ClampPositiveInfF64);

BENCHMARK(BM_Scalar_ClampNegativeInfF32);
BENCHMARK(BM_Scalar_ClampNegativeInfF64);

BENCHMARK(BM_Scalar_ClampInfiniteBoundsF32);
BENCHMARK(BM_Scalar_ClampInfiniteBoundsF64);

BENCHMARK(BM_Scalar_ClampPositiveInfInputInfiniteBoundsF32);
BENCHMARK(BM_Scalar_ClampPositiveInfInputInfiniteBoundsF64);

BENCHMARK(BM_Scalar_ClampNegativeInfInputInfiniteBoundsF32);
BENCHMARK(BM_Scalar_ClampNegativeInfInputInfiniteBoundsF64);

BENCHMARK(BM_Scalar_AbsF32);
BENCHMARK(BM_Scalar_AbsF64);

BENCHMARK(BM_Scalar_AbsPositiveF32);
BENCHMARK(BM_Scalar_AbsNegativeF32);

BENCHMARK(BM_Scalar_AbsPositiveF64);
BENCHMARK(BM_Scalar_AbsNegativeF64);

BENCHMARK(BM_Scalar_AbsPositiveZeroF32);
BENCHMARK(BM_Scalar_AbsNegativeZeroF32);

BENCHMARK(BM_Scalar_AbsPositiveZeroF64);
BENCHMARK(BM_Scalar_AbsNegativeZeroF64);

BENCHMARK(BM_Scalar_AbsPositiveInfF32);
BENCHMARK(BM_Scalar_AbsNegativeInfF32);

BENCHMARK(BM_Scalar_AbsPositiveInfF64);
BENCHMARK(BM_Scalar_AbsNegativeInfF64);

BENCHMARK(BM_Scalar_AbsNaNF32);
BENCHMARK(BM_Scalar_AbsNaNF64);

BENCHMARK(BM_Scalar_LerpF32);
BENCHMARK(BM_Scalar_LerpF64);

BENCHMARK(BM_Scalar_LerpF32_SameSign);
BENCHMARK(BM_Scalar_LerpF32_OppositeSign);

BENCHMARK(BM_Scalar_LerpF64_SameSign);
BENCHMARK(BM_Scalar_LerpF64_OppositeSign);

BENCHMARK(BM_Scalar_IsFiniteF32);
BENCHMARK(BM_Scalar_IsFiniteF64);

BENCHMARK(BM_Scalar_IsNaNF32);
BENCHMARK(BM_Scalar_IsNaNF64);

int main(int argc, char** argv)
{
    InitializeScalarBenchmarkInputs();

    ::benchmark::Initialize(&argc, argv);

    if (::benchmark::ReportUnrecognizedArguments(argc, argv))
        return 1;

    ::benchmark::RunSpecifiedBenchmarks();

    ::benchmark::Shutdown();

    return 0;
}
