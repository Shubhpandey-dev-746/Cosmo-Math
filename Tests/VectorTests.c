
#include "CosmoMath/Vector/Vector.h"

#include <assert.h>
#include <math.h>
#include <float.h>
#include <stdio.h>

static void TestVector2F32Constants(void)
{
    CM_Vector2F32 zero = CM_Vector2_ZeroF32();
    assert(zero.x == 0.0f && zero.y == 0.0f);

    CM_Vector2F32 one = CM_Vector2_OneF32();
    assert(one.x == 1.0f && one.y == 1.0f);

    CM_Vector2F32 unitX = CM_Vector2_UnitXF32();
    assert(unitX.x == 1.0f && unitX.y == 0.0f);

    CM_Vector2F32 unitY = CM_Vector2_UnitYF32();
    assert(unitY.x == 0.0f && unitY.y == 1.0f);

    CM_Vector2F32 negativeUnitX = CM_Vector2_NegativeUnitXF32();
    assert(negativeUnitX.x == -1.0f && negativeUnitX.y == 0.0f);

    CM_Vector2F32 negativeUnitY = CM_Vector2_NegativeUnitYF32();
    assert(negativeUnitY.x == 0.0f && negativeUnitY.y == -1.0f);
}

static void TestVector2F64Constants(void)
{
    CM_Vector2F64 zero = CM_Vector2_ZeroF64();
    assert(zero.x == 0.0 && zero.y == 0.0);

    CM_Vector2F64 one = CM_Vector2_OneF64();
    assert(one.x == 1.0 && one.y == 1.0);

    CM_Vector2F64 unitX = CM_Vector2_UnitXF64();
    assert(unitX.x == 1.0 && unitX.y == 0.0);

    CM_Vector2F64 unitY = CM_Vector2_UnitYF64();
    assert(unitY.x == 0.0 && unitY.y == 1.0);

    CM_Vector2F64 negativeUnitX = CM_Vector2_NegativeUnitXF64();
    assert(negativeUnitX.x == -1.0 && negativeUnitX.y == 0.0);

    CM_Vector2F64 negativeUnitY = CM_Vector2_NegativeUnitYF64();
    assert(negativeUnitY.x == 0.0 && negativeUnitY.y == -1.0);
}

