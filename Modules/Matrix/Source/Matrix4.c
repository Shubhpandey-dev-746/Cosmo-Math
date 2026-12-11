
#include <math.h>

#include "CosmoMath/Matrix/Matrix.h"

CM_Matrix4F32 CM_Matrix4_ZeroF32(void)
{
    CM_Matrix4F32 result = {{0.0f}};

    return result;
}

CM_Matrix4F64 CM_Matrix4_ZeroF64(void)
{
    CM_Matrix4F64 result = {{0.0}};

    return result;
}

CM_Matrix4F32 CM_Matrix4_IdentityF32(void)
{
    CM_Matrix4F32 result = {{
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    }};

    return result;
}

CM_Matrix4F64 CM_Matrix4_IdentityF64(void)
{
    CM_Matrix4F64 result = {{
        1.0, 0.0, 0.0, 0.0,
        0.0, 1.0, 0.0, 0.0,
        0.0, 0.0, 1.0, 0.0,
        0.0, 0.0, 0.0, 1.0
    }};

    return result;
}

CM_Matrix4F32 CM_Matrix4_AddF32(
    CM_Matrix4F32 a,
    CM_Matrix4F32 b)
{
    CM_Matrix4F32 result;

    for (CM_UInt32 i = 0; i < 16; ++i)
    {
        result.elements[i] = a.elements[i] + b.elements[i];
    }

    return result;
}

CM_Matrix4F64 CM_Matrix4_AddF64(
    CM_Matrix4F64 a,
    CM_Matrix4F64 b)
{
    CM_Matrix4F64 result;

    for (CM_UInt32 i = 0; i < 16; ++i)
    {
        result.elements[i] = a.elements[i] + b.elements[i];
    }

    return result;
}

CM_Matrix4F32 CM_Matrix4_SubtractF32(
    CM_Matrix4F32 a,
    CM_Matrix4F32 b)
{
    CM_Matrix4F32 result;

    for (CM_UInt32 i = 0; i < 16; ++i)
    {
        result.elements[i] = a.elements[i] - b.elements[i];
    }

    return result;
}

CM_Matrix4F64 CM_Matrix4_SubtractF64(
    CM_Matrix4F64 a,
    CM_Matrix4F64 b)
{
    CM_Matrix4F64 result;

    for (CM_UInt32 i = 0; i < 16; ++i)
    {
        result.elements[i] = a.elements[i] - b.elements[i];
    }

    return result;
}

CM_Matrix4F32 CM_Matrix4_MultiplyScalarF32(
    CM_Matrix4F32 matrix,
    CM_Float32 scalar)
{
    CM_Matrix4F32 result;

    for (CM_UInt32 i = 0; i < 16; ++i)
    {
        result.elements[i] = matrix.elements[i] * scalar;
    }

    return result;
}

CM_Matrix4F64 CM_Matrix4_MultiplyScalarF64(
    CM_Matrix4F64 matrix,
    CM_Float64 scalar)
{
    CM_Matrix4F64 result;

    for (CM_UInt32 i = 0; i < 16; ++i)
    {
        result.elements[i] = matrix.elements[i] * scalar;
    }

    return result;
}

CM_Matrix4F32 CM_Matrix4_MultiplyF32(
    CM_Matrix4F32 a,
    CM_Matrix4F32 b)
{
    CM_Matrix4F32 result;

    for (CM_UInt32 column = 0; column < 4; ++column)
    {
        for (CM_UInt32 row = 0; row < 4; ++row)
        {
            CM_Float32 sum = 0.0f;

            for (CM_UInt32 k = 0; k < 4; ++k)
            {
                sum +=
                    a.elements[k * 4 + row] *
                    b.elements[column * 4 + k];
            }

            result.elements[column * 4 + row] = sum;
        }
    }

    return result;
}

CM_Matrix4F64 CM_Matrix4_MultiplyF64(
    CM_Matrix4F64 a,
    CM_Matrix4F64 b)
{
    CM_Matrix4F64 result;

    for (CM_UInt32 column = 0; column < 4; ++column)
    {
        for (CM_UInt32 row = 0; row < 4; ++row)
        {
            CM_Float64 sum = 0.0;

            for (CM_UInt32 k = 0; k < 4; ++k)
            {
                sum +=
                    a.elements[k * 4 + row] *
                    b.elements[column * 4 + k];
            }

            result.elements[column * 4 + row] = sum;
        }
    }

    return result;
}

CM_Matrix4F32 CM_Matrix4_TransposeF32(CM_Matrix4F32 matrix)
{
    CM_Matrix4F32 result;

    for (CM_UInt32 column = 0; column < 4; ++column)
    {
        for (CM_UInt32 row = 0; row < 4; ++row)
        {
            result.elements[column * 4 + row] =
                matrix.elements[row * 4 + column];
        }
    }

    return result;
}

CM_Matrix4F64 CM_Matrix4_TransposeF64(CM_Matrix4F64 matrix)
{
    CM_Matrix4F64 result;

    for (CM_UInt32 column = 0; column < 4; ++column)
    {
        for (CM_UInt32 row = 0; row < 4; ++row)
        {
            result.elements[column * 4 + row] =
                matrix.elements[row * 4 + column];
        }
    }

    return result;
}

