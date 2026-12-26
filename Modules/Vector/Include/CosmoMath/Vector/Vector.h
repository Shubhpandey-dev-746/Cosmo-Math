
#ifndef COSMOMATH_VECTOR_VECTOR_H
#define COSMOMATH_VECTOR_VECTOR_H

#include <stdbool.h>

#include "CosmoMath/Core/Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Vector2 */

typedef struct CM_Vector2F32
{
    CM_Float32 x;
    CM_Float32 y;
} CM_Vector2F32;

typedef struct CM_Vector2F64
{
    CM_Float64 x;
    CM_Float64 y;
} CM_Vector2F64;

/* Vector3 */

typedef struct CM_Vector3F32
{
    CM_Float32 x;
    CM_Float32 y;
    CM_Float32 z;
} CM_Vector3F32;

typedef struct CM_Vector3F64
{
    CM_Float64 x;
    CM_Float64 y;
    CM_Float64 z;
} CM_Vector3F64;

/* Vector4 */

typedef struct CM_Vector4F32
{
    CM_Float32 x;
    CM_Float32 y;
    CM_Float32 z;
    CM_Float32 w;
} CM_Vector4F32;

typedef struct CM_Vector4F64
{
    CM_Float64 x;
    CM_Float64 y;
    CM_Float64 z;
    CM_Float64 w;
} CM_Vector4F64;

/* Vector2 Constants */

CM_Vector2F32 CM_Vector2_ZeroF32(void);
CM_Vector2F32 CM_Vector2_OneF32(void);

CM_Vector2F32 CM_Vector2_UnitXF32(void);
CM_Vector2F32 CM_Vector2_UnitYF32(void);

CM_Vector2F32 CM_Vector2_NegativeUnitXF32(void);
CM_Vector2F32 CM_Vector2_NegativeUnitYF32(void);

CM_Vector2F64 CM_Vector2_ZeroF64(void);
CM_Vector2F64 CM_Vector2_OneF64(void);

CM_Vector2F64 CM_Vector2_UnitXF64(void);
CM_Vector2F64 CM_Vector2_UnitYF64(void);

CM_Vector2F64 CM_Vector2_NegativeUnitXF64(void);
CM_Vector2F64 CM_Vector2_NegativeUnitYF64(void);

/* Vector3 Constants */

CM_Vector3F32 CM_Vector3_ZeroF32(void);
CM_Vector3F32 CM_Vector3_OneF32(void);

CM_Vector3F32 CM_Vector3_UnitXF32(void);
CM_Vector3F32 CM_Vector3_UnitYF32(void);
CM_Vector3F32 CM_Vector3_UnitZF32(void);

CM_Vector3F32 CM_Vector3_NegativeUnitXF32(void);
CM_Vector3F32 CM_Vector3_NegativeUnitYF32(void);
CM_Vector3F32 CM_Vector3_NegativeUnitZF32(void);

CM_Vector3F64 CM_Vector3_ZeroF64(void);
CM_Vector3F64 CM_Vector3_OneF64(void);

CM_Vector3F64 CM_Vector3_UnitXF64(void);
CM_Vector3F64 CM_Vector3_UnitYF64(void);
CM_Vector3F64 CM_Vector3_UnitZF64(void);

CM_Vector3F64 CM_Vector3_NegativeUnitXF64(void);
CM_Vector3F64 CM_Vector3_NegativeUnitYF64(void);
CM_Vector3F64 CM_Vector3_NegativeUnitZF64(void);

/* Vector4 Constants */

CM_Vector4F32 CM_Vector4_ZeroF32(void);
CM_Vector4F32 CM_Vector4_OneF32(void);

CM_Vector4F32 CM_Vector4_UnitXF32(void);
CM_Vector4F32 CM_Vector4_UnitYF32(void);
CM_Vector4F32 CM_Vector4_UnitZF32(void);
CM_Vector4F32 CM_Vector4_UnitWF32(void);

CM_Vector4F32 CM_Vector4_NegativeUnitXF32(void);
CM_Vector4F32 CM_Vector4_NegativeUnitYF32(void);
CM_Vector4F32 CM_Vector4_NegativeUnitZF32(void);
CM_Vector4F32 CM_Vector4_NegativeUnitWF32(void);

