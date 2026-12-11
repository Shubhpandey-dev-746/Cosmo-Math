
#include "CosmoMath/Matrix/Matrix.h"

CM_Matrix3F32 CM_Matrix3_ZeroF32(void)
{
    CM_Matrix3F32 result = {{0.0f}};

    return result;
}

CM_Matrix3F64 CM_Matrix3_ZeroF64(void)
{
    CM_Matrix3F64 result = {{0.0}};

    return result;
}

CM_Matrix3F32 CM_Matrix3_IdentityF32(void)
{
    CM_Matrix3F32 result = {{0.0f}};

    result.elements[0] = 1.0f;
    result.elements[4] = 1.0f;
    result.elements[8] = 1.0f;

    return result;
}

CM_Matrix3F64 CM_Matrix3_IdentityF64(void)
{
    CM_Matrix3F64 result = {{0.0}};

    result.elements[0] = 1.0;
    result.elements[4] = 1.0;
    result.elements[8] = 1.0;

    return result;
}

CM_Matrix3F32 CM_Matrix3_AddF32(CM_Matrix3F32 a, CM_Matrix3F32 b)
{
    CM_Matrix3F32 result;

    for (size_t i = 0; i < 9; ++i)
    {
        result.elements[i] = a.elements[i] + b.elements[i];
    }

    return result;
}

CM_Matrix3F64 CM_Matrix3_AddF64(CM_Matrix3F64 a, CM_Matrix3F64 b)
{
    CM_Matrix3F64 result;

    for (size_t i = 0; i < 9; ++i)
    {
        result.elements[i] = a.elements[i] + b.elements[i];
    }

    return result;
}

CM_Matrix3F32 CM_Matrix3_SubtractF32(CM_Matrix3F32 a, CM_Matrix3F32 b)
{
    CM_Matrix3F32 result;

    for (size_t i = 0; i < 9; ++i)
    {
        result.elements[i] = a.elements[i] - b.elements[i];
    }

    return result;
}

CM_Matrix3F64 CM_Matrix3_SubtractF64(CM_Matrix3F64 a, CM_Matrix3F64 b)
{
    CM_Matrix3F64 result;

    for (size_t i = 0; i < 9; ++i)
    {
        result.elements[i] = a.elements[i] - b.elements[i];
    }

    return result;
}

CM_Matrix3F32 CM_Matrix3_MultiplyScalarF32(
    CM_Matrix3F32 matrix,
    CM_Float32 scalar)
{
    CM_Matrix3F32 result;

    for (size_t i = 0; i < 9; ++i)
    {
        result.elements[i] = matrix.elements[i] * scalar;
    }

    return result;
}

CM_Matrix3F64 CM_Matrix3_MultiplyScalarF64(
    CM_Matrix3F64 matrix,
    CM_Float64 scalar)
{
    CM_Matrix3F64 result;

    for (size_t i = 0; i < 9; ++i)
    {
        result.elements[i] = matrix.elements[i] * scalar;
    }

    return result;
}

CM_Matrix3F32 CM_Matrix3_MultiplyF32(
    CM_Matrix3F32 a,
    CM_Matrix3F32 b)
{
    CM_Matrix3F32 result;

    for (size_t column = 0; column < 3; ++column)
    {
        for (size_t row = 0; row < 3; ++row)
        {
            result.elements[column * 3 + row] =
                a.elements[0 * 3 + row] * b.elements[column * 3 + 0] +
                a.elements[1 * 3 + row] * b.elements[column * 3 + 1] +
                a.elements[2 * 3 + row] * b.elements[column * 3 + 2];
        }
    }

    return result;
}

CM_Matrix3F64 CM_Matrix3_MultiplyF64(
    CM_Matrix3F64 a,
    CM_Matrix3F64 b)
{
    CM_Matrix3F64 result;

    for (size_t column = 0; column < 3; ++column)
    {
        for (size_t row = 0; row < 3; ++row)
        {
            result.elements[column * 3 + row] =
                a.elements[0 * 3 + row] * b.elements[column * 3 + 0] +
                a.elements[1 * 3 + row] * b.elements[column * 3 + 1] +
                a.elements[2 * 3 + row] * b.elements[column * 3 + 2];
        }
    }

    return result;
}

CM_Matrix3F32 CM_Matrix3_TransposeF32(CM_Matrix3F32 matrix)
{
    CM_Matrix3F32 result;

    for (size_t column = 0; column < 3; ++column)
    {
        for (size_t row = 0; row < 3; ++row)
        {
            result.elements[column * 3 + row] =
                matrix.elements[row * 3 + column];
        }
    }

    return result;
}

CM_Matrix3F64 CM_Matrix3_TransposeF64(CM_Matrix3F64 matrix)
{
    CM_Matrix3F64 result;

    for (size_t column = 0; column < 3; ++column)
    {
        for (size_t row = 0; row < 3; ++row)
        {
            result.elements[column * 3 + row] =
                matrix.elements[row * 3 + column];
        }
    }

    return result;
}

CM_Float32 CM_Matrix3_DeterminantF32(CM_Matrix3F32 matrix)
{
    return
        matrix.elements[0] *
            (matrix.elements[4] * matrix.elements[8] -
             matrix.elements[7] * matrix.elements[5]) -

        matrix.elements[3] *
            (matrix.elements[1] * matrix.elements[8] -
             matrix.elements[7] * matrix.elements[2]) +

        matrix.elements[6] *
            (matrix.elements[1] * matrix.elements[5] -
             matrix.elements[4] * matrix.elements[2]);
}

