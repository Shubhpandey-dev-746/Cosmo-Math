
#include "CosmoMath/Transform/Transform.h"

#include "CosmoMath/Scalar/Scalar.h"

#include <float.h>
#include <math.h>

/* ============================================================
 * Internal Helpers
 * ============================================================ */

static bool CM_Transform2_IsFiniteF32(CM_Transform2F32 t)
{
    return
        CM_Scalar_IsFiniteF32(t.position.x) &&
        CM_Scalar_IsFiniteF32(t.position.y) &&
        CM_Scalar_IsFiniteF32(t.rotation) &&
        CM_Scalar_IsFiniteF32(t.scale.x) &&
        CM_Scalar_IsFiniteF32(t.scale.y);
}

static bool CM_Transform2_IsFiniteF64(CM_Transform2F64 t)
{
    return
        CM_Scalar_IsFiniteF64(t.position.x) &&
        CM_Scalar_IsFiniteF64(t.position.y) &&
        CM_Scalar_IsFiniteF64(t.rotation) &&
        CM_Scalar_IsFiniteF64(t.scale.x) &&
        CM_Scalar_IsFiniteF64(t.scale.y);
}

static bool CM_Transform2_IsMatrixFiniteF32(CM_Matrix3F32 m)
{
    for (size_t i = 0; i < 9; ++i)
        if (!CM_Scalar_IsFiniteF32(m.elements[i]))
            return false;

    return true;
}

static bool CM_Transform2_IsMatrixFiniteF64(CM_Matrix3F64 m)
{
    for (size_t i = 0; i < 9; ++i)
        if (!CM_Scalar_IsFiniteF64(m.elements[i]))
            return false;

    return true;
}

/* ============================================================
 * Identity
 * ============================================================ */

CM_Transform2F32 CM_Transform2_IdentityF32(void)
{
    return (CM_Transform2F32) {
        { 0.0f, 0.0f },
        0.0f,
        { 1.0f, 1.0f }
    };
}

CM_Transform2F64 CM_Transform2_IdentityF64(void)
{
    return (CM_Transform2F64) {
        { 0.0, 0.0 },
        0.0,
        { 1.0, 1.0 }
    };
}

/* ============================================================
 * Validation
 * ============================================================ */

bool CM_Transform2_IsValidF32(CM_Transform2F32 transform)
{
    return CM_Transform2_IsFiniteF32(transform);
}

bool CM_Transform2_IsValidF64(CM_Transform2F64 transform)
{
    return CM_Transform2_IsFiniteF64(transform);
}

/* ============================================================
 * Matrix Conversion
 * Column-major, column vectors, T * R * S.
 * ============================================================ */

bool CM_Transform2_ToMatrixF32(
    CM_Transform2F32 transform,
    CM_Matrix3F32* result)
{
    if (result == NULL || !CM_Transform2_IsValidF32(transform))
        return false;

    const double c = cos((double)transform.rotation);
    const double s = sin((double)transform.rotation);

    const double sx = (double)transform.scale.x;
    const double sy = (double)transform.scale.y;

    const double values[9] = {
        c * sx,
        s * sx,
        0.0,

        -s * sy,
        c * sy,
        0.0,

        (double)transform.position.x,
        (double)transform.position.y,
        1.0
    };

    CM_Matrix3F32 matrix;

    for (size_t i = 0; i < 9; ++i)
    {
        if (!isfinite(values[i]) ||
            fabs(values[i]) > (double)FLT_MAX)
        {
            return false;
        }

        matrix.elements[i] = (CM_Float32)values[i];
    }

    *result = matrix;
    return true;
}

bool CM_Transform2_ToMatrixF64(
    CM_Transform2F64 transform,
    CM_Matrix3F64* result)
{
    if (result == NULL || !CM_Transform2_IsValidF64(transform))
        return false;

    CM_Float64 c = cos(transform.rotation);
    CM_Float64 s = sin(transform.rotation);

    CM_Matrix3F64 matrix = {{
        c * transform.scale.x,
        s * transform.scale.x,
        0.0,

        -s * transform.scale.y,
        c * transform.scale.y,
        0.0,

        transform.position.x,
        transform.position.y,
        1.0
    }};

    if (!CM_Transform2_IsMatrixFiniteF64(matrix))
        return false;

    *result = matrix;
    return true;
}