CM_Vector4F64 CM_Vector4_ZeroF64(void);
CM_Vector4F64 CM_Vector4_OneF64(void);

CM_Vector4F64 CM_Vector4_UnitXF64(void);
CM_Vector4F64 CM_Vector4_UnitYF64(void);
CM_Vector4F64 CM_Vector4_UnitZF64(void);
CM_Vector4F64 CM_Vector4_UnitWF64(void);

CM_Vector4F64 CM_Vector4_NegativeUnitXF64(void);
CM_Vector4F64 CM_Vector4_NegativeUnitYF64(void);
CM_Vector4F64 CM_Vector4_NegativeUnitZF64(void);
CM_Vector4F64 CM_Vector4_NegativeUnitWF64(void);

/* Vector2 Arithmetic */

CM_Vector2F32 CM_Vector2_AddF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Vector2F64 CM_Vector2_AddF64(CM_Vector2F64 a, CM_Vector2F64 b);

CM_Vector2F32 CM_Vector2_SubtractF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Vector2F64 CM_Vector2_SubtractF64(CM_Vector2F64 a, CM_Vector2F64 b);

CM_Vector2F32 CM_Vector2_NegateF32(CM_Vector2F32 value);
CM_Vector2F64 CM_Vector2_NegateF64(CM_Vector2F64 value);


/* Vector3 Arithmetic */

CM_Vector3F32 CM_Vector3_AddF32(CM_Vector3F32 a, CM_Vector3F32 b);
CM_Vector3F64 CM_Vector3_AddF64(CM_Vector3F64 a, CM_Vector3F64 b);

CM_Vector3F32 CM_Vector3_SubtractF32(CM_Vector3F32 a, CM_Vector3F32 b);
CM_Vector3F64 CM_Vector3_SubtractF64(CM_Vector3F64 a, CM_Vector3F64 b);

CM_Vector3F32 CM_Vector3_NegateF32(CM_Vector3F32 value);
CM_Vector3F64 CM_Vector3_NegateF64(CM_Vector3F64 value);


/* Vector4 Arithmetic */

CM_Vector4F32 CM_Vector4_AddF32(CM_Vector4F32 a, CM_Vector4F32 b);
CM_Vector4F64 CM_Vector4_AddF64(CM_Vector4F64 a, CM_Vector4F64 b);

CM_Vector4F32 CM_Vector4_SubtractF32(CM_Vector4F32 a, CM_Vector4F32 b);
CM_Vector4F64 CM_Vector4_SubtractF64(CM_Vector4F64 a, CM_Vector4F64 b);

CM_Vector4F32 CM_Vector4_NegateF32(CM_Vector4F32 value);
CM_Vector4F64 CM_Vector4_NegateF64(CM_Vector4F64 value);

/* Vector2 Multiplication and Division */

CM_Vector2F32 CM_Vector2_MultiplyScalarF32(CM_Vector2F32 value, CM_Float32 scalar);
CM_Vector2F64 CM_Vector2_MultiplyScalarF64(CM_Vector2F64 value, CM_Float64 scalar);

CM_Vector2F32 CM_Vector2_MultiplyF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Vector2F64 CM_Vector2_MultiplyF64(CM_Vector2F64 a, CM_Vector2F64 b);

CM_Vector2F32 CM_Vector2_DivideScalarF32(CM_Vector2F32 value, CM_Float32 scalar);
CM_Vector2F64 CM_Vector2_DivideScalarF64(CM_Vector2F64 value, CM_Float64 scalar);

CM_Vector2F32 CM_Vector2_DivideF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Vector2F64 CM_Vector2_DivideF64(CM_Vector2F64 a, CM_Vector2F64 b);


/* Vector3 Multiplication and Division */

CM_Vector3F32 CM_Vector3_MultiplyScalarF32(CM_Vector3F32 value, CM_Float32 scalar);
CM_Vector3F64 CM_Vector3_MultiplyScalarF64(CM_Vector3F64 value, CM_Float64 scalar);

CM_Vector3F32 CM_Vector3_MultiplyF32(CM_Vector3F32 a, CM_Vector3F32 b);
CM_Vector3F64 CM_Vector3_MultiplyF64(CM_Vector3F64 a, CM_Vector3F64 b);