static void TestVector2F32Arithmetic(void)
{
    CM_Vector2F32 a = {3.0f, 4.0f};
    CM_Vector2F32 b = {1.0f, 2.0f};

    CM_Vector2F32 result =
        CM_Vector2_AddF32(a, b);
    assert(result.x == 4.0f && result.y == 6.0f);

    result = CM_Vector2_SubtractF32(a, b);
    assert(result.x == 2.0f && result.y == 2.0f);

    result = CM_Vector2_NegateF32(a);
    assert(result.x == -3.0f && result.y == -4.0f);

    result = CM_Vector2_MultiplyScalarF32(a, 2.0f);
    assert(result.x == 6.0f && result.y == 8.0f);

    result = CM_Vector2_MultiplyF32(a, b);
    assert(result.x == 3.0f && result.y == 8.0f);

    result = CM_Vector2_DivideScalarF32(a, 2.0f);
    assert(result.x == 1.5f && result.y == 2.0f);

    result = CM_Vector2_DivideF32(a, b);
    assert(result.x == 3.0f && result.y == 2.0f);

    result = CM_Vector2_DivideScalarF32(a, 0.0f);
    assert(isnan(result.x) && isnan(result.y));

    result = CM_Vector2_DivideF32(a, (CM_Vector2F32){0.0f, 2.0f});
    assert(isnan(result.x) && result.y == 2.0f);

    /* Arithmetic Edge Cases */

    result = CM_Vector2_AddF32(
        (CM_Vector2F32){FLT_MAX, 1.0f},
        (CM_Vector2F32){FLT_MAX, -1.0f}
    );

    assert(isinf(result.x));
    assert(result.y == 0.0f);

    result = CM_Vector2_SubtractF32(
        (CM_Vector2F32){FLT_MAX, 1.0f},
        (CM_Vector2F32){-FLT_MAX, 2.0f}
    );

    assert(isinf(result.x));
    assert(result.y == -1.0f);

    result = CM_Vector2_NegateF32(
        (CM_Vector2F32){INFINITY, -INFINITY}
    );

    assert(isinf(result.x) && signbit(result.x));
    assert(isinf(result.y) && !signbit(result.y));

    result = CM_Vector2_AddF32(
        (CM_Vector2F32){NAN, 1.0f},
        (CM_Vector2F32){2.0f, NAN}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Multiplication Edge Cases */

    result = CM_Vector2_MultiplyScalarF32(
        (CM_Vector2F32){FLT_MAX, -FLT_MAX},
        2.0f
    );

    assert(isinf(result.x) && !signbit(result.x));
    assert(isinf(result.y) && signbit(result.y));

    result = CM_Vector2_MultiplyF32(
        (CM_Vector2F32){INFINITY, NAN},
        (CM_Vector2F32){2.0f, 1.0f}
    );

    assert(isinf(result.x));
    assert(isnan(result.y));

    result = CM_Vector2_MultiplyScalarF32(
        (CM_Vector2F32){-0.0f, 0.0f},
        -2.0f
    );

    assert(result.x == 0.0f && !signbit(result.x));
    assert(result.y == 0.0f && signbit(result.y));

    /* Division Edge Cases */

    result = CM_Vector2_DivideScalarF32(
        (CM_Vector2F32){1.0f, 2.0f},
        -0.0f
    );

    assert(isnan(result.x) && isnan(result.y));

    result = CM_Vector2_DivideF32(
        (CM_Vector2F32){NAN, INFINITY},
        (CM_Vector2F32){2.0f, 2.0f}
    );

    assert(isnan(result.x));
    assert(isinf(result.y));

    result = CM_Vector2_DivideF32(
        (CM_Vector2F32){1.0f, -1.0f},
        (CM_Vector2F32){INFINITY, INFINITY}
    );

    assert(result.x == 0.0f && !signbit(result.x));
    assert(result.y == 0.0f && signbit(result.y));
}

static void TestVector2F64Arithmetic(void)
{
    CM_Vector2F64 a = {3.0, 4.0};
    CM_Vector2F64 b = {1.0, 2.0};

    CM_Vector2F64 result =
        CM_Vector2_AddF64(a, b);
    assert(result.x == 4.0 && result.y == 6.0);

    result = CM_Vector2_SubtractF64(a, b);
    assert(result.x == 2.0 && result.y == 2.0);

    result = CM_Vector2_NegateF64(a);
    assert(result.x == -3.0 && result.y == -4.0);

    result = CM_Vector2_MultiplyScalarF64(a, 2.0);
    assert(result.x == 6.0 && result.y == 8.0);

    result = CM_Vector2_MultiplyF64(a, b);
    assert(result.x == 3.0 && result.y == 8.0);

    result = CM_Vector2_DivideScalarF64(a, 2.0);
    assert(result.x == 1.5 && result.y == 2.0);

    result = CM_Vector2_DivideF64(a, b);
    assert(result.x == 3.0 && result.y == 2.0);

    result = CM_Vector2_DivideScalarF64(a, 0.0);
    assert(isnan(result.x) && isnan(result.y));

    result = CM_Vector2_DivideF64(a, (CM_Vector2F64){0.0, 2.0});
    assert(isnan(result.x) && result.y == 2.0);

    /* Arithmetic Edge Cases */

    result = CM_Vector2_AddF64(
        (CM_Vector2F64){DBL_MAX, 1.0},
        (CM_Vector2F64){DBL_MAX, -1.0}
    );

    assert(isinf(result.x));
    assert(result.y == 0.0);

    result = CM_Vector2_SubtractF64(
        (CM_Vector2F64){DBL_MAX, 1.0},
        (CM_Vector2F64){-DBL_MAX, 2.0}
    );

    assert(isinf(result.x));
    assert(result.y == -1.0);

    result = CM_Vector2_NegateF64(
        (CM_Vector2F64){INFINITY, -INFINITY}
    );

    assert(isinf(result.x) && signbit(result.x));
    assert(isinf(result.y) && !signbit(result.y));

    result = CM_Vector2_AddF64(
        (CM_Vector2F64){NAN, 1.0},
        (CM_Vector2F64){2.0, NAN}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Multiplication Edge Cases */

    result = CM_Vector2_MultiplyScalarF64(
        (CM_Vector2F64){DBL_MAX, -DBL_MAX},
        2.0
    );

    assert(isinf(result.x) && !signbit(result.x));
    assert(isinf(result.y) && signbit(result.y));

    result = CM_Vector2_MultiplyF64(
        (CM_Vector2F64){INFINITY, NAN},
        (CM_Vector2F64){2.0, 1.0}
    );

    assert(isinf(result.x));
    assert(isnan(result.y));

    result = CM_Vector2_MultiplyScalarF64(
        (CM_Vector2F64){-0.0, 0.0},
        -2.0
    );

    assert(result.x == 0.0 && !signbit(result.x));
    assert(result.y == 0.0 && signbit(result.y));

    /* Division Edge Cases */

    result = CM_Vector2_DivideScalarF64(
        (CM_Vector2F64){1.0, 2.0},
        -0.0
    );

    assert(isnan(result.x) && isnan(result.y));

    result = CM_Vector2_DivideF64(
        (CM_Vector2F64){NAN, INFINITY},
        (CM_Vector2F64){2.0, 2.0}
    );

    assert(isnan(result.x));
    assert(isinf(result.y));

    result = CM_Vector2_DivideF64(
        (CM_Vector2F64){1.0, -1.0},
        (CM_Vector2F64){INFINITY, INFINITY}
    );

    assert(result.x == 0.0 && !signbit(result.x));
    assert(result.y == 0.0 && signbit(result.y));
}

static void TestVector2F32DotCross(void)
{
    CM_Vector2F32 a = {3.0f, 4.0f};
    CM_Vector2F32 b = {1.0f, 2.0f};

    CM_Float32 dot = CM_Vector2_DotF32(a, b);
    assert(dot == 11.0f);

    CM_Float32 cross = CM_Vector2_CrossF32(a, b);
    assert(cross == 2.0f);

    /* Zero Vector */

    CM_Vector2F32 zero = {0.0f, 0.0f};

    assert(CM_Vector2_DotF32(zero, a) == 0.0f);
    assert(CM_Vector2_CrossF32(zero, a) == 0.0f);

    /* Perpendicular Vectors */

    CM_Vector2F32 perpendicularA = {1.0f, 0.0f};
    CM_Vector2F32 perpendicularB = {0.0f, 1.0f};

    assert(CM_Vector2_DotF32(perpendicularA, perpendicularB) == 0.0f);
    assert(CM_Vector2_CrossF32(perpendicularA, perpendicularB) == 1.0f);

    /* Parallel Vectors */

    CM_Vector2F32 parallel = {6.0f, 8.0f};

    assert(CM_Vector2_CrossF32(a, parallel) == 0.0f);

    /* NaN Propagation */

    CM_Vector2F32 nanVector = {NAN, 1.0f};

    assert(isnan(CM_Vector2_DotF32(nanVector, a)));
    assert(isnan(CM_Vector2_CrossF32(nanVector, a)));

    /* Large Values - Intermediate Precision */

    CM_Vector2F32 largeA = {FLT_MAX, FLT_MAX};
    CM_Vector2F32 largeDotB = {2.0f, -2.0f};
    CM_Vector2F32 largeCrossB = {2.0f, 2.0f};

    assert(CM_Vector2_DotF32(largeA, largeDotB) == 0.0f);
    assert(CM_Vector2_CrossF32(largeA, largeCrossB) == 0.0f);

    /* Infinity Propagation */

    CM_Vector2F32 infinite = {INFINITY, 1.0f};
    CM_Vector2F32 finite = {1.0f, 2.0f};

    assert(isinf(CM_Vector2_DotF32(infinite, finite)));
    assert(isinf(CM_Vector2_CrossF32(infinite, finite)));
}

static void TestVector2F64DotCross(void)
{
    CM_Vector2F64 a = {3.0, 4.0};
    CM_Vector2F64 b = {1.0, 2.0};

    CM_Float64 dot = CM_Vector2_DotF64(a, b);
    assert(dot == 11.0);

    CM_Float64 cross = CM_Vector2_CrossF64(a, b);
    assert(cross == 2.0);

    /* Zero Vector */

    CM_Vector2F64 zero = {0.0, 0.0};

    assert(CM_Vector2_DotF64(zero, a) == 0.0);
    assert(CM_Vector2_CrossF64(zero, a) == 0.0);

    /* Perpendicular Vectors */

    CM_Vector2F64 perpendicularA = {1.0, 0.0};
    CM_Vector2F64 perpendicularB = {0.0, 1.0};

    assert(CM_Vector2_DotF64(perpendicularA, perpendicularB) == 0.0);
    assert(CM_Vector2_CrossF64(perpendicularA, perpendicularB) == 1.0);

    /* Parallel Vectors */

    CM_Vector2F64 parallel = {6.0, 8.0};

    assert(CM_Vector2_CrossF64(a, parallel) == 0.0);

    /* NaN Propagation */

    CM_Vector2F64 nanVector = {NAN, 1.0};

    assert(isnan(CM_Vector2_DotF64(nanVector, a)));
    assert(isnan(CM_Vector2_CrossF64(nanVector, a)));

    /* Large Values - Overflow */

    CM_Vector2F64 largeA = {DBL_MAX, 0.0};
    CM_Vector2F64 largeB = {2.0, 0.0};

    assert(isinf(CM_Vector2_DotF64(largeA, largeB)));
    assert(!signbit(CM_Vector2_DotF64(largeA, largeB)));

    assert(CM_Vector2_CrossF64(largeA, largeB) == 0.0);

    /* Infinity Propagation */

    CM_Vector2F64 infinite = {INFINITY, 1.0};
    CM_Vector2F64 finite = {1.0, 2.0};

    assert(isinf(CM_Vector2_DotF64(infinite, finite)));
    assert(isinf(CM_Vector2_CrossF64(infinite, finite)));
}

static void TestVector2F32Geometry(void)
{
    CM_Vector2F32 a = {3.0f, 4.0f};
    CM_Vector2F32 b = {0.0f, 0.0f};

    assert(CM_Vector2_LengthSquaredF32(a) == 25.0f);
    assert(CM_Vector2_LengthF32(a) == 5.0f);
    assert(CM_Vector2_DistanceF32(a, b) == 5.0f);

    CM_Vector2F32 result = CM_Vector2_NormalizeF32(a);

    assert(fabsf(result.x - 0.6f) < 0.00001f);
    assert(fabsf(result.y - 0.8f) < 0.00001f);

    result = CM_Vector2_NormalizeF32(b);
    assert(result.x == 0.0f && result.y == 0.0f);

    /* Extreme Finite Values */

    CM_Vector2F32 extreme = {
        FLT_MAX / 2.0f,
        FLT_MAX / 2.0f
    };

    float extremeLength = CM_Vector2_LengthF32(extreme);

    assert(isfinite(extremeLength));
    assert(extremeLength > 0.0f);

    result = CM_Vector2_NormalizeF32(extreme);

    assert(isfinite(result.x));
    assert(isfinite(result.y));
    assert(fabsf(CM_Vector2_LengthF32(result) - 1.0f) < 0.00001f);

    /* Length Squared Overflow */

    CM_Vector2F32 largeSquared = {
        FLT_MAX / 2.0f,
        FLT_MAX / 2.0f
    };

    assert(isinf(CM_Vector2_LengthSquaredF32(largeSquared)));

    /* Length Squared Underflow */

    CM_Vector2F32 smallSquared = {
        FLT_TRUE_MIN,
        FLT_TRUE_MIN
    };

    assert(CM_Vector2_LengthSquaredF32(smallSquared) == 0.0f);

    /* Subnormal Values */

    CM_Vector2F32 subnormal = {
        FLT_TRUE_MIN,
        FLT_TRUE_MIN
    };

    result = CM_Vector2_NormalizeF32(subnormal);

    assert(isfinite(result.x));
    assert(isfinite(result.y));
    assert(fabsf(CM_Vector2_LengthF32(result) - 1.0f) < 0.00001f);

    /* Distance with Extreme Coordinates */

    CM_Vector2F32 distanceA = {
        FLT_MAX / 2.0f,
        0.0f
    };

    CM_Vector2F32 distanceB = {
        -FLT_MAX / 2.0f,
        0.0f
    };

    /* Distance Beyond Representable Range */

    CM_Vector2F32 overflowA = {
        -FLT_MAX,
        0.0f
    };

    CM_Vector2F32 overflowB = {
        FLT_MAX,
        0.0f
    };

    assert(isinf(CM_Vector2_DistanceF32(overflowA, overflowB)));

    float distance = CM_Vector2_DistanceF32(distanceA, distanceB);

    assert(isfinite(distance));
    assert(distance > FLT_MAX / 2.0f);

    /* Non-finite Values */

    CM_Vector2F32 invalid = {NAN, 1.0f};
    CM_Vector2F32 infinite = {INFINITY, 1.0f};

    result = CM_Vector2_NormalizeF32(invalid);
    assert(isnan(result.x) && isnan(result.y));

    result = CM_Vector2_NormalizeF32(infinite);
    assert(isnan(result.x) && isnan(result.y));

    assert(isnan(CM_Vector2_LengthF32(invalid)));
    assert(isinf(CM_Vector2_LengthF32(infinite)));

    assert(isnan(CM_Vector2_DistanceF32(invalid, b)));
    assert(isinf(CM_Vector2_DistanceF32(infinite, b)));

    assert(isnan(CM_Vector2_LengthSquaredF32(invalid)));
    assert(isinf(CM_Vector2_LengthSquaredF32(infinite)));

    /* Signed Zero */

    CM_Vector2F32 signedZero = {
        -0.0f,
        -0.0f
    };

    result = CM_Vector2_NormalizeF32(signedZero);

    assert(result.x == 0.0f);
    assert(result.y == 0.0f);
    assert(!signbit(result.x));
    assert(!signbit(result.y));
}

static void TestVector2F64Geometry(void)
{
    CM_Vector2F64 a = {3.0, 4.0};
    CM_Vector2F64 b = {0.0, 0.0};

    assert(CM_Vector2_LengthSquaredF64(a) == 25.0);
    assert(CM_Vector2_LengthF64(a) == 5.0);
    assert(CM_Vector2_DistanceF64(a, b) == 5.0);

    CM_Vector2F64 result = CM_Vector2_NormalizeF64(a);

    assert(fabs(result.x - 0.6) < 0.0000000001);
    assert(fabs(result.y - 0.8) < 0.0000000001);

    result = CM_Vector2_NormalizeF64(b);
    assert(result.x == 0.0 && result.y == 0.0);

    /* Extreme Finite Values */

    CM_Vector2F64 extreme = {
        DBL_MAX / 2.0,
        DBL_MAX / 2.0
    };

    double extremeLength = CM_Vector2_LengthF64(extreme);

    assert(isfinite(extremeLength));
    assert(extremeLength > 0.0);

    result = CM_Vector2_NormalizeF64(extreme);

    assert(isfinite(result.x));
    assert(isfinite(result.y));
    assert(fabs(CM_Vector2_LengthF64(result) - 1.0) < 0.0000000001);

    /* Length Squared Overflow */

    CM_Vector2F64 largeSquared = {
        DBL_MAX / 2.0,
        DBL_MAX / 2.0
    };

    assert(isinf(CM_Vector2_LengthSquaredF64(largeSquared)));

    /* Length Squared Underflow */

    CM_Vector2F64 smallSquared = {
        DBL_TRUE_MIN,
        DBL_TRUE_MIN
    };

    assert(CM_Vector2_LengthSquaredF64(smallSquared) == 0.0);

    /* Subnormal Values */

    CM_Vector2F64 subnormal = {
        DBL_TRUE_MIN,
        DBL_TRUE_MIN
    };

    result = CM_Vector2_NormalizeF64(subnormal);

    assert(isfinite(result.x));
    assert(isfinite(result.y));
    assert(fabs(CM_Vector2_LengthF64(result) - 1.0) < 0.0000000001);

    /* Distance with Extreme Coordinates */

    CM_Vector2F64 distanceA = {
        DBL_MAX / 2.0,
        0.0
    };

    CM_Vector2F64 distanceB = {
        -DBL_MAX / 2.0,
        0.0
    };

    double distance = CM_Vector2_DistanceF64(distanceA, distanceB);

    assert(isfinite(distance));
    assert(distance > DBL_MAX / 2.0);

    /* Distance Beyond Representable Range */

    CM_Vector2F64 overflowA = {
        -DBL_MAX,
        0.0
    };

    CM_Vector2F64 overflowB = {
        DBL_MAX,
        0.0
    };

    assert(isinf(CM_Vector2_DistanceF64(overflowA, overflowB)));

    /* Non-finite Values */

    CM_Vector2F64 invalid = {NAN, 1.0};
    CM_Vector2F64 infinite = {INFINITY, 1.0};

    result = CM_Vector2_NormalizeF64(invalid);
    assert(isnan(result.x) && isnan(result.y));

    result = CM_Vector2_NormalizeF64(infinite);
    assert(isnan(result.x) && isnan(result.y));

    assert(isnan(CM_Vector2_LengthF64(invalid)));
    assert(isinf(CM_Vector2_LengthF64(infinite)));

    assert(isnan(CM_Vector2_DistanceF64(invalid, b)));
    assert(isinf(CM_Vector2_DistanceF64(infinite, b)));

    assert(isnan(CM_Vector2_LengthSquaredF64(invalid)));
    assert(isinf(CM_Vector2_LengthSquaredF64(infinite)));

    /* Signed Zero */

    CM_Vector2F64 signedZero = {
        -0.0,
        -0.0
    };

    result = CM_Vector2_NormalizeF64(signedZero);

    assert(result.x == 0.0);
    assert(result.y == 0.0);
    assert(!signbit(result.x));
    assert(!signbit(result.y));
}

static void TestVector2F32Comparison(void)
{
    CM_Vector2F32 a = {1.0f, 2.0f};
    CM_Vector2F32 b = {1.0f, 2.0f};
    CM_Vector2F32 c = {1.0f, 2.001f};

    assert(CM_Vector2_EqualsF32(a, b));
    assert(CM_Vector2_NotEqualsF32(a, c));

    assert(CM_Vector2_ApproximatelyEqualsF32(a, c, 0.01f));
    assert(CM_Vector2_ApproximatelyNotEqualsF32(a, c, 0.0001f));

    assert(!CM_Vector2_ApproximatelyEqualsF32(a, c, -0.01f));
    assert(!CM_Vector2_ApproximatelyNotEqualsF32(a, c, -0.01f));

    /* Infinity Comparison */

    CM_Vector2F32 positiveInfinity = {INFINITY, 2.0f};
    CM_Vector2F32 sameInfinity = {INFINITY, 2.0f};
    CM_Vector2F32 negativeInfinity = {-INFINITY, 2.0f};

    assert(CM_Vector2_EqualsF32(positiveInfinity, sameInfinity));
    assert(CM_Vector2_ApproximatelyEqualsF32(
        positiveInfinity, sameInfinity, 0.001f));

    assert(!CM_Vector2_ApproximatelyEqualsF32(
        positiveInfinity, negativeInfinity, 0.001f));

    /* NaN Comparison */

    CM_Vector2F32 nanVector = {NAN, 2.0f};

    assert(!CM_Vector2_EqualsF32(nanVector, nanVector));
    assert(!CM_Vector2_ApproximatelyEqualsF32(
        nanVector, nanVector, 0.001f));
    assert(!CM_Vector2_ApproximatelyNotEqualsF32(
        nanVector, nanVector, 0.001f));

    /* Zero Epsilon and Exact Boundary */

    CM_Vector2F32 zeroEpsilonA = {1.0f, 2.0f};
    CM_Vector2F32 zeroEpsilonB = {1.0f, 2.0f};

    assert(CM_Vector2_ApproximatelyEqualsF32(
        zeroEpsilonA, zeroEpsilonB, 0.0f));

    CM_Vector2F32 boundaryA = {1.0f, 2.0f};
    CM_Vector2F32 boundaryB = {1.125f, 2.0f};

    assert(CM_Vector2_ApproximatelyEqualsF32(
        boundaryA, boundaryB, 0.125f));

    assert(!CM_Vector2_ApproximatelyNotEqualsF32(
        boundaryA, boundaryB, 0.125f));

    /* NaN Epsilon */

    assert(!CM_Vector2_ApproximatelyEqualsF32(
        a, c, NAN));

    assert(!CM_Vector2_ApproximatelyNotEqualsF32(
        a, c, NAN));

    /* Positive Infinity Epsilon */

    assert(CM_Vector2_ApproximatelyEqualsF32(
        a, c, INFINITY));

    assert(!CM_Vector2_ApproximatelyNotEqualsF32(
        a, c, INFINITY));

    /* Signed Zero */

    CM_Vector2F32 positiveZero = {0.0f, 0.0f};
    CM_Vector2F32 negativeZero = {-0.0f, -0.0f};

    assert(CM_Vector2_EqualsF32(positiveZero, negativeZero));
    assert(!CM_Vector2_NotEqualsF32(positiveZero, negativeZero));
}

static void TestVector2F64Comparison(void)
{
    CM_Vector2F64 a = {1.0, 2.0};
    CM_Vector2F64 b = {1.0, 2.0};
    CM_Vector2F64 c = {1.0, 2.001};

    assert(CM_Vector2_EqualsF64(a, b));
    assert(CM_Vector2_NotEqualsF64(a, c));

    assert(CM_Vector2_ApproximatelyEqualsF64(a, c, 0.01));
    assert(CM_Vector2_ApproximatelyNotEqualsF64(a, c, 0.0001));

    assert(!CM_Vector2_ApproximatelyEqualsF64(a, c, -0.01));
    assert(!CM_Vector2_ApproximatelyNotEqualsF64(a, c, -0.01));

    /* Infinity Comparison */

    CM_Vector2F64 positiveInfinity = {INFINITY, 2.0};
    CM_Vector2F64 sameInfinity = {INFINITY, 2.0};
    CM_Vector2F64 negativeInfinity = {-INFINITY, 2.0};

    assert(CM_Vector2_EqualsF64(positiveInfinity, sameInfinity));
    assert(CM_Vector2_ApproximatelyEqualsF64(
        positiveInfinity, sameInfinity, 0.001));

    assert(!CM_Vector2_ApproximatelyEqualsF64(
        positiveInfinity, negativeInfinity, 0.001));

    /* NaN Comparison */

    CM_Vector2F64 nanVector = {NAN, 2.0};

    assert(!CM_Vector2_EqualsF64(nanVector, nanVector));
    assert(!CM_Vector2_ApproximatelyEqualsF64(
        nanVector, nanVector, 0.001));
    assert(!CM_Vector2_ApproximatelyNotEqualsF64(
        nanVector, nanVector, 0.001));

    /* Zero Epsilon and Exact Boundary */

    CM_Vector2F64 zeroEpsilonA = {1.0, 2.0};
    CM_Vector2F64 zeroEpsilonB = {1.0, 2.0};

    assert(CM_Vector2_ApproximatelyEqualsF64(
        zeroEpsilonA, zeroEpsilonB, 0.0));

    CM_Vector2F64 boundaryA = {1.0, 2.0};
    CM_Vector2F64 boundaryB = {1.125, 2.0};

    assert(CM_Vector2_ApproximatelyEqualsF64(
        boundaryA, boundaryB, 0.125));

    assert(!CM_Vector2_ApproximatelyNotEqualsF64(
        boundaryA, boundaryB, 0.125));

    /* NaN Epsilon */

    assert(!CM_Vector2_ApproximatelyEqualsF64(
        a, c, NAN));

    assert(!CM_Vector2_ApproximatelyNotEqualsF64(
        a, c, NAN));

    /* Positive Infinity Epsilon */

    assert(CM_Vector2_ApproximatelyEqualsF64(
        a, c, INFINITY));

    assert(!CM_Vector2_ApproximatelyNotEqualsF64(
        a, c, INFINITY));

    /* Signed Zero */

    CM_Vector2F64 positiveZero = {0.0, 0.0};
    CM_Vector2F64 negativeZero = {-0.0, -0.0};

    assert(CM_Vector2_EqualsF64(positiveZero, negativeZero));
    assert(!CM_Vector2_NotEqualsF64(positiveZero, negativeZero));
}

static void TestVector2F32Interpolation(void)
{
    CM_Vector2F32 a = {0.0f, 0.0f};
    CM_Vector2F32 b = {10.0f, 0.0f};

    CM_Vector2F32 result =
        CM_Vector2_LerpF32(a, b, 0.5f);

    assert(fabsf(result.x - 5.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    result = CM_Vector2_NlerpF32(a, b, 0.5f);

    assert(fabsf(result.x - 1.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){0.0f, 1.0f},
        0.5f
    );

    assert(fabsf(result.x - 0.70710678f) < 0.0001f);
    assert(fabsf(result.y - 0.70710678f) < 0.0001f);

    /* Lerp Endpoint Tests */

    CM_Vector2F32 endpointA = {3.0f, -5.0f};
    CM_Vector2F32 endpointB = {8.0f, 12.0f};

    result = CM_Vector2_LerpF32(endpointA, endpointB, 0.0f);

    assert(result.x == endpointA.x);
    assert(result.y == endpointA.y);

    result = CM_Vector2_LerpF32(endpointA, endpointB, 1.0f);

    assert(result.x == endpointB.x);
    assert(result.y == endpointB.y);

    /* Lerp Extrapolation Tests */

    result = CM_Vector2_LerpF32(endpointA, endpointB, -1.0f);

    assert(result.x == -2.0f);
    assert(result.y == -22.0f);

    result = CM_Vector2_LerpF32(endpointA, endpointB, 2.0f);

    assert(result.x == 13.0f);
    assert(result.y == 29.0f);

    /* Lerp Large Value Stability */

    CM_Vector2F32 largeA = {-FLT_MAX, -FLT_MAX};
    CM_Vector2F32 largeB = {FLT_MAX, FLT_MAX};

    result = CM_Vector2_LerpF32(largeA, largeB, 0.5f);

    assert(result.x == 0.0f);
    assert(result.y == 0.0f);

    /* Lerp Same-Sign Large Value Stability */

    result = CM_Vector2_LerpF32(
        (CM_Vector2F32){FLT_MAX, FLT_MAX},
        (CM_Vector2F32){FLT_MAX / 2.0f, FLT_MAX / 2.0f},
        0.5f
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabsf(result.x / FLT_MAX - 0.75f) < 0.00001f);
    assert(fabsf(result.y / FLT_MAX - 0.75f) < 0.00001f);

    /* Nlerp Edge Case Tests */

    /* Same Direction */

    result = CM_Vector2_NlerpF32(
        (CM_Vector2F32){2.0f, 0.0f},
        (CM_Vector2F32){4.0f, 0.0f},
        0.5f
    );

    assert(fabsf(result.x - 1.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    /* Opposite Direction - Zero Midpoint */

    result = CM_Vector2_NlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){-1.0f, 0.0f},
        0.5f
    );

    assert(result.x == 0.0f);
    assert(result.y == 0.0f);

    /* Zero Input */

    result = CM_Vector2_NlerpF32(
        (CM_Vector2F32){0.0f, 0.0f},
        (CM_Vector2F32){1.0f, 0.0f},
        0.5f
    );

    assert(result.x == 1.0f);
    assert(result.y == 0.0f);

    /* Nlerp Non-finite Input Tests */

    result = CM_Vector2_NlerpF32(
        (CM_Vector2F32){NAN, 1.0f},
        (CM_Vector2F32){1.0f, 0.0f},
        0.5f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    result = CM_Vector2_NlerpF32(
        (CM_Vector2F32){INFINITY, 1.0f},
        (CM_Vector2F32){1.0f, 0.0f},
        0.5f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    const CM_Float32 invSqrt5 = 0.4472135955f;

    result = CM_Vector2_NlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){0.0f, 1.0f},
        -1.0f
    );

    assert(fabsf(result.x - 2.0f * invSqrt5) < 0.00001f);
    assert(fabsf(result.y + invSqrt5) < 0.00001f);

    result = CM_Vector2_NlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){0.0f, 1.0f},
        2.0f
    );

    assert(fabsf(result.x + invSqrt5) < 0.00001f);
    assert(fabsf(result.y - 2.0f * invSqrt5) < 0.00001f);

    /* Slerp Endpoint Tests */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){2.0f, 0.0f},
        (CM_Vector2F32){0.0f, 3.0f},
        0.0f
    );

    assert(fabsf(result.x - 1.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){2.0f, 0.0f},
        (CM_Vector2F32){0.0f, 3.0f},
        1.0f
    );

    assert(fabsf(result.x) < 0.00001f);
    assert(fabsf(result.y - 1.0f) < 0.00001f);

    /* Slerp Same Direction */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){2.0f, 0.0f},
        (CM_Vector2F32){4.0f, 0.0f},
        0.5f
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabsf(result.x - 1.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    /* Slerp Antiparallel Tests */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){-1.0f, 0.0f},
        0.5f
    );

    assert(fabsf(result.x) < 0.00001f);
    assert(fabsf(result.y - 1.0f) < 0.00001f);

    /* Slerp Extrapolation Tests */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){0.0f, 1.0f},
        -1.0f
    );

    assert(fabsf(result.x) < 0.00001f);
    assert(fabsf(result.y + 1.0f) < 0.00001f);

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){0.0f, 1.0f},
        2.0f
    );

    assert(fabsf(result.x + 1.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    /* Slerp Invalid Input Tests */

    /* Zero Vector */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){0.0f, 0.0f},
        (CM_Vector2F32){1.0f, 0.0f},
        0.5f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN Input */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){NAN, 1.0f},
        (CM_Vector2F32){1.0f, 0.0f},
        0.5f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Input */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){INFINITY, 1.0f},
        (CM_Vector2F32){1.0f, 0.0f},
        0.5f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Non-finite Interpolation Factor */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){0.0f, 1.0f},
        INFINITY
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Slerp Near-Parallel Tests */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){1.0f, 0.000001f},
        0.5f
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabsf(CM_Vector2_LengthF32(result) - 1.0f) < 0.00001f);

    /* Slerp Large Finite Interpolation Factor */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){0.0f, 1.0f},
        FLT_MAX
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabsf(CM_Vector2_LengthF32(result) - 1.0f) < 0.0001f);

    /* Slerp Near-Parallel Large Interpolation Factor */

    result = CM_Vector2_SlerpF32(
        (CM_Vector2F32){1.0f, 0.0f},
        (CM_Vector2F32){1.0f, 0.000001f},
        FLT_MAX
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabsf(CM_Vector2_LengthF32(result) - 1.0f) < 0.0001f);
}