/* ============================================================
 * Point Transformation
 * ============================================================ */

bool CM_Transform2_TransformPointF32(
    CM_Transform2F32 transform,
    CM_Vector2F32 point,
    CM_Vector2F32* result)
{
    if (
        result == NULL ||
        !CM_Transform2_IsValidF32(transform) ||
        !CM_Scalar_IsFiniteF32(point.x) ||
        !CM_Scalar_IsFiniteF32(point.y))
        return false;

    const double c = cos((double)transform.rotation);
    const double s = sin((double)transform.rotation);

    const double scaled_x =
        (double)point.x * (double)transform.scale.x;

    const double scaled_y =
        (double)point.y * (double)transform.scale.y;

    const double output_x =
        c * scaled_x - s * scaled_y +
        (double)transform.position.x;

    const double output_y =
        s * scaled_x + c * scaled_y +
        (double)transform.position.y;

    if (
        !isfinite(output_x) ||
        !isfinite(output_y) ||
        fabs(output_x) > (double)FLT_MAX ||
        fabs(output_y) > (double)FLT_MAX)
        return false;

    const CM_Vector2F32 output = {
        (CM_Float32)output_x,
        (CM_Float32)output_y
    };

    *result = output;
    return true;
}

bool CM_Transform2_TransformPointF64(
    CM_Transform2F64 transform,
    CM_Vector2F64 point,
    CM_Vector2F64* result)
{
    if (
        result == NULL ||
        !CM_Transform2_IsValidF64(transform) ||
        !CM_Scalar_IsFiniteF64(point.x) ||
        !CM_Scalar_IsFiniteF64(point.y))
        return false;

    CM_Matrix3F64 matrix;

    if (!CM_Transform2_ToMatrixF64(transform, &matrix))
        return false;

    CM_Vector3F64 input = { point.x, point.y, 1.0 };

    CM_Vector3F64 output =
        CM_Matrix3_MultiplyVectorF64(matrix, input);

    if (
        !CM_Scalar_IsFiniteF64(output.x) ||
        !CM_Scalar_IsFiniteF64(output.y))
        return false;

    *result = (CM_Vector2F64) { output.x, output.y };
    return true;
}

/* ============================================================
 * Direction Transformation
 * Translation is intentionally excluded.
 * ============================================================ */

bool CM_Transform2_TransformDirectionF32(
    CM_Transform2F32 transform,
    CM_Vector2F32 direction,
    CM_Vector2F32* result)
{
    if (
        result == NULL ||
        !CM_Transform2_IsValidF32(transform) ||
        !CM_Scalar_IsFiniteF32(direction.x) ||
        !CM_Scalar_IsFiniteF32(direction.y))
        return false;

    const double c = cos((double)transform.rotation);
    const double s = sin((double)transform.rotation);

    const double scaled_x =
        (double)direction.x * (double)transform.scale.x;

    const double scaled_y =
        (double)direction.y * (double)transform.scale.y;

    const double output_x =
        c * scaled_x - s * scaled_y;

    const double output_y =
        s * scaled_x + c * scaled_y;

    if (
        !isfinite(output_x) ||
        !isfinite(output_y) ||
        fabs(output_x) > (double)FLT_MAX ||
        fabs(output_y) > (double)FLT_MAX)
        return false;

    const CM_Vector2F32 output = {
        (CM_Float32)output_x,
        (CM_Float32)output_y
    };

    *result = output;
    return true;
}

bool CM_Transform2_TransformDirectionF64(
    CM_Transform2F64 transform,
    CM_Vector2F64 direction,
    CM_Vector2F64* result)
{
    if (
        result == NULL ||
        !CM_Transform2_IsValidF64(transform) ||
        !CM_Scalar_IsFiniteF64(direction.x) ||
        !CM_Scalar_IsFiniteF64(direction.y))
        return false;

    const double c = cos(transform.rotation);
    const double s = sin(transform.rotation);

    const double scaled_x =
        direction.x * transform.scale.x;

    const double scaled_y =
        direction.y * transform.scale.y;

    const double output_x =
        c * scaled_x - s * scaled_y;

    const double output_y =
        s * scaled_x + c * scaled_y;

    if (!isfinite(output_x) || !isfinite(output_y))
        return false;

    const CM_Vector2F64 output = {
        output_x,
        output_y
    };

    *result = output;
    return true;
}