CM_Vector3F32 CM_Vector3_DivideScalarF32(CM_Vector3F32 value, CM_Float32 scalar);
CM_Vector3F64 CM_Vector3_DivideScalarF64(CM_Vector3F64 value, CM_Float64 scalar);

CM_Vector3F32 CM_Vector3_DivideF32(CM_Vector3F32 a, CM_Vector3F32 b);
CM_Vector3F64 CM_Vector3_DivideF64(CM_Vector3F64 a, CM_Vector3F64 b);


/* Vector4 Multiplication and Division */

CM_Vector4F32 CM_Vector4_MultiplyScalarF32(CM_Vector4F32 value, CM_Float32 scalar);
CM_Vector4F64 CM_Vector4_MultiplyScalarF64(CM_Vector4F64 value, CM_Float64 scalar);

CM_Vector4F32 CM_Vector4_MultiplyF32(CM_Vector4F32 a, CM_Vector4F32 b);
CM_Vector4F64 CM_Vector4_MultiplyF64(CM_Vector4F64 a, CM_Vector4F64 b);

CM_Vector4F32 CM_Vector4_DivideScalarF32(CM_Vector4F32 value, CM_Float32 scalar);
CM_Vector4F64 CM_Vector4_DivideScalarF64(CM_Vector4F64 value, CM_Float64 scalar);

CM_Vector4F32 CM_Vector4_DivideF32(CM_Vector4F32 a, CM_Vector4F32 b);
CM_Vector4F64 CM_Vector4_DivideF64(CM_Vector4F64 a, CM_Vector4F64 b);

/* Dot Product */

CM_Float32 CM_Vector2_DotF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Float64 CM_Vector2_DotF64(CM_Vector2F64 a, CM_Vector2F64 b);

CM_Float32 CM_Vector3_DotF32(CM_Vector3F32 a, CM_Vector3F32 b);
CM_Float64 CM_Vector3_DotF64(CM_Vector3F64 a, CM_Vector3F64 b);

CM_Float32 CM_Vector4_DotF32(CM_Vector4F32 a, CM_Vector4F32 b);
CM_Float64 CM_Vector4_DotF64(CM_Vector4F64 a, CM_Vector4F64 b);


/* Cross Product */

/* Vector2 Cross Product returns a scalar */

CM_Float32 CM_Vector2_CrossF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Float64 CM_Vector2_CrossF64(CM_Vector2F64 a, CM_Vector2F64 b);


/* Vector3 Cross Product returns a vector */

CM_Vector3F32 CM_Vector3_CrossF32(CM_Vector3F32 a, CM_Vector3F32 b);
CM_Vector3F64 CM_Vector3_CrossF64(CM_Vector3F64 a, CM_Vector3F64 b);

/* Vector2 Length and Distance */

CM_Float32 CM_Vector2_LengthSquaredF32(CM_Vector2F32 value);
CM_Float64 CM_Vector2_LengthSquaredF64(CM_Vector2F64 value);

CM_Float32 CM_Vector2_LengthF32(CM_Vector2F32 value);
CM_Float64 CM_Vector2_LengthF64(CM_Vector2F64 value);

CM_Float32 CM_Vector2_DistanceF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Float64 CM_Vector2_DistanceF64(CM_Vector2F64 a, CM_Vector2F64 b);

CM_Vector2F32 CM_Vector2_NormalizeF32(CM_Vector2F32 value);
CM_Vector2F64 CM_Vector2_NormalizeF64(CM_Vector2F64 value);


/* Vector3 Length and Distance */

CM_Float32 CM_Vector3_LengthSquaredF32(CM_Vector3F32 value);
CM_Float64 CM_Vector3_LengthSquaredF64(CM_Vector3F64 value);

CM_Float32 CM_Vector3_LengthF32(CM_Vector3F32 value);
CM_Float64 CM_Vector3_LengthF64(CM_Vector3F64 value);

CM_Float32 CM_Vector3_DistanceF32(CM_Vector3F32 a, CM_Vector3F32 b);
CM_Float64 CM_Vector3_DistanceF64(CM_Vector3F64 a, CM_Vector3F64 b);