static void TestVector2F64Interpolation(void)
{
    CM_Vector2F64 a = {0.0, 0.0};
    CM_Vector2F64 b = {10.0, 0.0};

    CM_Vector2F64 result =
        CM_Vector2_LerpF64(a, b, 0.5);

    assert(fabs(result.x - 5.0) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);

    result = CM_Vector2_NlerpF64(a, b, 0.5);

    assert(fabs(result.x - 1.0) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){0.0, 1.0},
        0.5
    );

    assert(fabs(result.x - 0.7071067811865476) < 0.0000000001);
    assert(fabs(result.y - 0.7071067811865476) < 0.0000000001);

    /* Lerp Endpoint Tests */

    CM_Vector2F64 endpointA = {3.0, -5.0};
    CM_Vector2F64 endpointB = {8.0, 12.0};

    result = CM_Vector2_LerpF64(endpointA, endpointB, 0.0);

    assert(result.x == endpointA.x);
    assert(result.y == endpointA.y);

    result = CM_Vector2_LerpF64(endpointA, endpointB, 1.0);

    assert(result.x == endpointB.x);
    assert(result.y == endpointB.y);

    /* Lerp Extrapolation Tests */

    result = CM_Vector2_LerpF64(endpointA, endpointB, -1.0);

    assert(result.x == -2.0);
    assert(result.y == -22.0);

    result = CM_Vector2_LerpF64(endpointA, endpointB, 2.0);

    assert(result.x == 13.0);
    assert(result.y == 29.0);

    /* Lerp Large Value Stability */

    CM_Vector2F64 largeA = {-DBL_MAX, -DBL_MAX};
    CM_Vector2F64 largeB = {DBL_MAX, DBL_MAX};

    result = CM_Vector2_LerpF64(largeA, largeB, 0.5);

    assert(result.x == 0.0);
    assert(result.y == 0.0);

    /* Lerp Same-Sign Large Value Stability */

    result = CM_Vector2_LerpF64(
        (CM_Vector2F64){DBL_MAX, DBL_MAX},
        (CM_Vector2F64){DBL_MAX / 2.0, DBL_MAX / 2.0},
        0.5
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabs(result.x / DBL_MAX - 0.75) < 0.0000000001);
    assert(fabs(result.y / DBL_MAX - 0.75) < 0.0000000001);

    /* Nlerp Edge Case Tests */

    /* Same Direction */

    result = CM_Vector2_NlerpF64(
        (CM_Vector2F64){2.0, 0.0},
        (CM_Vector2F64){4.0, 0.0},
        0.5
    );

    assert(fabs(result.x - 1.0) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);

    /* Opposite Direction - Zero Midpoint */

    result = CM_Vector2_NlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){-1.0, 0.0},
        0.5
    );

    assert(result.x == 0.0);
    assert(result.y == 0.0);

    /* Zero Input */

    result = CM_Vector2_NlerpF64(
        (CM_Vector2F64){0.0, 0.0},
        (CM_Vector2F64){1.0, 0.0},
        0.5
    );

    assert(result.x == 1.0);
    assert(result.y == 0.0);

    /* Nlerp Non-finite Input Tests */

    result = CM_Vector2_NlerpF64(
        (CM_Vector2F64){NAN, 1.0},
        (CM_Vector2F64){1.0, 0.0},
        0.5
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    result = CM_Vector2_NlerpF64(
        (CM_Vector2F64){INFINITY, 1.0},
        (CM_Vector2F64){1.0, 0.0},
        0.5
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Nlerp Extrapolation Tests */

    const CM_Float64 invSqrt5 = 0.4472135954999579;

    result = CM_Vector2_NlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){0.0, 1.0},
        -1.0
    );

    assert(fabs(result.x - 2.0 * invSqrt5) < 0.0000000001);
    assert(fabs(result.y + invSqrt5) < 0.0000000001);

    result = CM_Vector2_NlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){0.0, 1.0},
        2.0
    );

    assert(fabs(result.x + invSqrt5) < 0.0000000001);
    assert(fabs(result.y - 2.0 * invSqrt5) < 0.0000000001);

    /* Slerp Endpoint Tests */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){2.0, 0.0},
        (CM_Vector2F64){0.0, 3.0},
        0.0
    );

    assert(fabs(result.x - 1.0) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){2.0, 0.0},
        (CM_Vector2F64){0.0, 3.0},
        1.0
    );

    assert(fabs(result.x) < 0.0000000001);
    assert(fabs(result.y - 1.0) < 0.0000000001);

    /* Slerp Same Direction */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){2.0, 0.0},
        (CM_Vector2F64){4.0, 0.0},
        0.5
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabs(result.x - 1.0) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);

    /* Slerp Antiparallel Tests */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){-1.0, 0.0},
        0.5
    );

    assert(fabs(result.x) < 0.0000000001);
    assert(fabs(result.y - 1.0) < 0.0000000001);

    /* Slerp Extrapolation Tests */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){0.0, 1.0},
        -1.0
    );

    assert(fabs(result.x) < 0.0000000001);
    assert(fabs(result.y + 1.0) < 0.0000000001);

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){0.0, 1.0},
        2.0
    );

    assert(fabs(result.x + 1.0) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);

    /* Slerp Invalid Input Tests */

    /* Zero Vector */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){0.0, 0.0},
        (CM_Vector2F64){1.0, 0.0},
        0.5
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN Input */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){NAN, 1.0},
        (CM_Vector2F64){1.0, 0.0},
        0.5
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Input */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){INFINITY, 1.0},
        (CM_Vector2F64){1.0, 0.0},
        0.5
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Non-finite Interpolation Factor */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){0.0, 1.0},
        INFINITY
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Slerp Near-Parallel Tests */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){1.0, 0.000000000001},
        0.5
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabs(CM_Vector2_LengthF64(result) - 1.0) < 0.0000000001);

    /* Slerp Large Finite Interpolation Factor */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){0.0, 1.0},
        DBL_MAX
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabs(CM_Vector2_LengthF64(result) - 1.0) < 0.0000000001);

    /* Slerp Near-Parallel Large Interpolation Factor */

    result = CM_Vector2_SlerpF64(
        (CM_Vector2F64){1.0, 0.0},
        (CM_Vector2F64){1.0, 0.000000000001},
        DBL_MAX
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabs(CM_Vector2_LengthF64(result) - 1.0) < 0.0000000001);
}