CM_Vector4F32 CM_Matrix4_MultiplyVectorF32(
    CM_Matrix4F32 matrix,
    CM_Vector4F32 vector)
{
    CM_Vector4F32 result;

    result.x =
        matrix.elements[0] * vector.x +
        matrix.elements[4] * vector.y +
        matrix.elements[8] * vector.z +
        matrix.elements[12] * vector.w;

    result.y =
        matrix.elements[1] * vector.x +
        matrix.elements[5] * vector.y +
        matrix.elements[9] * vector.z +
        matrix.elements[13] * vector.w;

    result.z =
        matrix.elements[2] * vector.x +
        matrix.elements[6] * vector.y +
        matrix.elements[10] * vector.z +
        matrix.elements[14] * vector.w;

    result.w =
        matrix.elements[3] * vector.x +
        matrix.elements[7] * vector.y +
        matrix.elements[11] * vector.z +
        matrix.elements[15] * vector.w;

    return result;
}

CM_Vector4F64 CM_Matrix4_MultiplyVectorF64(
    CM_Matrix4F64 matrix,
    CM_Vector4F64 vector)
{
    CM_Vector4F64 result;

    result.x =
        matrix.elements[0] * vector.x +
        matrix.elements[4] * vector.y +
        matrix.elements[8] * vector.z +
        matrix.elements[12] * vector.w;

    result.y =
        matrix.elements[1] * vector.x +
        matrix.elements[5] * vector.y +
        matrix.elements[9] * vector.z +
        matrix.elements[13] * vector.w;

    result.z =
        matrix.elements[2] * vector.x +
        matrix.elements[6] * vector.y +
        matrix.elements[10] * vector.z +
        matrix.elements[14] * vector.w;

    result.w =
        matrix.elements[3] * vector.x +
        matrix.elements[7] * vector.y +
        matrix.elements[11] * vector.z +
        matrix.elements[15] * vector.w;

    return result;
}

static CM_Float32 CM_Matrix4_Determinant3F32(
    CM_Float32 a00, CM_Float32 a01, CM_Float32 a02,
    CM_Float32 a10, CM_Float32 a11, CM_Float32 a12,
    CM_Float32 a20, CM_Float32 a21, CM_Float32 a22)
{
    return
        a00 * (a11 * a22 - a12 * a21) -
        a01 * (a10 * a22 - a12 * a20) +
        a02 * (a10 * a21 - a11 * a20);
}

static CM_Float64 CM_Matrix4_Determinant3F64(
    CM_Float64 a00, CM_Float64 a01, CM_Float64 a02,
    CM_Float64 a10, CM_Float64 a11, CM_Float64 a12,
    CM_Float64 a20, CM_Float64 a21, CM_Float64 a22)
{
    return
        a00 * (a11 * a22 - a12 * a21) -
        a01 * (a10 * a22 - a12 * a20) +
        a02 * (a10 * a21 - a11 * a20);
}

CM_Float32 CM_Matrix4_DeterminantF32(CM_Matrix4F32 matrix)
{
    const CM_Float32 d0 = CM_Matrix4_Determinant3F32(
        matrix.elements[5], matrix.elements[9], matrix.elements[13],
        matrix.elements[6], matrix.elements[10], matrix.elements[14],
        matrix.elements[7], matrix.elements[11], matrix.elements[15]
    );

    const CM_Float32 d1 = CM_Matrix4_Determinant3F32(
        matrix.elements[1], matrix.elements[9], matrix.elements[13],
        matrix.elements[2], matrix.elements[10], matrix.elements[14],
        matrix.elements[3], matrix.elements[11], matrix.elements[15]
    );

    const CM_Float32 d2 = CM_Matrix4_Determinant3F32(
        matrix.elements[1], matrix.elements[5], matrix.elements[13],
        matrix.elements[2], matrix.elements[6], matrix.elements[14],
        matrix.elements[3], matrix.elements[7], matrix.elements[15]
    );

    const CM_Float32 d3 = CM_Matrix4_Determinant3F32(
        matrix.elements[1], matrix.elements[5], matrix.elements[9],
        matrix.elements[2], matrix.elements[6], matrix.elements[10],
        matrix.elements[3], matrix.elements[7], matrix.elements[11]
    );

    return
        matrix.elements[0] * d0 -
        matrix.elements[4] * d1 +
        matrix.elements[8] * d2 -
        matrix.elements[12] * d3;
}