CM_Vector3F32 CM_Vector3_NormalizeF32(CM_Vector3F32 value);
CM_Vector3F64 CM_Vector3_NormalizeF64(CM_Vector3F64 value);


/* Vector4 Length and Distance */

CM_Float32 CM_Vector4_LengthSquaredF32(CM_Vector4F32 value);
CM_Float64 CM_Vector4_LengthSquaredF64(CM_Vector4F64 value);

CM_Float32 CM_Vector4_LengthF32(CM_Vector4F32 value);
CM_Float64 CM_Vector4_LengthF64(CM_Vector4F64 value);

CM_Float32 CM_Vector4_DistanceF32(CM_Vector4F32 a, CM_Vector4F32 b);
CM_Float64 CM_Vector4_DistanceF64(CM_Vector4F64 a, CM_Vector4F64 b);

CM_Vector4F32 CM_Vector4_NormalizeF32(CM_Vector4F32 value);
CM_Vector4F64 CM_Vector4_NormalizeF64(CM_Vector4F64 value);

/* Vector2 Comparison */

bool CM_Vector2_EqualsF32(CM_Vector2F32 a, CM_Vector2F32 b);
bool CM_Vector2_EqualsF64(CM_Vector2F64 a, CM_Vector2F64 b);

bool CM_Vector2_NotEqualsF32(CM_Vector2F32 a, CM_Vector2F32 b);
bool CM_Vector2_NotEqualsF64(CM_Vector2F64 a, CM_Vector2F64 b);

bool CM_Vector2_ApproximatelyEqualsF32(
    CM_Vector2F32 a, CM_Vector2F32 b, CM_Float32 epsilon);
bool CM_Vector2_ApproximatelyEqualsF64(
    CM_Vector2F64 a, CM_Vector2F64 b, CM_Float64 epsilon);

bool CM_Vector2_ApproximatelyNotEqualsF32(
    CM_Vector2F32 a, CM_Vector2F32 b, CM_Float32 epsilon);
bool CM_Vector2_ApproximatelyNotEqualsF64(
    CM_Vector2F64 a, CM_Vector2F64 b, CM_Float64 epsilon);


/* Vector3 Comparison */

bool CM_Vector3_EqualsF32(CM_Vector3F32 a, CM_Vector3F32 b);
bool CM_Vector3_EqualsF64(CM_Vector3F64 a, CM_Vector3F64 b);

bool CM_Vector3_NotEqualsF32(CM_Vector3F32 a, CM_Vector3F32 b);
bool CM_Vector3_NotEqualsF64(CM_Vector3F64 a, CM_Vector3F64 b);

bool CM_Vector3_ApproximatelyEqualsF32(
    CM_Vector3F32 a, CM_Vector3F32 b, CM_Float32 epsilon);
bool CM_Vector3_ApproximatelyEqualsF64(
    CM_Vector3F64 a, CM_Vector3F64 b, CM_Float64 epsilon);

bool CM_Vector3_ApproximatelyNotEqualsF32(
    CM_Vector3F32 a, CM_Vector3F32 b, CM_Float32 epsilon);
bool CM_Vector3_ApproximatelyNotEqualsF64(
    CM_Vector3F64 a, CM_Vector3F64 b, CM_Float64 epsilon);


/* Vector4 Comparison */

bool CM_Vector4_EqualsF32(CM_Vector4F32 a, CM_Vector4F32 b);
bool CM_Vector4_EqualsF64(CM_Vector4F64 a, CM_Vector4F64 b);

bool CM_Vector4_NotEqualsF32(CM_Vector4F32 a, CM_Vector4F32 b);
bool CM_Vector4_NotEqualsF64(CM_Vector4F64 a, CM_Vector4F64 b);

bool CM_Vector4_ApproximatelyEqualsF32(
    CM_Vector4F32 a, CM_Vector4F32 b, CM_Float32 epsilon);
bool CM_Vector4_ApproximatelyEqualsF64(
    CM_Vector4F64 a, CM_Vector4F64 b, CM_Float64 epsilon);

bool CM_Vector4_ApproximatelyNotEqualsF32(
    CM_Vector4F32 a, CM_Vector4F32 b, CM_Float32 epsilon);