static void TestVector2F32ReflectProject(void)
{
    CM_Vector2F32 value = {3.0f, -4.0f};
    CM_Vector2F32 normal = {0.0f, 1.0f};

    CM_Vector2F32 result =
        CM_Vector2_ReflectF32(value, normal);

    assert(fabsf(result.x - 3.0f) < 0.00001f);
    assert(fabsf(result.y - 4.0f) < 0.00001f);

    CM_Vector2F32 onto = {2.0f, 0.0f};

    result = CM_Vector2_ProjectF32(value, onto);

    assert(fabsf(result.x - 3.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    result = CM_Vector2_ProjectF32(
        value, (CM_Vector2F32){0.0f, 0.0f}
    );

    assert(result.x == 0.0f && result.y == 0.0f);

    /* Non-unit normal */

    result = CM_Vector2_ReflectF32(
        (CM_Vector2F32){3.0f, -4.0f},
        (CM_Vector2F32){0.0f, 2.0f}
    );

    assert(fabsf(result.x - 3.0f) < 0.00001f);
    assert(fabsf(result.y - 4.0f) < 0.00001f);

    /* Extreme finite reflection */

    result = CM_Vector2_ReflectF32(
        (CM_Vector2F32){FLT_MAX, FLT_MAX},
        (CM_Vector2F32){1.0f, 1.0f}
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabsf(result.x / FLT_MAX + 1.0f) < 0.0001f);
    assert(fabsf(result.y / FLT_MAX + 1.0f) < 0.0001f);

    /* Zero normal */

    result = CM_Vector2_ReflectF32(
        (CM_Vector2F32){3.0f, -4.0f},
        (CM_Vector2F32){0.0f, 0.0f}
    );
    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Extremely large non-zero projection vector */

    result = CM_Vector2_ProjectF32(
        (CM_Vector2F32){3.0f, -4.0f},
        (CM_Vector2F32){FLT_MAX, 0.0f}
    );

    assert(fabsf(result.x - 3.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    /* Extremely small non-zero projection vector */

    result = CM_Vector2_ProjectF32(
        (CM_Vector2F32){3.0f, -4.0f},
        (CM_Vector2F32){nextafterf(0.0f, 1.0f), 0.0f}
    );

    assert(fabsf(result.x - 3.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    /* NaN normal */

    result = CM_Vector2_ReflectF32(
        (CM_Vector2F32){3.0f, -4.0f},
        (CM_Vector2F32){NAN, 1.0f}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite normal */

    result = CM_Vector2_ReflectF32(
        (CM_Vector2F32){3.0f, -4.0f},
        (CM_Vector2F32){INFINITY, 1.0f}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN value */

    result = CM_Vector2_ReflectF32(
        (CM_Vector2F32){NAN, -4.0f},
        (CM_Vector2F32){0.0f, 1.0f}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite value */

    result = CM_Vector2_ReflectF32(
        (CM_Vector2F32){INFINITY, -4.0f},
        (CM_Vector2F32){1.0f, 0.0f}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN projection vector */

    result = CM_Vector2_ProjectF32(
        (CM_Vector2F32){3.0f, -4.0f},
        (CM_Vector2F32){NAN, 1.0f}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite projection vector */

    result = CM_Vector2_ProjectF32(
        (CM_Vector2F32){3.0f, -4.0f},
        (CM_Vector2F32){INFINITY, 1.0f}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN projection value */

    result = CM_Vector2_ProjectF32(
        (CM_Vector2F32){NAN, -4.0f},
        (CM_Vector2F32){1.0f, 0.0f}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite projection value */

    result = CM_Vector2_ProjectF32(
        (CM_Vector2F32){INFINITY, -4.0f},
        (CM_Vector2F32){1.0f, 0.0f}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Extreme finite projection value */

    result = CM_Vector2_ProjectF32(
        (CM_Vector2F32){FLT_MAX, FLT_MAX},
        (CM_Vector2F32){1.0f, 1.0f}
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));
    assert(fabsf(result.x / FLT_MAX - 1.0f) < 1.0e-5f);
    assert(fabsf(result.y / FLT_MAX - 1.0f) < 1.0e-5f);
}

static void TestVector2F64ReflectProject(void)
{
    CM_Vector2F64 value = {3.0, -4.0};
    CM_Vector2F64 normal = {0.0, 1.0};

    CM_Vector2F64 result =
        CM_Vector2_ReflectF64(value, normal);

    assert(fabs(result.x - 3.0) < 0.0000000001);
    assert(fabs(result.y - 4.0) < 0.0000000001);

    CM_Vector2F64 onto = {2.0, 0.0};

    result = CM_Vector2_ProjectF64(value, onto);

    assert(fabs(result.x - 3.0) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);

    result = CM_Vector2_ProjectF64(
        value, (CM_Vector2F64){0.0, 0.0}
    );

    assert(result.x == 0.0 && result.y == 0.0);

    /* Non-unit normal */

    result = CM_Vector2_ReflectF64(
        (CM_Vector2F64){3.0, -4.0},
        (CM_Vector2F64){0.0, 2.0}
    );

    assert(fabs(result.x - 3.0) < 0.0000000001);
    assert(fabs(result.y - 4.0) < 0.0000000001);

    /* Extreme finite reflection */

    result = CM_Vector2_ReflectF64(
        (CM_Vector2F64){DBL_MAX, DBL_MAX},
        (CM_Vector2F64){1.0, 1.0}
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabs(result.x / DBL_MAX + 1.0) < 0.0000000001);
    assert(fabs(result.y / DBL_MAX + 1.0) < 0.0000000001);

    /* Zero normal */

    result = CM_Vector2_ReflectF64(
        (CM_Vector2F64){3.0, -4.0},
        (CM_Vector2F64){0.0, 0.0}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Extremely large non-zero projection vector */

    result = CM_Vector2_ProjectF64(
        (CM_Vector2F64){3.0, -4.0},
        (CM_Vector2F64){DBL_MAX, 0.0}
    );

    assert(fabs(result.x - 3.0) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);

    /* Extremely small non-zero projection vector */

    result = CM_Vector2_ProjectF64(
        (CM_Vector2F64){3.0, -4.0},
        (CM_Vector2F64){nextafter(0.0, 1.0), 0.0}
    );

    assert(fabs(result.x - 3.0) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);

    /* NaN normal */

    result = CM_Vector2_ReflectF64(
        (CM_Vector2F64){3.0, -4.0},
        (CM_Vector2F64){NAN, 1.0}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite normal */

    result = CM_Vector2_ReflectF64(
        (CM_Vector2F64){3.0, -4.0},
        (CM_Vector2F64){INFINITY, 1.0}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN value */

    result = CM_Vector2_ReflectF64(
        (CM_Vector2F64){NAN, -4.0},
        (CM_Vector2F64){0.0, 1.0}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite value */

    result = CM_Vector2_ReflectF64(
        (CM_Vector2F64){INFINITY, -4.0},
        (CM_Vector2F64){1.0, 0.0}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN projection vector */

    result = CM_Vector2_ProjectF64(
        (CM_Vector2F64){3.0, -4.0},
        (CM_Vector2F64){NAN, 1.0}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite projection vector */

    result = CM_Vector2_ProjectF64(
        (CM_Vector2F64){3.0, -4.0},
        (CM_Vector2F64){INFINITY, 1.0}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN projection value */

    result = CM_Vector2_ProjectF64(
        (CM_Vector2F64){NAN, -4.0},
        (CM_Vector2F64){1.0, 0.0}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite projection value */

    result = CM_Vector2_ProjectF64(
        (CM_Vector2F64){INFINITY, -4.0},
        (CM_Vector2F64){1.0, 0.0}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Extreme finite projection value */

    result = CM_Vector2_ProjectF64(
        (CM_Vector2F64){DBL_MAX, DBL_MAX},
        (CM_Vector2F64){1.0, 1.0}
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));
    assert(fabs(result.x / DBL_MAX - 1.0) < 1.0e-10);
    assert(fabs(result.y / DBL_MAX - 1.0) < 1.0e-10);
}

static void TestVector2F32AngleBetween(void)
{
    CM_Vector2F32 x = {1.0f, 0.0f};
    CM_Vector2F32 y = {0.0f, 1.0f};

    CM_Float32 angle = CM_Vector2_AngleBetweenF32(x, y);
    assert(fabsf(angle - 1.57079632679f) < 0.0001f);

    angle = CM_Vector2_SignedAngleF32(x, y);
    assert(fabsf(angle - 1.57079632679f) < 0.0001f);

    angle = CM_Vector2_SignedAngleF32(y, x);
    assert(fabsf(angle + 1.57079632679f) < 0.0001f);

    CM_Vector2F32 perpendicular = CM_Vector2_PerpendicularF32(x);
    assert(perpendicular.x == 0.0f);
    assert(perpendicular.y == 1.0f);

    /* Near-parallel vectors */

    CM_Vector2F32 nearParallel = {1.0f, 0.000001f};

    angle = CM_Vector2_AngleBetweenF32(x, nearParallel);

    assert(angle > 0.0f);
    assert(angle < 0.00001f);

    /* Near-antiparallel vectors */

    CM_Vector2F32 nearAntiparallel = {-1.0f, 0.000001f};

    angle = CM_Vector2_AngleBetweenF32(x, nearAntiparallel);

    assert(angle < 3.1415927f);
    assert(angle > 3.1415f);

    /* Signed angle: near-parallel vectors */

    angle = CM_Vector2_SignedAngleF32(x, nearParallel);

    assert(angle > 0.0f);
    assert(angle < 0.00001f);

    /* Signed angle: near-antiparallel vectors */

    angle = CM_Vector2_SignedAngleF32(x, nearAntiparallel);

    assert(angle < 3.1415927f);
    assert(angle > 3.1415f);

    /* Signed angle: opposite vectors */

    CM_Vector2F32 opposite = {-1.0f, 0.0f};

    angle = CM_Vector2_SignedAngleF32(x, opposite);

    assert(fabsf(angle - 3.14159265358979323846f) < 0.0001f);

    /* Signed angle: zero vector */

    CM_Vector2F32 zero = {0.0f, 0.0f};

    assert(isnan(CM_Vector2_SignedAngleF32(x, zero)));
}

static void TestVector2F64AngleBetween(void)
{
    CM_Vector2F64 x = {1.0, 0.0};
    CM_Vector2F64 y = {0.0, 1.0};

    CM_Float64 angle = CM_Vector2_AngleBetweenF64(x, y);
    assert(fabs(angle - 1.5707963267948966) < 0.0000000001);

    angle = CM_Vector2_SignedAngleF64(x, y);
    assert(fabs(angle - 1.5707963267948966) < 0.0000000001);

    angle = CM_Vector2_SignedAngleF64(y, x);
    assert(fabs(angle + 1.5707963267948966) < 0.0000000001);

    CM_Vector2F64 perpendicular = CM_Vector2_PerpendicularF64(x);
    assert(perpendicular.x == 0.0);
    assert(perpendicular.y == 1.0);

    /* Near-parallel vectors */

    CM_Vector2F64 nearParallel = {1.0, 0.000000000001};

    angle = CM_Vector2_AngleBetweenF64(x, nearParallel);

    assert(angle > 0.0);
    assert(angle < 0.00000000001);

    /* Near-antiparallel vectors */

    CM_Vector2F64 nearAntiparallel = {-1.0, 0.000000000001};

    angle = CM_Vector2_AngleBetweenF64(x, nearAntiparallel);

    assert(angle < 3.1415926535897932);
    assert(angle > 3.1415926535);

    /* Signed angle: near-parallel vectors */

    angle = CM_Vector2_SignedAngleF64(x, nearParallel);
    assert(angle > 0.0);
    assert(angle < 0.00000000001);

    /* Signed angle: near-antiparallel vectors */

    angle = CM_Vector2_SignedAngleF64(x, nearAntiparallel);

    assert(angle < 3.1415926535897932);
    assert(angle > 3.1415926535);

    /* Signed angle: opposite vectors */

    CM_Vector2F64 opposite = {-1.0, 0.0};

    angle = CM_Vector2_SignedAngleF64(x, opposite);

    assert(fabs(angle - 3.14159265358979323846) < 0.0000000001);

    /* Signed angle: zero vector */

    CM_Vector2F64 zero = {0.0, 0.0};

    assert(isnan(CM_Vector2_SignedAngleF64(x, zero)));
}

static void TestVector2F32Utilities(void)
{
    CM_Vector2F32 a = {-3.0f, 5.0f};
    CM_Vector2F32 b = {2.0f, 4.0f};

    CM_Vector2F32 result = CM_Vector2_MinF32(a, b);
    assert(result.x == -3.0f && result.y == 4.0f);

    result = CM_Vector2_MaxF32(a, b);
    assert(result.x == 2.0f && result.y == 5.0f);

    result = CM_Vector2_ClampF32(
        a,
        (CM_Vector2F32){-2.0f, 0.0f},
        (CM_Vector2F32){2.0f, 4.0f}
    );
    assert(result.x == -2.0f && result.y == 4.0f);

    result = CM_Vector2_AbsF32(a);
    assert(result.x == 3.0f && result.y == 5.0f);

    result = CM_Vector2_SignF32(a);
    assert(result.x == -1.0f && result.y == 1.0f);


    /* NaN propagation */

    CM_Vector2F32 nanValue = {NAN, 2.0f};
    CM_Vector2F32 normalValue = {1.0f, 3.0f};

    CM_Vector2F32 minResult =
        CM_Vector2_MinF32(nanValue, normalValue);

    assert(isnan(minResult.x));
    assert(minResult.y == 2.0f);

    CM_Vector2F32 maxResult =
        CM_Vector2_MaxF32(nanValue, normalValue);

    assert(isnan(maxResult.x));
    assert(maxResult.y == 3.0f);

    CM_Vector2F32 clampResult =
        CM_Vector2_ClampF32(
            nanValue,
            (CM_Vector2F32){0.0f, 0.0f},
            (CM_Vector2F32){4.0f, 4.0f}
        );

    assert(isnan(clampResult.x));
    assert(clampResult.y == 2.0f);

}

static void TestVector2F64Utilities(void)
{
    CM_Vector2F64 a = {-3.0, 5.0};
    CM_Vector2F64 b = {2.0, 4.0};

    CM_Vector2F64 result = CM_Vector2_MinF64(a, b);
    assert(result.x == -3.0 && result.y == 4.0);

    result = CM_Vector2_MaxF64(a, b);
    assert(result.x == 2.0 && result.y == 5.0);

    result = CM_Vector2_ClampF64(
        a,
        (CM_Vector2F64){-2.0, 0.0},
        (CM_Vector2F64){2.0, 4.0}
    );
    assert(result.x == -2.0 && result.y == 4.0);

    result = CM_Vector2_AbsF64(a);
    assert(result.x == 3.0 && result.y == 5.0);

    result = CM_Vector2_SignF64(a);
    assert(result.x == -1.0 && result.y == 1.0);

    /* NaN propagation */

    CM_Vector2F64 nanValue = {NAN, 2.0};
    CM_Vector2F64 normalValue = {1.0, 3.0};

    CM_Vector2F64 minResult =
        CM_Vector2_MinF64(nanValue, normalValue);

    assert(isnan(minResult.x));
    assert(minResult.y == 2.0);

    CM_Vector2F64 maxResult =
        CM_Vector2_MaxF64(nanValue, normalValue);

    assert(isnan(maxResult.x));
    assert(maxResult.y == 3.0);

    CM_Vector2F64 clampResult =
        CM_Vector2_ClampF64(
            nanValue,
            (CM_Vector2F64){0.0, 0.0},
            (CM_Vector2F64){4.0, 4.0}
        );

    assert(isnan(clampResult.x));
    assert(clampResult.y == 2.0);
}

static void TestVector2F32Movement(void)
{
    CM_Vector2F32 current = {0.0f, 0.0f};
    CM_Vector2F32 target = {10.0f, 0.0f};

    CM_Vector2F32 result =
        CM_Vector2_MoveTowardsF32(current, target, 3.0f);

    assert(fabsf(result.x - 3.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    result = CM_Vector2_MoveTowardsF32(current, target, 20.0f);
    assert(result.x == 10.0f && result.y == 0.0f);

    /* Zero Maximum Distance */

    result = CM_Vector2_MoveTowardsF32(
        current, target, 0.0f
    );

    assert(result.x == current.x);
    assert(result.y == current.y);

    /* Negative Maximum Distance */

    result = CM_Vector2_MoveTowardsF32(
        current, target, -1.0f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Current Equals Target */

    result = CM_Vector2_MoveTowardsF32(
        current, current, 3.0f
    );

    assert(result.x == current.x);
    assert(result.y == current.y);

    /* NaN Current Input */

    result = CM_Vector2_MoveTowardsF32(
        (CM_Vector2F32){NAN, 0.0f},
        target,
        1.0f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN Target Input */

    result = CM_Vector2_MoveTowardsF32(
        current,
        (CM_Vector2F32){NAN, 0.0f},
        1.0f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN Maximum Distance */

    result = CM_Vector2_MoveTowardsF32(
        current,
        target,
        NAN
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Current Input */

    result = CM_Vector2_MoveTowardsF32(
        (CM_Vector2F32){INFINITY, 0.0f},
        target,
        1.0f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Target Input */

    result = CM_Vector2_MoveTowardsF32(
        current,
        (CM_Vector2F32){0.0f, INFINITY},
        1.0f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Maximum Distance */

    result = CM_Vector2_MoveTowardsF32(
        current,
        target,
        INFINITY
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Extreme Finite Coordinates */

    result = CM_Vector2_MoveTowardsF32(
        (CM_Vector2F32){FLT_MAX, 0.0f},
        (CM_Vector2F32){-FLT_MAX, 0.0f},
        FLT_MAX
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabsf(result.x) < 1.0f);
    assert(result.y == 0.0f);

    /* Direction - Same Position */

    result = CM_Vector2_DirectionF32(
        current,
        current
    );

    assert(result.x == 0.0f);
    assert(result.y == 0.0f);

    /* Direction - NaN Input */

    result = CM_Vector2_DirectionF32(
        (CM_Vector2F32){NAN, 0.0f},
        target
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Direction - Infinite Input */

    result = CM_Vector2_DirectionF32(
        current,
        (CM_Vector2F32){0.0f, INFINITY}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Direction - Extreme Finite Coordinates */

    result = CM_Vector2_DirectionF32(
        (CM_Vector2F32){FLT_MAX, 0.0f},
        (CM_Vector2F32){-FLT_MAX, 0.0f}
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));
    assert(fabsf(result.x + 1.0f) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);

    result = CM_Vector2_ClampMagnitudeF32(
        (CM_Vector2F32){6.0f, 8.0f}, 5.0f
    );

    assert(fabsf(result.x - 3.0f) < 0.00001f);
    assert(fabsf(result.y - 4.0f) < 0.00001f);

    /* ClampMagnitude - Zero Vector */

    result = CM_Vector2_ClampMagnitudeF32(
        (CM_Vector2F32){0.0f, 0.0f},
        5.0f
    );

    assert(result.x == 0.0f);
    assert(result.y == 0.0f);

    /* ClampMagnitude - Zero Maximum */

    result = CM_Vector2_ClampMagnitudeF32(
        (CM_Vector2F32){6.0f, 8.0f},
        0.0f
    );

    assert(result.x == 0.0f);
    assert(result.y == 0.0f);

    /* ClampMagnitude - Negative Maximum */

    result = CM_Vector2_ClampMagnitudeF32(
        (CM_Vector2F32){6.0f, 8.0f},
        -1.0f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* ClampMagnitude - NaN Input */

    result = CM_Vector2_ClampMagnitudeF32(
        (CM_Vector2F32){NAN, 8.0f},
        5.0f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* ClampMagnitude - Infinite Input */

    result = CM_Vector2_ClampMagnitudeF32(
        (CM_Vector2F32){INFINITY, 8.0f},
        5.0f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* ClampMagnitude - NaN Maximum */

    result = CM_Vector2_ClampMagnitudeF32(
        (CM_Vector2F32){6.0f, 8.0f},
        NAN
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* ClampMagnitude - Infinite Maximum */

    result = CM_Vector2_ClampMagnitudeF32(
        (CM_Vector2F32){6.0f, 8.0f},
        INFINITY
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* ClampMagnitude - Extreme Finite Inputs */

    result = CM_Vector2_ClampMagnitudeF32(
        (CM_Vector2F32){FLT_MAX, FLT_MAX},
        FLT_MAX
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabsf(result.x / FLT_MAX - 0.70710678f) < 0.00001f);
    assert(fabsf(result.y / FLT_MAX - 0.70710678f) < 0.00001f);

    result = CM_Vector2_DirectionF32(
        (CM_Vector2F32){1.0f, 2.0f},
        (CM_Vector2F32){4.0f, 6.0f}
    );

    assert(fabsf(result.x - 0.6f) < 0.00001f);
    assert(fabsf(result.y - 0.8f) < 0.00001f);
}

static void TestVector2F64Movement(void)
{
    CM_Vector2F64 current = {0.0, 0.0};
    CM_Vector2F64 target = {10.0, 0.0};

    CM_Vector2F64 result =
        CM_Vector2_MoveTowardsF64(current, target, 3.0);

    assert(fabs(result.x - 3.0) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);

    result = CM_Vector2_MoveTowardsF64(current, target, 20.0);
    assert(result.x == 10.0 && result.y == 0.0);

    /* Zero Maximum Distance */

    result = CM_Vector2_MoveTowardsF64(
        current, target, 0.0
    );

    assert(result.x == current.x);
    assert(result.y == current.y);

    /* Negative Maximum Distance */

    result = CM_Vector2_MoveTowardsF64(
        current, target, -1.0
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Current Equals Target */

    result = CM_Vector2_MoveTowardsF64(
        current, current, 3.0
    );

    assert(result.x == current.x);
    assert(result.y == current.y);

    /* NaN Current Input */

    result = CM_Vector2_MoveTowardsF64(
        (CM_Vector2F64){NAN, 0.0},
        target,
        1.0
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN Target Input */

    result = CM_Vector2_MoveTowardsF64(
        current,
        (CM_Vector2F64){NAN, 0.0},
        1.0
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN Maximum Distance */

    result = CM_Vector2_MoveTowardsF64(
        current,
        target,
        NAN
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Current Input */

    result = CM_Vector2_MoveTowardsF64(
        (CM_Vector2F64){INFINITY, 0.0},
        target,
        1.0
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Target Input */

    result = CM_Vector2_MoveTowardsF64(
        current,
        (CM_Vector2F64){0.0, INFINITY},
        1.0
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Maximum Distance */

    result = CM_Vector2_MoveTowardsF64(
        current,
        target,
        INFINITY
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Extreme Finite Coordinates */

    result = CM_Vector2_MoveTowardsF64(
        (CM_Vector2F64){DBL_MAX, 0.0},
        (CM_Vector2F64){-DBL_MAX, 0.0},
        DBL_MAX
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabs(result.x) < 1.0);
    assert(result.y == 0.0);

    /* Direction - Same Position */

    result = CM_Vector2_DirectionF64(
        current,
        current
    );

    assert(result.x == 0.0);
    assert(result.y == 0.0);

    /* Direction - NaN Input */

    result = CM_Vector2_DirectionF64(
        (CM_Vector2F64){NAN, 0.0},
        target
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Direction - Infinite Input */

    result = CM_Vector2_DirectionF64(
        current,
        (CM_Vector2F64){0.0, INFINITY}
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Direction - Extreme Finite Coordinates */

    result = CM_Vector2_DirectionF64(
        (CM_Vector2F64){DBL_MAX, 0.0},
        (CM_Vector2F64){-DBL_MAX, 0.0}
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));
    assert(fabs(result.x + 1.0) < 1e-12);
    assert(fabs(result.y) < 1e-12);

    result = CM_Vector2_ClampMagnitudeF64(
        (CM_Vector2F64){6.0, 8.0}, 5.0
    );

    assert(fabs(result.x - 3.0) < 0.0000000001);
    assert(fabs(result.y - 4.0) < 0.0000000001);

    /* ClampMagnitude - Zero Vector */

    result = CM_Vector2_ClampMagnitudeF64(
        (CM_Vector2F64){0.0, 0.0},
        5.0
    );

    assert(result.x == 0.0);
    assert(result.y == 0.0);

    /* ClampMagnitude - Zero Maximum */

    result = CM_Vector2_ClampMagnitudeF64(
        (CM_Vector2F64){6.0, 8.0},
        0.0
    );

    assert(result.x == 0.0);
    assert(result.y == 0.0);

    /* ClampMagnitude - Negative Maximum */

    result = CM_Vector2_ClampMagnitudeF64(
        (CM_Vector2F64){6.0, 8.0},
        -1.0
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* ClampMagnitude - NaN Input */

    result = CM_Vector2_ClampMagnitudeF64(
        (CM_Vector2F64){NAN, 8.0},
        5.0
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* ClampMagnitude - Infinite Input */

    result = CM_Vector2_ClampMagnitudeF64(
        (CM_Vector2F64){INFINITY, 8.0},
        5.0
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* ClampMagnitude - NaN Maximum */

    result = CM_Vector2_ClampMagnitudeF64(
        (CM_Vector2F64){6.0, 8.0},
        NAN
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* ClampMagnitude - Infinite Maximum */

    result = CM_Vector2_ClampMagnitudeF64(
        (CM_Vector2F64){6.0, 8.0},
        INFINITY
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* ClampMagnitude - Extreme Finite Inputs */

    result = CM_Vector2_ClampMagnitudeF64(
        (CM_Vector2F64){DBL_MAX, DBL_MAX},
        DBL_MAX
    );

    assert(isfinite(result.x));
    assert(isfinite(result.y));

    assert(fabs(result.x / DBL_MAX - 0.7071067811865475) < 1e-12);
    assert(fabs(result.y / DBL_MAX - 0.7071067811865475) < 1e-12);

    result = CM_Vector2_DirectionF64(
        (CM_Vector2F64){1.0, 2.0},
        (CM_Vector2F64){4.0, 6.0}
    );

    assert(fabs(result.x - 0.6) < 0.0000000001);
    assert(fabs(result.y - 0.8) < 0.0000000001);
}

static void TestVector2F32Rotation(void)
{
    const float halfPi = 1.57079632679f;

    CM_Vector2F32 result = CM_Vector2_RotateF32(
        (CM_Vector2F32){1.0f, 0.0f},
        halfPi
    );

    assert(fabsf(result.x) < 0.00001f);
    assert(fabsf(result.y - 1.0f) < 0.00001f);

    result = CM_Vector2_RotateF32(
        (CM_Vector2F32){3.0f, 4.0f},
        0.0f
    );

    assert(result.x == 3.0f && result.y == 4.0f);

    /* Negative Angle - Clockwise Rotation */

    result = CM_Vector2_RotateF32(
        (CM_Vector2F32){1.0f, 0.0f},
        -halfPi
    );

    assert(fabsf(result.x) < 0.00001f);
    assert(fabsf(result.y + 1.0f) < 0.00001f);

    /* NaN Vector Input */

    result = CM_Vector2_RotateF32(
        (CM_Vector2F32){NAN, 1.0f},
        0.0f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Vector Input */

    result = CM_Vector2_RotateF32(
        (CM_Vector2F32){INFINITY, 1.0f},
        0.0f
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN Angle */

    result = CM_Vector2_RotateF32(
        (CM_Vector2F32){1.0f, 0.0f},
        NAN
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Angle */

    result = CM_Vector2_RotateF32(
        (CM_Vector2F32){1.0f, 0.0f},
        INFINITY
    );

    assert(isnan(result.x));
    assert(isnan(result.y));
}

static void TestVector2F64Rotation(void)
{
    const double halfPi = 1.5707963267948966;

    CM_Vector2F64 result = CM_Vector2_RotateF64(
        (CM_Vector2F64){1.0, 0.0},
        halfPi
    );

    assert(fabs(result.x) < 0.0000000001);
    assert(fabs(result.y - 1.0) < 0.0000000001);

    result = CM_Vector2_RotateF64(
        (CM_Vector2F64){3.0, 4.0},
        0.0
    );

    assert(result.x == 3.0 && result.y == 4.0);

    /* Negative Angle - Clockwise Rotation */

    result = CM_Vector2_RotateF64(
        (CM_Vector2F64){1.0, 0.0},
        -halfPi
    );

    assert(fabs(result.x) < 0.0000000001);
    assert(fabs(result.y + 1.0) < 0.0000000001);

    /* NaN Vector Input */

    result = CM_Vector2_RotateF64(
        (CM_Vector2F64){NAN, 1.0},
        0.0
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Vector Input */

    result = CM_Vector2_RotateF64(
        (CM_Vector2F64){INFINITY, 1.0},
        0.0
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* NaN Angle */

    result = CM_Vector2_RotateF64(
        (CM_Vector2F64){1.0, 0.0},
        NAN
    );

    assert(isnan(result.x));
    assert(isnan(result.y));

    /* Infinite Angle */

    result = CM_Vector2_RotateF64(
        (CM_Vector2F64){1.0, 0.0},
        INFINITY
    );

    assert(isnan(result.x));
    assert(isnan(result.y));
}

static void TestVector2F32EdgeCases(void)
{
    const float nanValue = NAN;

    /* Zero normalization */
    CM_Vector2F32 result =
        CM_Vector2_NormalizeF32((CM_Vector2F32){0.0f, 0.0f});

    assert(result.x == 0.0f && result.y == 0.0f);

    /* Division by zero */
    result = CM_Vector2_DivideScalarF32(
        (CM_Vector2F32){4.0f, 8.0f}, 0.0f
    );

    assert(isnan(result.x) && isnan(result.y));

    /* NaN comparison */
    assert(!CM_Vector2_EqualsF32(
        (CM_Vector2F32){nanValue, 2.0f},
        (CM_Vector2F32){nanValue, 2.0f}
    ));

    /* Invalid clamp range */
    result = CM_Vector2_ClampF32(
        (CM_Vector2F32){1.0f, 2.0f},
        (CM_Vector2F32){3.0f, 0.0f},
        (CM_Vector2F32){2.0f, 4.0f}
    );

    assert(isnan(result.x));
    assert(result.y == 2.0f);

    /* Sign of zero */
    result = CM_Vector2_SignF32(
        (CM_Vector2F32){-0.0f, 0.0f}
    );

    assert(result.x == 0.0f && result.y == 0.0f);

    /* Negative epsilon is invalid */
    assert(!CM_Vector2_ApproximatelyEqualsF32(
        (CM_Vector2F32){1.0f, 2.0f},
        (CM_Vector2F32){1.0f, 2.0f},
        -0.001f
    ));
}

static void TestVector2F64EdgeCases(void)
{
    const double nanValue = NAN;

    CM_Vector2F64 result =
        CM_Vector2_NormalizeF64((CM_Vector2F64){0.0, 0.0});

    assert(result.x == 0.0 && result.y == 0.0);

    result = CM_Vector2_DivideScalarF64(
        (CM_Vector2F64){4.0, 8.0}, 0.0
    );

    assert(isnan(result.x) && isnan(result.y));

    assert(!CM_Vector2_EqualsF64(
        (CM_Vector2F64){nanValue, 2.0},
        (CM_Vector2F64){nanValue, 2.0}
    ));

    result = CM_Vector2_ClampF64(
        (CM_Vector2F64){1.0, 2.0},
        (CM_Vector2F64){3.0, 0.0},
        (CM_Vector2F64){2.0, 4.0}
    );

    assert(isnan(result.x));
    assert(result.y == 2.0);

    result = CM_Vector2_SignF64(
        (CM_Vector2F64){-0.0, 0.0}
    );

    assert(result.x == 0.0 && result.y == 0.0);

    assert(!CM_Vector2_ApproximatelyEqualsF64(
        (CM_Vector2F64){1.0, 2.0},
        (CM_Vector2F64){1.0, 2.0},
        -0.001
    ));
}

static void TestVector3F32Constants(void)
{
    CM_Vector3F32 zero = CM_Vector3_ZeroF32();
    assert(zero.x == 0.0f && zero.y == 0.0f && zero.z == 0.0f);

    CM_Vector3F32 one = CM_Vector3_OneF32();
    assert(one.x == 1.0f && one.y == 1.0f && one.z == 1.0f);

    CM_Vector3F32 unitX = CM_Vector3_UnitXF32();
    assert(unitX.x == 1.0f && unitX.y == 0.0f && unitX.z == 0.0f);

    CM_Vector3F32 unitY = CM_Vector3_UnitYF32();
    assert(unitY.x == 0.0f && unitY.y == 1.0f && unitY.z == 0.0f);

    CM_Vector3F32 unitZ = CM_Vector3_UnitZF32();
    assert(unitZ.x == 0.0f && unitZ.y == 0.0f && unitZ.z == 1.0f);

    CM_Vector3F32 negativeUnitX = CM_Vector3_NegativeUnitXF32();
    assert(negativeUnitX.x == -1.0f && negativeUnitX.y == 0.0f && negativeUnitX.z == 0.0f);

    CM_Vector3F32 negativeUnitY = CM_Vector3_NegativeUnitYF32();
    assert(negativeUnitY.x == 0.0f && negativeUnitY.y == -1.0f && negativeUnitY.z == 0.0f);

    CM_Vector3F32 negativeUnitZ = CM_Vector3_NegativeUnitZF32();
    assert(negativeUnitZ.x == 0.0f && negativeUnitZ.y == 0.0f && negativeUnitZ.z == -1.0f);
}


static void TestVector3F64Constants(void)
{
    CM_Vector3F64 zero = CM_Vector3_ZeroF64();
    assert(zero.x == 0.0 && zero.y == 0.0 && zero.z == 0.0);

    CM_Vector3F64 one = CM_Vector3_OneF64();
    assert(one.x == 1.0 && one.y == 1.0 && one.z == 1.0);

    CM_Vector3F64 unitX = CM_Vector3_UnitXF64();
    assert(unitX.x == 1.0 && unitX.y == 0.0 && unitX.z == 0.0);

    CM_Vector3F64 unitY = CM_Vector3_UnitYF64();
    assert(unitY.x == 0.0 && unitY.y == 1.0 && unitY.z == 0.0);

    CM_Vector3F64 unitZ = CM_Vector3_UnitZF64();
    assert(unitZ.x == 0.0 && unitZ.y == 0.0 && unitZ.z == 1.0);

    CM_Vector3F64 negativeUnitX = CM_Vector3_NegativeUnitXF64();
    assert(negativeUnitX.x == -1.0 && negativeUnitX.y == 0.0 && negativeUnitX.z == 0.0);

    CM_Vector3F64 negativeUnitY = CM_Vector3_NegativeUnitYF64();
    assert(negativeUnitY.x == 0.0 && negativeUnitY.y == -1.0 && negativeUnitY.z == 0.0);

    CM_Vector3F64 negativeUnitZ = CM_Vector3_NegativeUnitZF64();
    assert(negativeUnitZ.x == 0.0 && negativeUnitZ.y == 0.0 && negativeUnitZ.z == -1.0);
}

static void TestVector3F32Arithmetic(void)
{
    CM_Vector3F32 a = {3.0f, 4.0f, 5.0f};
    CM_Vector3F32 b = {1.0f, 2.0f, 3.0f};

    CM_Vector3F32 result = CM_Vector3_AddF32(a, b);
    assert(result.x == 4.0f && result.y == 6.0f && result.z == 8.0f);

    result = CM_Vector3_SubtractF32(a, b);
    assert(result.x == 2.0f && result.y == 2.0f && result.z == 2.0f);

    result = CM_Vector3_NegateF32(a);
    assert(result.x == -3.0f && result.y == -4.0f && result.z == -5.0f);

    result = CM_Vector3_MultiplyScalarF32(a, 2.0f);
    assert(result.x == 6.0f && result.y == 8.0f && result.z == 10.0f);

    result = CM_Vector3_MultiplyF32(a, b);
    assert(result.x == 3.0f && result.y == 8.0f && result.z == 15.0f);

    result = CM_Vector3_DivideScalarF32(a, 2.0f);
    assert(result.x == 1.5f && result.y == 2.0f && result.z == 2.5f);

    result = CM_Vector3_DivideF32(a, b);
    assert(result.x == 3.0f && result.y == 2.0f);
    assert(fabsf(result.z - (5.0f / 3.0f)) < 0.00001f);

    result = CM_Vector3_DivideScalarF32(a, 0.0f);
    assert(isnan(result.x) && isnan(result.y) && isnan(result.z));

    result = CM_Vector3_DivideF32(
        a,
        (CM_Vector3F32){0.0f, 2.0f, 0.0f}
    );

    assert(isnan(result.x));
    assert(result.y == 2.0f);
    assert(isnan(result.z));
}

static void TestVector3F64Arithmetic(void)
{
    CM_Vector3F64 a = {3.0, 4.0, 5.0};
    CM_Vector3F64 b = {1.0, 2.0, 3.0};

    CM_Vector3F64 result = CM_Vector3_AddF64(a, b);
    assert(result.x == 4.0 && result.y == 6.0 && result.z == 8.0);

    result = CM_Vector3_SubtractF64(a, b);
    assert(result.x == 2.0 && result.y == 2.0 && result.z == 2.0);

    result = CM_Vector3_NegateF64(a);
    assert(result.x == -3.0 && result.y == -4.0 && result.z == -5.0);

    result = CM_Vector3_MultiplyScalarF64(a, 2.0);
    assert(result.x == 6.0 && result.y == 8.0 && result.z == 10.0);

    result = CM_Vector3_MultiplyF64(a, b);
    assert(result.x == 3.0 && result.y == 8.0 && result.z == 15.0);

    result = CM_Vector3_DivideScalarF64(a, 2.0);
    assert(result.x == 1.5 && result.y == 2.0 && result.z == 2.5);

    result = CM_Vector3_DivideF64(a, b);
    assert(result.x == 3.0 && result.y == 2.0);
    assert(fabs(result.z - (5.0 / 3.0)) < 0.0000000001);

    result = CM_Vector3_DivideScalarF64(a, 0.0);
    assert(isnan(result.x) && isnan(result.y) && isnan(result.z));

    result = CM_Vector3_DivideF64(
        a,
        (CM_Vector3F64){0.0, 2.0, 0.0}
    );

    assert(isnan(result.x));
    assert(result.y == 2.0);
    assert(isnan(result.z));
}

static void TestVector3F32DotCross(void)
{
    CM_Vector3F32 a = {1.0f, 2.0f, 3.0f};
    CM_Vector3F32 b = {4.0f, 5.0f, 6.0f};

    CM_Float32 dot = CM_Vector3_DotF32(a, b);
    assert(dot == 32.0f);

    CM_Vector3F32 cross = CM_Vector3_CrossF32(a, b);

    assert(cross.x == -3.0f);
    assert(cross.y == 6.0f);
    assert(cross.z == -3.0f);
}

static void TestVector3F64DotCross(void)
{
    CM_Vector3F64 a = {1.0, 2.0, 3.0};
    CM_Vector3F64 b = {4.0, 5.0, 6.0};

    CM_Float64 dot = CM_Vector3_DotF64(a, b);
    assert(dot == 32.0);

    CM_Vector3F64 cross = CM_Vector3_CrossF64(a, b);

    assert(cross.x == -3.0);
    assert(cross.y == 6.0);
    assert(cross.z == -3.0);
}

static void TestVector3F32Geometry(void)
{
    CM_Vector3F32 a = {3.0f, 4.0f, 12.0f};
    CM_Vector3F32 b = {0.0f, 0.0f, 0.0f};

    CM_Float32 lengthSquared = CM_Vector3_LengthSquaredF32(a);
    assert(lengthSquared == 169.0f);

    CM_Float32 length = CM_Vector3_LengthF32(a);
    assert(fabsf(length - 13.0f) < 0.00001f);

    CM_Float32 distance = CM_Vector3_DistanceF32(a, b);
    assert(fabsf(distance - 13.0f) < 0.00001f);

    CM_Vector3F32 normalized = CM_Vector3_NormalizeF32(a);

    assert(fabsf(normalized.x - (3.0f / 13.0f)) < 0.00001f);
    assert(fabsf(normalized.y - (4.0f / 13.0f)) < 0.00001f);
    assert(fabsf(normalized.z - (12.0f / 13.0f)) < 0.00001f);

    CM_Vector3F32 zero = CM_Vector3_NormalizeF32(b);

    assert(zero.x == 0.0f);
    assert(zero.y == 0.0f);
    assert(zero.z == 0.0f);

    /* Extreme Finite Values */

    CM_Vector3F32 extreme = {
        FLT_MAX / 2.0f,
        FLT_MAX / 2.0f,
        FLT_MAX / 2.0f
    };

    CM_Float32 extremeLength = CM_Vector3_LengthF32(extreme);

    assert(isfinite(extremeLength));
    assert(extremeLength > 0.0f);

    normalized = CM_Vector3_NormalizeF32(extreme);

    assert(isfinite(normalized.x));
    assert(isfinite(normalized.y));
    assert(isfinite(normalized.z));
    assert(fabsf(CM_Vector3_LengthF32(normalized) - 1.0f) < 0.00001f);

    /* Subnormal Values */

    CM_Vector3F32 subnormal = {
        FLT_TRUE_MIN,
        FLT_TRUE_MIN,
        FLT_TRUE_MIN
    };

    normalized = CM_Vector3_NormalizeF32(subnormal);

    assert(isfinite(normalized.x));
    assert(isfinite(normalized.y));
    assert(isfinite(normalized.z));
    assert(fabsf(CM_Vector3_LengthF32(normalized) - 1.0f) < 0.00001f);

    /* Distance with Extreme Coordinates */

    CM_Vector3F32 distanceA = {
        FLT_MAX / 2.0f, 0.0f, 0.0f
    };

    CM_Vector3F32 distanceB = {
        -FLT_MAX / 2.0f, 0.0f, 0.0f
    };

    distance = CM_Vector3_DistanceF32(distanceA, distanceB);

    assert(isfinite(distance));
    assert(distance > FLT_MAX / 2.0f);

    /* Non-finite Values */

    CM_Vector3F32 invalid = {NAN, 1.0f, 2.0f};
    CM_Vector3F32 infinite = {INFINITY, 1.0f, 2.0f};

    normalized = CM_Vector3_NormalizeF32(invalid);
    assert(isnan(normalized.x));
    assert(isnan(normalized.y));
    assert(isnan(normalized.z));

    normalized = CM_Vector3_NormalizeF32(infinite);
    assert(isnan(normalized.x));
    assert(isnan(normalized.y));
    assert(isnan(normalized.z));

    assert(isnan(CM_Vector3_LengthF32(invalid)));
    assert(isinf(CM_Vector3_LengthF32(infinite)));

    assert(isnan(CM_Vector3_DistanceF32(invalid, b)));
    assert(isinf(CM_Vector3_DistanceF32(infinite, b)));
}

static void TestVector3F64Geometry(void)
{
    CM_Vector3F64 a = {3.0, 4.0, 12.0};
    CM_Vector3F64 b = {0.0, 0.0, 0.0};

    CM_Float64 lengthSquared = CM_Vector3_LengthSquaredF64(a);
    assert(lengthSquared == 169.0);

    CM_Float64 length = CM_Vector3_LengthF64(a);
    assert(fabs(length - 13.0) < 0.0000000001);

    CM_Float64 distance = CM_Vector3_DistanceF64(a, b);
    assert(fabs(distance - 13.0) < 0.0000000001);

    CM_Vector3F64 normalized = CM_Vector3_NormalizeF64(a);

    assert(fabs(normalized.x - (3.0 / 13.0)) < 0.0000000001);
    assert(fabs(normalized.y - (4.0 / 13.0)) < 0.0000000001);
    assert(fabs(normalized.z - (12.0 / 13.0)) < 0.0000000001);

    CM_Vector3F64 zero = CM_Vector3_NormalizeF64(b);

    assert(zero.x == 0.0);
    assert(zero.y == 0.0);
    assert(zero.z == 0.0);

    /* Extreme Finite Values */

    CM_Vector3F64 extreme = {
        DBL_MAX / 2.0,
        DBL_MAX / 2.0,
        DBL_MAX / 2.0
    };

    CM_Float64 extremeLength = CM_Vector3_LengthF64(extreme);

    assert(isfinite(extremeLength));
    assert(extremeLength > 0.0);

    normalized = CM_Vector3_NormalizeF64(extreme);

    assert(isfinite(normalized.x));
    assert(isfinite(normalized.y));
    assert(isfinite(normalized.z));
    assert(fabs(CM_Vector3_LengthF64(normalized) - 1.0) < 0.0000000001);

    /* Subnormal Values */

    CM_Vector3F64 subnormal = {
        DBL_TRUE_MIN,
        DBL_TRUE_MIN,
        DBL_TRUE_MIN
    };

    normalized = CM_Vector3_NormalizeF64(subnormal);

    assert(isfinite(normalized.x));
    assert(isfinite(normalized.y));
    assert(isfinite(normalized.z));
    assert(fabs(CM_Vector3_LengthF64(normalized) - 1.0) < 0.0000000001);

    /* Distance with Extreme Coordinates */

    CM_Vector3F64 distanceA = {
        DBL_MAX / 2.0, 0.0, 0.0
    };

    CM_Vector3F64 distanceB = {
        -DBL_MAX / 2.0, 0.0, 0.0
    };

    distance = CM_Vector3_DistanceF64(distanceA, distanceB);

    assert(isfinite(distance));
    assert(distance > DBL_MAX / 2.0);

    /* Non-finite Values */

    CM_Vector3F64 invalid = {NAN, 1.0, 2.0};
    CM_Vector3F64 infinite = {INFINITY, 1.0, 2.0};

    normalized = CM_Vector3_NormalizeF64(invalid);
    assert(isnan(normalized.x));
    assert(isnan(normalized.y));
    assert(isnan(normalized.z));

    normalized = CM_Vector3_NormalizeF64(infinite);
    assert(isnan(normalized.x));
    assert(isnan(normalized.y));
    assert(isnan(normalized.z));

    assert(isnan(CM_Vector3_LengthF64(invalid)));
    assert(isinf(CM_Vector3_LengthF64(infinite)));

    assert(isnan(CM_Vector3_DistanceF64(invalid, b)));
    assert(isinf(CM_Vector3_DistanceF64(infinite, b)));
}

static void TestVector3F32Comparison(void)
{
    CM_Vector3F32 a = {1.0f, 2.0f, 3.0f};
    CM_Vector3F32 b = {1.0f, 2.0f, 3.0f};
    CM_Vector3F32 c = {1.0f, 2.0f, 4.0f};

    assert(CM_Vector3_EqualsF32(a, b));
    assert(!CM_Vector3_EqualsF32(a, c));

    assert(CM_Vector3_NotEqualsF32(a, c));
    assert(!CM_Vector3_NotEqualsF32(a, b));

    CM_Vector3F32 near = {1.001f, 2.001f, 3.001f};

    assert(CM_Vector3_ApproximatelyEqualsF32(a, near, 0.002f));
    assert(CM_Vector3_ApproximatelyNotEqualsF32(a, near, 0.0001f));

    assert(!CM_Vector3_ApproximatelyEqualsF32(a, near, -0.1f));
    assert(!CM_Vector3_ApproximatelyNotEqualsF32(a, near, -0.1f));
}

static void TestVector3F64Comparison(void)
{
    CM_Vector3F64 a = {1.0, 2.0, 3.0};
    CM_Vector3F64 b = {1.0, 2.0, 3.0};
    CM_Vector3F64 c = {1.0, 2.0, 4.0};

    assert(CM_Vector3_EqualsF64(a, b));
    assert(!CM_Vector3_EqualsF64(a, c));

    assert(CM_Vector3_NotEqualsF64(a, c));
    assert(!CM_Vector3_NotEqualsF64(a, b));

    CM_Vector3F64 near = {1.000001, 2.000001, 3.000001};

    assert(CM_Vector3_ApproximatelyEqualsF64(a, near, 0.000002));
    assert(CM_Vector3_ApproximatelyNotEqualsF64(a, near, 0.0000001));

    assert(!CM_Vector3_ApproximatelyEqualsF64(a, near, -0.1));
    assert(!CM_Vector3_ApproximatelyNotEqualsF64(a, near, -0.1));
}

static void TestVector3F32Interpolation(void)
{
    CM_Vector3F32 a = {0.0f, 0.0f, 0.0f};
    CM_Vector3F32 b = {10.0f, 20.0f, 30.0f};

    CM_Vector3F32 result = CM_Vector3_LerpF32(a, b, 0.5f);

    assert(result.x == 5.0f);
    assert(result.y == 10.0f);
    assert(result.z == 15.0f);

    result = CM_Vector3_NlerpF32(a, b, 0.5f);

    CM_Float32 inverseLength = 1.0f / sqrtf(350.0f);

    assert(fabsf(result.x - 5.0f * inverseLength) < 0.00001f);
    assert(fabsf(result.y - 10.0f * inverseLength) < 0.00001f);
    assert(fabsf(result.z - 15.0f * inverseLength) < 0.00001f);

    CM_Vector3F32 opposite = {-1.0f, 0.0f, 0.0f};

    result = CM_Vector3_SlerpF32(
        (CM_Vector3F32){1.0f, 0.0f, 0.0f},
        opposite,
        0.5f
    );

    assert(fabsf(result.x) < 0.00001f);
    assert(fabsf(result.y) < 0.00001f);
    assert(fabsf(result.z - 1.0f) < 0.00001f);
}

static void TestVector3F64Interpolation(void)
{
    CM_Vector3F64 a = {0.0, 0.0, 0.0};
    CM_Vector3F64 b = {10.0, 20.0, 30.0};

    CM_Vector3F64 result = CM_Vector3_LerpF64(a, b, 0.5);

    assert(result.x == 5.0);
    assert(result.y == 10.0);
    assert(result.z == 15.0);

    result = CM_Vector3_NlerpF64(a, b, 0.5);

    CM_Float64 inverseLength = 1.0 / sqrt(350.0);

    assert(fabs(result.x - 5.0 * inverseLength) < 0.0000000001);
    assert(fabs(result.y - 10.0 * inverseLength) < 0.0000000001);
    assert(fabs(result.z - 15.0 * inverseLength) < 0.0000000001);

    CM_Vector3F64 opposite = {-1.0, 0.0, 0.0};

    result = CM_Vector3_SlerpF64(
        (CM_Vector3F64){1.0, 0.0, 0.0},
        opposite,
        0.5
    );

    assert(fabs(result.x) < 0.0000000001);
    assert(fabs(result.y) < 0.0000000001);
    assert(fabs(result.z - 1.0f) < 0.0000000001);
}

static void TestVector3F32ReflectProject(void)
{
    CM_Vector3F32 value = {1.0f, -1.0f, 0.0f};
    CM_Vector3F32 normal = {0.0f, 1.0f, 0.0f};

    CM_Vector3F32 reflected =
        CM_Vector3_ReflectF32(value, normal);

    assert(reflected.x == 1.0f);
    assert(reflected.y == 1.0f);
    assert(reflected.z == 0.0f);

    CM_Vector3F32 onto = {2.0f, 0.0f, 0.0f};

    CM_Vector3F32 projected =
        CM_Vector3_ProjectF32(value, onto);

    assert(projected.x == 1.0f);
    assert(projected.y == 0.0f);
    assert(projected.z == 0.0f);

    CM_Vector3F32 zero =
        CM_Vector3_ProjectF32(value, (CM_Vector3F32){0.0f, 0.0f, 0.0f});

    assert(zero.x == 0.0f);
    assert(zero.y == 0.0f);
    assert(zero.z == 0.0f);
}

static void TestVector3F64ReflectProject(void)
{
    CM_Vector3F64 value = {1.0, -1.0, 0.0};
    CM_Vector3F64 normal = {0.0, 1.0, 0.0};

    CM_Vector3F64 reflected =
        CM_Vector3_ReflectF64(value, normal);

    assert(reflected.x == 1.0);
    assert(reflected.y == 1.0);
    assert(reflected.z == 0.0);

    CM_Vector3F64 onto = {2.0, 0.0, 0.0};

    CM_Vector3F64 projected =
        CM_Vector3_ProjectF64(value, onto);

    assert(projected.x == 1.0);
    assert(projected.y == 0.0);
    assert(projected.z == 0.0);

    CM_Vector3F64 zero =
        CM_Vector3_ProjectF64(value, (CM_Vector3F64){0.0, 0.0, 0.0});

    assert(zero.x == 0.0);
    assert(zero.y == 0.0);
    assert(zero.z == 0.0);
}

static void TestVector3F32AngleBetween(void)
{
    CM_Vector3F32 xAxis = {1.0f, 0.0f, 0.0f};
    CM_Vector3F32 yAxis = {0.0f, 1.0f, 0.0f};
    CM_Vector3F32 opposite = {-1.0f, 0.0f, 0.0f};

    CM_Float32 angle = CM_Vector3_AngleBetweenF32(xAxis, yAxis);

    assert(fabsf(angle - (float)(acos(-1.0) / 2.0)) < 0.00001f);

    angle = CM_Vector3_AngleBetweenF32(xAxis, opposite);

    assert(fabsf(angle - (float)acos(-1.0)) < 0.00001f);

    angle = CM_Vector3_AngleBetweenF32(xAxis, xAxis);

    assert(fabsf(angle) < 0.00001f);

    angle = CM_Vector3_AngleBetweenF32(
        (CM_Vector3F32){0.0f, 0.0f, 0.0f},
        xAxis
    );

    assert(isnan(angle));
}

static void TestVector3F64AngleBetween(void)
{
    CM_Vector3F64 xAxis = {1.0, 0.0, 0.0};
    CM_Vector3F64 yAxis = {0.0, 1.0, 0.0};
    CM_Vector3F64 opposite = {-1.0, 0.0, 0.0};

    CM_Float64 angle = CM_Vector3_AngleBetweenF64(xAxis, yAxis);

    assert(fabs(angle - (acos(-1.0) / 2.0)) < 0.0000000001);

    angle = CM_Vector3_AngleBetweenF64(xAxis, opposite);

    assert(fabs(angle - acos(-1.0)) < 0.0000000001);

    angle = CM_Vector3_AngleBetweenF64(xAxis, xAxis);

    assert(fabs(angle) < 0.0000000001);

    angle = CM_Vector3_AngleBetweenF64(
        (CM_Vector3F64){0.0, 0.0, 0.0},
        xAxis
    );

    assert(isnan(angle));
}

static void TestVector3F32Utilities(void)
{
    CM_Vector3F32 a = {-2.0f, 4.0f, -6.0f};
    CM_Vector3F32 b = {3.0f, 2.0f, -1.0f};

    CM_Vector3F32 result = CM_Vector3_MinF32(a, b);

    assert(result.x == -2.0f);
    assert(result.y == 2.0f);
    assert(result.z == -6.0f);

    result = CM_Vector3_MaxF32(a, b);

    assert(result.x == 3.0f);
    assert(result.y == 4.0f);
    assert(result.z == -1.0f);

    result = CM_Vector3_ClampF32(
        a,
        (CM_Vector3F32){-1.0f, 0.0f, -5.0f},
        (CM_Vector3F32){1.0f, 3.0f, 5.0f}
    );

    assert(result.x == -1.0f);
    assert(result.y == 3.0f);
    assert(result.z == -5.0f);

    result = CM_Vector3_AbsF32(a);

    assert(result.x == 2.0f);
    assert(result.y == 4.0f);
    assert(result.z == 6.0f);

    result = CM_Vector3_SignF32(a);

    assert(result.x == -1.0f);
    assert(result.y == 1.0f);
    assert(result.z == -1.0f);

    result = CM_Vector3_SignF32(
        (CM_Vector3F32){0.0f, -0.0f, 5.0f}
    );

    assert(result.x == 0.0f);
    assert(result.y == 0.0f);
    assert(result.z == 1.0f);

    /* NaN propagation */

    CM_Vector3F32 nanValue = {NAN, 2.0f, 3.0f};
    CM_Vector3F32 normalValue = {1.0f, 4.0f, 5.0f};

    CM_Vector3F32 minResult =
        CM_Vector3_MinF32(nanValue, normalValue);

    assert(isnan(minResult.x));
    assert(minResult.y == 2.0f);
    assert(minResult.z == 3.0f);

    CM_Vector3F32 maxResult =
        CM_Vector3_MaxF32(nanValue, normalValue);

    assert(isnan(maxResult.x));
    assert(maxResult.y == 4.0f);
    assert(maxResult.z == 5.0f);

    CM_Vector3F32 clampResult =
        CM_Vector3_ClampF32(
            nanValue,
            (CM_Vector3F32){0.0f, 0.0f, 0.0f},
            (CM_Vector3F32){6.0f, 6.0f, 6.0f}
        );

    assert(isnan(clampResult.x));
    assert(clampResult.y == 2.0f);
    assert(clampResult.z == 3.0f);
}

static void TestVector3F64Utilities(void)
{
    CM_Vector3F64 a = {-2.0, 4.0, -6.0};
    CM_Vector3F64 b = {3.0, 2.0, -1.0};

    CM_Vector3F64 result = CM_Vector3_MinF64(a, b);

    assert(result.x == -2.0);
    assert(result.y == 2.0);
    assert(result.z == -6.0);

    result = CM_Vector3_MaxF64(a, b);

    assert(result.x == 3.0);
    assert(result.y == 4.0);
    assert(result.z == -1.0);

    result = CM_Vector3_ClampF64(
        a,
        (CM_Vector3F64){-1.0, 0.0, -5.0},
        (CM_Vector3F64){1.0, 3.0, 5.0}
    );

    assert(result.x == -1.0);
    assert(result.y == 3.0);
    assert(result.z == -5.0);

    result = CM_Vector3_AbsF64(a);

    assert(result.x == 2.0);
    assert(result.y == 4.0);
    assert(result.z == 6.0);

    result = CM_Vector3_SignF64(a);

    assert(result.x == -1.0);
    assert(result.y == 1.0);
    assert(result.z == -1.0);

    result = CM_Vector3_SignF64(
        (CM_Vector3F64){0.0, -0.0, 5.0}
    );

    assert(result.x == 0.0);
    assert(result.y == 0.0);
    assert(result.z == 1.0);

    /* NaN propagation */

    CM_Vector3F64 nanValue = {NAN, 2.0, 3.0};
    CM_Vector3F64 normalValue = {1.0, 4.0, 5.0};

    CM_Vector3F64 minResult =
        CM_Vector3_MinF64(nanValue, normalValue);

    assert(isnan(minResult.x));
    assert(minResult.y == 2.0);
    assert(minResult.z == 3.0);

    CM_Vector3F64 maxResult =
        CM_Vector3_MaxF64(nanValue, normalValue);

    assert(isnan(maxResult.x));
    assert(maxResult.y == 4.0);
    assert(maxResult.z == 5.0);

    CM_Vector3F64 clampResult =
        CM_Vector3_ClampF64(
            nanValue,
            (CM_Vector3F64){0.0, 0.0, 0.0},
            (CM_Vector3F64){6.0, 6.0, 6.0}
        );

    assert(isnan(clampResult.x));
    assert(clampResult.y == 2.0);
    assert(clampResult.z == 3.0);
}

static void TestVector3F32Movement(void)
{
    CM_Vector3F32 current = {0.0f, 0.0f, 0.0f};
    CM_Vector3F32 target = {10.0f, 0.0f, 0.0f};

    CM_Vector3F32 result =
        CM_Vector3_MoveTowardsF32(current, target, 3.0f);

    assert(result.x == 3.0f);
    assert(result.y == 0.0f);
    assert(result.z == 0.0f);

    result = CM_Vector3_MoveTowardsF32(current, target, 20.0f);

    assert(result.x == 10.0f);
    assert(result.y == 0.0f);
    assert(result.z == 0.0f);

    result = CM_Vector3_ClampMagnitudeF32(
        (CM_Vector3F32){6.0f, 8.0f, 0.0f},
        5.0f
    );

    assert(fabsf(result.x - 3.0f) < 0.00001f);
    assert(fabsf(result.y - 4.0f) < 0.00001f);
    assert(result.z == 0.0f);

    result = CM_Vector3_DirectionF32(
        (CM_Vector3F32){1.0f, 2.0f, 3.0f},
        (CM_Vector3F32){4.0f, 6.0f, 3.0f}
    );

    assert(fabsf(result.x - 0.6f) < 0.00001f);
    assert(fabsf(result.y - 0.8f) < 0.00001f);
    assert(result.z == 0.0f);

    result = CM_Vector3_DirectionF32(current, current);

    assert(result.x == 0.0f);
    assert(result.y == 0.0f);
    assert(result.z == 0.0f);
}

static void TestVector3F64Movement(void)
{
    CM_Vector3F64 current = {0.0, 0.0, 0.0};
    CM_Vector3F64 target = {10.0, 0.0, 0.0};

    CM_Vector3F64 result =
        CM_Vector3_MoveTowardsF64(current, target, 3.0);

    assert(result.x == 3.0);
    assert(result.y == 0.0);
    assert(result.z == 0.0);

    result = CM_Vector3_MoveTowardsF64(current, target, 20.0);

    assert(result.x == 10.0);
    assert(result.y == 0.0);
    assert(result.z == 0.0);

    result = CM_Vector3_ClampMagnitudeF64(
        (CM_Vector3F64){6.0, 8.0, 0.0},
        5.0
    );

    assert(fabs(result.x - 3.0) < 0.0000000001);
    assert(fabs(result.y - 4.0) < 0.0000000001);
    assert(result.z == 0.0);

    result = CM_Vector3_DirectionF64(
        (CM_Vector3F64){1.0, 2.0, 3.0},
        (CM_Vector3F64){4.0, 6.0, 3.0}
    );

    assert(fabs(result.x - 0.6) < 0.0000000001);
    assert(fabs(result.y - 0.8) < 0.0000000001);
    assert(result.z == 0.0);

    result = CM_Vector3_DirectionF64(current, current);

    assert(result.x == 0.0);
    assert(result.y == 0.0);
    assert(result.z == 0.0);
}

static void TestVector3F32EdgeCases(void)
{
    CM_Vector3F32 zero = {0.0f, 0.0f, 0.0f};
    CM_Vector3F32 value = {1.0f, 2.0f, 3.0f};

    CM_Vector3F32 result = CM_Vector3_NormalizeF32(zero);

    assert(result.x == 0.0f);
    assert(result.y == 0.0f);
    assert(result.z == 0.0f);

    result = CM_Vector3_DivideScalarF32(value, -0.0f);

    assert(isnan(result.x));
    assert(isnan(result.y));
    assert(isnan(result.z));

    result = CM_Vector3_ClampF32(
        value,
        (CM_Vector3F32){2.0f, 0.0f, 0.0f},
        (CM_Vector3F32){1.0f, 3.0f, 4.0f}
    );

    assert(isnan(result.x));
    assert(result.y == 2.0f);
    assert(result.z == 3.0f);

    result = CM_Vector3_SignF32(
        (CM_Vector3F32){NAN, INFINITY, -INFINITY}
    );

    assert(isnan(result.x));
    assert(result.y == 1.0f);
    assert(result.z == -1.0f);

    CM_Vector3F32 nanVector = {NAN, 2.0f, 3.0f};

    assert(!CM_Vector3_EqualsF32(nanVector, nanVector));
    assert(!CM_Vector3_ApproximatelyEqualsF32(value, value, -1.0f));
    assert(!CM_Vector3_ApproximatelyNotEqualsF32(value, value, NAN));
}

static void TestVector3F64EdgeCases(void)
{
    CM_Vector3F64 zero = {0.0, 0.0, 0.0};
    CM_Vector3F64 value = {1.0, 2.0, 3.0};

    CM_Vector3F64 result = CM_Vector3_NormalizeF64(zero);

    assert(result.x == 0.0);
    assert(result.y == 0.0);
    assert(result.z == 0.0);

    result = CM_Vector3_DivideScalarF64(value, -0.0);

    assert(isnan(result.x));
    assert(isnan(result.y));
    assert(isnan(result.z));

    result = CM_Vector3_ClampF64(
        value,
        (CM_Vector3F64){2.0, 0.0, 0.0},
        (CM_Vector3F64){1.0, 3.0, 4.0}
    );

    assert(isnan(result.x));
    assert(result.y == 2.0);
    assert(result.z == 3.0);

    result = CM_Vector3_SignF64(
        (CM_Vector3F64){NAN, INFINITY, -INFINITY}
    );

    assert(isnan(result.x));
    assert(result.y == 1.0);
    assert(result.z == -1.0);

    CM_Vector3F64 nanVector = {NAN, 2.0, 3.0};

    assert(!CM_Vector3_EqualsF64(nanVector, nanVector));
    assert(!CM_Vector3_ApproximatelyEqualsF64(value, value, -1.0));
    assert(!CM_Vector3_ApproximatelyNotEqualsF64(value, value, NAN));
}

static void TestVector4F32Constants(void)
{
    CM_Vector4F32 zero = CM_Vector4_ZeroF32();
    assert(zero.x == 0.0f && zero.y == 0.0f && zero.z == 0.0f && zero.w == 0.0f);

    CM_Vector4F32 one = CM_Vector4_OneF32();
    assert(one.x == 1.0f && one.y == 1.0f && one.z == 1.0f && one.w == 1.0f);

    CM_Vector4F32 unitX = CM_Vector4_UnitXF32();
    assert(unitX.x == 1.0f && unitX.y == 0.0f && unitX.z == 0.0f && unitX.w == 0.0f);

    CM_Vector4F32 unitY = CM_Vector4_UnitYF32();
    assert(unitY.x == 0.0f && unitY.y == 1.0f && unitY.z == 0.0f && unitY.w == 0.0f);

    CM_Vector4F32 unitZ = CM_Vector4_UnitZF32();
    assert(unitZ.x == 0.0f && unitZ.y == 0.0f && unitZ.z == 1.0f && unitZ.w == 0.0f);

    CM_Vector4F32 unitW = CM_Vector4_UnitWF32();
    assert(unitW.x == 0.0f && unitW.y == 0.0f && unitW.z == 0.0f && unitW.w == 1.0f);

    CM_Vector4F32 negativeUnitX = CM_Vector4_NegativeUnitXF32();
    assert(negativeUnitX.x == -1.0f && negativeUnitX.y == 0.0f && negativeUnitX.z == 0.0f && negativeUnitX.w == 0.0f);

    CM_Vector4F32 negativeUnitY = CM_Vector4_NegativeUnitYF32();
    assert(negativeUnitY.x == 0.0f && negativeUnitY.y == -1.0f && negativeUnitY.z == 0.0f && negativeUnitY.w == 0.0f);

    CM_Vector4F32 negativeUnitZ = CM_Vector4_NegativeUnitZF32();
    assert(negativeUnitZ.x == 0.0f && negativeUnitZ.y == 0.0f && negativeUnitZ.z == -1.0f && negativeUnitZ.w == 0.0f);

    CM_Vector4F32 negativeUnitW = CM_Vector4_NegativeUnitWF32();
    assert(negativeUnitW.x == 0.0f && negativeUnitW.y == 0.0f && negativeUnitW.z == 0.0f && negativeUnitW.w == -1.0f);
}


static void TestVector4F64Constants(void)
{
    CM_Vector4F64 zero = CM_Vector4_ZeroF64();
    assert(zero.x == 0.0 && zero.y == 0.0 && zero.z == 0.0 && zero.w == 0.0);

    CM_Vector4F64 one = CM_Vector4_OneF64();
    assert(one.x == 1.0 && one.y == 1.0 && one.z == 1.0 && one.w == 1.0);

    CM_Vector4F64 unitX = CM_Vector4_UnitXF64();
    assert(unitX.x == 1.0 && unitX.y == 0.0 && unitX.z == 0.0 && unitX.w == 0.0);

    CM_Vector4F64 unitY = CM_Vector4_UnitYF64();
    assert(unitY.x == 0.0 && unitY.y == 1.0 && unitY.z == 0.0 && unitY.w == 0.0);

    CM_Vector4F64 unitZ = CM_Vector4_UnitZF64();
    assert(unitZ.x == 0.0 && unitZ.y == 0.0 && unitZ.z == 1.0 && unitZ.w == 0.0);

    CM_Vector4F64 unitW = CM_Vector4_UnitWF64();
    assert(unitW.x == 0.0 && unitW.y == 0.0 && unitW.z == 0.0 && unitW.w == 1.0);

    CM_Vector4F64 negativeUnitX = CM_Vector4_NegativeUnitXF64();
    assert(negativeUnitX.x == -1.0 && negativeUnitX.y == 0.0 && negativeUnitX.z == 0.0 && negativeUnitX.w == 0.0);

    CM_Vector4F64 negativeUnitY = CM_Vector4_NegativeUnitYF64();
    assert(negativeUnitY.x == 0.0 && negativeUnitY.y == -1.0 && negativeUnitY.z == 0.0 && negativeUnitY.w == 0.0);

    CM_Vector4F64 negativeUnitZ = CM_Vector4_NegativeUnitZF64();
    assert(negativeUnitZ.x == 0.0 && negativeUnitZ.y == 0.0 && negativeUnitZ.z == -1.0 && negativeUnitZ.w == 0.0);

    CM_Vector4F64 negativeUnitW = CM_Vector4_NegativeUnitWF64();
    assert(negativeUnitW.x == 0.0 && negativeUnitW.y == 0.0 && negativeUnitW.z == 0.0 && negativeUnitW.w == -1.0);
}


/* Vector4 F32 Arithmetic Tests */

static void TestVector4F32Arithmetic(void)
{
    CM_Vector4F32 a = {1.0f, 2.0f, 3.0f, 4.0f};
    CM_Vector4F32 b = {5.0f, 6.0f, 7.0f, 8.0f};

    CM_Vector4F32 result = CM_Vector4_AddF32(a, b);

    assert(result.x == 6.0f);
    assert(result.y == 8.0f);
    assert(result.z == 10.0f);
    assert(result.w == 12.0f);

    result = CM_Vector4_SubtractF32(b, a);

    assert(result.x == 4.0f);
    assert(result.y == 4.0f);
    assert(result.z == 4.0f);
    assert(result.w == 4.0f);

    result = CM_Vector4_NegateF32(a);

    assert(result.x == -1.0f);
    assert(result.y == -2.0f);
    assert(result.z == -3.0f);
    assert(result.w == -4.0f);
}

/* Vector4 F64 Arithmetic Tests */

static void TestVector4F64Arithmetic(void)
{
    CM_Vector4F64 a = {1.0, 2.0, 3.0, 4.0};
    CM_Vector4F64 b = {5.0, 6.0, 7.0, 8.0};

    CM_Vector4F64 result = CM_Vector4_AddF64(a, b);

    assert(result.x == 6.0);
    assert(result.y == 8.0);
    assert(result.z == 10.0);
    assert(result.w == 12.0);

    result = CM_Vector4_SubtractF64(b, a);

    assert(result.x == 4.0);
    assert(result.y == 4.0);
    assert(result.z == 4.0);
    assert(result.w == 4.0);

    result = CM_Vector4_NegateF64(a);

    assert(result.x == -1.0);
    assert(result.y == -2.0);
    assert(result.z == -3.0);
    assert(result.w == -4.0);
}


/* Vector4 F32 Multiply & Divide Tests */

static void TestVector4F32MultiplyDivide(void)
{
    CM_Vector4F32 a = {2.0f, 4.0f, 6.0f, 8.0f};
    CM_Vector4F32 b = {2.0f, 2.0f, 3.0f, 4.0f};

    CM_Vector4F32 result =
        CM_Vector4_MultiplyScalarF32(a, 2.0f);

    assert(result.x == 4.0f);
    assert(result.y == 8.0f);
    assert(result.z == 12.0f);
    assert(result.w == 16.0f);

    result = CM_Vector4_MultiplyF32(a, b);

    assert(result.x == 4.0f);
    assert(result.y == 8.0f);
    assert(result.z == 18.0f);
    assert(result.w == 32.0f);

    result = CM_Vector4_DivideScalarF32(a, 2.0f);

    assert(result.x == 1.0f);
    assert(result.y == 2.0f);
    assert(result.z == 3.0f);
    assert(result.w == 4.0f);

    result = CM_Vector4_DivideF32(a, b);

    assert(result.x == 1.0f);
    assert(result.y == 2.0f);
    assert(result.z == 2.0f);
    assert(result.w == 2.0f);
}

/* Vector4 F64 Multiply & Divide Tests */

static void TestVector4F64MultiplyDivide(void)
{
    CM_Vector4F64 a = {2.0, 4.0, 6.0, 8.0};
    CM_Vector4F64 b = {2.0, 2.0, 3.0, 4.0};

    CM_Vector4F64 result =
        CM_Vector4_MultiplyScalarF64(a, 2.0);

    assert(result.x == 4.0);
    assert(result.y == 8.0);
    assert(result.z == 12.0);
    assert(result.w == 16.0);

    result = CM_Vector4_MultiplyF64(a, b);

    assert(result.x == 4.0);
    assert(result.y == 8.0);
    assert(result.z == 18.0);
    assert(result.w == 32.0);

    result = CM_Vector4_DivideScalarF64(a, 2.0);

    assert(result.x == 1.0);
    assert(result.y == 2.0);
    assert(result.z == 3.0);
    assert(result.w == 4.0);

    result = CM_Vector4_DivideF64(a, b);

    assert(result.x == 1.0);
    assert(result.y == 2.0);
    assert(result.z == 2.0);
    assert(result.w == 2.0);
}


/* Vector4 F32 Dot Product Test */

static void TestVector4F32Dot(void)
{
    CM_Vector4F32 a = {1.0f, 2.0f, 3.0f, 4.0f};
    CM_Vector4F32 b = {5.0f, 6.0f, 7.0f, 8.0f};

    CM_Float32 result = CM_Vector4_DotF32(a, b);

    assert(result == 70.0f);
}

/* Vector4 F64 Dot Product Test */

static void TestVector4F64Dot(void)
{
    CM_Vector4F64 a = {1.0, 2.0, 3.0, 4.0};
    CM_Vector4F64 b = {5.0, 6.0, 7.0, 8.0};

    CM_Float64 result = CM_Vector4_DotF64(a, b);

    assert(result == 70.0);
}


/* Vector4 F32 Geometry Tests */

static void TestVector4F32Geometry(void)
{
    CM_Vector4F32 a = {2.0f, 2.0f, 2.0f, 2.0f};
    CM_Vector4F32 b = {1.0f, 2.0f, 3.0f, 4.0f};

    assert(CM_Vector4_LengthSquaredF32(a) == 16.0f);
    assert(fabsf(CM_Vector4_LengthF32(a) - 4.0f) < 1e-6f);

    assert(fabsf(
        CM_Vector4_DistanceF32(b, a) - sqrtf(6.0f)
    ) < 1e-6f);

    CM_Vector4F32 normalized = CM_Vector4_NormalizeF32(a);

    assert(fabsf(normalized.x - 0.5f) < 1e-6f);
    assert(fabsf(normalized.y - 0.5f) < 1e-6f);
    assert(fabsf(normalized.z - 0.5f) < 1e-6f);
    assert(fabsf(normalized.w - 0.5f) < 1e-6f);

    /* Zero Vector */

    CM_Vector4F32 zero = {0.0f, 0.0f, 0.0f, 0.0f};

    normalized = CM_Vector4_NormalizeF32(zero);

    assert(normalized.x == 0.0f);
    assert(normalized.y == 0.0f);
    assert(normalized.z == 0.0f);
    assert(normalized.w == 0.0f);

    /* Extreme Finite Values */

    CM_Vector4F32 extreme = {
        FLT_MAX / 2.0f,
        FLT_MAX / 2.0f,
        FLT_MAX / 2.0f,
        FLT_MAX / 2.0f
    };

    CM_Float32 extremeLength = CM_Vector4_LengthF32(extreme);

    assert(isfinite(extremeLength));
    assert(extremeLength > 0.0f);

    normalized = CM_Vector4_NormalizeF32(extreme);

    assert(isfinite(normalized.x));
    assert(isfinite(normalized.y));
    assert(isfinite(normalized.z));
    assert(isfinite(normalized.w));
    assert(fabsf(CM_Vector4_LengthF32(normalized) - 1.0f) < 0.00001f);

    /* Subnormal Values */

    CM_Vector4F32 subnormal = {
        FLT_TRUE_MIN,
        FLT_TRUE_MIN,
        FLT_TRUE_MIN,
        FLT_TRUE_MIN
    };

    normalized = CM_Vector4_NormalizeF32(subnormal);

    assert(isfinite(normalized.x));
    assert(isfinite(normalized.y));
    assert(isfinite(normalized.z));
    assert(isfinite(normalized.w));
    assert(fabsf(CM_Vector4_LengthF32(normalized) - 1.0f) < 0.00001f);

    /* Distance with Extreme Coordinates */

    CM_Vector4F32 distanceA = {
        FLT_MAX / 2.0f, 0.0f, 0.0f, 0.0f
    };

    CM_Vector4F32 distanceB = {
        -FLT_MAX / 2.0f, 0.0f, 0.0f, 0.0f
    };

    CM_Float32 distance = CM_Vector4_DistanceF32(distanceA, distanceB);

    assert(isfinite(distance));
    assert(distance > FLT_MAX / 2.0f);

    /* Non-finite Values */

    CM_Vector4F32 invalid = {NAN, 1.0f, 2.0f, 3.0f};
    CM_Vector4F32 infinite = {INFINITY, 1.0f, 2.0f, 3.0f};

    normalized = CM_Vector4_NormalizeF32(invalid);

    assert(isnan(normalized.x));
    assert(isnan(normalized.y));
    assert(isnan(normalized.z));
    assert(isnan(normalized.w));

    normalized = CM_Vector4_NormalizeF32(infinite);

    assert(isnan(normalized.x));
    assert(isnan(normalized.y));
    assert(isnan(normalized.z));
    assert(isnan(normalized.w));

    assert(isnan(CM_Vector4_LengthF32(invalid)));
    assert(isinf(CM_Vector4_LengthF32(infinite)));

    assert(isnan(CM_Vector4_DistanceF32(invalid, zero)));
    assert(isinf(CM_Vector4_DistanceF32(infinite, zero)));
}

/* Vector4 F64 Geometry Tests */

static void TestVector4F64Geometry(void)
{
    CM_Vector4F64 a = {2.0, 2.0, 2.0, 2.0};
    CM_Vector4F64 b = {1.0, 2.0, 3.0, 4.0};

    assert(CM_Vector4_LengthSquaredF64(a) == 16.0);
    assert(fabs(CM_Vector4_LengthF64(a) - 4.0) < 1e-12);

    assert(fabs(
        CM_Vector4_DistanceF64(b, a) - sqrt(6.0)
    ) < 1e-12);

    CM_Vector4F64 normalized = CM_Vector4_NormalizeF64(a);

    assert(fabs(normalized.x - 0.5) < 1e-12);
    assert(fabs(normalized.y - 0.5) < 1e-12);
    assert(fabs(normalized.z - 0.5) < 1e-12);
    assert(fabs(normalized.w - 0.5) < 1e-12);

    /* Zero Vector */

    CM_Vector4F64 zero = {0.0, 0.0, 0.0, 0.0};

    normalized = CM_Vector4_NormalizeF64(zero);

    assert(normalized.x == 0.0);
    assert(normalized.y == 0.0);
    assert(normalized.z == 0.0);
    assert(normalized.w == 0.0);

    /* Extreme Finite Values */

    CM_Vector4F64 extreme = {
        DBL_MAX / 2.0,
        DBL_MAX / 2.0,
        DBL_MAX / 2.0,
        DBL_MAX / 2.0
    };

    CM_Float64 extremeLength = CM_Vector4_LengthF64(extreme);

    assert(isfinite(extremeLength));
    assert(extremeLength > 0.0);

    normalized = CM_Vector4_NormalizeF64(extreme);

    assert(isfinite(normalized.x));
    assert(isfinite(normalized.y));
    assert(isfinite(normalized.z));
    assert(isfinite(normalized.w));
    assert(fabs(CM_Vector4_LengthF64(normalized) - 1.0) < 0.0000000001);

    /* Subnormal Values */

    CM_Vector4F64 subnormal = {
        DBL_TRUE_MIN,
        DBL_TRUE_MIN,
        DBL_TRUE_MIN,
        DBL_TRUE_MIN
    };

    normalized = CM_Vector4_NormalizeF64(subnormal);

    assert(isfinite(normalized.x));
    assert(isfinite(normalized.y));
    assert(isfinite(normalized.z));
    assert(isfinite(normalized.w));
    assert(fabs(CM_Vector4_LengthF64(normalized) - 1.0) < 0.0000000001);

    /* Distance with Extreme Coordinates */

    CM_Vector4F64 distanceA = {
        DBL_MAX / 2.0, 0.0, 0.0, 0.0
    };

    CM_Vector4F64 distanceB = {
        -DBL_MAX / 2.0, 0.0, 0.0, 0.0
    };

    CM_Float64 distance = CM_Vector4_DistanceF64(distanceA, distanceB);

    assert(isfinite(distance));
    assert(distance > DBL_MAX / 2.0);

    /* Non-finite Values */

    CM_Vector4F64 invalid = {NAN, 1.0, 2.0, 3.0};
    CM_Vector4F64 infinite = {INFINITY, 1.0, 2.0, 3.0};

    normalized = CM_Vector4_NormalizeF64(invalid);

    assert(isnan(normalized.x));
    assert(isnan(normalized.y));
    assert(isnan(normalized.z));
    assert(isnan(normalized.w));

    normalized = CM_Vector4_NormalizeF64(infinite);

    assert(isnan(normalized.x));
    assert(isnan(normalized.y));
    assert(isnan(normalized.z));
    assert(isnan(normalized.w));

    assert(isnan(CM_Vector4_LengthF64(invalid)));
    assert(isinf(CM_Vector4_LengthF64(infinite)));

    assert(isnan(CM_Vector4_DistanceF64(invalid, zero)));
    assert(isinf(CM_Vector4_DistanceF64(infinite, zero)));
}


/* Vector4 F32 Comparison Tests */

static void TestVector4F32Comparison(void)
{
    CM_Vector4F32 a = {1.0f, 2.0f, 3.0f, 4.0f};
    CM_Vector4F32 b = {1.0f, 2.0f, 3.0f, 4.0f};
    CM_Vector4F32 c = {1.0f, 2.0f, 3.0f, 4.001f};

    assert(CM_Vector4_EqualsF32(a, b));
    assert(!CM_Vector4_NotEqualsF32(a, b));

    assert(CM_Vector4_NotEqualsF32(a, c));
    assert(!CM_Vector4_EqualsF32(a, c));

    assert(CM_Vector4_ApproximatelyEqualsF32(a, c, 0.01f));
    assert(CM_Vector4_ApproximatelyNotEqualsF32(a, c, 0.0001f));
}

/* Vector4 F64 Comparison Tests */

static void TestVector4F64Comparison(void)
{
    CM_Vector4F64 a = {1.0, 2.0, 3.0, 4.0};
    CM_Vector4F64 b = {1.0, 2.0, 3.0, 4.0};
    CM_Vector4F64 c = {1.0, 2.0, 3.0, 4.001};

    assert(CM_Vector4_EqualsF64(a, b));
    assert(!CM_Vector4_NotEqualsF64(a, b));

    assert(CM_Vector4_NotEqualsF64(a, c));
    assert(!CM_Vector4_EqualsF64(a, c));

    assert(CM_Vector4_ApproximatelyEqualsF64(a, c, 0.01));
    assert(CM_Vector4_ApproximatelyNotEqualsF64(a, c, 0.0001));
}


/* Vector4 F32 Interpolation Tests */

static void TestVector4F32Interpolation(void)
{
    CM_Vector4F32 a = {1.0f, 0.0f, 0.0f, 0.0f};
    CM_Vector4F32 b = {0.0f, 1.0f, 0.0f, 0.0f};

    CM_Vector4F32 result = CM_Vector4_LerpF32(a, b, 0.5f);

    assert(fabsf(result.x - 0.5f) < 1e-6f);
    assert(fabsf(result.y - 0.5f) < 1e-6f);

    result = CM_Vector4_NlerpF32(a, b, 0.5f);

    assert(fabsf(result.x - 0.7071067f) < 1e-5f);
    assert(fabsf(result.y - 0.7071067f) < 1e-5f);

    result = CM_Vector4_SlerpF32(a, b, 0.5f);

    assert(fabsf(result.x - 0.7071067f) < 1e-5f);
    assert(fabsf(result.y - 0.7071067f) < 1e-5f);

    CM_Vector4F32 opposite = {-1.0f, 0.0f, 0.0f, 0.0f};

    result = CM_Vector4_SlerpF32(a, opposite, 0.5f);

    assert(fabsf(CM_Vector4_LengthF32(result) - 1.0f) < 1e-5f);
}

/* Vector4 F64 Interpolation Tests */

static void TestVector4F64Interpolation(void)
{
    CM_Vector4F64 a = {1.0, 0.0, 0.0, 0.0};
    CM_Vector4F64 b = {0.0, 1.0, 0.0, 0.0};

    CM_Vector4F64 result = CM_Vector4_LerpF64(a, b, 0.5);

    assert(fabs(result.x - 0.5) < 1e-12);
    assert(fabs(result.y - 0.5) < 1e-12);

    result = CM_Vector4_NlerpF64(a, b, 0.5);

    assert(fabs(result.x - 0.7071067811865475) < 1e-12);
    assert(fabs(result.y - 0.7071067811865475) < 1e-12);

    result = CM_Vector4_SlerpF64(a, b, 0.5);

    assert(fabs(result.x - 0.7071067811865475) < 1e-12);
    assert(fabs(result.y - 0.7071067811865475) < 1e-12);

    CM_Vector4F64 opposite = {-1.0, 0.0, 0.0, 0.0};

    result = CM_Vector4_SlerpF64(a, opposite, 0.5);

    assert(fabs(CM_Vector4_LengthF64(result) - 1.0) < 1e-12);
}


/* Vector4 F32 Reflect & Project Tests */

static void TestVector4F32ReflectProject(void)
{
    CM_Vector4F32 value = {1.0f, -1.0f, 0.0f, 0.0f};
    CM_Vector4F32 normal = {0.0f, 1.0f, 0.0f, 0.0f};

    CM_Vector4F32 result =
        CM_Vector4_ReflectF32(value, normal);

    assert(result.x == 1.0f);
    assert(result.y == 1.0f);
    assert(result.z == 0.0f);
    assert(result.w == 0.0f);

    result = CM_Vector4_ProjectF32(value, normal);

    assert(result.x == 0.0f);
    assert(result.y == -1.0f);
    assert(result.z == 0.0f);
    assert(result.w == 0.0f);
}

/* Vector4 F64 Reflect & Project Tests */

static void TestVector4F64ReflectProject(void)
{
    CM_Vector4F64 value = {1.0, -1.0, 0.0, 0.0};
    CM_Vector4F64 normal = {0.0, 1.0, 0.0, 0.0};

    CM_Vector4F64 result =
        CM_Vector4_ReflectF64(value, normal);

    assert(result.x == 1.0);
    assert(result.y == 1.0);
    assert(result.z == 0.0);
    assert(result.w == 0.0);

    result = CM_Vector4_ProjectF64(value, normal);

    assert(result.x == 0.0);
    assert(result.y == -1.0);
    assert(result.z == 0.0);
    assert(result.w == 0.0);
}


/* Vector4 F32 Angle Between Tests */

static void TestVector4F32AngleBetween(void)
{
    CM_Vector4F32 a = {1.0f, 0.0f, 0.0f, 0.0f};
    CM_Vector4F32 b = {0.0f, 1.0f, 0.0f, 0.0f};

    CM_Float32 angle = CM_Vector4_AngleBetweenF32(a, b);

    assert(fabsf(angle - (float)(acos(-1.0) / 2.0)) < 1e-5f);

    CM_Vector4F32 opposite = {-1.0f, 0.0f, 0.0f, 0.0f};

    angle = CM_Vector4_AngleBetweenF32(a, opposite);

    assert(fabsf(angle - (float)acos(-1.0)) < 1e-5f);

    CM_Vector4F32 zero = CM_Vector4_ZeroF32();

    assert(isnan(CM_Vector4_AngleBetweenF32(a, zero)));
}

/* Vector4 F64 Angle Between Tests */

static void TestVector4F64AngleBetween(void)
{
    CM_Vector4F64 a = {1.0, 0.0, 0.0, 0.0};
    CM_Vector4F64 b = {0.0, 1.0, 0.0, 0.0};

    CM_Float64 angle = CM_Vector4_AngleBetweenF64(a, b);

    assert(fabs(angle - (acos(-1.0) / 2.0)) < 1e-12);

    CM_Vector4F64 opposite = {-1.0, 0.0, 0.0, 0.0};

    angle = CM_Vector4_AngleBetweenF64(a, opposite);

    assert(fabs(angle - acos(-1.0)) < 1e-12);

    CM_Vector4F64 zero = CM_Vector4_ZeroF64();

    assert(isnan(CM_Vector4_AngleBetweenF64(a, zero)));
}


/* Vector4 F32 Utilities Tests */

static void TestVector4F32Utilities(void)
{
    CM_Vector4F32 a = {-2.0f, 4.0f, -6.0f, 8.0f};
    CM_Vector4F32 b = {1.0f, 3.0f, -7.0f, 9.0f};

    CM_Vector4F32 result = CM_Vector4_MinF32(a, b);

    assert(result.x == -2.0f);
    assert(result.y == 3.0f);
    assert(result.z == -7.0f);
    assert(result.w == 8.0f);

    result = CM_Vector4_MaxF32(a, b);

    assert(result.x == 1.0f);
    assert(result.y == 4.0f);
    assert(result.z == -6.0f);
    assert(result.w == 9.0f);

    result = CM_Vector4_ClampF32(a, (CM_Vector4F32){-1.0f, -1.0f, -1.0f, -1.0f}, (CM_Vector4F32){5.0f, 5.0f, 5.0f, 5.0f});

    assert(result.x == -1.0f);
    assert(result.y == 4.0f);
    assert(result.z == -1.0f);
    assert(result.w == 5.0f);

    result = CM_Vector4_AbsF32(a);

    assert(result.x == 2.0f);
    assert(result.y == 4.0f);
    assert(result.z == 6.0f);
    assert(result.w == 8.0f);

    result = CM_Vector4_SignF32(a);

    assert(result.x == -1.0f);
    assert(result.y == 1.0f);
    assert(result.z == -1.0f);
    assert(result.w == 1.0f);

    /* NaN propagation */

    CM_Vector4F32 nanValue = {NAN, 2.0f, 3.0f, 4.0f};
    CM_Vector4F32 normalValue = {1.0f, 5.0f, 6.0f, 7.0f};

    CM_Vector4F32 minResult =
        CM_Vector4_MinF32(nanValue, normalValue);

    assert(isnan(minResult.x));
    assert(minResult.y == 2.0f);
    assert(minResult.z == 3.0f);
    assert(minResult.w == 4.0f);

    CM_Vector4F32 maxResult =
        CM_Vector4_MaxF32(nanValue, normalValue);

    assert(isnan(maxResult.x));
    assert(maxResult.y == 5.0f);
    assert(maxResult.z == 6.0f);
    assert(maxResult.w == 7.0f);

    CM_Vector4F32 clampResult =
        CM_Vector4_ClampF32(
            nanValue,
            (CM_Vector4F32){0.0f, 0.0f, 0.0f, 0.0f},
            (CM_Vector4F32){8.0f, 8.0f, 8.0f, 8.0f}
        );

    assert(isnan(clampResult.x));
    assert(clampResult.y == 2.0f);
    assert(clampResult.z == 3.0f);
    assert(clampResult.w == 4.0f);
}

/* Vector4 F64 Utilities Tests */

static void TestVector4F64Utilities(void)
{
    CM_Vector4F64 a = {-2.0, 4.0, -6.0, 8.0};
    CM_Vector4F64 b = {1.0, 3.0, -7.0, 9.0};

    CM_Vector4F64 result = CM_Vector4_MinF64(a, b);

    assert(result.x == -2.0);
    assert(result.y == 3.0);
    assert(result.z == -7.0);
    assert(result.w == 8.0);

    result = CM_Vector4_MaxF64(a, b);

    assert(result.x == 1.0);
    assert(result.y == 4.0);
    assert(result.z == -6.0);
    assert(result.w == 9.0);

    result = CM_Vector4_ClampF64(a, (CM_Vector4F64){-1.0, -1.0, -1.0, -1.0}, (CM_Vector4F64){5.0, 5.0, 5.0, 5.0});

    assert(result.x == -1.0);
    assert(result.y == 4.0);
    assert(result.z == -1.0);
    assert(result.w == 5.0);

    result = CM_Vector4_AbsF64(a);

    assert(result.x == 2.0);
    assert(result.y == 4.0);
    assert(result.z == 6.0);
    assert(result.w == 8.0);

    result = CM_Vector4_SignF64(a);

    assert(result.x == -1.0);
    assert(result.y == 1.0);
    assert(result.z == -1.0);
    assert(result.w == 1.0);

    /* NaN propagation */

    CM_Vector4F64 nanValue = {NAN, 2.0, 3.0, 4.0};
    CM_Vector4F64 normalValue = {1.0, 5.0, 6.0, 7.0};

    CM_Vector4F64 minResult =
        CM_Vector4_MinF64(nanValue, normalValue);

    assert(isnan(minResult.x));
    assert(minResult.y == 2.0);
    assert(minResult.z == 3.0);
    assert(minResult.w == 4.0);

    CM_Vector4F64 maxResult =
        CM_Vector4_MaxF64(nanValue, normalValue);

    assert(isnan(maxResult.x));
    assert(maxResult.y == 5.0);
    assert(maxResult.z == 6.0);
    assert(maxResult.w == 7.0);

    CM_Vector4F64 clampResult =
        CM_Vector4_ClampF64(
            nanValue,
            (CM_Vector4F64){0.0, 0.0, 0.0, 0.0},
            (CM_Vector4F64){8.0, 8.0, 8.0, 8.0}
        );

    assert(isnan(clampResult.x));
    assert(clampResult.y == 2.0);
    assert(clampResult.z == 3.0);
    assert(clampResult.w == 4.0);
}


/* Vector4 F32 Movement Tests */

static void TestVector4F32Movement(void)
{
    CM_Vector4F32 current = {0.0f, 0.0f, 0.0f, 0.0f};
    CM_Vector4F32 target = {3.0f, 0.0f, 0.0f, 4.0f};

    CM_Vector4F32 result =
        CM_Vector4_MoveTowardsF32(current, target, 2.0f);

    assert(fabsf(result.x - 1.2f) < 1e-6f);
    assert(fabsf(result.w - 1.6f) < 1e-6f);

    result = CM_Vector4_ClampMagnitudeF32(target, 2.5f);

    assert(fabsf(CM_Vector4_LengthF32(result) - 2.5f) < 1e-5f);

    result = CM_Vector4_DirectionF32(current, target);

    assert(fabsf(result.x - 0.6f) < 1e-6f);
    assert(fabsf(result.w - 0.8f) < 1e-6f);
}

/* Vector4 F64 Movement Tests */

static void TestVector4F64Movement(void)
{
    CM_Vector4F64 current = {0.0, 0.0, 0.0, 0.0};
    CM_Vector4F64 target = {3.0, 0.0, 0.0, 4.0};

    CM_Vector4F64 result =
        CM_Vector4_MoveTowardsF64(current, target, 2.0);

    assert(fabs(result.x - 1.2) < 1e-12);
    assert(fabs(result.w - 1.6) < 1e-12);

    result = CM_Vector4_ClampMagnitudeF64(target, 2.5);

    assert(fabs(CM_Vector4_LengthF64(result) - 2.5) < 1e-12);

    result = CM_Vector4_DirectionF64(current, target);

    assert(fabs(result.x - 0.6) < 1e-12);
    assert(fabs(result.w - 0.8) < 1e-12);
}


/* Vector4 F32 Edge Cases */

static void TestVector4F32EdgeCases(void)
{
    CM_Vector4F32 zero = CM_Vector4_ZeroF32();
    CM_Vector4F32 a = {1.0f, 2.0f, 3.0f, 4.0f};

    CM_Vector4F32 result = CM_Vector4_NormalizeF32(zero);

    assert(result.x == 0.0f);
    assert(result.y == 0.0f);
    assert(result.z == 0.0f);
    assert(result.w == 0.0f);

    result = CM_Vector4_DivideScalarF32(a, 0.0f);

    assert(isnan(result.x));
    assert(isnan(result.y));
    assert(isnan(result.z));
    assert(isnan(result.w));

    result = CM_Vector4_DivideF32(
        a,
        (CM_Vector4F32){0.0f, 2.0f, 0.0f, 4.0f}
    );

    assert(isnan(result.x));
    assert(result.y == 1.0f);
    assert(isnan(result.z));
    assert(result.w == 1.0f);

    result = CM_Vector4_ClampF32(a, (CM_Vector4F32){5.0f, 5.0f, 5.0f, 5.0f}, (CM_Vector4F32){2.0f, 2.0f, 2.0f, 2.0f});

    assert(isnan(result.x));
    assert(isnan(result.y));
    assert(isnan(result.z));
    assert(isnan(result.w));

    assert(!CM_Vector4_ApproximatelyEqualsF32(a, a, -1.0f));
    assert(!CM_Vector4_ApproximatelyEqualsF32(a, a, NAN));

    CM_Vector4F32 nanVector = {NAN, 2.0f, 3.0f, 4.0f};

    assert(!CM_Vector4_EqualsF32(nanVector, nanVector));
    assert(isnan(CM_Vector4_AngleBetweenF32(a, zero)));
}

/* Vector4 F64 Edge Cases */

static void TestVector4F64EdgeCases(void)
{
    CM_Vector4F64 zero = CM_Vector4_ZeroF64();
    CM_Vector4F64 a = {1.0, 2.0, 3.0, 4.0};

    CM_Vector4F64 result = CM_Vector4_NormalizeF64(zero);

    assert(result.x == 0.0);
    assert(result.y == 0.0);
    assert(result.z == 0.0);
    assert(result.w == 0.0);

    result = CM_Vector4_DivideScalarF64(a, 0.0);

    assert(isnan(result.x));
    assert(isnan(result.y));
    assert(isnan(result.z));
    assert(isnan(result.w));

    result = CM_Vector4_DivideF64(
        a,
        (CM_Vector4F64){0.0, 2.0, 0.0, 4.0}
    );

    assert(isnan(result.x));
    assert(result.y == 1.0);
    assert(isnan(result.z));
    assert(result.w == 1.0);

    result = CM_Vector4_ClampF64(a, (CM_Vector4F64){5.0, 5.0, 5.0, 5.0}, (CM_Vector4F64){2.0, 2.0, 2.0, 2.0});

    assert(isnan(result.x));
    assert(isnan(result.y));
    assert(isnan(result.z));
    assert(isnan(result.w));

    assert(!CM_Vector4_ApproximatelyEqualsF64(a, a, -1.0));
    assert(!CM_Vector4_ApproximatelyEqualsF64(a, a, NAN));

    CM_Vector4F64 nanVector = {NAN, 2.0, 3.0, 4.0};

    assert(!CM_Vector4_EqualsF64(nanVector, nanVector));
    assert(isnan(CM_Vector4_AngleBetweenF64(a, zero)));
}

int main(void)
{
    TestVector2F32Constants();
    TestVector2F64Constants();
    TestVector3F32Constants();
    TestVector3F64Constants();
    TestVector4F32Constants();
    TestVector4F64Constants();

    TestVector2F32Arithmetic();
    TestVector2F64Arithmetic();
    TestVector3F32Arithmetic();
    TestVector3F64Arithmetic();
    TestVector4F32Arithmetic();
    TestVector4F64Arithmetic();

    TestVector4F32MultiplyDivide();
    TestVector4F64MultiplyDivide();

    TestVector2F32DotCross();
    TestVector2F64DotCross();
    TestVector3F32DotCross();
    TestVector3F64DotCross();

    TestVector4F32Dot();
    TestVector4F64Dot();

    TestVector2F32Geometry();
    TestVector2F64Geometry();
    TestVector3F32Geometry();
    TestVector3F64Geometry();
    TestVector4F32Geometry();
    TestVector4F64Geometry();

    TestVector2F32Comparison();
    TestVector2F64Comparison();
    TestVector3F32Comparison();
    TestVector3F64Comparison();
    TestVector4F32Comparison();
    TestVector4F64Comparison();

    TestVector2F32Interpolation();
    TestVector2F64Interpolation();
    TestVector3F32Interpolation();
    TestVector3F64Interpolation();
    TestVector4F32Interpolation();
    TestVector4F64Interpolation();

    TestVector2F32ReflectProject();
    TestVector2F64ReflectProject();
    TestVector3F32ReflectProject();
    TestVector3F64ReflectProject();
    TestVector4F32ReflectProject();
    TestVector4F64ReflectProject();

    TestVector2F32AngleBetween();
    TestVector2F64AngleBetween();
    TestVector3F32AngleBetween();
    TestVector3F64AngleBetween();
    TestVector4F32AngleBetween();
    TestVector4F64AngleBetween();

    TestVector2F32Utilities();
    TestVector2F64Utilities();
    TestVector3F32Utilities();
    TestVector3F64Utilities();
    TestVector4F32Utilities();
    TestVector4F64Utilities();

    TestVector2F32Movement();
    TestVector2F64Movement();
    TestVector3F32Movement();
    TestVector3F64Movement();
    TestVector4F32Movement();
    TestVector4F64Movement();

    TestVector2F32Rotation();
    TestVector2F64Rotation();

    TestVector2F32EdgeCases();
    TestVector2F64EdgeCases();
    TestVector3F32EdgeCases();
    TestVector3F64EdgeCases();
    TestVector4F32EdgeCases();
    TestVector4F64EdgeCases();

    printf("Vector tests passed.\n");

    return 0;
}
