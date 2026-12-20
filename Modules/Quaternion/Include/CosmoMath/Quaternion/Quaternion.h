
#ifndef COSMOMATH_QUATERNION_QUATERNION_H
#define COSMOMATH_QUATERNION_QUATERNION_H

#include "CosmoMath/Core/Types.h"
#include "CosmoMath/Vector/Vector.h"

#include <stdbool.h>

/* Quaternion */

typedef struct CM_QuaternionF32
{
    CM_Float32 x;
    CM_Float32 y;
    CM_Float32 z;
    CM_Float32 w;
} CM_QuaternionF32;

typedef struct CM_QuaternionF64
{
    CM_Float64 x;
    CM_Float64 y;
    CM_Float64 z;
    CM_Float64 w;
} CM_QuaternionF64;

/* Constants */

CM_QuaternionF32 CM_Quaternion_ZeroF32(void);
CM_QuaternionF32 CM_Quaternion_IdentityF32(void);

CM_QuaternionF64 CM_Quaternion_ZeroF64(void);
CM_QuaternionF64 CM_Quaternion_IdentityF64(void);

/* Arithmetic */

CM_QuaternionF32 CM_Quaternion_AddF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
);

CM_QuaternionF32 CM_Quaternion_SubtractF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
);

CM_QuaternionF32 CM_Quaternion_NegateF32(
    CM_QuaternionF32 q
);

CM_QuaternionF64 CM_Quaternion_AddF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
);

CM_QuaternionF64 CM_Quaternion_SubtractF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
);

CM_QuaternionF64 CM_Quaternion_NegateF64(
    CM_QuaternionF64 q
);

/* Multiplication */

CM_QuaternionF32 CM_Quaternion_MultiplyScalarF32(
    CM_QuaternionF32 q,
    CM_Float32 scalar
);

CM_QuaternionF32 CM_Quaternion_MultiplyF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
);

CM_QuaternionF64 CM_Quaternion_MultiplyScalarF64(
    CM_QuaternionF64 q,
    CM_Float64 scalar
);

CM_QuaternionF64 CM_Quaternion_MultiplyF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
);

/* Mathematics */

CM_Float32 CM_Quaternion_DotF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
);

CM_Float32 CM_Quaternion_LengthSquaredF32(
    CM_QuaternionF32 q
);

CM_Float32 CM_Quaternion_LengthF32(
    CM_QuaternionF32 q
);

CM_Float64 CM_Quaternion_DotF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
);

CM_Float64 CM_Quaternion_LengthSquaredF64(
    CM_QuaternionF64 q
);

CM_Float64 CM_Quaternion_LengthF64(
    CM_QuaternionF64 q
);

/* Normalization */

CM_QuaternionF32 CM_Quaternion_NormalizeF32(
    CM_QuaternionF32 q
);

CM_QuaternionF64 CM_Quaternion_NormalizeF64(
    CM_QuaternionF64 q
);

/* Conjugation and Inverse */

CM_QuaternionF32 CM_Quaternion_ConjugateF32(
    CM_QuaternionF32 q
);

CM_QuaternionF32 CM_Quaternion_InverseF32(
    CM_QuaternionF32 q
);

CM_QuaternionF64 CM_Quaternion_ConjugateF64(
    CM_QuaternionF64 q
);

CM_QuaternionF64 CM_Quaternion_InverseF64(
    CM_QuaternionF64 q
);

/* Comparison */

bool CM_Quaternion_EqualsF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
);

bool CM_Quaternion_NotEqualsF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
);

bool CM_Quaternion_ApproximatelyEqualsF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b,
    CM_Float32 tolerance
);

bool CM_Quaternion_EqualsF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
);

bool CM_Quaternion_NotEqualsF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
);

bool CM_Quaternion_ApproximatelyEqualsF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b,
    CM_Float64 tolerance
);

/* Rotation: Axis-Angle */

bool CM_Quaternion_FromAxisAngleF32(
    CM_Vector3F32 axis,
    CM_Float32 angle,
    CM_QuaternionF32* result
);

bool CM_Quaternion_ToAxisAngleF32(
    CM_QuaternionF32 q,
    CM_Vector3F32* axis,
    CM_Float32* angle
);

bool CM_Quaternion_FromAxisAngleF64(
    CM_Vector3F64 axis,
    CM_Float64 angle,
    CM_QuaternionF64* result
);

bool CM_Quaternion_ToAxisAngleF64(
    CM_QuaternionF64 q,
    CM_Vector3F64* axis,
    CM_Float64* angle
);

/* Vector Rotation */

bool CM_Quaternion_RotateVector3F32(
    CM_QuaternionF32 q,
    CM_Vector3F32 vector,
    CM_Vector3F32* result
);

bool CM_Quaternion_RotateVector3F64(
    CM_QuaternionF64 q,
    CM_Vector3F64 vector,
    CM_Vector3F64* result
);

/* Interpolation */

CM_QuaternionF32 CM_Quaternion_NlerpF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b,
    CM_Float32 t
);

CM_QuaternionF32 CM_Quaternion_SlerpF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b,
    CM_Float32 t
);

CM_QuaternionF64 CM_Quaternion_NlerpF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b,
    CM_Float64 t
);

CM_QuaternionF64 CM_Quaternion_SlerpF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b,
    CM_Float64 t
);

/* Division */

CM_QuaternionF32 CM_Quaternion_DivideF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
);

CM_QuaternionF64 CM_Quaternion_DivideF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
);

#endif