/* ============================================================
 * Matrix Decomposition
 *
 * Accepts affine TRS matrices only.
 * Rejects shear and degenerate basis vectors.
 * ============================================================ */


static bool CM_Transform2_DecomposeF32(
    CM_Matrix3F32 m,
    CM_Transform2F32* result)
{
    if (result == NULL || !CM_Transform2_IsMatrixFiniteF32(m))
        return false;

    const CM_Float32 tolerance = 64.0f * FLT_EPSILON;

    /* Validate affine matrix structure. */

    if (
        fabsf(m.elements[2]) > tolerance ||
        fabsf(m.elements[5]) > tolerance ||
        fabsf(m.elements[8] - 1.0f) > tolerance)
        return false;

    CM_Float32 ax = m.elements[0];
    CM_Float32 ay = m.elements[1];

    CM_Float32 bx = m.elements[3];
    CM_Float32 by = m.elements[4];

    CM_Float32 sx = hypotf(ax, ay);
    CM_Float32 sy = hypotf(bx, by);

    if (
        !CM_Scalar_IsFiniteF32(sx) ||
        !CM_Scalar_IsFiniteF32(sy))
        return false;

    CM_Float32 rotation = 0.0f;

    /* Both basis vectors are non-zero. */

    if (sx > 0.0f && sy > 0.0f)
    {
        CM_Float32 ux = ax / sx;
        CM_Float32 uy = ay / sx;

        CM_Float32 vx = bx / sy;
        CM_Float32 vy = by / sy;

        CM_Float32 dot = ux * vx + uy * vy;

        if (
            !CM_Scalar_IsFiniteF32(dot) ||
            fabsf(dot) > tolerance)
            return false;

        CM_Float32 cross = ux * vy - uy * vx;

        if (!CM_Scalar_IsFiniteF32(cross))
            return false;

        rotation = atan2f(uy, ux);

        if (cross < 0.0f)
            sy = -sy;
    }
    /* Only the first basis vector is non-zero. */

    else if (sx > 0.0f)
    {
        rotation = atan2f(ay, ax);
    }
    /* Only the second basis vector is non-zero. */

    else if (sy > 0.0f)
    {
        rotation = atan2f(-bx, by);
    }

    /* Both scales are zero: rotation is arbitrary. */

    CM_Transform2F32 transform = {
        { m.elements[6], m.elements[7] },
        rotation,
        { sx, sy }
    };

    if (!CM_Transform2_IsValidF32(transform))
        return false;

    *result = transform;
    return true;
}

static bool CM_Transform2_DecomposeF64(
    CM_Matrix3F64 m,
    CM_Transform2F64* result)
{
    if (result == NULL || !CM_Transform2_IsMatrixFiniteF64(m))
        return false;

    const CM_Float64 tolerance = 64.0 * DBL_EPSILON;

    /* Validate affine matrix structure. */

    if (
        fabs(m.elements[2]) > tolerance ||
        fabs(m.elements[5]) > tolerance ||
        fabs(m.elements[8] - 1.0) > tolerance)
        return false;

    CM_Float64 ax = m.elements[0];
    CM_Float64 ay = m.elements[1];

    CM_Float64 bx = m.elements[3];
    CM_Float64 by = m.elements[4];

    CM_Float64 sx = hypot(ax, ay);
    CM_Float64 sy = hypot(bx, by);

    if (
        !CM_Scalar_IsFiniteF64(sx) ||
        !CM_Scalar_IsFiniteF64(sy))
        return false;

    CM_Float64 rotation = 0.0;

    /* Both basis vectors are non-zero. */

    if (sx > 0.0 && sy > 0.0)
    {
        CM_Float64 ux = ax / sx;
        CM_Float64 uy = ay / sx;

        CM_Float64 vx = bx / sy;
        CM_Float64 vy = by / sy;

        CM_Float64 dot = ux * vx + uy * vy;

        if (
            !CM_Scalar_IsFiniteF64(dot) ||
            fabs(dot) > tolerance)
            return false;

        CM_Float64 cross = ux * vy - uy * vx;

        if (!CM_Scalar_IsFiniteF64(cross))
            return false;

        rotation = atan2(uy, ux);

        if (cross < 0.0)
            sy = -sy;
    }
    /* Only the first basis vector is non-zero. */

    else if (sx > 0.0)
    {
        rotation = atan2(ay, ax);
    }
    /* Only the second basis vector is non-zero. */

    else if (sy > 0.0)
    {
        rotation = atan2(-bx, by);
    }

    /* Both scales are zero: rotation is arbitrary. */

    CM_Transform2F64 transform = {
        { m.elements[6], m.elements[7] },
        rotation,
        { sx, sy }
    };

    if (!CM_Transform2_IsValidF64(transform))
        return false;

    *result = transform;
    return true;
}