CM_Float64 CM_Matrix3_DeterminantF64(CM_Matrix3F64 matrix)
{
    return
        matrix.elements[0] *
            (matrix.elements[4] * matrix.elements[8] -
             matrix.elements[7] * matrix.elements[5]) -

        matrix.elements[3] *
            (matrix.elements[1] * matrix.elements[8] -
             matrix.elements[7] * matrix.elements[2]) +

        matrix.elements[6] *
            (matrix.elements[1] * matrix.elements[5] -
             matrix.elements[4] * matrix.elements[2]);
}

CM_Matrix3F32 CM_Matrix3_InverseF32(CM_Matrix3F32 matrix)
{
    CM_Float32 determinant = CM_Matrix3_DeterminantF32(matrix);

    if (determinant == 0.0f)
    {
        return CM_Matrix3_ZeroF32();
    }

    CM_Matrix3F32 result;

    result.elements[0] =
        (matrix.elements[4] * matrix.elements[8] -
         matrix.elements[7] * matrix.elements[5]) / determinant;

    result.elements[1] =
        (matrix.elements[7] * matrix.elements[2] -
         matrix.elements[1] * matrix.elements[8]) / determinant;

    result.elements[2] =
        (matrix.elements[1] * matrix.elements[5] -
         matrix.elements[4] * matrix.elements[2]) / determinant;

    result.elements[3] =
        (matrix.elements[6] * matrix.elements[5] -
         matrix.elements[3] * matrix.elements[8]) / determinant;

    result.elements[4] =
        (matrix.elements[0] * matrix.elements[8] -
         matrix.elements[6] * matrix.elements[2]) / determinant;

    result.elements[5] =
        (matrix.elements[3] * matrix.elements[2] -
         matrix.elements[0] * matrix.elements[5]) / determinant;

    result.elements[6] =
        (matrix.elements[3] * matrix.elements[7] -
         matrix.elements[6] * matrix.elements[4]) / determinant;

    result.elements[7] =
        (matrix.elements[6] * matrix.elements[1] -
         matrix.elements[0] * matrix.elements[7]) / determinant;

    result.elements[8] =
        (matrix.elements[0] * matrix.elements[4] -
         matrix.elements[3] * matrix.elements[1]) / determinant;

    return result;
}

CM_Matrix3F64 CM_Matrix3_InverseF64(CM_Matrix3F64 matrix)
{
    CM_Float64 determinant = CM_Matrix3_DeterminantF64(matrix);

    if (determinant == 0.0)
    {
        return CM_Matrix3_ZeroF64();
    }

    CM_Matrix3F64 result;

    result.elements[0] =
        (matrix.elements[4] * matrix.elements[8] -
         matrix.elements[7] * matrix.elements[5]) / determinant;

    result.elements[1] =
        (matrix.elements[7] * matrix.elements[2] -
         matrix.elements[1] * matrix.elements[8]) / determinant;

    result.elements[2] =
        (matrix.elements[1] * matrix.elements[5] -
         matrix.elements[4] * matrix.elements[2]) / determinant;

    result.elements[3] =
        (matrix.elements[6] * matrix.elements[5] -
         matrix.elements[3] * matrix.elements[8]) / determinant;

    result.elements[4] =
        (matrix.elements[0] * matrix.elements[8] -
         matrix.elements[6] * matrix.elements[2]) / determinant;

    result.elements[5] =
        (matrix.elements[3] * matrix.elements[2] -
         matrix.elements[0] * matrix.elements[5]) / determinant;

    result.elements[6] =
        (matrix.elements[3] * matrix.elements[7] -
         matrix.elements[6] * matrix.elements[4]) / determinant;

    result.elements[7] =
        (matrix.elements[6] * matrix.elements[1] -
         matrix.elements[0] * matrix.elements[7]) / determinant;

    result.elements[8] =
        (matrix.elements[0] * matrix.elements[4] -
         matrix.elements[3] * matrix.elements[1]) / determinant;

    return result;
}

CM_Vector3F32 CM_Matrix3_MultiplyVectorF32(
    CM_Matrix3F32 matrix,
    CM_Vector3F32 vector)
{
    CM_Vector3F32 result;

    result.x =
        matrix.elements[0] * vector.x +
        matrix.elements[3] * vector.y +
        matrix.elements[6] * vector.z;

    result.y =
        matrix.elements[1] * vector.x +
        matrix.elements[4] * vector.y +
        matrix.elements[7] * vector.z;

    result.z =
        matrix.elements[2] * vector.x +
        matrix.elements[5] * vector.y +
        matrix.elements[8] * vector.z;

    return result;
}

CM_Vector3F64 CM_Matrix3_MultiplyVectorF64(
    CM_Matrix3F64 matrix,
    CM_Vector3F64 vector)
{
    CM_Vector3F64 result;

    result.x =
        matrix.elements[0] * vector.x +
        matrix.elements[3] * vector.y +
        matrix.elements[6] * vector.z;

    result.y =
        matrix.elements[1] * vector.x +
        matrix.elements[4] * vector.y +
        matrix.elements[7] * vector.z;

    result.z =
        matrix.elements[2] * vector.x +
        matrix.elements[5] * vector.y +
        matrix.elements[8] * vector.z;

    return result;
}

