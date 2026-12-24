
#include "CosmoMath/Transform/Transform.h"

#include "CosmoMath/Scalar/Scalar.h"

#include <float.h>
#include <math.h>
#include <stddef.h>

/* ============================================================
 * Internal double-precision types
 * ============================================================ */

typedef struct CM_TransformDVec3
{
    double x;
    double y;
    double z;
} CM_TransformDVec3;

typedef struct CM_TransformDQuat
{
    double x;
    double y;
    double z;
    double w;
} CM_TransformDQuat;

typedef struct CM_TransformDMat4
{
    double elements[16];
} CM_TransformDMat4;

/* ============================================================
 * Internal validation
 * ============================================================ */

static bool CM_TransformD_IsFinite(double value)
{
    return isfinite(value) != 0;
}

static bool CM_TransformD_IsFiniteVec3(CM_TransformDVec3 v)
{
    return
        CM_TransformD_IsFinite(v.x) &&
        CM_TransformD_IsFinite(v.y) &&
        CM_TransformD_IsFinite(v.z);
}

static bool CM_TransformD_IsFiniteQuat(CM_TransformDQuat q)
{
    return
        CM_TransformD_IsFinite(q.x) &&
        CM_TransformD_IsFinite(q.y) &&
        CM_TransformD_IsFinite(q.z) &&
        CM_TransformD_IsFinite(q.w);
}

static bool CM_TransformD_IsFiniteMatrix(CM_TransformDMat4 m)
{
    for (size_t i = 0; i < 16; ++i)
    {
        if (!CM_TransformD_IsFinite(m.elements[i]))
            return false;
    }

    return true;
}

/* ============================================================
 * Vector mathematics
 * ============================================================ */