/* ============================================================
 * Transform Composition
 * Result = Parent * Local
 * ============================================================ */

bool CM_Transform2_CombineF32(
    CM_Transform2F32 parent,
    CM_Transform2F32 local,
    CM_Transform2F32* result)
{
    if (
        result == NULL ||
        !CM_Transform2_IsValidF32(parent) ||
        !CM_Transform2_IsValidF32(local))
        return false;

    CM_Matrix3F32 a;
    CM_Matrix3F32 b;

    if (
        !CM_Transform2_ToMatrixF32(parent, &a) ||
        !CM_Transform2_ToMatrixF32(local, &b))
        return false;

    CM_Matrix3F32 combined;

    for (int column = 0; column < 3; ++column)
    {
        for (int row = 0; row < 3; ++row)
        {
            double value = 0.0;

            for (int k = 0; k < 3; ++k)
            {
                value +=
                    (double)a.elements[k * 3 + row] *
                    (double)b.elements[column * 3 + k];
            }

            if (
                !isfinite(value) ||
                fabs(value) > (double)FLT_MAX)
                return false;

            combined.elements[column * 3 + row] =
                (CM_Float32)value;
        }
    }

    CM_Transform2F32 output;

    if (!CM_Transform2_DecomposeF32(combined, &output))
        return false;

    *result = output;
    return true;
}

bool CM_Transform2_CombineF64(
    CM_Transform2F64 parent,
    CM_Transform2F64 local,
    CM_Transform2F64* result)
{
    if (
        result == NULL ||
        !CM_Transform2_IsValidF64(parent) ||
        !CM_Transform2_IsValidF64(local))
        return false;

    CM_Matrix3F64 a;
    CM_Matrix3F64 b;

    if (
        !CM_Transform2_ToMatrixF64(parent, &a) ||
        !CM_Transform2_ToMatrixF64(local, &b))
        return false;

    CM_Matrix3F64 combined;

    for (int column = 0; column < 3; ++column)
    {
        for (int row = 0; row < 3; ++row)
        {
            double value = 0.0;

            for (int k = 0; k < 3; ++k)
            {
                value +=
                    a.elements[k * 3 + row] *
                    b.elements[column * 3 + k];
            }

            if (!isfinite(value))
                return false;

            combined.elements[column * 3 + row] = value;
        }
    }

    CM_Transform2F64 output;

    if (!CM_Transform2_DecomposeF64(combined, &output))
        return false;

    *result = output;
    return true;
}

/* ============================================================
 * Transform Inverse
 * ============================================================ */

