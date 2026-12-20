#include <stdio.h>
#include <math.h>
#include <float.h>

#include "CosmoMath/Quaternion/Quaternion.h"

static int CM_Test_ApproximatelyEqualF32(float a, float b)
{
    return fabsf(a - b) < 0.0001f;
}

static int CM_Test_ApproximatelyEqualF64(double a, double b)
{
    return fabs(a - b) < 0.0000000001;
}

static int CM_Test_QuaternionF32(
    CM_QuaternionF32 actual,
    CM_QuaternionF32 expected)
{
    return CM_Test_ApproximatelyEqualF32(actual.x, expected.x) &&
           CM_Test_ApproximatelyEqualF32(actual.y, expected.y) &&
           CM_Test_ApproximatelyEqualF32(actual.z, expected.z) &&
           CM_Test_ApproximatelyEqualF32(actual.w, expected.w);
}

static int CM_Test_QuaternionF64(
    CM_QuaternionF64 actual,
    CM_QuaternionF64 expected)
{
    return CM_Test_ApproximatelyEqualF64(actual.x, expected.x) &&
           CM_Test_ApproximatelyEqualF64(actual.y, expected.y) &&
           CM_Test_ApproximatelyEqualF64(actual.z, expected.z) &&
           CM_Test_ApproximatelyEqualF64(actual.w, expected.w);
}

static int CM_Test_NormalizeExtremeF32(void)
{
    CM_QuaternionF32 large =
    {
        FLT_MAX, FLT_MAX, 0.0f, 0.0f
    };

    CM_QuaternionF32 small =
    {
        FLT_MIN, FLT_MIN, 0.0f, 0.0f
    };

    CM_QuaternionF32 normalized_large =
        CM_Quaternion_NormalizeF32(large);

    CM_QuaternionF32 normalized_small =
        CM_Quaternion_NormalizeF32(small);

    const CM_Float32 expected = 0.70710678f;

    if (!CM_Test_ApproximatelyEqualF32(
            normalized_large.x, expected) ||
        !CM_Test_ApproximatelyEqualF32(
            normalized_large.y, expected))
    {
        printf("NormalizeExtremeF32: Large value test failed.\n");
        return 1;
    }

    if (!CM_Test_ApproximatelyEqualF32(
            normalized_small.x, expected) ||
        !CM_Test_ApproximatelyEqualF32(
            normalized_small.y, expected))
    {
        printf("NormalizeExtremeF32: Small value test failed.\n");
        return 1;
    }

    printf("NormalizeExtremeF32: Passed.\n");
    return 0;
}

static int CM_Test_NormalizeExtremeF64(void)
{
    CM_QuaternionF64 large =
    {
        DBL_MAX, DBL_MAX, 0.0, 0.0
    };

    CM_QuaternionF64 small =
    {
        DBL_MIN, DBL_MIN, 0.0, 0.0
    };

    CM_QuaternionF64 normalized_large =
        CM_Quaternion_NormalizeF64(large);

    CM_QuaternionF64 normalized_small =
        CM_Quaternion_NormalizeF64(small);

    const CM_Float64 expected = 0.7071067811865475;

    if (!CM_Test_ApproximatelyEqualF64(
            normalized_large.x, expected) ||
        !CM_Test_ApproximatelyEqualF64(
            normalized_large.y, expected))
    {
        printf("NormalizeExtremeF64: Large value test failed.\n");
        return 1;
    }

    if (!CM_Test_ApproximatelyEqualF64(
            normalized_small.x, expected) ||
        !CM_Test_ApproximatelyEqualF64(
            normalized_small.y, expected))
    {
        printf("NormalizeExtremeF64: Small value test failed.\n");
        return 1;
    }

    printf("NormalizeExtremeF64: Passed.\n");
    return 0;
}

