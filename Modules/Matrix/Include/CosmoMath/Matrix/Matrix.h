
#ifndef COSMOMATH_MATRIX_MATRIX_H
#define COSMOMATH_MATRIX_MATRIX_H

#include "CosmoMath/Core/Types.h"
#include "CosmoMath/Vector/Vector.h"

/* Matrix2 */

typedef struct CM_Matrix2F32
{
    CM_Float32 elements[4];
} CM_Matrix2F32;

typedef struct CM_Matrix2F64
{
    CM_Float64 elements[4];
} CM_Matrix2F64;

/* Matrix3 */

typedef struct CM_Matrix3F32
{
    CM_Float32 elements[9];
} CM_Matrix3F32;

typedef struct CM_Matrix3F64
{
    CM_Float64 elements[9];
} CM_Matrix3F64;

/* Matrix4 */

typedef struct CM_Matrix4F32
{
    CM_Float32 elements[16];
} CM_Matrix4F32;

typedef struct CM_Matrix4F64
{
    CM_Float64 elements[16];
} CM_Matrix4F64;

/* Matrix2 F32 */

CM_Matrix2F32 CM_Matrix2_ZeroF32(void);
CM_Matrix2F32 CM_Matrix2_IdentityF32(void);

CM_Matrix2F32 CM_Matrix2_AddF32(CM_Matrix2F32 a, CM_Matrix2F32 b);
CM_Matrix2F32 CM_Matrix2_SubtractF32(CM_Matrix2F32 a, CM_Matrix2F32 b);
CM_Matrix2F32 CM_Matrix2_MultiplyScalarF32(CM_Matrix2F32 matrix, CM_Float32 scalar);
CM_Matrix2F32 CM_Matrix2_MultiplyF32(CM_Matrix2F32 a, CM_Matrix2F32 b);

CM_Matrix2F32 CM_Matrix2_TransposeF32(CM_Matrix2F32 matrix);
CM_Float32 CM_Matrix2_DeterminantF32(CM_Matrix2F32 matrix);
CM_Matrix2F32 CM_Matrix2_InverseF32(CM_Matrix2F32 matrix);

CM_Vector2F32 CM_Matrix2_MultiplyVectorF32(
    CM_Matrix2F32 matrix,
    CM_Vector2F32 vector
);

/* Matrix2 F64 */

CM_Matrix2F64 CM_Matrix2_ZeroF64(void);
CM_Matrix2F64 CM_Matrix2_IdentityF64(void);

CM_Matrix2F64 CM_Matrix2_AddF64(CM_Matrix2F64 a, CM_Matrix2F64 b);
CM_Matrix2F64 CM_Matrix2_SubtractF64(CM_Matrix2F64 a, CM_Matrix2F64 b);
CM_Matrix2F64 CM_Matrix2_MultiplyScalarF64(CM_Matrix2F64 matrix, CM_Float64 scalar);
CM_Matrix2F64 CM_Matrix2_MultiplyF64(CM_Matrix2F64 a, CM_Matrix2F64 b);

CM_Matrix2F64 CM_Matrix2_TransposeF64(CM_Matrix2F64 matrix);
CM_Float64 CM_Matrix2_DeterminantF64(CM_Matrix2F64 matrix);
CM_Matrix2F64 CM_Matrix2_InverseF64(CM_Matrix2F64 matrix);

CM_Vector2F64 CM_Matrix2_MultiplyVectorF64(
    CM_Matrix2F64 matrix,
    CM_Vector2F64 vector
);

/* Matrix3 F32 */

CM_Matrix3F32 CM_Matrix3_ZeroF32(void);
CM_Matrix3F32 CM_Matrix3_IdentityF32(void);

CM_Matrix3F32 CM_Matrix3_AddF32(CM_Matrix3F32 a, CM_Matrix3F32 b);
CM_Matrix3F32 CM_Matrix3_SubtractF32(CM_Matrix3F32 a, CM_Matrix3F32 b);
CM_Matrix3F32 CM_Matrix3_MultiplyScalarF32(
    CM_Matrix3F32 matrix,
    CM_Float32 scalar
);

CM_Matrix3F32 CM_Matrix3_MultiplyF32(
    CM_Matrix3F32 a,
    CM_Matrix3F32 b
);