bool CM_Transform2_InverseF32(
    CM_Transform2F32 transform,
    CM_Transform2F32* result)
{
    if (
        result == NULL ||
        !CM_Transform2_IsValidF32(transform))
        return false;

    CM_Matrix3F32 matrix;

    if (!CM_Transform2_ToMatrixF32(transform, &matrix))
        return false;

    double augmented[3][6] = {0};

    for (int row = 0; row < 3; ++row)
    {
        for (int column = 0; column < 3; ++column)
        {
            augmented[row][column] =
                (double)matrix.elements[column * 3 + row];
        }

        augmented[row][row + 3] = 1.0;
    }

    for (int column = 0; column < 3; ++column)
    {
        int pivot_row = column;
        double pivot_magnitude =
            fabs(augmented[column][column]);

        for (int row = column + 1; row < 3; ++row)
        {
            double magnitude = fabs(augmented[row][column]);

            if (magnitude > pivot_magnitude)
            {
                pivot_magnitude = magnitude;
                pivot_row = row;
            }
        }

        if (pivot_magnitude == 0.0 ||
            !isfinite(pivot_magnitude))
            return false;

        if (pivot_row != column)
        {
            for (int k = 0; k < 6; ++k)
            {
                double temporary = augmented[column][k];
                augmented[column][k] = augmented[pivot_row][k];
                augmented[pivot_row][k] = temporary;
            }
        }

        double pivot = augmented[column][column];

        for (int k = 0; k < 6; ++k)
        {
            augmented[column][k] /= pivot;

            if (!isfinite(augmented[column][k]))
                return false;
        }

        for (int row = 0; row < 3; ++row)
        {
            if (row == column)
                continue;

            double factor = augmented[row][column];

            for (int k = 0; k < 6; ++k)
            {
                augmented[row][k] -=
                    factor * augmented[column][k];

                if (!isfinite(augmented[row][k]))
                    return false;
            }
        }
    }

    CM_Matrix3F32 inverse;

    for (int row = 0; row < 3; ++row)
    {
        for (int column = 0; column < 3; ++column)
        {
            double value = augmented[row][column + 3];

            if (
                !isfinite(value) ||
                fabs(value) > (double)FLT_MAX)
                return false;

            inverse.elements[column * 3 + row] =
                (CM_Float32)value;
        }
    }

    CM_Transform2F32 output;

    if (!CM_Transform2_DecomposeF32(inverse, &output))
        return false;

    *result = output;
    return true;
}

bool CM_Transform2_InverseF64(
    CM_Transform2F64 transform,
    CM_Transform2F64* result)
{
    if (
        result == NULL ||
        !CM_Transform2_IsValidF64(transform))
        return false;

    CM_Matrix3F64 matrix;

    if (!CM_Transform2_ToMatrixF64(transform, &matrix))
        return false;

    double augmented[3][6] = {0};

    for (int row = 0; row < 3; ++row)
    {
        for (int column = 0; column < 3; ++column)
        {
            augmented[row][column] =
                matrix.elements[column * 3 + row];
        }

        augmented[row][row + 3] = 1.0;
    }

    for (int column = 0; column < 3; ++column)
    {
        int pivot_row = column;
        double pivot_magnitude =
            fabs(augmented[column][column]);

        for (int row = column + 1; row < 3; ++row)
        {
            double magnitude = fabs(augmented[row][column]);

            if (magnitude > pivot_magnitude)
            {
                pivot_magnitude = magnitude;
                pivot_row = row;
            }
        }

        if (pivot_magnitude == 0.0 ||
            !isfinite(pivot_magnitude))
            return false;

        if (pivot_row != column)
        {
            for (int k = 0; k < 6; ++k)
            {
                double temporary = augmented[column][k];
                augmented[column][k] = augmented[pivot_row][k];
                augmented[pivot_row][k] = temporary;
            }
        }

        double pivot = augmented[column][column];

        for (int k = 0; k < 6; ++k)
        {
            augmented[column][k] /= pivot;

            if (!isfinite(augmented[column][k]))
                return false;
        }

        for (int row = 0; row < 3; ++row)
        {
            if (row == column)
                continue;

            double factor = augmented[row][column];

            for (int k = 0; k < 6; ++k)
            {
                augmented[row][k] -=
                    factor * augmented[column][k];

                if (!isfinite(augmented[row][k]))
                    return false;
            }
        }
    }

    CM_Matrix3F64 inverse;

    for (int row = 0; row < 3; ++row)
    {
        for (int column = 0; column < 3; ++column)
        {
            double value = augmented[row][column + 3];

            if (!isfinite(value))
                return false;

            inverse.elements[column * 3 + row] = value;
        }
    }

    CM_Transform2F64 output;

    if (!CM_Transform2_DecomposeF64(inverse, &output))
        return false;

    *result = output;
    return true;
}