int main(void)
{
    printf("Running CosmoMath Quaternion Tests...\n");

    /* Constants */

    CM_QuaternionF32 zero_f32 = CM_Quaternion_ZeroF32();
    CM_QuaternionF32 identity_f32 = CM_Quaternion_IdentityF32();

    CM_QuaternionF64 zero_f64 = CM_Quaternion_ZeroF64();
    CM_QuaternionF64 identity_f64 = CM_Quaternion_IdentityF64();

    if (!CM_Test_QuaternionF32(
            zero_f32, (CM_QuaternionF32){0.0f, 0.0f, 0.0f, 0.0f}))
        return 1;

    if (!CM_Test_QuaternionF32(
            identity_f32, (CM_QuaternionF32){0.0f, 0.0f, 0.0f, 1.0f}))
        return 1;

    if (!CM_Test_QuaternionF64(
            zero_f64, (CM_QuaternionF64){0.0, 0.0, 0.0, 0.0}))
        return 1;

    if (!CM_Test_QuaternionF64(
            identity_f64, (CM_QuaternionF64){0.0, 0.0, 0.0, 1.0}))
        return 1;

    /* Basic Arithmetic */

    CM_QuaternionF32 a = {1.0f, 2.0f, 3.0f, 4.0f};
    CM_QuaternionF32 b = {2.0f, 3.0f, 4.0f, 5.0f};

    if (!CM_Test_QuaternionF32(
            CM_Quaternion_AddF32(a, b),
            (CM_QuaternionF32){3.0f, 5.0f, 7.0f, 9.0f}))
        return 1;

    if (!CM_Test_QuaternionF32(
            CM_Quaternion_SubtractF32(b, a),
            (CM_QuaternionF32){1.0f, 1.0f, 1.0f, 1.0f}))
        return 1;

    if (!CM_Test_QuaternionF32(
            CM_Quaternion_NegateF32(a),
            (CM_QuaternionF32){-1.0f, -2.0f, -3.0f, -4.0f}))
        return 1;

    CM_QuaternionF64 a64 = {1.0, 2.0, 3.0, 4.0};
    CM_QuaternionF64 b64 = {2.0, 3.0, 4.0, 5.0};

    if (!CM_Test_QuaternionF64(
            CM_Quaternion_AddF64(a64, b64),
            (CM_QuaternionF64){3.0, 5.0, 7.0, 9.0}))
        return 1;

    if (!CM_Test_QuaternionF64(
            CM_Quaternion_SubtractF64(b64, a64),
            (CM_QuaternionF64){1.0, 1.0, 1.0, 1.0}))
        return 1;

    if (!CM_Test_QuaternionF64(
            CM_Quaternion_NegateF64(a64),
            (CM_QuaternionF64){-1.0, -2.0, -3.0, -4.0}))
        return 1;

    /* Scalar Multiplication */

    if (!CM_Test_QuaternionF32(
            CM_Quaternion_MultiplyScalarF32(a, 2.0f),
            (CM_QuaternionF32){2.0f, 4.0f, 6.0f, 8.0f}))
        return 1;

    /* Hamilton Multiplication */

    CM_QuaternionF32 h1 = {1.0f, 2.0f, 3.0f, 4.0f};
    CM_QuaternionF32 h2 = {5.0f, 6.0f, 7.0f, 8.0f};

    if (!CM_Test_QuaternionF32(
            CM_Quaternion_MultiplyF32(h1, h2),
            (CM_QuaternionF32){24.0f, 48.0f, 48.0f, -6.0f}))
        return 1;

    /* F64 Scalar Multiplication */

    if (!CM_Test_QuaternionF64(
            CM_Quaternion_MultiplyScalarF64(a64, 2.0),
            (CM_QuaternionF64){2.0, 4.0, 6.0, 8.0}))
        return 1;

    /* F64 Hamilton Multiplication */

    CM_QuaternionF64 h1_64 = {1.0, 2.0, 3.0, 4.0};
    CM_QuaternionF64 h2_64 = {5.0, 6.0, 7.0, 8.0};

    if (!CM_Test_QuaternionF64(
            CM_Quaternion_MultiplyF64(h1_64, h2_64),
            (CM_QuaternionF64){24.0, 48.0, 48.0, -6.0}))
        return 1;

    /* Dot Product */

    if (!CM_Test_ApproximatelyEqualF32(
            CM_Quaternion_DotF32(a, b),
            40.0f))
        return 1;

    /* Length Squared */

    if (!CM_Test_ApproximatelyEqualF32(
            CM_Quaternion_LengthSquaredF32(a),
            30.0f))
        return 1;

    /* Length */

    if (!CM_Test_ApproximatelyEqualF32(
            CM_Quaternion_LengthF32(a),
            sqrtf(30.0f)))
        return 1;

    /* F32 Length: Extreme Values */
    float large_length =
        CM_Quaternion_LengthF32(
            (CM_QuaternionF32){FLT_MAX, 0.0f, 0.0f, 0.0f}
        );

    if (large_length != FLT_MAX)
        return 1;

    float small_length =
        CM_Quaternion_LengthF32(
            (CM_QuaternionF32){FLT_TRUE_MIN, 0.0f, 0.0f, 0.0f}
        );

    if (small_length != FLT_TRUE_MIN)
        return 1;

    /* F64 Dot Product */

    if (!CM_Test_ApproximatelyEqualF64(
            CM_Quaternion_DotF64(a64, b64),
            40.0))
        return 1;

    /* F64 Length Squared */

    if (!CM_Test_ApproximatelyEqualF64(
            CM_Quaternion_LengthSquaredF64(a64),
            30.0))
        return 1;

    /* F64 Length */

    if (!CM_Test_ApproximatelyEqualF64(
            CM_Quaternion_LengthF64(a64),
            sqrt(30.0)))
        return 1;

    /* F64 Length: Extreme Values */

    double large_length64 =
        CM_Quaternion_LengthF64(
            (CM_QuaternionF64){DBL_MAX, 0.0, 0.0, 0.0}
        );

    if (large_length64 != DBL_MAX)
        return 1;

    double small_length64 =
        CM_Quaternion_LengthF64(
            (CM_QuaternionF64){DBL_TRUE_MIN, 0.0, 0.0, 0.0}
        );

    if (small_length64 != DBL_TRUE_MIN)
        return 1;

    /* Normalize */

    CM_QuaternionF32 normalized =
        CM_Quaternion_NormalizeF32(a);

    if (!CM_Test_ApproximatelyEqualF32(
            CM_Quaternion_LengthF32(normalized),
            1.0f))
        return 1;

    /* Conjugate */

    if (!CM_Test_QuaternionF32(
            CM_Quaternion_ConjugateF32(a),
            (CM_QuaternionF32){-1.0f, -2.0f, -3.0f, 4.0f}))
        return 1;

    /* Inverse */

    CM_QuaternionF32 inverse =
        CM_Quaternion_InverseF32(a);

    CM_QuaternionF32 product =
        CM_Quaternion_MultiplyF32(a, inverse);

    if (!CM_Test_QuaternionF32(
            product,
            CM_Quaternion_IdentityF32()))
        return 1;

    /* F32 Inverse: Extreme Values */

    CM_QuaternionF32 large_inverse =
        CM_Quaternion_InverseF32(
            (CM_QuaternionF32){FLT_MAX, 0.0f, 0.0f, 0.0f}
        );

    CM_QuaternionF32 large_product =
        CM_Quaternion_MultiplyF32(
            (CM_QuaternionF32){FLT_MAX, 0.0f, 0.0f, 0.0f},
            large_inverse
        );

    if (!CM_Test_QuaternionF32(
            large_product,
            CM_Quaternion_IdentityF32()))
        return 1;

    CM_QuaternionF32 small_inverse =
        CM_Quaternion_InverseF32(
            (CM_QuaternionF32){FLT_MIN, 0.0f, 0.0f, 0.0f}
        );

    CM_QuaternionF32 small_product =
        CM_Quaternion_MultiplyF32(
            (CM_QuaternionF32){FLT_MIN, 0.0f, 0.0f, 0.0f},
            small_inverse
        );

    if (!CM_Test_QuaternionF32(
            small_product,
            CM_Quaternion_IdentityF32()))
        return 1;

    /* F64 Normalize */

    CM_QuaternionF64 normalized64 =
        CM_Quaternion_NormalizeF64(a64);

    if (!CM_Test_ApproximatelyEqualF64(
            CM_Quaternion_LengthF64(normalized64),
            1.0))
        return 1;

    /* F64 Conjugate */

    if (!CM_Test_QuaternionF64(
            CM_Quaternion_ConjugateF64(a64),
            (CM_QuaternionF64){-1.0, -2.0, -3.0, 4.0}))
        return 1;

    /* F64 Inverse */

    CM_QuaternionF64 inverse64 =
        CM_Quaternion_InverseF64(a64);

    CM_QuaternionF64 product64 =
        CM_Quaternion_MultiplyF64(a64, inverse64);

    if (!CM_Test_QuaternionF64(
            product64,
            CM_Quaternion_IdentityF64()))
        return 1;

    /* F64 Inverse: Extreme Values */

    CM_QuaternionF64 large_inverse64 =
        CM_Quaternion_InverseF64(
            (CM_QuaternionF64){DBL_MAX, 0.0, 0.0, 0.0}
        );

    CM_QuaternionF64 large_product64 =
        CM_Quaternion_MultiplyF64(
            (CM_QuaternionF64){DBL_MAX, 0.0, 0.0, 0.0},
            large_inverse64
        );

    if (!CM_Test_QuaternionF64(
            large_product64,
            CM_Quaternion_IdentityF64()))
        return 1;

    CM_QuaternionF64 small_inverse64 =
        CM_Quaternion_InverseF64(
            (CM_QuaternionF64){DBL_MIN, 0.0, 0.0, 0.0}
        );

    CM_QuaternionF64 small_product64 =
        CM_Quaternion_MultiplyF64(
            (CM_QuaternionF64){DBL_MIN, 0.0, 0.0, 0.0},
            small_inverse64
        );

    if (!CM_Test_QuaternionF64(
            small_product64,
            CM_Quaternion_IdentityF64()))
        return 1;

    /* Comparison */

    CM_QuaternionF32 compare_a = {1.0f, 2.0f, 3.0f, 4.0f};
    CM_QuaternionF32 compare_b = {1.0f, 2.0f, 3.0f, 4.0f};
    CM_QuaternionF32 compare_c = {1.0f, 2.0f, 3.0f, 5.0f};

    if (!CM_Quaternion_EqualsF32(compare_a, compare_b))
        return 1;

    if (!CM_Quaternion_NotEqualsF32(compare_a, compare_c))
        return 1;

    CM_QuaternionF32 approximate = {
        1.00001f, 2.0f, 3.0f, 4.0f
    };

    if (!CM_Quaternion_ApproximatelyEqualsF32(
            compare_a, approximate, 0.001f))
        return 1;

    /* F64 Comparison */

    CM_QuaternionF64 compare_a64 = {1.0, 2.0, 3.0, 4.0};
    CM_QuaternionF64 compare_b64 = {1.0, 2.0, 3.0, 4.0};
    CM_QuaternionF64 compare_c64 = {1.0, 2.0, 3.0, 5.0};

    if (!CM_Quaternion_EqualsF64(compare_a64, compare_b64))
        return 1;

    if (!CM_Quaternion_NotEqualsF64(compare_a64, compare_c64))
        return 1;

    CM_QuaternionF64 approximate64 = {
        1.00000001, 2.0, 3.0, 4.0
    };

    if (!CM_Quaternion_ApproximatelyEqualsF64(
            compare_a64, approximate64, 0.000001))
        return 1;

    /* Axis-Angle Conversion */

    CM_Vector3F32 axis = {0.0f, 1.0f, 0.0f};

    CM_QuaternionF32 rotation;

    if (!CM_Quaternion_FromAxisAngleF32(
            axis, 1.57079632679f, &rotation))
        return 1;

    CM_Vector3F32 result_axis;
    CM_Float32 result_angle;

    if (!CM_Quaternion_ToAxisAngleF32(
            rotation, &result_axis, &result_angle))
        return 1;

    if (!CM_Test_ApproximatelyEqualF32(
            result_angle, 1.57079632679f))
        return 1;

    if (!CM_Test_ApproximatelyEqualF32(
            result_axis.y, 1.0f))
        return 1;

    /* F32 Axis-Angle Extreme Axis Tests */

    CM_Vector3F32 large_axis = { FLT_MAX, 0.0f, 0.0f };
    CM_QuaternionF32 large_rotation;

    if (!CM_Quaternion_FromAxisAngleF32(
            large_axis, 1.0f, &large_rotation))
        return 1;

    CM_Vector3F32 large_result_axis;
    CM_Float32 large_result_angle;

    if (!CM_Quaternion_ToAxisAngleF32(
            large_rotation,
            &large_result_axis,
            &large_result_angle))
        return 1;

    if (!CM_Test_ApproximatelyEqualF32(
            large_result_axis.x, 1.0f))
        return 1;

    if (!CM_Test_ApproximatelyEqualF32(
            large_result_angle, 1.0f))
        return 1;


    CM_Vector3F32 small_axis = { FLT_MIN, 0.0f, 0.0f };
    CM_QuaternionF32 small_rotation;

    if (!CM_Quaternion_FromAxisAngleF32(
            small_axis, 1.0f, &small_rotation))
        return 1;

    CM_Vector3F32 small_result_axis;
    CM_Float32 small_result_angle;

    if (!CM_Quaternion_ToAxisAngleF32(
            small_rotation,
            &small_result_axis,
            &small_result_angle))
        return 1;

    if (!CM_Test_ApproximatelyEqualF32(
            small_result_axis.x, 1.0f))
        return 1;

    if (!CM_Test_ApproximatelyEqualF32(
            small_result_angle, 1.0f))
        return 1;

    /* F32 Axis-Angle Invalid Input Tests */

    CM_QuaternionF32 invalid_rotation;

    /* Zero axis */
    CM_Vector3F32 zero_axis = { 0.0f, 0.0f, 0.0f };

    if (CM_Quaternion_FromAxisAngleF32(
            zero_axis, 1.0f, &invalid_rotation))
        return 1;

    /* Non-finite axis */
    CM_Vector3F32 invalid_axis = { NAN, 0.0f, 0.0f };

    if (CM_Quaternion_FromAxisAngleF32(
            invalid_axis, 1.0f, &invalid_rotation))
        return 1;

    /* Non-finite angle */
    CM_Vector3F32 valid_axis = { 1.0f, 0.0f, 0.0f };

    if (CM_Quaternion_FromAxisAngleF32(
            valid_axis, INFINITY, &invalid_rotation))
        return 1;

    /* F64 Axis-Angle Conversion */

    CM_Vector3F64 axis64 = {0.0, 1.0, 0.0};

    CM_QuaternionF64 rotation64;

    if (!CM_Quaternion_FromAxisAngleF64(
            axis64, 1.5707963267948966, &rotation64))
        return 1;

    CM_Vector3F64 result_axis64;
    CM_Float64 result_angle64;

    if (!CM_Quaternion_ToAxisAngleF64(
            rotation64, &result_axis64, &result_angle64))
        return 1;

    if (!CM_Test_ApproximatelyEqualF64(
            result_angle64, 1.5707963267948966))
        return 1;

    if (!CM_Test_ApproximatelyEqualF64(
            result_axis64.y, 1.0))
        return 1;

    /* F64 Axis-Angle Extreme Axis Tests */

    CM_Vector3F64 large_axis64 = { DBL_MAX, 0.0, 0.0 };
    CM_QuaternionF64 large_rotation64;

    if (!CM_Quaternion_FromAxisAngleF64(
            large_axis64, 1.0, &large_rotation64))
        return 1;

    CM_Vector3F64 large_result_axis64;
    CM_Float64 large_result_angle64;

    if (!CM_Quaternion_ToAxisAngleF64(
            large_rotation64,
            &large_result_axis64,
            &large_result_angle64))
        return 1;

    if (!CM_Test_ApproximatelyEqualF64(
            large_result_axis64.x, 1.0))
        return 1;

    if (!CM_Test_ApproximatelyEqualF64(
            large_result_angle64, 1.0))
        return 1;


    CM_Vector3F64 small_axis64 = { DBL_MIN, 0.0, 0.0 };
    CM_QuaternionF64 small_rotation64;

    if (!CM_Quaternion_FromAxisAngleF64(
            small_axis64, 1.0, &small_rotation64))
        return 1;

    CM_Vector3F64 small_result_axis64;
    CM_Float64 small_result_angle64;

    if (!CM_Quaternion_ToAxisAngleF64(
            small_rotation64,
            &small_result_axis64,
            &small_result_angle64))
        return 1;

    if (!CM_Test_ApproximatelyEqualF64(
            small_result_axis64.x, 1.0))
        return 1;

    if (!CM_Test_ApproximatelyEqualF64(
            small_result_angle64, 1.0))
        return 1;

    /* F64 Axis-Angle Invalid Input Tests */

    CM_QuaternionF64 invalid_rotation64;

    /* Zero axis */
    CM_Vector3F64 zero_axis64 = { 0.0, 0.0, 0.0 };

    if (CM_Quaternion_FromAxisAngleF64(
            zero_axis64, 1.0, &invalid_rotation64))
        return 1;

    /* Non-finite axis */
    CM_Vector3F64 invalid_axis64 = { NAN, 0.0, 0.0 };

    if (CM_Quaternion_FromAxisAngleF64(
            invalid_axis64, 1.0, &invalid_rotation64))
        return 1;

    /* Non-finite angle */
    CM_Vector3F64 valid_axis64 = { 1.0, 0.0, 0.0 };

    if (CM_Quaternion_FromAxisAngleF64(
            valid_axis64, INFINITY, &invalid_rotation64))
        return 1;

    /* Vector Rotation */

    CM_Vector3F32 input_vector = {1.0f, 0.0f, 0.0f};
    CM_Vector3F32 rotated_vector;

    if (!CM_Quaternion_RotateVector3F32(
            rotation, input_vector, &rotated_vector))
        return 1;

    if (!CM_Test_ApproximatelyEqualF32(
            rotated_vector.x, 0.0f))
        return 1;

    if (!CM_Test_ApproximatelyEqualF32(
            rotated_vector.y, 0.0f))
        return 1;

    if (!CM_Test_ApproximatelyEqualF32(
            rotated_vector.z, -1.0f))
        return 1;

    /* F32 Vector Rotation Extreme Tests */

    CM_Vector3F32 large_vector = { FLT_MAX, 0.0f, 0.0f };
    CM_Vector3F32 large_rotated;

    if (!CM_Quaternion_RotateVector3F32(rotation, large_vector, &large_rotated))
    {
        printf("RotateVector3F32: Large vector rotation failed.\n");
        return 1;
    }

    if (!CM_Test_ApproximatelyEqualF32(
            large_rotated.z / FLT_MAX, -1.0f))
    {
        printf("RotateVector3F32: Extreme value comparison failed.\n");
        return 1;
    }

    /* Zero vector */

    CM_Vector3F32 zero_vector = { 0.0f, 0.0f, 0.0f };
    CM_Vector3F32 zero_rotated;

    if (!CM_Quaternion_RotateVector3F32(
            rotation, zero_vector, &zero_rotated))
        return 1;

    if (zero_rotated.x != 0.0f ||
        zero_rotated.y != 0.0f ||
        zero_rotated.z != 0.0f)
        return 1;

    /* F32 Vector Rotation Invalid Input Tests */

    CM_Vector3F32 invalid_vector = { NAN, 0.0f, 0.0f };
    CM_Vector3F32 invalid_result;

    if (CM_Quaternion_RotateVector3F32(
            rotation, invalid_vector, &invalid_result))
        return 1;

    invalid_vector = (CM_Vector3F32){ INFINITY, 0.0f, 0.0f };

    if (CM_Quaternion_RotateVector3F32(
            rotation, invalid_vector, &invalid_result))
        return 1;

    /* F64 Vector Rotation */

    CM_Vector3F64 input_vector64 = {1.0, 0.0, 0.0};
    CM_Vector3F64 rotated_vector64;

    if (!CM_Quaternion_RotateVector3F64(
            rotation64, input_vector64, &rotated_vector64))
        return 1;

    if (!CM_Test_ApproximatelyEqualF64(
            rotated_vector64.x, 0.0))
        return 1;

    if (!CM_Test_ApproximatelyEqualF64(
            rotated_vector64.y, 0.0))
        return 1;

    if (!CM_Test_ApproximatelyEqualF64(
            rotated_vector64.z, -1.0))
        return 1;

    /* F64 Vector Rotation Extreme Tests */

    CM_Vector3F64 large_vector64 = { DBL_MAX, 0.0, 0.0 };
    CM_Vector3F64 large_rotated64;

    if (!CM_Quaternion_RotateVector3F64(
            rotation64, large_vector64, &large_rotated64))
        return 1;

    if (!CM_Test_ApproximatelyEqualF64(
            large_rotated64.z / DBL_MAX, -1.0))
    {
        printf("RotateVector3F64: Extreme value comparison failed.\n");
        return 1;
    }

    /* Zero vector */

    CM_Vector3F64 zero_vector64 = { 0.0, 0.0, 0.0 };
    CM_Vector3F64 zero_rotated64;

    if (!CM_Quaternion_RotateVector3F64(
            rotation64, zero_vector64, &zero_rotated64))
        return 1;

    if (zero_rotated64.x != 0.0 ||
        zero_rotated64.y != 0.0 ||
        zero_rotated64.z != 0.0)
        return 1;

    /* F64 Vector Rotation Invalid Input Tests */

    CM_Vector3F64 invalid_vector64 = { NAN, 0.0, 0.0 };
    CM_Vector3F64 invalid_result64;

    if (CM_Quaternion_RotateVector3F64(
            rotation64, invalid_vector64, &invalid_result64))
        return 1;

    invalid_vector64 = (CM_Vector3F64){ INFINITY, 0.0, 0.0 };

    if (CM_Quaternion_RotateVector3F64(
            rotation64, invalid_vector64, &invalid_result64))
        return 1;

    /* Normalized Linear Interpolation (Nlerp) */

    CM_QuaternionF32 nlerp_result =
        CM_Quaternion_NlerpF32(
            CM_Quaternion_IdentityF32(),
            rotation,
            0.5f
        );

    if (!CM_Test_ApproximatelyEqualF32(
            CM_Quaternion_LengthF32(nlerp_result),
            1.0f))
        return 1;

    /* F32 Nlerp Invalid Input Tests */

    CM_QuaternionF32 zero_quaternion =
        CM_Quaternion_ZeroF32();

    CM_QuaternionF32 invalid_quaternion =
    {
        NAN, 0.0f, 0.0f, 1.0f
    };

    CM_QuaternionF32 invalid_nlerp =
        CM_Quaternion_NlerpF32(
            zero_quaternion,
            rotation,
            0.5f
        );

    if (CM_Quaternion_LengthSquaredF32(invalid_nlerp) != 0.0f)
        return 1;

    invalid_nlerp =
        CM_Quaternion_NlerpF32(
            invalid_quaternion,
            rotation,
            0.5f
        );

    if (CM_Quaternion_LengthSquaredF32(invalid_nlerp) != 0.0f)
        return 1;

    /* Invalid interpolation parameter */

    invalid_nlerp =
        CM_Quaternion_NlerpF32(
            CM_Quaternion_IdentityF32(),
            rotation,
            NAN
        );

    if (CM_Quaternion_LengthSquaredF32(invalid_nlerp) != 0.0f)
        return 1;

    /* F32 Nlerp Extreme Input Test */

    CM_QuaternionF32 large_quaternion =
    {
        FLT_MAX,
        FLT_MAX,
        FLT_MAX,
        FLT_MAX
    };

    CM_QuaternionF32 extreme_nlerp =
        CM_Quaternion_NlerpF32(
            large_quaternion,
            CM_Quaternion_IdentityF32(),
            0.5f
        );

    if (!CM_Test_ApproximatelyEqualF32(
            CM_Quaternion_LengthF32(extreme_nlerp),
            1.0f))
        return 1;

    /* Spherical Linear Interpolation (Slerp) */

    CM_QuaternionF32 slerp_result =
        CM_Quaternion_SlerpF32(
            CM_Quaternion_IdentityF32(),
            rotation,
            0.5f
        );

    if (!CM_Test_ApproximatelyEqualF32(
            CM_Quaternion_LengthF32(slerp_result),
            1.0f))
        return 1;

    /* F32 Slerp Invalid Input Tests */

    CM_QuaternionF32 invalid_slerp =
        CM_Quaternion_SlerpF32(
            CM_Quaternion_ZeroF32(),
            rotation,
            0.5f
        );

    if (CM_Quaternion_LengthSquaredF32(invalid_slerp) != 0.0f)
        return 1;

    invalid_slerp =
        CM_Quaternion_SlerpF32(
            invalid_quaternion,
            rotation,
            0.5f
        );

    if (CM_Quaternion_LengthSquaredF32(invalid_slerp) != 0.0f)
        return 1;

    invalid_slerp =
        CM_Quaternion_SlerpF32(
            CM_Quaternion_IdentityF32(),
            rotation,
            NAN
        );

    if (CM_Quaternion_LengthSquaredF32(invalid_slerp) != 0.0f)
        return 1;

    /* F32 Slerp Extrapolation Test */

    CM_QuaternionF32 extrapolated_slerp =
        CM_Quaternion_SlerpF32(
            CM_Quaternion_IdentityF32(),
            rotation,
            1.5f
        );

    if (!CM_Test_ApproximatelyEqualF32(
            CM_Quaternion_LengthF32(extrapolated_slerp),
            1.0f))
        return 1;

    /* F64 Nlerp */

    CM_QuaternionF64 nlerp_result64 =
        CM_Quaternion_NlerpF64(
            CM_Quaternion_IdentityF64(),
            rotation64,
            0.5
        );

    if (!CM_Test_ApproximatelyEqualF64(
            CM_Quaternion_LengthF64(nlerp_result64),
            1.0))
        return 1;

    /* F64 Nlerp Invalid Input Tests */

    CM_QuaternionF64 zero_quaternion64 =
        CM_Quaternion_ZeroF64();

    CM_QuaternionF64 invalid_quaternion64 =
    {
        NAN, 0.0, 0.0, 1.0
    };

    CM_QuaternionF64 invalid_nlerp64 =
        CM_Quaternion_NlerpF64(
            zero_quaternion64,
            rotation64,
            0.5
        );

    if (CM_Quaternion_LengthSquaredF64(invalid_nlerp64) != 0.0)
        return 1;

    invalid_nlerp64 =
        CM_Quaternion_NlerpF64(
            invalid_quaternion64,
            rotation64,
            0.5
        );

    if (CM_Quaternion_LengthSquaredF64(invalid_nlerp64) != 0.0)
        return 1;

    invalid_nlerp64 =
        CM_Quaternion_NlerpF64(
            CM_Quaternion_IdentityF64(),
            rotation64,
            NAN
        );

    if (CM_Quaternion_LengthSquaredF64(invalid_nlerp64) != 0.0)
        return 1;

    /* F64 Nlerp Extreme Input Test */

    CM_QuaternionF64 large_quaternion64 =
    {
        DBL_MAX,
        DBL_MAX,
        DBL_MAX,
        DBL_MAX
    };

    CM_QuaternionF64 extreme_nlerp64 =
        CM_Quaternion_NlerpF64(
            large_quaternion64,
            CM_Quaternion_IdentityF64(),
            0.5
        );

    if (!CM_Test_ApproximatelyEqualF64(
            CM_Quaternion_LengthF64(extreme_nlerp64),
            1.0))
        return 1;

    /* F64 Slerp */

    CM_QuaternionF64 slerp_result64 =
        CM_Quaternion_SlerpF64(
            CM_Quaternion_IdentityF64(),
            rotation64,
            0.5
        );

    if (!CM_Test_ApproximatelyEqualF64(
            CM_Quaternion_LengthF64(slerp_result64),
            1.0))
        return 1;

    /* F64 Slerp Invalid Input Tests */

    CM_QuaternionF64 invalid_slerp64 =
        CM_Quaternion_SlerpF64(
            CM_Quaternion_ZeroF64(),
            rotation64,
            0.5
        );

    if (CM_Quaternion_LengthSquaredF64(invalid_slerp64) != 0.0)
        return 1;

    invalid_slerp64 =
        CM_Quaternion_SlerpF64(
            invalid_quaternion64,
            rotation64,
            0.5
        );

    if (CM_Quaternion_LengthSquaredF64(invalid_slerp64) != 0.0)
        return 1;

    invalid_slerp64 =
        CM_Quaternion_SlerpF64(
            CM_Quaternion_IdentityF64(),
            rotation64,
            NAN
        );

    if (CM_Quaternion_LengthSquaredF64(invalid_slerp64) != 0.0)
        return 1;

    /* F64 Slerp Extrapolation Test */

    CM_QuaternionF64 extrapolated_slerp64 =
        CM_Quaternion_SlerpF64(
            CM_Quaternion_IdentityF64(),
            rotation64,
            1.5
        );

    if (!CM_Test_ApproximatelyEqualF64(
            CM_Quaternion_LengthF64(extrapolated_slerp64),
            1.0))
        return 1;

    /* F32 Division */

    CM_QuaternionF32 division_result =
        CM_Quaternion_DivideF32(a, a);

    if (!CM_Test_QuaternionF32(
            division_result,
            CM_Quaternion_IdentityF32()))
        return 1;

    /* F64 Division */

    CM_QuaternionF64 division_result64 =
        CM_Quaternion_DivideF64(a64, a64);

    if (!CM_Test_QuaternionF64(
            division_result64,
            CM_Quaternion_IdentityF64()))
        return 1;

    /* Extreme-value normalization tests */

    if (CM_Test_NormalizeExtremeF32() != 0)
        return 1;

    if (CM_Test_NormalizeExtremeF64() != 0)
        return 1;

    printf("All Quaternion tests passed!\n");

    return 0;
}