CM_Matrix3F32 CM_Matrix3_TransposeF32(CM_Matrix3F32 matrix);
CM_Float32 CM_Matrix3_DeterminantF32(CM_Matrix3F32 matrix);
CM_Matrix3F32 CM_Matrix3_InverseF32(CM_Matrix3F32 matrix);

CM_Vector3F32 CM_Matrix3_MultiplyVectorF32(
    CM_Matrix3F32 matrix,
    CM_Vector3F32 vector
);

/* Matrix3 F64 */

CM_Matrix3F64 CM_Matrix3_ZeroF64(void);
CM_Matrix3F64 CM_Matrix3_IdentityF64(void);

CM_Matrix3F64 CM_Matrix3_AddF64(CM_Matrix3F64 a, CM_Matrix3F64 b);
CM_Matrix3F64 CM_Matrix3_SubtractF64(CM_Matrix3F64 a, CM_Matrix3F64 b);
CM_Matrix3F64 CM_Matrix3_MultiplyScalarF64(
    CM_Matrix3F64 matrix,
    CM_Float64 scalar
);

CM_Matrix3F64 CM_Matrix3_MultiplyF64(
    CM_Matrix3F64 a,
    CM_Matrix3F64 b
);

CM_Matrix3F64 CM_Matrix3_TransposeF64(CM_Matrix3F64 matrix);
CM_Float64 CM_Matrix3_DeterminantF64(CM_Matrix3F64 matrix);
CM_Matrix3F64 CM_Matrix3_InverseF64(CM_Matrix3F64 matrix);

CM_Vector3F64 CM_Matrix3_MultiplyVectorF64(
    CM_Matrix3F64 matrix,
    CM_Vector3F64 vector
);

/* Matrix4 F32 */

CM_Matrix4F32 CM_Matrix4_ZeroF32(void);
CM_Matrix4F32 CM_Matrix4_IdentityF32(void);

CM_Matrix4F32 CM_Matrix4_AddF32(CM_Matrix4F32 a, CM_Matrix4F32 b);
CM_Matrix4F32 CM_Matrix4_SubtractF32(CM_Matrix4F32 a, CM_Matrix4F32 b);
CM_Matrix4F32 CM_Matrix4_MultiplyScalarF32(
    CM_Matrix4F32 matrix,
    CM_Float32 scalar
);

CM_Matrix4F32 CM_Matrix4_MultiplyF32(
    CM_Matrix4F32 a,
    CM_Matrix4F32 b
);

CM_Matrix4F32 CM_Matrix4_TransposeF32(CM_Matrix4F32 matrix);
CM_Float32 CM_Matrix4_DeterminantF32(CM_Matrix4F32 matrix);
CM_Matrix4F32 CM_Matrix4_InverseF32(CM_Matrix4F32 matrix);

CM_Vector4F32 CM_Matrix4_MultiplyVectorF32(
    CM_Matrix4F32 matrix,
    CM_Vector4F32 vector
);

/* Matrix4 F64 */

CM_Matrix4F64 CM_Matrix4_ZeroF64(void);
CM_Matrix4F64 CM_Matrix4_IdentityF64(void);

CM_Matrix4F64 CM_Matrix4_AddF64(CM_Matrix4F64 a, CM_Matrix4F64 b);
CM_Matrix4F64 CM_Matrix4_SubtractF64(CM_Matrix4F64 a, CM_Matrix4F64 b);
CM_Matrix4F64 CM_Matrix4_MultiplyScalarF64(
    CM_Matrix4F64 matrix,
    CM_Float64 scalar
);

CM_Matrix4F64 CM_Matrix4_MultiplyF64(
    CM_Matrix4F64 a,
    CM_Matrix4F64 b
);

CM_Matrix4F64 CM_Matrix4_TransposeF64(CM_Matrix4F64 matrix);
CM_Float64 CM_Matrix4_DeterminantF64(CM_Matrix4F64 matrix);
CM_Matrix4F64 CM_Matrix4_InverseF64(CM_Matrix4F64 matrix);

CM_Vector4F64 CM_Matrix4_MultiplyVectorF64(
    CM_Matrix4F64 matrix,
    CM_Vector4F64 vector
);

#endif