bool CM_Vector4_ApproximatelyNotEqualsF64(
    CM_Vector4F64 a, CM_Vector4F64 b, CM_Float64 epsilon);

/* Vector2 Interpolation */

CM_Vector2F32 CM_Vector2_LerpF32(CM_Vector2F32 a, CM_Vector2F32 b, CM_Float32 t);
CM_Vector2F64 CM_Vector2_LerpF64(CM_Vector2F64 a, CM_Vector2F64 b, CM_Float64 t);

CM_Vector2F32 CM_Vector2_NlerpF32(CM_Vector2F32 a, CM_Vector2F32 b, CM_Float32 t);
CM_Vector2F64 CM_Vector2_NlerpF64(CM_Vector2F64 a, CM_Vector2F64 b, CM_Float64 t);

CM_Vector2F32 CM_Vector2_SlerpF32(CM_Vector2F32 a, CM_Vector2F32 b, CM_Float32 t);
CM_Vector2F64 CM_Vector2_SlerpF64(CM_Vector2F64 a, CM_Vector2F64 b, CM_Float64 t);


/* Vector3 Interpolation */

CM_Vector3F32 CM_Vector3_LerpF32(CM_Vector3F32 a, CM_Vector3F32 b, CM_Float32 t);
CM_Vector3F64 CM_Vector3_LerpF64(CM_Vector3F64 a, CM_Vector3F64 b, CM_Float64 t);

CM_Vector3F32 CM_Vector3_NlerpF32(CM_Vector3F32 a, CM_Vector3F32 b, CM_Float32 t);
CM_Vector3F64 CM_Vector3_NlerpF64(CM_Vector3F64 a, CM_Vector3F64 b, CM_Float64 t);

CM_Vector3F32 CM_Vector3_SlerpF32(CM_Vector3F32 a, CM_Vector3F32 b, CM_Float32 t);
CM_Vector3F64 CM_Vector3_SlerpF64(CM_Vector3F64 a, CM_Vector3F64 b, CM_Float64 t);


/* Vector4 Interpolation */

CM_Vector4F32 CM_Vector4_LerpF32(CM_Vector4F32 a, CM_Vector4F32 b, CM_Float32 t);
CM_Vector4F64 CM_Vector4_LerpF64(CM_Vector4F64 a, CM_Vector4F64 b, CM_Float64 t);

CM_Vector4F32 CM_Vector4_NlerpF32(CM_Vector4F32 a, CM_Vector4F32 b, CM_Float32 t);
CM_Vector4F64 CM_Vector4_NlerpF64(CM_Vector4F64 a, CM_Vector4F64 b, CM_Float64 t);

CM_Vector4F32 CM_Vector4_SlerpF32(CM_Vector4F32 a, CM_Vector4F32 b, CM_Float32 t);
CM_Vector4F64 CM_Vector4_SlerpF64(CM_Vector4F64 a, CM_Vector4F64 b, CM_Float64 t);

/* Vector2 Reflection and Projection */

CM_Vector2F32 CM_Vector2_ReflectF32(CM_Vector2F32 value, CM_Vector2F32 normal);
CM_Vector2F64 CM_Vector2_ReflectF64(CM_Vector2F64 value, CM_Vector2F64 normal);

CM_Vector2F32 CM_Vector2_ProjectF32(CM_Vector2F32 value, CM_Vector2F32 onto);
CM_Vector2F64 CM_Vector2_ProjectF64(CM_Vector2F64 value, CM_Vector2F64 onto);


/* Vector3 Reflection and Projection */

CM_Vector3F32 CM_Vector3_ReflectF32(CM_Vector3F32 value, CM_Vector3F32 normal);
CM_Vector3F64 CM_Vector3_ReflectF64(CM_Vector3F64 value, CM_Vector3F64 normal);

CM_Vector3F32 CM_Vector3_ProjectF32(CM_Vector3F32 value, CM_Vector3F32 onto);
CM_Vector3F64 CM_Vector3_ProjectF64(CM_Vector3F64 value, CM_Vector3F64 onto);


/* Vector4 Reflection and Projection */

