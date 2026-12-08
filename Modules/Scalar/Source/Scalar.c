#include "CosmoMath/Scalar/Scalar.h"

#include <math.h>

/* Minimum */

CM_Float32 CM_Scalar_MinF32(CM_Float32 a, CM_Float32 b)
{
    if (isnan(a) || isnan(b))
        return NAN;

    if (a == b)
        return signbit(a) ? a : b;

    return (a < b) ? a : b;
}

CM_Float64 CM_Scalar_MinF64(CM_Float64 a, CM_Float64 b)
{
    if (isnan(a) || isnan(b))
        return NAN;

    if (a == b)
        return signbit(a) ? a : b;

    return (a < b) ? a : b;
}

/* Maximum */

CM_Float32 CM_Scalar_MaxF32(CM_Float32 a, CM_Float32 b)
{
    if (isnan(a) || isnan(b))
        return NAN;

    if (a == b)
        return signbit(a) ? b : a;

    return (a > b) ? a : b;
}

CM_Float64 CM_Scalar_MaxF64(CM_Float64 a, CM_Float64 b)
{
    if (isnan(a) || isnan(b))
        return NAN;

    if (a == b)
        return signbit(a) ? b : a;

    return (a > b) ? a : b;
}

/* Clamp */

CM_Float32 CM_Scalar_ClampF32(
    CM_Float32 value, CM_Float32 min, CM_Float32 max)
{
    if (isnan(value) || isnan(min) || isnan(max) || min > max)
        return NAN;

    return CM_Scalar_MinF32(CM_Scalar_MaxF32(value, min), max);
}

CM_Float64 CM_Scalar_ClampF64(
    CM_Float64 value, CM_Float64 min, CM_Float64 max)
{
    if (isnan(value) || isnan(min) || isnan(max) || min > max)
        return NAN;

    return CM_Scalar_MinF64(CM_Scalar_MaxF64(value, min), max);
}

/* Absolute value */

CM_Float32 CM_Scalar_AbsF32(CM_Float32 value)
{
    return fabsf(value);
}

CM_Float64 CM_Scalar_AbsF64(CM_Float64 value)
{
    return fabs(value);
}

/* Linear interpolation */

CM_Float32 CM_Scalar_LerpF32(
    CM_Float32 a, CM_Float32 b, CM_Float32 t)
{
    return a + (b - a) * t;
}

CM_Float64 CM_Scalar_LerpF64(
    CM_Float64 a, CM_Float64 b, CM_Float64 t)
{
    return a + (b - a) * t;
}

/* Floating-point classification */

bool CM_Scalar_IsFiniteF32(CM_Float32 value)
{
    return isfinite(value);
}

bool CM_Scalar_IsFiniteF64(CM_Float64 value)
{
    return isfinite(value);
}

bool CM_Scalar_IsNaNF32(CM_Float32 value)
{
    return isnan(value);
}

bool CM_Scalar_IsNaNF64(CM_Float64 value)
{
    return isnan(value);
}
