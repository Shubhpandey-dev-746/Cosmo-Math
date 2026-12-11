
#include "CosmoMath/Matrix/Matrix.h"

/* Matrix2 F32 */

CM_Matrix2F32 CM_Matrix2_ZeroF32(void)
{
    return (CM_Matrix2F32){ .elements = {0.0f, 0.0f, 0.0f, 0.0f} };
}

CM_Matrix2F32 CM_Matrix2_IdentityF32(void)
{
    return (CM_Matrix2F32){ .elements = {1.0f, 0.0f, 0.0f, 1.0f} };
}

CM_Matrix2F32 CM_Matrix2_AddF32(CM_Matrix2F32 a, CM_Matrix2F32 b)
{
    CM_Matrix2F32 result;

    for (size_t i = 0; i < 4; ++i)
        result.elements[i] = a.elements[i] + b.elements[i];

    return result;
}

CM_Matrix2F32 CM_Matrix2_SubtractF32(CM_Matrix2F32 a, CM_Matrix2F32 b)
{
    CM_Matrix2F32 result;

    for (size_t i = 0; i < 4; ++i)
        result.elements[i] = a.elements[i] - b.elements[i];

    return result;
}

CM_Matrix2F32 CM_Matrix2_MultiplyScalarF32(
    CM_Matrix2F32 matrix,
    CM_Float32 scalar)
{
    CM_Matrix2F32 result;

    for (size_t i = 0; i < 4; ++i)
        result.elements[i] = matrix.elements[i] * scalar;

    return result;
}


/* Matrix2 F64 */

CM_Matrix2F64 CM_Matrix2_ZeroF64(void)
{
    return (CM_Matrix2F64){ .elements = {0.0, 0.0, 0.0, 0.0} };
}

CM_Matrix2F64 CM_Matrix2_IdentityF64(void)
{
    return (CM_Matrix2F64){ .elements = {1.0, 0.0, 0.0, 1.0} };
}

CM_Matrix2F64 CM_Matrix2_AddF64(CM_Matrix2F64 a, CM_Matrix2F64 b)
{
    CM_Matrix2F64 result;

    for (size_t i = 0; i < 4; ++i)
        result.elements[i] = a.elements[i] + b.elements[i];

    return result;
}

CM_Matrix2F64 CM_Matrix2_SubtractF64(CM_Matrix2F64 a, CM_Matrix2F64 b)
{
    CM_Matrix2F64 result;

    for (size_t i = 0; i < 4; ++i)
        result.elements[i] = a.elements[i] - b.elements[i];

    return result;
}

CM_Matrix2F64 CM_Matrix2_MultiplyScalarF64(
    CM_Matrix2F64 matrix,
    CM_Float64 scalar)
{
    CM_Matrix2F64 result;

    for (size_t i = 0; i < 4; ++i)
        result.elements[i] = matrix.elements[i] * scalar;

    return result;
}

CM_Matrix2F32 CM_Matrix2_MultiplyF32(
    CM_Matrix2F32 a,
    CM_Matrix2F32 b)
{
    CM_Matrix2F32 result;

    result.elements[0] = a.elements[0] * b.elements[0]
                       + a.elements[2] * b.elements[1];

    result.elements[1] = a.elements[1] * b.elements[0]
                       + a.elements[3] * b.elements[1];

    result.elements[2] = a.elements[0] * b.elements[2]
                       + a.elements[2] * b.elements[3];

    result.elements[3] = a.elements[1] * b.elements[2]
                       + a.elements[3] * b.elements[3];

    return result;
}

CM_Matrix2F32 CM_Matrix2_TransposeF32(CM_Matrix2F32 matrix)
{
    CM_Matrix2F32 result = matrix;

    result.elements[1] = matrix.elements[2];
    result.elements[2] = matrix.elements[1];

    return result;
}

CM_Matrix2F64 CM_Matrix2_MultiplyF64(
    CM_Matrix2F64 a,
    CM_Matrix2F64 b)
{
    CM_Matrix2F64 result;

    result.elements[0] = a.elements[0] * b.elements[0]
                       + a.elements[2] * b.elements[1];

    result.elements[1] = a.elements[1] * b.elements[0]
                       + a.elements[3] * b.elements[1];

    result.elements[2] = a.elements[0] * b.elements[2]
                       + a.elements[2] * b.elements[3];

    result.elements[3] = a.elements[1] * b.elements[2]
                       + a.elements[3] * b.elements[3];

    return result;
}

CM_Matrix2F64 CM_Matrix2_TransposeF64(CM_Matrix2F64 matrix)
{
    CM_Matrix2F64 result = matrix;

    result.elements[1] = matrix.elements[2];
    result.elements[2] = matrix.elements[1];

    return result;
}

CM_Float32 CM_Matrix2_DeterminantF32(CM_Matrix2F32 matrix)
{
    return matrix.elements[0] * matrix.elements[3]
         - matrix.elements[2] * matrix.elements[1];
}

CM_Matrix2F32 CM_Matrix2_InverseF32(CM_Matrix2F32 matrix)
{
    CM_Float32 determinant = CM_Matrix2_DeterminantF32(matrix);

    if (determinant == 0.0f)
        return CM_Matrix2_ZeroF32();

    CM_Float32 inverseDeterminant = 1.0f / determinant;

    return (CM_Matrix2F32){
        .elements = {
             matrix.elements[3] * inverseDeterminant,
            -matrix.elements[1] * inverseDeterminant,
            -matrix.elements[2] * inverseDeterminant,
             matrix.elements[0] * inverseDeterminant
        }
    };
}

CM_Float64 CM_Matrix2_DeterminantF64(CM_Matrix2F64 matrix)
{
    return matrix.elements[0] * matrix.elements[3]
         - matrix.elements[2] * matrix.elements[1];
}

CM_Matrix2F64 CM_Matrix2_InverseF64(CM_Matrix2F64 matrix)
{
    CM_Float64 determinant = CM_Matrix2_DeterminantF64(matrix);

    if (determinant == 0.0)
        return CM_Matrix2_ZeroF64();

    CM_Float64 inverseDeterminant = 1.0 / determinant;

    return (CM_Matrix2F64){
        .elements = {
             matrix.elements[3] * inverseDeterminant,
            -matrix.elements[1] * inverseDeterminant,
            -matrix.elements[2] * inverseDeterminant,
             matrix.elements[0] * inverseDeterminant
        }
    };
}

CM_Vector2F32 CM_Matrix2_MultiplyVectorF32(
    CM_Matrix2F32 matrix,
    CM_Vector2F32 vector)
{
    return (CM_Vector2F32){
        .x = matrix.elements[0] * vector.x
           + matrix.elements[2] * vector.y,

        .y = matrix.elements[1] * vector.x
           + matrix.elements[3] * vector.y
    };
}

CM_Vector2F64 CM_Matrix2_MultiplyVectorF64(
    CM_Matrix2F64 matrix,
    CM_Vector2F64 vector)
{
    return (CM_Vector2F64){
        .x = matrix.elements[0] * vector.x
           + matrix.elements[2] * vector.y,

        .y = matrix.elements[1] * vector.x
           + matrix.elements[3] * vector.y
    };
}
