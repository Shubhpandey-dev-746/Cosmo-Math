#ifndef COSMOMATH_SCALAR_SCALAR_H
#define COSMOMATH_SCALAR_SCALAR_H

#include <stdbool.h>

#include "CosmoMath/Core/Types.h"

/* Minimum */

CM_Float32 CM_Scalar_MinF32(CM_Float32 a, CM_Float32 b);
CM_Float64 CM_Scalar_MinF64(CM_Float64 a, CM_Float64 b);

/* Maximum */

CM_Float32 CM_Scalar_MaxF32(CM_Float32 a, CM_Float32 b);
CM_Float64 CM_Scalar_MaxF64(CM_Float64 a, CM_Float64 b);

/* Clamp */

CM_Float32 CM_Scalar_ClampF32(
    CM_Float32 value, CM_Float32 min, CM_Float32 max);

CM_Float64 CM_Scalar_ClampF64(
    CM_Float64 value, CM_Float64 min, CM_Float64 max);

/* Absolute value */

CM_Float32 CM_Scalar_AbsF32(CM_Float32 value);
CM_Float64 CM_Scalar_AbsF64(CM_Float64 value);

/* Linear interpolation */

CM_Float32 CM_Scalar_LerpF32(
    CM_Float32 a, CM_Float32 b, CM_Float32 t);

CM_Float64 CM_Scalar_LerpF64(
    CM_Float64 a, CM_Float64 b, CM_Float64 t);

/* Floating-point classification */

bool CM_Scalar_IsFiniteF32(CM_Float32 value);
bool CM_Scalar_IsFiniteF64(CM_Float64 value);

bool CM_Scalar_IsNaNF32(CM_Float32 value);
bool CM_Scalar_IsNaNF64(CM_Float64 value);

#endif