static double CM_TransformD_Dot3(
    CM_TransformDVec3 a,
    CM_TransformDVec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static CM_TransformDVec3 CM_TransformD_Cross3(
    CM_TransformDVec3 a,
    CM_TransformDVec3 b)
{
    CM_TransformDVec3 result =
    {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };

    return result;
}

static double CM_TransformD_Length3(CM_TransformDVec3 v)
{
    return hypot(hypot(v.x, v.y), v.z);
}

static bool CM_TransformD_Normalize3(
    CM_TransformDVec3 v,
    CM_TransformDVec3* result)
{
    if (result == NULL || !CM_TransformD_IsFiniteVec3(v))
        return false;

    const double length = CM_TransformD_Length3(v);

    if (!CM_TransformD_IsFinite(length) || length == 0.0)
        return false;

    CM_TransformDVec3 output =
    {
        v.x / length,
        v.y / length,
        v.z / length
    };

    if (!CM_TransformD_IsFiniteVec3(output))
        return false;

    *result = output;
    return true;
}

/* ============================================================
 * Quaternion normalization
 * ============================================================ */

static bool CM_TransformD_NormalizeQuat(
    CM_TransformDQuat q,
    CM_TransformDQuat* result)
{
    if (result == NULL || !CM_TransformD_IsFiniteQuat(q))
        return false;

    const double length = hypot(
        hypot(q.x, q.y),
        hypot(q.z, q.w)
    );

    if (!CM_TransformD_IsFinite(length) || length == 0.0)
        return false;

    CM_TransformDQuat output =
    {
        q.x / length,
        q.y / length,
        q.z / length,
        q.w / length
    };

    if (!CM_TransformD_IsFiniteQuat(output))
        return false;

    *result = output;
    return true;
}

/* ============================================================
 * Quaternion vector rotation
 * ============================================================ */

static CM_TransformDVec3 CM_TransformD_RotateVector(
    CM_TransformDQuat q,
    CM_TransformDVec3 v)
{
    const CM_TransformDVec3 u = {q.x, q.y, q.z};

    const CM_TransformDVec3 uv =
        CM_TransformD_Cross3(u, v);

    const CM_TransformDVec3 uuv =
        CM_TransformD_Cross3(u, uv);

    CM_TransformDVec3 result =
    {
        v.x + 2.0 * (q.w * uv.x + uuv.x),
        v.y + 2.0 * (q.w * uv.y + uuv.y),
        v.z + 2.0 * (q.w * uv.z + uuv.z)
    };

    return result;
}

/* ============================================================
 * Matrix construction
 *
 * Column-major storage.
 * Column vectors.
 * Transform order: Translation * Rotation * Scale.
 * ============================================================ */

static bool CM_TransformD_ToMatrix(
    CM_TransformDVec3 position,
    CM_TransformDQuat rotation,
    CM_TransformDVec3 scale,
    CM_TransformDMat4* result)
{
    if (result == NULL ||
        !CM_TransformD_IsFiniteVec3(position) ||
        !CM_TransformD_IsFiniteVec3(scale))
    {
        return false;
    }

    if (!CM_TransformD_NormalizeQuat(rotation, &rotation))
        return false;

    const double x = rotation.x;
    const double y = rotation.y;
    const double z = rotation.z;
    const double w = rotation.w;

    const double xx = x * x;
    const double yy = y * y;
    const double zz = z * z;

    const double xy = x * y;
    const double xz = x * z;
    const double yz = y * z;

    const double wx = w * x;
    const double wy = w * y;
    const double wz = w * z;

    CM_TransformDMat4 output = {{0.0}};

    /* First column */

    output.elements[0] =
        (1.0 - 2.0 * (yy + zz)) * scale.x;

    output.elements[1] =
        (2.0 * (xy + wz)) * scale.x;

    output.elements[2] =
        (2.0 * (xz - wy)) * scale.x;

    /* Second column */

    output.elements[4] =
        (2.0 * (xy - wz)) * scale.y;

    output.elements[5] =
        (1.0 - 2.0 * (xx + zz)) * scale.y;

    output.elements[6] =
        (2.0 * (yz + wx)) * scale.y;

    /* Third column */

    output.elements[8] =
        (2.0 * (xz + wy)) * scale.z;

    output.elements[9] =
        (2.0 * (yz - wx)) * scale.z;

    output.elements[10] =
        (1.0 - 2.0 * (xx + yy)) * scale.z;

    /* Translation */

    output.elements[12] = position.x;
    output.elements[13] = position.y;
    output.elements[14] = position.z;
    output.elements[15] = 1.0;

    if (!CM_TransformD_IsFiniteMatrix(output))
        return false;

    *result = output;
    return true;
}


/* ============================================================
 * Rotation matrix to quaternion
 *
 * Matrix elements use column-major storage.
 * Input must be orthonormal and right-handed.
 * ============================================================ */

static bool CM_TransformD_MatrixToQuat(
    CM_TransformDMat4 matrix,
    CM_TransformDQuat* result)
{
    if (result == NULL || !CM_TransformD_IsFiniteMatrix(matrix))
        return false;

    const double m00 = matrix.elements[0];
    const double m01 = matrix.elements[4];
    const double m02 = matrix.elements[8];

    const double m10 = matrix.elements[1];
    const double m11 = matrix.elements[5];
    const double m12 = matrix.elements[9];

    const double m20 = matrix.elements[2];
    const double m21 = matrix.elements[6];
    const double m22 = matrix.elements[10];

    CM_TransformDQuat q = {0.0, 0.0, 0.0, 1.0};

    const double trace = m00 + m11 + m22;

    if (trace > 0.0)
    {
        const double s = 2.0 * sqrt(trace + 1.0);

        if (s == 0.0 || !CM_TransformD_IsFinite(s))
            return false;

        q.w = 0.25 * s;
        q.x = (m21 - m12) / s;
        q.y = (m02 - m20) / s;
        q.z = (m10 - m01) / s;
    }
    else if (m00 > m11 && m00 > m22)
    {
        const double s = 2.0 * sqrt(1.0 + m00 - m11 - m22);

        if (s == 0.0 || !CM_TransformD_IsFinite(s))
            return false;

        q.w = (m21 - m12) / s;
        q.x = 0.25 * s;
        q.y = (m01 + m10) / s;
        q.z = (m02 + m20) / s;
    }
    else if (m11 > m22)
    {
        const double s = 2.0 * sqrt(1.0 + m11 - m00 - m22);

        if (s == 0.0 || !CM_TransformD_IsFinite(s))
            return false;

        q.w = (m02 - m20) / s;
        q.x = (m01 + m10) / s;
        q.y = 0.25 * s;
        q.z = (m12 + m21) / s;
    }
    else
    {
        const double s = 2.0 * sqrt(1.0 + m22 - m00 - m11);

        if (s == 0.0 || !CM_TransformD_IsFinite(s))
            return false;

        q.w = (m10 - m01) / s;
        q.x = (m02 + m20) / s;
        q.y = (m12 + m21) / s;
        q.z = 0.25 * s;
    }

    if (!CM_TransformD_NormalizeQuat(q, &q))
        return false;

    *result = q;
    return true;
}


/* ============================================================
 * Internal matrix multiplication
 * ============================================================ */

static CM_TransformDMat4 CM_TransformD_MultiplyMatrix(
    CM_TransformDMat4 a,
    CM_TransformDMat4 b)
{
    CM_TransformDMat4 result = {{0.0}};

    for (size_t column = 0; column < 4; ++column)
    {
        for (size_t row = 0; row < 4; ++row)
        {
            double sum = 0.0;

            for (size_t k = 0; k < 4; ++k)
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


/* ============================================================
 * TRS matrix decomposition
 *
 * Rejects shear.
 * Supports zero-scale axes.
 * Preserves reflections using signed scale.
 * ============================================================ */

static bool CM_TransformD_Decompose(
    CM_TransformDMat4 matrix,
    double tolerance,
    CM_TransformDVec3* position,
    CM_TransformDQuat* rotation,
    CM_TransformDVec3* scale)
{
    if (position == NULL || rotation == NULL || scale == NULL ||
        !CM_TransformD_IsFiniteMatrix(matrix) ||
        !CM_TransformD_IsFinite(tolerance) ||
        tolerance <= 0.0)
    {
        return false;
    }

    /* Validate affine matrix structure. */

    if (fabs(matrix.elements[3]) > tolerance ||
        fabs(matrix.elements[7]) > tolerance ||
        fabs(matrix.elements[11]) > tolerance ||
        fabs(matrix.elements[15] - 1.0) > tolerance)
    {
        return false;
    }

    CM_TransformDVec3 columns[3] =
    {
        {matrix.elements[0], matrix.elements[1], matrix.elements[2]},
        {matrix.elements[4], matrix.elements[5], matrix.elements[6]},
        {matrix.elements[8], matrix.elements[9], matrix.elements[10]}
    };

    double lengths[3] =
    {
        CM_TransformD_Length3(columns[0]),
        CM_TransformD_Length3(columns[1]),
        CM_TransformD_Length3(columns[2])
    };

    for (size_t i = 0; i < 3; ++i)
    {
        if (!CM_TransformD_IsFinite(lengths[i]))
            return false;
    }

    CM_TransformDVec3 axes[3] = {{0.0}};

    bool present[3] =
    {
        lengths[0] > 0.0,
        lengths[1] > 0.0,
        lengths[2] > 0.0
    };

    for (size_t i = 0; i < 3; ++i)
    {
        if (present[i])
        {
            axes[i].x = columns[i].x / lengths[i];
            axes[i].y = columns[i].y / lengths[i];
            axes[i].z = columns[i].z / lengths[i];
        }
    }

    /* Reject shear between existing basis vectors. */

    for (size_t i = 0; i < 3; ++i)
    {
        for (size_t j = i + 1; j < 3; ++j)
        {
            if (present[i] && present[j])
            {
                if (fabs(CM_TransformD_Dot3(axes[i], axes[j]))
                    > tolerance)
                {
                    return false;
                }
            }
        }
    }

    /* Reconstruct missing axes deterministically. */

    const size_t count =
        (size_t)present[0] +
        (size_t)present[1] +
        (size_t)present[2];

    if (count == 2)
    {
        if (!present[0])
            axes[0] = CM_TransformD_Cross3(axes[1], axes[2]);

        else if (!present[1])
            axes[1] = CM_TransformD_Cross3(axes[2], axes[0]);

        else
            axes[2] = CM_TransformD_Cross3(axes[0], axes[1]);

        CM_TransformDVec3 normalized;

        const size_t missing =
            !present[0] ? 0 : (!present[1] ? 1 : 2);

        if (!CM_TransformD_Normalize3(axes[missing], &normalized))
            return false;

        axes[missing] = normalized;
    }
    else if (count == 1)
    {
        size_t existing = present[0] ? 0 : (present[1] ? 1 : 2);
        size_t missingA = (existing + 1) % 3;
        size_t missingB = (existing + 2) % 3;

        CM_TransformDVec3 reference =
            fabs(axes[existing].x) < 0.75
                ? (CM_TransformDVec3){1.0, 0.0, 0.0}
                : (CM_TransformDVec3){0.0, 1.0, 0.0};

        if (!CM_TransformD_Normalize3(
            CM_TransformD_Cross3(axes[existing], reference),
            &axes[missingB]))
        {
            return false;
        }

        axes[missingA] =
            CM_TransformD_Cross3(axes[missingB], axes[existing]);
    }
    else if (count == 0)
    {
        axes[0] = (CM_TransformDVec3){1.0, 0.0, 0.0};
        axes[1] = (CM_TransformDVec3){0.0, 1.0, 0.0};
        axes[2] = (CM_TransformDVec3){0.0, 0.0, 1.0};
    }

    /* Determine reflection orientation. */

    const CM_TransformDVec3 cross =
        CM_TransformD_Cross3(axes[0], axes[1]);

    const double orientation =
        CM_TransformD_Dot3(cross, axes[2]);

    CM_TransformDVec3 outputScale =
    {
        lengths[0],
        lengths[1],
        lengths[2]
    };

    if (orientation < 0.0)
    {
        size_t largest = 0;

        if (lengths[1] > lengths[largest])
            largest = 1;

        if (lengths[2] > lengths[largest])
            largest = 2;

        axes[largest].x = -axes[largest].x;
        axes[largest].y = -axes[largest].y;
        axes[largest].z = -axes[largest].z;

        if (largest == 0) outputScale.x = -outputScale.x;
        if (largest == 1) outputScale.y = -outputScale.y;
        if (largest == 2) outputScale.z = -outputScale.z;
    }

    /* Build rotation matrix. */

    CM_TransformDMat4 rotationMatrix = {{0.0}};

    rotationMatrix.elements[0] = axes[0].x;
    rotationMatrix.elements[1] = axes[0].y;
    rotationMatrix.elements[2] = axes[0].z;

    rotationMatrix.elements[4] = axes[1].x;
    rotationMatrix.elements[5] = axes[1].y;
    rotationMatrix.elements[6] = axes[1].z;

    rotationMatrix.elements[8] = axes[2].x;
    rotationMatrix.elements[9] = axes[2].y;
    rotationMatrix.elements[10] = axes[2].z;

    rotationMatrix.elements[15] = 1.0;

    CM_TransformDQuat outputRotation;

    if (!CM_TransformD_MatrixToQuat(
        rotationMatrix, &outputRotation))
    {
        return false;
    }

    CM_TransformDVec3 outputPosition =
    {
        matrix.elements[12],
        matrix.elements[13],
        matrix.elements[14]
    };

    if (!CM_TransformD_IsFiniteVec3(outputPosition) ||
        !CM_TransformD_IsFiniteVec3(outputScale))
    {
        return false;
    }

    *position = outputPosition;
    *rotation = outputRotation;
    *scale = outputScale;

    return true;
}


/* ============================================================
 * Matrix inversion
 *
 * Gauss-Jordan elimination with partial pivoting.
 * Rejects singular matrices and non-finite results.
 * ============================================================ */

static bool CM_TransformD_InverseMatrix(
    CM_TransformDMat4 matrix,
    CM_TransformDMat4* result)
{
    if (result == NULL || !CM_TransformD_IsFiniteMatrix(matrix))
        return false;

    double augmented[4][8] = {{0.0}};

    /* Convert column-major input into row-oriented workspace. */

    for (size_t row = 0; row < 4; ++row)
    {
        for (size_t column = 0; column < 4; ++column)
        {
            augmented[row][column] =
                matrix.elements[column * 4 + row];
        }

        augmented[row][row + 4] = 1.0;
    }

    for (size_t pivotColumn = 0; pivotColumn < 4; ++pivotColumn)
    {
        /* Find the row with the largest absolute pivot. */

        size_t pivotRow = pivotColumn;
        double largestPivot =
            fabs(augmented[pivotColumn][pivotColumn]);

        for (size_t row = pivotColumn + 1; row < 4; ++row)
        {
            const double candidate =
                fabs(augmented[row][pivotColumn]);

            if (candidate > largestPivot)
            {
                largestPivot = candidate;
                pivotRow = row;
            }
        }

        if (largestPivot == 0.0 ||
            !CM_TransformD_IsFinite(largestPivot))
        {
            return false;
        }

        /* Swap rows when necessary. */

        if (pivotRow != pivotColumn)
        {
            for (size_t column = 0; column < 8; ++column)
            {
                const double temporary =
                    augmented[pivotColumn][column];

                augmented[pivotColumn][column] =
                    augmented[pivotRow][column];

                augmented[pivotRow][column] = temporary;
            }
        }

        /* Normalize the pivot row. */

        const double pivot =
            augmented[pivotColumn][pivotColumn];

        for (size_t column = 0; column < 8; ++column)
        {
            augmented[pivotColumn][column] /= pivot;

            if (!CM_TransformD_IsFinite(
                augmented[pivotColumn][column]))
            {
                return false;
            }
        }

        /* Eliminate the pivot column from other rows. */

        for (size_t row = 0; row < 4; ++row)
        {
            if (row == pivotColumn)
                continue;

            const double factor =
                augmented[row][pivotColumn];

            for (size_t column = 0; column < 8; ++column)
            {
                augmented[row][column] -=
                    factor * augmented[pivotColumn][column];

                if (!CM_TransformD_IsFinite(
                    augmented[row][column]))
                {
                    return false;
                }
            }
        }
    }

    /* Convert the inverse back to column-major storage. */

    CM_TransformDMat4 output = {{0.0}};

    for (size_t row = 0; row < 4; ++row)
    {
        for (size_t column = 0; column < 4; ++column)
        {
            output.elements[column * 4 + row] =
                augmented[row][column + 4];
        }
    }

    if (!CM_TransformD_IsFiniteMatrix(output))
        return false;

    *result = output;
    return true;
}


/* ============================================================
 * Public transform conversion
 * ============================================================ */

static CM_TransformDVec3 CM_TransformD_FromVector3F32(
    CM_Vector3F32 value)
{
    return (CM_TransformDVec3)
    {
        (double)value.x,
        (double)value.y,
        (double)value.z
    };
}

static CM_TransformDVec3 CM_TransformD_FromVector3F64(
    CM_Vector3F64 value)
{
    return (CM_TransformDVec3)
    {
        value.x,
        value.y,
        value.z
    };
}

static CM_TransformDQuat CM_TransformD_FromQuaternionF32(
    CM_QuaternionF32 value)
{
    return (CM_TransformDQuat)
    {
        (double)value.x,
        (double)value.y,
        (double)value.z,
        (double)value.w
    };
}

static CM_TransformDQuat CM_TransformD_FromQuaternionF64(
    CM_QuaternionF64 value)
{
    return (CM_TransformDQuat)
    {
        value.x,
        value.y,
        value.z,
        value.w
    };
}

static bool CM_TransformD_ToVector3F32(
    CM_TransformDVec3 value,
    CM_Vector3F32* result)
{
    if (result == NULL || !CM_TransformD_IsFiniteVec3(value))
        return false;

    if (fabs(value.x) > (double)FLT_MAX ||
        fabs(value.y) > (double)FLT_MAX ||
        fabs(value.z) > (double)FLT_MAX)
    {
        return false;
    }

    const CM_Vector3F32 output =
    {
        (CM_Float32)value.x,
        (CM_Float32)value.y,
        (CM_Float32)value.z
    };

    *result = output;
    return true;
}

static bool CM_TransformD_ToVector3F64(
    CM_TransformDVec3 value,
    CM_Vector3F64* result)
{
    if (result == NULL || !CM_TransformD_IsFiniteVec3(value))
        return false;

    const CM_Vector3F64 output =
    {
        value.x,
        value.y,
        value.z
    };

    *result = output;
    return true;
}

static bool CM_TransformD_ToQuaternionF32(
    CM_TransformDQuat value,
    CM_QuaternionF32* result)
{
    if (result == NULL || !CM_TransformD_IsFiniteQuat(value))
        return false;

    if (fabs(value.x) > (double)FLT_MAX ||
        fabs(value.y) > (double)FLT_MAX ||
        fabs(value.z) > (double)FLT_MAX ||
        fabs(value.w) > (double)FLT_MAX)
    {
        return false;
    }

    const CM_QuaternionF32 output =
    {
        (CM_Float32)value.x,
        (CM_Float32)value.y,
        (CM_Float32)value.z,
        (CM_Float32)value.w
    };

    *result = output;
    return true;
}

static bool CM_TransformD_ToQuaternionF64(
    CM_TransformDQuat value,
    CM_QuaternionF64* result)
{
    if (result == NULL || !CM_TransformD_IsFiniteQuat(value))
        return false;

    *result = (CM_QuaternionF64)
    {
        value.x,
        value.y,
        value.z,
        value.w
    };

    return true;
}

/* ============================================================
 * Public transform validation
 * ============================================================ */

bool CM_Transform3_IsValidF32(CM_Transform3F32 transform)
{
    CM_TransformDQuat normalized;

    return
        CM_TransformD_IsFiniteVec3(
            CM_TransformD_FromVector3F32(transform.position)) &&
        CM_TransformD_IsFiniteVec3(
            CM_TransformD_FromVector3F32(transform.scale)) &&
        CM_TransformD_NormalizeQuat(
            CM_TransformD_FromQuaternionF32(transform.rotation),
            &normalized);
}

bool CM_Transform3_IsValidF64(CM_Transform3F64 transform)
{
    CM_TransformDQuat normalized;

    return
        CM_TransformD_IsFiniteVec3(
            CM_TransformD_FromVector3F64(transform.position)) &&
        CM_TransformD_IsFiniteVec3(
            CM_TransformD_FromVector3F64(transform.scale)) &&
        CM_TransformD_NormalizeQuat(
            CM_TransformD_FromQuaternionF64(transform.rotation),
            &normalized);
}


/* ============================================================
 * Identity
 * ============================================================ */

CM_Transform3F32 CM_Transform3_IdentityF32(void)
{
    CM_Transform3F32 result =
    {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f},
        {1.0f, 1.0f, 1.0f}
    };

    return result;
}

CM_Transform3F64 CM_Transform3_IdentityF64(void)
{
    CM_Transform3F64 result =
    {
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0, 1.0},
        {1.0, 1.0, 1.0}
    };

    return result;
}

/* ============================================================
 * ToMatrix
 * ============================================================ */

bool CM_Transform3_ToMatrixF32(
    CM_Transform3F32 transform,
    CM_Matrix4F32* result)
{
    if (result == NULL || !CM_Transform3_IsValidF32(transform))
        return false;

    CM_TransformDMat4 matrix;

    if (!CM_TransformD_ToMatrix(
        CM_TransformD_FromVector3F32(transform.position),
        CM_TransformD_FromQuaternionF32(transform.rotation),
        CM_TransformD_FromVector3F32(transform.scale),
        &matrix))
    {
        return false;
    }

    CM_Matrix4F32 output;

    for (size_t i = 0; i < 16; ++i)
    {
        if (!CM_TransformD_IsFinite(matrix.elements[i]) ||
            fabs(matrix.elements[i]) > (double)FLT_MAX)
        {
            return false;
        }

        output.elements[i] = (CM_Float32)matrix.elements[i];
    }

    *result = output;
    return true;
}

bool CM_Transform3_ToMatrixF64(
    CM_Transform3F64 transform,
    CM_Matrix4F64* result)
{
    if (result == NULL || !CM_Transform3_IsValidF64(transform))
        return false;

    CM_TransformDMat4 matrix;

    if (!CM_TransformD_ToMatrix(
        CM_TransformD_FromVector3F64(transform.position),
        CM_TransformD_FromQuaternionF64(transform.rotation),
        CM_TransformD_FromVector3F64(transform.scale),
        &matrix))
    {
        return false;
    }

    CM_Matrix4F64 output;

    for (size_t i = 0; i < 16; ++i)
        output.elements[i] = matrix.elements[i];

    *result = output;
    return true;
}

/* ============================================================
 * TransformPoint
 * ============================================================ */

bool CM_Transform3_TransformPointF32(
    CM_Transform3F32 transform,
    CM_Vector3F32 point,
    CM_Vector3F32* result)
{
    if (result == NULL || !CM_Transform3_IsValidF32(transform))
        return false;

    const CM_TransformDVec3 input =
        CM_TransformD_FromVector3F32(point);

    if (!CM_TransformD_IsFiniteVec3(input))
        return false;

    CM_TransformDMat4 matrix;

    if (!CM_TransformD_ToMatrix(
        CM_TransformD_FromVector3F32(transform.position),
        CM_TransformD_FromQuaternionF32(transform.rotation),
        CM_TransformD_FromVector3F32(transform.scale),
        &matrix))
    {
        return false;
    }

    CM_TransformDVec3 output =
    {
        matrix.elements[0] * input.x +
        matrix.elements[4] * input.y +
        matrix.elements[8] * input.z +
        matrix.elements[12],

        matrix.elements[1] * input.x +
        matrix.elements[5] * input.y +
        matrix.elements[9] * input.z +
        matrix.elements[13],

        matrix.elements[2] * input.x +
        matrix.elements[6] * input.y +
        matrix.elements[10] * input.z +
        matrix.elements[14]
    };

    CM_Vector3F32 converted;

    if (!CM_TransformD_ToVector3F32(output, &converted))
        return false;

    *result = converted;
    return true;
}

bool CM_Transform3_TransformPointF64(
    CM_Transform3F64 transform,
    CM_Vector3F64 point,
    CM_Vector3F64* result)
{
    if (result == NULL || !CM_Transform3_IsValidF64(transform))
        return false;

    const CM_TransformDVec3 input =
        CM_TransformD_FromVector3F64(point);

    if (!CM_TransformD_IsFiniteVec3(input))
        return false;

    CM_TransformDMat4 matrix;

    if (!CM_TransformD_ToMatrix(
        CM_TransformD_FromVector3F64(transform.position),
        CM_TransformD_FromQuaternionF64(transform.rotation),
        CM_TransformD_FromVector3F64(transform.scale),
        &matrix))
    {
        return false;
    }

    CM_TransformDVec3 output =
    {
        matrix.elements[0] * input.x +
        matrix.elements[4] * input.y +
        matrix.elements[8] * input.z +
        matrix.elements[12],

        matrix.elements[1] * input.x +
        matrix.elements[5] * input.y +
        matrix.elements[9] * input.z +
        matrix.elements[13],

        matrix.elements[2] * input.x +
        matrix.elements[6] * input.y +
        matrix.elements[10] * input.z +
        matrix.elements[14]
    };

    return CM_TransformD_ToVector3F64(output, result);
}

/* ============================================================
 * TransformDirection
 *
 * Applies scale and rotation, but not translation.
 * ============================================================ */

bool CM_Transform3_TransformDirectionF32(
    CM_Transform3F32 transform,
    CM_Vector3F32 direction,
    CM_Vector3F32* result)
{
    if (result == NULL || !CM_Transform3_IsValidF32(transform))
        return false;

    CM_TransformDVec3 input =
        CM_TransformD_FromVector3F32(direction);

    if (!CM_TransformD_IsFiniteVec3(input))
        return false;

    const CM_TransformDVec3 scale =
        CM_TransformD_FromVector3F32(transform.scale);

    input.x *= scale.x;
    input.y *= scale.y;
    input.z *= scale.z;

    CM_TransformDQuat rotation;

    if (!CM_TransformD_NormalizeQuat(
        CM_TransformD_FromQuaternionF32(transform.rotation),
        &rotation))
    {
        return false;
    }

    const CM_TransformDVec3 output =
        CM_TransformD_RotateVector(rotation, input);

    CM_Vector3F32 converted;

    if (!CM_TransformD_ToVector3F32(output, &converted))
        return false;

    *result = converted;
    return true;
}

bool CM_Transform3_TransformDirectionF64(
    CM_Transform3F64 transform,
    CM_Vector3F64 direction,
    CM_Vector3F64* result)
{
    if (result == NULL || !CM_Transform3_IsValidF64(transform))
        return false;

    CM_TransformDVec3 input =
        CM_TransformD_FromVector3F64(direction);

    if (!CM_TransformD_IsFiniteVec3(input))
        return false;

    const CM_TransformDVec3 scale =
        CM_TransformD_FromVector3F64(transform.scale);

    input.x *= scale.x;
    input.y *= scale.y;
    input.z *= scale.z;

    CM_TransformDQuat rotation;

    if (!CM_TransformD_NormalizeQuat(
        CM_TransformD_FromQuaternionF64(transform.rotation),
        &rotation))
    {
        return false;
    }

    const CM_TransformDVec3 output =
        CM_TransformD_RotateVector(rotation, input);

    return CM_TransformD_ToVector3F64(output, result);
}


/* ============================================================
 * Combine
 *
 * World transform = Parent * Local.
 * ============================================================ */

bool CM_Transform3_CombineF32(
    CM_Transform3F32 parent,
    CM_Transform3F32 local,
    CM_Transform3F32* result)
{
    if (result == NULL ||
        !CM_Transform3_IsValidF32(parent) ||
        !CM_Transform3_IsValidF32(local))
    {
        return false;
    }

    CM_TransformDMat4 parentMatrix;
    CM_TransformDMat4 localMatrix;

    if (!CM_TransformD_ToMatrix(
            CM_TransformD_FromVector3F32(parent.position),
            CM_TransformD_FromQuaternionF32(parent.rotation),
            CM_TransformD_FromVector3F32(parent.scale),
            &parentMatrix) ||
        !CM_TransformD_ToMatrix(
            CM_TransformD_FromVector3F32(local.position),
            CM_TransformD_FromQuaternionF32(local.rotation),
            CM_TransformD_FromVector3F32(local.scale),
            &localMatrix))
    {
        return false;
    }

    const CM_TransformDMat4 combined =
        CM_TransformD_MultiplyMatrix(parentMatrix, localMatrix);

    CM_TransformDVec3 position;
    CM_TransformDQuat rotation;
    CM_TransformDVec3 scale;

    if (!CM_TransformD_Decompose(
        combined,
        128.0 * (double)FLT_EPSILON,
        &position,
        &rotation,
        &scale))
    {
        return false;
    }

    CM_Transform3F32 output;

    if (!CM_TransformD_ToVector3F32(position, &output.position) ||
        !CM_TransformD_ToQuaternionF32(rotation, &output.rotation) ||
        !CM_TransformD_ToVector3F32(scale, &output.scale))
    {
        return false;
    }

    *result = output;
    return true;
}

bool CM_Transform3_CombineF64(
    CM_Transform3F64 parent,
    CM_Transform3F64 local,
    CM_Transform3F64* result)
{
    if (result == NULL ||
        !CM_Transform3_IsValidF64(parent) ||
        !CM_Transform3_IsValidF64(local))
    {
        return false;
    }

    CM_TransformDMat4 parentMatrix;
    CM_TransformDMat4 localMatrix;

    if (!CM_TransformD_ToMatrix(
            CM_TransformD_FromVector3F64(parent.position),
            CM_TransformD_FromQuaternionF64(parent.rotation),
            CM_TransformD_FromVector3F64(parent.scale),
            &parentMatrix) ||
        !CM_TransformD_ToMatrix(
            CM_TransformD_FromVector3F64(local.position),
            CM_TransformD_FromQuaternionF64(local.rotation),
            CM_TransformD_FromVector3F64(local.scale),
            &localMatrix))
    {
        return false;
    }

    const CM_TransformDMat4 combined =
        CM_TransformD_MultiplyMatrix(parentMatrix, localMatrix);

    CM_TransformDVec3 position;
    CM_TransformDQuat rotation;
    CM_TransformDVec3 scale;

    if (!CM_TransformD_Decompose(
        combined,
        128.0 * DBL_EPSILON,
        &position,
        &rotation,
        &scale))
    {
        return false;
    }

    CM_Transform3F64 output;

    if (!CM_TransformD_ToVector3F64(position, &output.position) ||
        !CM_TransformD_ToQuaternionF64(rotation, &output.rotation) ||
        !CM_TransformD_ToVector3F64(scale, &output.scale))
    {
        return false;
    }

    *result = output;
    return true;
}

/* ============================================================
 * Inverse
 * ============================================================ */

bool CM_Transform3_InverseF32(
    CM_Transform3F32 transform,
    CM_Transform3F32* result)
{
    if (result == NULL || !CM_Transform3_IsValidF32(transform))
        return false;

    CM_TransformDMat4 matrix;
    CM_TransformDMat4 inverseMatrix;

    if (!CM_TransformD_ToMatrix(
            CM_TransformD_FromVector3F32(transform.position),
            CM_TransformD_FromQuaternionF32(transform.rotation),
            CM_TransformD_FromVector3F32(transform.scale),
            &matrix) ||
        !CM_TransformD_InverseMatrix(matrix, &inverseMatrix))
    {
        return false;
    }

    CM_TransformDVec3 position;
    CM_TransformDQuat rotation;
    CM_TransformDVec3 scale;

    if (!CM_TransformD_Decompose(
        inverseMatrix,
        128.0 * (double)FLT_EPSILON,
        &position,
        &rotation,
        &scale))
    {
        return false;
    }

    CM_Transform3F32 output;

    if (!CM_TransformD_ToVector3F32(position, &output.position) ||
        !CM_TransformD_ToQuaternionF32(rotation, &output.rotation) ||
        !CM_TransformD_ToVector3F32(scale, &output.scale))
    {
        return false;
    }

    *result = output;
    return true;
}

bool CM_Transform3_InverseF64(
    CM_Transform3F64 transform,
    CM_Transform3F64* result)
{
    if (result == NULL || !CM_Transform3_IsValidF64(transform))
        return false;

    CM_TransformDMat4 matrix;
    CM_TransformDMat4 inverseMatrix;

    if (!CM_TransformD_ToMatrix(
            CM_TransformD_FromVector3F64(transform.position),
            CM_TransformD_FromQuaternionF64(transform.rotation),
            CM_TransformD_FromVector3F64(transform.scale),
            &matrix) ||
        !CM_TransformD_InverseMatrix(matrix, &inverseMatrix))
    {
        return false;
    }

    CM_TransformDVec3 position;
    CM_TransformDQuat rotation;
    CM_TransformDVec3 scale;

    if (!CM_TransformD_Decompose(
        inverseMatrix,
        128.0 * DBL_EPSILON,
        &position,
        &rotation,
        &scale))
    {
        return false;
    }

    CM_Transform3F64 output;

    if (!CM_TransformD_ToVector3F64(position, &output.position) ||
        !CM_TransformD_ToQuaternionF64(rotation, &output.rotation) ||
        !CM_TransformD_ToVector3F64(scale, &output.scale))
    {
        return false;
    }

    *result = output;
    return true;
}