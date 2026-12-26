#include "CosmoMath/Scalar/Scalar.h"

#include <float.h>
#include <math.h>
#include <stdio.h>

#define CHECK(condition)                                      \
    do                                                        \
    {                                                         \
        if (!(condition))                                     \
        {                                                     \
            printf("FAILED: %s (line %d)\n",                  \
                   #condition, __LINE__);                    \
            return 1;                                         \
        }                                                     \
    } while (0)

#define NEAR_F32(a, b) (fabsf((a) - (b)) <= 1e-6f)
#define NEAR_F64(a, b) (fabs((a) - (b)) <= 1e-12)

/* Minimum and Maximum */

static int TestMinMax(void)
{
    CHECK(CM_Scalar_MinF32(5.0f, 3.0f) == 3.0f);
    CHECK(CM_Scalar_MinF64(5.0, 3.0) == 3.0);

    CHECK(CM_Scalar_MaxF32(5.0f, 3.0f) == 5.0f);
    CHECK(CM_Scalar_MaxF64(5.0, 3.0) == 5.0);

    CHECK(isnan(CM_Scalar_MinF32(NAN, 1.0f)));
    CHECK(isnan(CM_Scalar_MaxF64(1.0, NAN)));

    /* Signed zero */

    CM_Float32 positiveZero = 0.0f;
    CM_Float32 negativeZero = -0.0f;

    CHECK(signbit(CM_Scalar_MinF32(positiveZero, negativeZero)));
    CHECK(signbit(CM_Scalar_MinF32(negativeZero, positiveZero)));

    CHECK(!signbit(CM_Scalar_MaxF32(positiveZero, negativeZero)));
    CHECK(!signbit(CM_Scalar_MaxF32(negativeZero, positiveZero)));

    /* Equal values */

    CHECK(CM_Scalar_MinF32(5.0f, 5.0f) == 5.0f);
    CHECK(CM_Scalar_MaxF32(5.0f, 5.0f) == 5.0f);

    /* Infinity */

    CHECK(CM_Scalar_MinF32(INFINITY, 5.0f) == 5.0f);
    CHECK(CM_Scalar_MaxF32(-INFINITY, 5.0f) == 5.0f);

    /* F64 signed zero */

    CM_Float64 positiveZeroF64 = 0.0;
    CM_Float64 negativeZeroF64 = -0.0;

    CHECK(signbit(CM_Scalar_MinF64(positiveZeroF64, negativeZeroF64)));
    CHECK(signbit(CM_Scalar_MinF64(negativeZeroF64, positiveZeroF64)));

    CHECK(!signbit(CM_Scalar_MaxF64(positiveZeroF64, negativeZeroF64)));
    CHECK(!signbit(CM_Scalar_MaxF64(negativeZeroF64, positiveZeroF64)));

    /* F64 equal values */

    CHECK(CM_Scalar_MinF64(5.0, 5.0) == 5.0);
    CHECK(CM_Scalar_MaxF64(5.0, 5.0) == 5.0);

    /* F64 infinity */

    CHECK(CM_Scalar_MinF64(INFINITY, 5.0) == 5.0);
    CHECK(CM_Scalar_MaxF64(-INFINITY, 5.0) == 5.0);

    return 0;
}

/* Clamp */

static int TestClamp(void)
{
    CHECK(CM_Scalar_ClampF32(5.0f, 0.0f, 10.0f) == 5.0f);
    CHECK(CM_Scalar_ClampF32(-5.0f, 0.0f, 10.0f) == 0.0f);
    CHECK(CM_Scalar_ClampF64(15.0, 0.0, 10.0) == 10.0);

    CHECK(CM_Scalar_ClampF64(5.0, 5.0, 5.0) == 5.0);
    CHECK(isnan(CM_Scalar_ClampF32(NAN, 0.0f, 10.0f)));
    CHECK(isnan(CM_Scalar_ClampF64(5.0, 10.0, 0.0)));

    /* F32 NaN bounds */

    CHECK(isnan(CM_Scalar_ClampF32(5.0f, NAN, 10.0f)));
    CHECK(isnan(CM_Scalar_ClampF32(5.0f, 0.0f, NAN)));

    /* F32 infinite bounds */

    CHECK(CM_Scalar_ClampF32(
        5.0f, -INFINITY, INFINITY) == 5.0f);

    CHECK(CM_Scalar_ClampF32(
        INFINITY, 0.0f, 10.0f) == 10.0f);

    CHECK(CM_Scalar_ClampF32(
        -INFINITY, 0.0f, 10.0f) == 0.0f);

    /* F32 signed-zero bounds */

    CHECK(signbit(CM_Scalar_ClampF32(
        -0.0f, -0.0f, 1.0f)));

    /* F64 NaN bounds */

    CHECK(isnan(CM_Scalar_ClampF64(5.0, NAN, 10.0)));
    CHECK(isnan(CM_Scalar_ClampF64(5.0, 0.0, NAN)));

    /* F64 infinite bounds */

    CHECK(CM_Scalar_ClampF64(
        5.0, -INFINITY, INFINITY) == 5.0);

    CHECK(CM_Scalar_ClampF64(
        INFINITY, 0.0, 10.0) == 10.0);

    CHECK(CM_Scalar_ClampF64(
        -INFINITY, 0.0, 10.0) == 0.0);

    /* F64 signed-zero bounds */

    CHECK(signbit(CM_Scalar_ClampF64(
        -0.0, -0.0, 1.0)));

    /* Invalid bounds */

    CHECK(isnan(CM_Scalar_ClampF32(5.0f, 10.0f, 0.0f)));

    /* F64 NaN value */

    CHECK(isnan(CM_Scalar_ClampF64(NAN, 0.0, 10.0)));

    return 0;
}

/* Absolute value */

static int TestAbs(void)
{
    CHECK(CM_Scalar_AbsF32(-5.0f) == 5.0f);
    CHECK(CM_Scalar_AbsF64(-10.0) == 10.0);

    CHECK(CM_Scalar_AbsF32(5.0f) == 5.0f);
    CHECK(CM_Scalar_AbsF64(0.0) == 0.0);

    /* F32 signed zero */

    CHECK(!signbit(CM_Scalar_AbsF32(-0.0f)));

    /* F32 infinity */

    CHECK(isinf(CM_Scalar_AbsF32(INFINITY)));
    CHECK(!signbit(CM_Scalar_AbsF32(-INFINITY)));

    /* F32 NaN */

    CHECK(isnan(CM_Scalar_AbsF32(NAN)));

    /* F32 maximum finite value */

    CHECK(CM_Scalar_AbsF32(FLT_MAX) == FLT_MAX);
    CHECK(CM_Scalar_AbsF32(-FLT_MAX) == FLT_MAX);

    /* F64 signed zero */

    CHECK(!signbit(CM_Scalar_AbsF64(-0.0)));

    /* F64 infinity */

    CHECK(isinf(CM_Scalar_AbsF64(INFINITY)));
    CHECK(!signbit(CM_Scalar_AbsF64(-INFINITY)));

    /* F64 NaN */

    CHECK(isnan(CM_Scalar_AbsF64(NAN)));

    /* F64 maximum finite value */

    CHECK(CM_Scalar_AbsF64(DBL_MAX) == DBL_MAX);
    CHECK(CM_Scalar_AbsF64(-DBL_MAX) == DBL_MAX);

    return 0;
}

/* Linear interpolation */

static int TestLerp(void)
{
    CHECK(NEAR_F32(CM_Scalar_LerpF32(0.0f, 10.0f, 0.5f), 5.0f));
    CHECK(NEAR_F64(CM_Scalar_LerpF64(0.0, 10.0, 0.5), 5.0));

    CHECK(CM_Scalar_LerpF32(2.0f, 8.0f, 0.0f) == 2.0f);
    CHECK(CM_Scalar_LerpF64(2.0, 8.0, 1.0) == 8.0);

    /* Extrapolation is allowed. */
    CHECK(CM_Scalar_LerpF32(0.0f, 10.0f, 2.0f) == 20.0f);

    /* F32 extreme-value interpolation */

    CHECK(CM_Scalar_LerpF32(
        -FLT_MAX, FLT_MAX, 0.5f) == 0.0f);

    CHECK(CM_Scalar_LerpF32(
        FLT_MAX, -FLT_MAX, 0.5f) == 0.0f);

    CHECK(CM_Scalar_LerpF32(
        -FLT_MAX, FLT_MAX, 2.0f) == INFINITY);

    /* F32 interpolation endpoints with extreme values */

    CHECK(CM_Scalar_LerpF32(
        -FLT_MAX, FLT_MAX, 0.0f) == -FLT_MAX);

    CHECK(CM_Scalar_LerpF32(
        -FLT_MAX, FLT_MAX, 1.0f) == FLT_MAX);

    /* F32 same-sign extreme values */

    CHECK(CM_Scalar_LerpF32(
        FLT_MAX, FLT_MAX, 0.5f) == FLT_MAX);

    CHECK(isfinite(CM_Scalar_LerpF32(
        FLT_MAX, FLT_MAX * 0.5f, 0.5f)));

    CHECK(CM_Scalar_LerpF32(FLT_MAX, FLT_MAX * 0.5f, 2.0f) == 0.0f);

    /* F32 interpolation of identical values */

    CHECK(CM_Scalar_LerpF32(
        12345.0f, 12345.0f, 0.75f) == 12345.0f);

    /* F32 extrapolation in negative direction */

    CHECK(CM_Scalar_LerpF32(
        0.0f, 10.0f, -1.0f) == -10.0f);

    /* F64 extreme-value interpolation */

    CHECK(CM_Scalar_LerpF64(
        -DBL_MAX, DBL_MAX, 0.5) == 0.0);

    CHECK(CM_Scalar_LerpF64(
        DBL_MAX, -DBL_MAX, 0.5) == 0.0);

    CHECK(CM_Scalar_LerpF64(
        -DBL_MAX, DBL_MAX, 2.0) == INFINITY);

    /* F64 interpolation endpoints with extreme values */

    CHECK(CM_Scalar_LerpF64(
        -DBL_MAX, DBL_MAX, 0.0) == -DBL_MAX);

    CHECK(CM_Scalar_LerpF64(
        -DBL_MAX, DBL_MAX, 1.0) == DBL_MAX);

    /* F64 same-sign extreme values */

    CHECK(CM_Scalar_LerpF64(
        DBL_MAX, DBL_MAX, 0.5) == DBL_MAX);

    CHECK(isfinite(CM_Scalar_LerpF64(
        DBL_MAX, DBL_MAX * 0.5, 0.5)));

    CHECK(CM_Scalar_LerpF64(DBL_MAX, DBL_MAX * 0.5, 2.0) == 0.0);

    /* F64 interpolation of identical values */

    CHECK(CM_Scalar_LerpF64(
        12345.0, 12345.0, 0.75) == 12345.0);

    /* F64 extrapolation in negative direction */

    CHECK(CM_Scalar_LerpF64(
        0.0, 10.0, -1.0) == -10.0);

    /* NaN interpolation */

    CHECK(isnan(CM_Scalar_LerpF32(
        NAN, 10.0f, 0.5f)));

    CHECK(isnan(CM_Scalar_LerpF32(
        10.0f, NAN, 0.5f)));

    CHECK(isnan(CM_Scalar_LerpF32(
        10.0f, 20.0f, NAN)));

    CHECK(isnan(CM_Scalar_LerpF64(
        NAN, 10.0, 0.5)));

    CHECK(isnan(CM_Scalar_LerpF64(
        10.0, NAN, 0.5)));

    CHECK(isnan(CM_Scalar_LerpF64(
        10.0, 20.0, NAN)));

    /* Infinity interpolation */

    CHECK(isnan(CM_Scalar_LerpF32(
        INFINITY, 10.0f, 0.5f)));

    CHECK(isinf(CM_Scalar_LerpF32(
        -INFINITY, 10.0f, 0.5f))
        && signbit(CM_Scalar_LerpF32(
            -INFINITY, 10.0f, 0.5f)));

    CHECK(isinf(CM_Scalar_LerpF32(
        10.0f, INFINITY, 0.5f))
        && !signbit(CM_Scalar_LerpF32(
            10.0f, INFINITY, 0.5f)));

    CHECK(isinf(CM_Scalar_LerpF32(
        10.0f, -INFINITY, 0.5f))
        && signbit(CM_Scalar_LerpF32(
            10.0f, -INFINITY, 0.5f)));

    CHECK(isnan(CM_Scalar_LerpF64(
        INFINITY, 10.0, 0.5)));

    CHECK(isinf(CM_Scalar_LerpF64(
        -INFINITY, 10.0, 0.5))
        && signbit(CM_Scalar_LerpF64(
            -INFINITY, 10.0, 0.5)));

    CHECK(isinf(CM_Scalar_LerpF64(
        10.0, INFINITY, 0.5))
        && !signbit(CM_Scalar_LerpF64(
            10.0, INFINITY, 0.5)));

    CHECK(isinf(CM_Scalar_LerpF64(
        10.0, -INFINITY, 0.5))
        && signbit(CM_Scalar_LerpF64(
            10.0, -INFINITY, 0.5)));

    /* Equal infinity interpolation */

    CHECK(CM_Scalar_LerpF32(
        INFINITY, INFINITY, 0.5f) == INFINITY);

    CHECK(CM_Scalar_LerpF32(
        -INFINITY, -INFINITY, 0.5f) == -INFINITY);

    CHECK(CM_Scalar_LerpF64(
        INFINITY, INFINITY, 0.5) == INFINITY);

    CHECK(CM_Scalar_LerpF64(
        -INFINITY, -INFINITY, 0.5) == -INFINITY);

    /* Signed-zero interpolation */

    CHECK(CM_Scalar_LerpF32(-0.0f, 0.0f, 0.0f) == 0.0f);
    CHECK(signbit(CM_Scalar_LerpF32(-0.0f, 0.0f, 0.0f)));

    CHECK(CM_Scalar_LerpF32(-0.0f, 0.0f, 1.0f) == 0.0f);
    CHECK(!signbit(CM_Scalar_LerpF32(-0.0f, 0.0f, 1.0f)));

    CHECK(CM_Scalar_LerpF64(-0.0, 0.0, 0.0) == 0.0);
    CHECK(signbit(CM_Scalar_LerpF64(-0.0, 0.0, 0.0)));

    CHECK(CM_Scalar_LerpF64(-0.0, 0.0, 1.0) == 0.0);
    CHECK(!signbit(CM_Scalar_LerpF64(-0.0, 0.0, 1.0)));

    /* Subnormal interpolation */

    CHECK(CM_Scalar_LerpF32(FLT_TRUE_MIN, FLT_TRUE_MIN * 2.0f, 0.5f) == FLT_TRUE_MIN);

    CHECK(CM_Scalar_LerpF32(-FLT_TRUE_MIN, -FLT_TRUE_MIN * 2.0f, 0.5f) == -FLT_TRUE_MIN);

    CHECK(CM_Scalar_LerpF64(DBL_TRUE_MIN, DBL_TRUE_MIN * 2.0, 0.5) == DBL_TRUE_MIN);

    CHECK(CM_Scalar_LerpF64(-DBL_TRUE_MIN, -DBL_TRUE_MIN * 2.0, 0.5) == -DBL_TRUE_MIN);

    CHECK(CM_Scalar_LerpF32(-FLT_MAX, FLT_MAX, -1.0f) == -INFINITY);

    CHECK(CM_Scalar_LerpF64(-DBL_MAX, DBL_MAX, -1.0) == -INFINITY);

    CM_Float32 expectedF32 = -FLT_MAX * 0.5f;
    CM_Float32 actualF32 = CM_Scalar_LerpF32(-FLT_MAX, FLT_MAX, 0.25f);

    CHECK(fabsf(actualF32 - expectedF32) <= FLT_EPSILON * fabsf(expectedF32));

    CM_Float64 expectedF64 = -DBL_MAX * 0.5;
    CM_Float64 actualF64 = CM_Scalar_LerpF64(-DBL_MAX, DBL_MAX, 0.25);

    CHECK(fabs(actualF64 - expectedF64) <= DBL_EPSILON * fabs(expectedF64));

    CHECK(CM_Scalar_LerpF32(FLT_MAX, 0.0f, 2.0f) == -FLT_MAX);

    CHECK(CM_Scalar_LerpF64(DBL_MAX, 0.0, 2.0) == -DBL_MAX);

    CM_Float32 expectedExtrapF32 = FLT_MAX * 0.5f;
    CM_Float32 actualExtrapF32 = CM_Scalar_LerpF32(FLT_MAX, FLT_MAX * 0.75f, 2.0f);

    CHECK(isfinite(actualExtrapF32));
    CHECK(fabsf(actualExtrapF32 - expectedExtrapF32) <= FLT_EPSILON * fabsf(expectedExtrapF32));

    CM_Float64 expectedExtrapF64 = DBL_MAX * 0.5;
    CM_Float64 actualExtrapF64 = CM_Scalar_LerpF64(DBL_MAX, DBL_MAX * 0.75, 2.0);

    CHECK(isfinite(actualExtrapF64));
    CHECK(fabs(actualExtrapF64 - expectedExtrapF64) <= DBL_EPSILON * fabs(expectedExtrapF64));

    CHECK(CM_Scalar_LerpF32(FLT_MAX, FLT_MAX, 3.0f) == FLT_MAX);
    CHECK(CM_Scalar_LerpF64(DBL_MAX, DBL_MAX, 3.0) == DBL_MAX);

    return 0;
}

/* Floating-point classification */

static int TestClassification(void)
{
    /* F32 */
    CHECK(CM_Scalar_IsFiniteF32(1.0f));
    CHECK(CM_Scalar_IsFiniteF32(0.0f));
    CHECK(CM_Scalar_IsFiniteF32(-123.5f));
    CHECK(CM_Scalar_IsFiniteF32(FLT_MAX));
    CHECK(CM_Scalar_IsFiniteF32(FLT_MIN));
    CHECK(!CM_Scalar_IsFiniteF32(INFINITY));
    CHECK(!CM_Scalar_IsFiniteF32(-INFINITY));
    CHECK(!CM_Scalar_IsFiniteF32(NAN));

    /* F64 */
    CHECK(CM_Scalar_IsFiniteF64(-100.0));
    CHECK(CM_Scalar_IsFiniteF64(0.0));
    CHECK(CM_Scalar_IsFiniteF64(-123.5));
    CHECK(CM_Scalar_IsFiniteF64(DBL_MAX));
    CHECK(CM_Scalar_IsFiniteF64(DBL_MIN));
    CHECK(!CM_Scalar_IsFiniteF64(INFINITY));
    CHECK(!CM_Scalar_IsFiniteF64(-INFINITY));
    CHECK(!CM_Scalar_IsFiniteF64(NAN));

    /* F32 IsNaN */

    CHECK(!CM_Scalar_IsNaNF32(1.0f));
    CHECK(CM_Scalar_IsNaNF32(NAN));
    CHECK(CM_Scalar_IsNaNF32(nanf("")));
    CHECK(!CM_Scalar_IsNaNF32(0.0f));
    CHECK(!CM_Scalar_IsNaNF32(FLT_MAX));
    CHECK(!CM_Scalar_IsNaNF32(INFINITY));
    CHECK(!CM_Scalar_IsNaNF32(-INFINITY));

    /* F64 IsNaN */

    CHECK(CM_Scalar_IsNaNF64(NAN));
    CHECK(CM_Scalar_IsNaNF64(nan("")));
    CHECK(!CM_Scalar_IsNaNF64(0.0));
    CHECK(!CM_Scalar_IsNaNF64(DBL_MAX));
    CHECK(!CM_Scalar_IsNaNF64(INFINITY));
    CHECK(!CM_Scalar_IsNaNF64(-INFINITY));

    return 0;
}

int main(void)
{
    CHECK(TestMinMax() == 0);
    CHECK(TestClamp() == 0);
    CHECK(TestAbs() == 0);
    CHECK(TestLerp() == 0);
    CHECK(TestClassification() == 0);

    printf("All Scalar tests passed.\n");
    return 0;
}