CM_Vector4F32 CM_Vector4_ReflectF32(CM_Vector4F32 value, CM_Vector4F32 normal);
CM_Vector4F64 CM_Vector4_ReflectF64(CM_Vector4F64 value, CM_Vector4F64 normal);

CM_Vector4F32 CM_Vector4_ProjectF32(CM_Vector4F32 value, CM_Vector4F32 onto);
CM_Vector4F64 CM_Vector4_ProjectF64(CM_Vector4F64 value, CM_Vector4F64 onto);

/* Angle Between */

CM_Float32 CM_Vector2_AngleBetweenF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Float64 CM_Vector2_AngleBetweenF64(CM_Vector2F64 a, CM_Vector2F64 b);

CM_Float32 CM_Vector3_AngleBetweenF32(CM_Vector3F32 a, CM_Vector3F32 b);
CM_Float64 CM_Vector3_AngleBetweenF64(CM_Vector3F64 a, CM_Vector3F64 b);

CM_Float32 CM_Vector4_AngleBetweenF32(CM_Vector4F32 a, CM_Vector4F32 b);
CM_Float64 CM_Vector4_AngleBetweenF64(CM_Vector4F64 a, CM_Vector4F64 b);


/* Signed Angle - Vector2 only */

CM_Float32 CM_Vector2_SignedAngleF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Float64 CM_Vector2_SignedAngleF64(CM_Vector2F64 a, CM_Vector2F64 b);


/* Perpendicular - Vector2 only */

CM_Vector2F32 CM_Vector2_PerpendicularF32(CM_Vector2F32 value);
CM_Vector2F64 CM_Vector2_PerpendicularF64(CM_Vector2F64 value);

/* Vector2 Utility Operations */

CM_Vector2F32 CM_Vector2_MinF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Vector2F64 CM_Vector2_MinF64(CM_Vector2F64 a, CM_Vector2F64 b);

CM_Vector2F32 CM_Vector2_MaxF32(CM_Vector2F32 a, CM_Vector2F32 b);
CM_Vector2F64 CM_Vector2_MaxF64(CM_Vector2F64 a, CM_Vector2F64 b);

CM_Vector2F32 CM_Vector2_ClampF32(CM_Vector2F32 value, CM_Vector2F32 min, CM_Vector2F32 max);
CM_Vector2F64 CM_Vector2_ClampF64(CM_Vector2F64 value, CM_Vector2F64 min, CM_Vector2F64 max);

CM_Vector2F32 CM_Vector2_AbsF32(CM_Vector2F32 value);
CM_Vector2F64 CM_Vector2_AbsF64(CM_Vector2F64 value);

CM_Vector2F32 CM_Vector2_SignF32(CM_Vector2F32 value);
CM_Vector2F64 CM_Vector2_SignF64(CM_Vector2F64 value);


/* Vector3 Utility Operations */

CM_Vector3F32 CM_Vector3_MinF32(CM_Vector3F32 a, CM_Vector3F32 b);
CM_Vector3F64 CM_Vector3_MinF64(CM_Vector3F64 a, CM_Vector3F64 b);

CM_Vector3F32 CM_Vector3_MaxF32(CM_Vector3F32 a, CM_Vector3F32 b);
CM_Vector3F64 CM_Vector3_MaxF64(CM_Vector3F64 a, CM_Vector3F64 b);

CM_Vector3F32 CM_Vector3_ClampF32(CM_Vector3F32 value, CM_Vector3F32 min, CM_Vector3F32 max);
CM_Vector3F64 CM_Vector3_ClampF64(CM_Vector3F64 value, CM_Vector3F64 min, CM_Vector3F64 max);

CM_Vector3F32 CM_Vector3_AbsF32(CM_Vector3F32 value);
CM_Vector3F64 CM_Vector3_AbsF64(CM_Vector3F64 value);

CM_Vector3F32 CM_Vector3_SignF32(CM_Vector3F32 value);
CM_Vector3F64 CM_Vector3_SignF64(CM_Vector3F64 value);


/* Vector4 Utility Operations */

CM_Vector4F32 CM_Vector4_MinF32(CM_Vector4F32 a, CM_Vector4F32 b);
CM_Vector4F64 CM_Vector4_MinF64(CM_Vector4F64 a, CM_Vector4F64 b);