CM_Float64 CM_Matrix4_DeterminantF64(CM_Matrix4F64 matrix)
{
    const CM_Float64 d0 = CM_Matrix4_Determinant3F64(
        matrix.elements[5], matrix.elements[9], matrix.elements[13],
        matrix.elements[6], matrix.elements[10], matrix.elements[14],
        matrix.elements[7], matrix.elements[11], matrix.elements[15]
    );

    const CM_Float64 d1 = CM_Matrix4_Determinant3F64(
        matrix.elements[1], matrix.elements[9], matrix.elements[13],
        matrix.elements[2], matrix.elements[10], matrix.elements[14],
        matrix.elements[3], matrix.elements[11], matrix.elements[15]
    );

    const CM_Float64 d2 = CM_Matrix4_Determinant3F64(
        matrix.elements[1], matrix.elements[5], matrix.elements[13],
        matrix.elements[2], matrix.elements[6], matrix.elements[14],
        matrix.elements[3], matrix.elements[7], matrix.elements[15]
    );

    const CM_Float64 d3 = CM_Matrix4_Determinant3F64(
        matrix.elements[1], matrix.elements[5], matrix.elements[9],
        matrix.elements[2], matrix.elements[6], matrix.elements[10],
        matrix.elements[3], matrix.elements[7], matrix.elements[11]
    );

    return
        matrix.elements[0] * d0 -
        matrix.elements[4] * d1 +
        matrix.elements[8] * d2 -
        matrix.elements[12] * d3;
}

CM_Matrix4F32 CM_Matrix4_InverseF32(CM_Matrix4F32 matrix)
{
    CM_Float32 augmented[4][8] = {0};

    for (CM_UInt32 row = 0; row < 4; ++row)
    {
        for (CM_UInt32 column = 0; column < 4; ++column)
        {
            augmented[row][column] =
                matrix.elements[column * 4 + row];
        }

        augmented[row][row + 4] = 1.0f;
    }

    for (CM_UInt32 pivot = 0; pivot < 4; ++pivot)
    {
        CM_UInt32 pivotRow = pivot;

        for (CM_UInt32 row = pivot + 1; row < 4; ++row)
        {
            if (fabsf(augmented[row][pivot]) >
                fabsf(augmented[pivotRow][pivot]))
            {
                pivotRow = row;
            }
        }

        if (augmented[pivotRow][pivot] == 0.0f)
        {
            return CM_Matrix4_ZeroF32();
        }

        if (pivotRow != pivot)
        {
            for (CM_UInt32 column = 0; column < 8; ++column)
            {
                const CM_Float32 temp =
                    augmented[pivot][column];

                augmented[pivot][column] =
                    augmented[pivotRow][column];

                augmented[pivotRow][column] = temp;
            }
        }

        const CM_Float32 pivotValue = augmented[pivot][pivot];

        for (CM_UInt32 column = 0; column < 8; ++column)
        {
            augmented[pivot][column] /= pivotValue;
        }

        for (CM_UInt32 row = 0; row < 4; ++row)
        {
            if (row == pivot)
            {
                continue;
            }

            const CM_Float32 factor = augmented[row][pivot];

            for (CM_UInt32 column = 0; column < 8; ++column)
            {
                augmented[row][column] -=
                    factor * augmented[pivot][column];
            }
        }
    }

    CM_Matrix4F32 result = CM_Matrix4_ZeroF32();

    for (CM_UInt32 row = 0; row < 4; ++row)
    {
        for (CM_UInt32 column = 0; column < 4; ++column)
        {
            result.elements[column * 4 + row] =
                augmented[row][column + 4];
        }
    }

    return result;
}

CM_Matrix4F64 CM_Matrix4_InverseF64(CM_Matrix4F64 matrix)
{
    CM_Float64 augmented[4][8] = {0};

    for (CM_UInt32 row = 0; row < 4; ++row)
    {
        for (CM_UInt32 column = 0; column < 4; ++column)
        {
            augmented[row][column] =
                matrix.elements[column * 4 + row];
        }

        augmented[row][row + 4] = 1.0;
    }

    for (CM_UInt32 pivot = 0; pivot < 4; ++pivot)
    {
        CM_UInt32 pivotRow = pivot;

        for (CM_UInt32 row = pivot + 1; row < 4; ++row)
        {
            if (fabs(augmented[row][pivot]) >
                fabs(augmented[pivotRow][pivot]))
            {
                pivotRow = row;
            }
        }

        if (augmented[pivotRow][pivot] == 0.0)
        {
            return CM_Matrix4_ZeroF64();
        }

        if (pivotRow != pivot)
        {
            for (CM_UInt32 column = 0; column < 8; ++column)
            {
                const CM_Float64 temp =
                    augmented[pivot][column];

                augmented[pivot][column] =
                    augmented[pivotRow][column];

                augmented[pivotRow][column] = temp;
            }
        }

        const CM_Float64 pivotValue = augmented[pivot][pivot];

        for (CM_UInt32 column = 0; column < 8; ++column)
        {
            augmented[pivot][column] /= pivotValue;
        }

        for (CM_UInt32 row = 0; row < 4; ++row)
        {
            if (row == pivot)
            {
                continue;
            }

            const CM_Float64 factor = augmented[row][pivot];

            for (CM_UInt32 column = 0; column < 8; ++column)
            {
                augmented[row][column] -=
                    factor * augmented[pivot][column];
            }
        }
    }

    CM_Matrix4F64 result = CM_Matrix4_ZeroF64();

    for (CM_UInt32 row = 0; row < 4; ++row)
    {
        for (CM_UInt32 column = 0; column < 4; ++column)
        {
            result.elements[column * 4 + row] =
                augmented[row][column + 4];
        }
    }

    return result;
}