CM_Vector4F32 CM_Vector4_MaxF32(CM_Vector4F32 a, CM_Vector4F32 b);
CM_Vector4F64 CM_Vector4_MaxF64(CM_Vector4F64 a, CM_Vector4F64 b);

CM_Vector4F32 CM_Vector4_ClampF32(CM_Vector4F32 value, CM_Vector4F32 min, CM_Vector4F32 max);
CM_Vector4F64 CM_Vector4_ClampF64(CM_Vector4F64 value, CM_Vector4F64 min, CM_Vector4F64 max);

CM_Vector4F32 CM_Vector4_AbsF32(CM_Vector4F32 value);
CM_Vector4F64 CM_Vector4_AbsF64(CM_Vector4F64 value);

CM_Vector4F32 CM_Vector4_SignF32(CM_Vector4F32 value);
CM_Vector4F64 CM_Vector4_SignF64(CM_Vector4F64 value);

/* Vector2 Movement Operations */

CM_Vector2F32 CM_Vector2_MoveTowardsF32(
    CM_Vector2F32 current, CM_Vector2F32 target, CM_Float32 maxDistance);
CM_Vector2F64 CM_Vector2_MoveTowardsF64(
    CM_Vector2F64 current, CM_Vector2F64 target, CM_Float64 maxDistance);

CM_Vector2F32 CM_Vector2_ClampMagnitudeF32(
    CM_Vector2F32 value, CM_Float32 maxMagnitude);
CM_Vector2F64 CM_Vector2_ClampMagnitudeF64(
    CM_Vector2F64 value, CM_Float64 maxMagnitude);

CM_Vector2F32 CM_Vector2_DirectionF32(
    CM_Vector2F32 from, CM_Vector2F32 to);
CM_Vector2F64 CM_Vector2_DirectionF64(
    CM_Vector2F64 from, CM_Vector2F64 to);


/* Vector3 Movement Operations */

CM_Vector3F32 CM_Vector3_MoveTowardsF32(
    CM_Vector3F32 current, CM_Vector3F32 target, CM_Float32 maxDistance);
CM_Vector3F64 CM_Vector3_MoveTowardsF64(
    CM_Vector3F64 current, CM_Vector3F64 target, CM_Float64 maxDistance);

CM_Vector3F32 CM_Vector3_ClampMagnitudeF32(
    CM_Vector3F32 value, CM_Float32 maxMagnitude);
CM_Vector3F64 CM_Vector3_ClampMagnitudeF64(
    CM_Vector3F64 value, CM_Float64 maxMagnitude);

CM_Vector3F32 CM_Vector3_DirectionF32(
    CM_Vector3F32 from, CM_Vector3F32 to);
CM_Vector3F64 CM_Vector3_DirectionF64(
    CM_Vector3F64 from, CM_Vector3F64 to);


/* Vector4 Movement Operations */

CM_Vector4F32 CM_Vector4_MoveTowardsF32(
    CM_Vector4F32 current, CM_Vector4F32 target, CM_Float32 maxDistance);
CM_Vector4F64 CM_Vector4_MoveTowardsF64(
    CM_Vector4F64 current, CM_Vector4F64 target, CM_Float64 maxDistance);

CM_Vector4F32 CM_Vector4_ClampMagnitudeF32(
    CM_Vector4F32 value, CM_Float32 maxMagnitude);
CM_Vector4F64 CM_Vector4_ClampMagnitudeF64(
    CM_Vector4F64 value, CM_Float64 maxMagnitude);

CM_Vector4F32 CM_Vector4_DirectionF32(
    CM_Vector4F32 from, CM_Vector4F32 to);
CM_Vector4F64 CM_Vector4_DirectionF64(
    CM_Vector4F64 from, CM_Vector4F64 to);

/* Vector2 Rotation */

CM_Vector2F32 CM_Vector2_RotateF32(
    CM_Vector2F32 value, CM_Float32 angleRadians);

CM_Vector2F64 CM_Vector2_RotateF64(
    CM_Vector2F64 value, CM_Float64 angleRadians);

#ifdef __cplusplus
}
#endif

#endif
