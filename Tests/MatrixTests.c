
#include <assert.h>
#include <math.h>

#include "CosmoMath/Matrix/Matrix.h"

static void TestMatrix2F32(void)
{
    CM_Matrix2F32 a = {
        .elements = {1.0f, 3.0f, 2.0f, 4.0f}
    };

    CM_Matrix2F32 b = {
        .elements = {5.0f, 7.0f, 6.0f, 8.0f}
    };

    CM_Matrix2F32 zero = CM_Matrix2_ZeroF32();
    CM_Matrix2F32 identity = CM_Matrix2_IdentityF32();

    for (size_t i = 0; i < 4; ++i)
        assert(zero.elements[i] == 0.0f);

    assert(identity.elements[0] == 1.0f);
    assert(identity.elements[1] == 0.0f);
    assert(identity.elements[2] == 0.0f);
    assert(identity.elements[3] == 1.0f);

    CM_Matrix2F32 sum = CM_Matrix2_AddF32(a, b);
    assert(sum.elements[0] == 6.0f);
    assert(sum.elements[3] == 12.0f);

    CM_Matrix2F32 difference = CM_Matrix2_SubtractF32(b, a);
    assert(difference.elements[0] == 4.0f);
    assert(difference.elements[3] == 4.0f);

    CM_Matrix2F32 scaled = CM_Matrix2_MultiplyScalarF32(a, 2.0f);
    assert(scaled.elements[0] == 2.0f);
    assert(scaled.elements[3] == 8.0f);

    CM_Matrix2F32 product = CM_Matrix2_MultiplyF32(a, b);
    assert(product.elements[0] == 19.0f);
    assert(product.elements[1] == 43.0f);
    assert(product.elements[2] == 22.0f);
    assert(product.elements[3] == 50.0f);

    CM_Matrix2F32 transposed = CM_Matrix2_TransposeF32(a);
    assert(transposed.elements[0] == 1.0f);
    assert(transposed.elements[1] == 2.0f);
    assert(transposed.elements[2] == 3.0f);
    assert(transposed.elements[3] == 4.0f);

    assert(CM_Matrix2_DeterminantF32(a) == -2.0f);

    CM_Matrix2F32 inverse = CM_Matrix2_InverseF32(a);
    assert(inverse.elements[0] == -2.0f);
    assert(inverse.elements[1] == 1.5f);
    assert(inverse.elements[2] == 1.0f);
    assert(inverse.elements[3] == -0.5f);

    CM_Vector2F32 vector = {2.0f, 3.0f};
    CM_Vector2F32 transformed =
        CM_Matrix2_MultiplyVectorF32(a, vector);

    assert(transformed.x == 8.0f);
    assert(transformed.y == 18.0f);

    CM_Matrix2F32 singular = CM_Matrix2_ZeroF32();
    CM_Matrix2F32 singularInverse =
        CM_Matrix2_InverseF32(singular);

    for (size_t i = 0; i < 4; ++i)
        assert(singularInverse.elements[i] == 0.0f);
}

static void TestMatrix2F64(void)
{
    CM_Matrix2F64 a = {
        .elements = {1.0, 3.0, 2.0, 4.0}
    };

    CM_Matrix2F64 b = {
        .elements = {5.0, 7.0, 6.0, 8.0}
    };

    CM_Matrix2F64 zero = CM_Matrix2_ZeroF64();
    CM_Matrix2F64 identity = CM_Matrix2_IdentityF64();

    for (size_t i = 0; i < 4; ++i)
        assert(zero.elements[i] == 0.0);

    assert(identity.elements[0] == 1.0);
    assert(identity.elements[3] == 1.0);
    assert(identity.elements[1] == 0.0);
    assert(identity.elements[2] == 0.0);

    CM_Matrix2F64 sum = CM_Matrix2_AddF64(a, b);
    assert(sum.elements[0] == 6.0);
    assert(sum.elements[3] == 12.0);

    CM_Matrix2F64 difference = CM_Matrix2_SubtractF64(b, a);
    assert(difference.elements[0] == 4.0);
    assert(difference.elements[3] == 4.0);

    CM_Matrix2F64 scaled = CM_Matrix2_MultiplyScalarF64(a, 2.0);
    assert(scaled.elements[0] == 2.0);
    assert(scaled.elements[3] == 8.0);

    CM_Matrix2F64 product = CM_Matrix2_MultiplyF64(a, b);
    assert(product.elements[0] == 19.0);
    assert(product.elements[1] == 43.0);
    assert(product.elements[2] == 22.0);
    assert(product.elements[3] == 50.0);

    CM_Matrix2F64 transposed = CM_Matrix2_TransposeF64(a);
    assert(transposed.elements[1] == 2.0);
    assert(transposed.elements[2] == 3.0);

    assert(CM_Matrix2_DeterminantF64(a) == -2.0);

    CM_Matrix2F64 inverse = CM_Matrix2_InverseF64(a);
    assert(inverse.elements[0] == -2.0);
    assert(inverse.elements[1] == 1.5);
    assert(inverse.elements[2] == 1.0);
    assert(inverse.elements[3] == -0.5);

    CM_Vector2F64 vector = {2.0, 3.0};
    CM_Vector2F64 transformed =
        CM_Matrix2_MultiplyVectorF64(a, vector);

    assert(transformed.x == 8.0);
    assert(transformed.y == 18.0);

    CM_Matrix2F64 singular = CM_Matrix2_ZeroF64();
    CM_Matrix2F64 singularInverse =
        CM_Matrix2_InverseF64(singular);

    for (size_t i = 0; i < 4; ++i)
        assert(singularInverse.elements[i] == 0.0);
}

static void TestMatrix3F32(void)
{
    CM_Matrix3F32 a = {
        .elements = {
            1.0f, 0.0f, 5.0f,
            2.0f, 1.0f, 6.0f,
            3.0f, 4.0f, 0.0f
        }
    };

    CM_Matrix3F32 diagonal = {
        .elements = {
            2.0f, 0.0f, 0.0f,
            0.0f, 3.0f, 0.0f,
            0.0f, 0.0f, 4.0f
        }
    };

    CM_Matrix3F32 zero = CM_Matrix3_ZeroF32();
    CM_Matrix3F32 identity = CM_Matrix3_IdentityF32();

    for (size_t i = 0; i < 9; ++i)
        assert(zero.elements[i] == 0.0f);

    assert(identity.elements[0] == 1.0f);
    assert(identity.elements[4] == 1.0f);
    assert(identity.elements[8] == 1.0f);

    assert(identity.elements[1] == 0.0f);
    assert(identity.elements[3] == 0.0f);

    CM_Matrix3F32 sum = CM_Matrix3_AddF32(a, diagonal);
    assert(sum.elements[0] == 3.0f);
    assert(sum.elements[4] == 4.0f);

    CM_Matrix3F32 difference =
        CM_Matrix3_SubtractF32(a, diagonal);

    assert(difference.elements[0] == -1.0f);
    assert(difference.elements[4] == -2.0f);

    CM_Matrix3F32 scaled =
        CM_Matrix3_MultiplyScalarF32(a, 2.0f);

    assert(scaled.elements[0] == 2.0f);
    assert(scaled.elements[4] == 2.0f);
    assert(scaled.elements[8] == 0.0f);

    CM_Matrix3F32 product =
        CM_Matrix3_MultiplyF32(a, diagonal);

    assert(product.elements[0] == 2.0f);
    assert(product.elements[1] == 0.0f);
    assert(product.elements[2] == 10.0f);
    assert(product.elements[3] == 6.0f);
    assert(product.elements[4] == 3.0f);
    assert(product.elements[5] == 18.0f);
    assert(product.elements[6] == 12.0f);
    assert(product.elements[7] == 16.0f);
    assert(product.elements[8] == 0.0f);

    CM_Matrix3F32 transposed =
        CM_Matrix3_TransposeF32(a);

    assert(transposed.elements[1] == 2.0f);
    assert(transposed.elements[3] == 0.0f);
    assert(transposed.elements[6] == 5.0f);

    assert(CM_Matrix3_DeterminantF32(a) == 1.0f);

    CM_Matrix3F32 inverse = CM_Matrix3_InverseF32(a);

    assert(inverse.elements[0] == -24.0f);
    assert(inverse.elements[1] == 20.0f);
    assert(inverse.elements[2] == -5.0f);
    assert(inverse.elements[3] == 18.0f);
    assert(inverse.elements[4] == -15.0f);
    assert(inverse.elements[5] == 4.0f);
    assert(inverse.elements[6] == 5.0f);
    assert(inverse.elements[7] == -4.0f);
    assert(inverse.elements[8] == 1.0f);

    CM_Vector3F32 vector = {1.0f, 2.0f, 3.0f};

    CM_Vector3F32 transformed =
        CM_Matrix3_MultiplyVectorF32(a, vector);

    assert(transformed.x == 14.0f);
    assert(transformed.y == 14.0f);
    assert(transformed.z == 17.0f);

    CM_Matrix3F32 singular = CM_Matrix3_ZeroF32();

    CM_Matrix3F32 singularInverse =
        CM_Matrix3_InverseF32(singular);

    for (size_t i = 0; i < 9; ++i)
        assert(singularInverse.elements[i] == 0.0f);
}

static void TestMatrix3F64(void)
{
    CM_Matrix3F64 a = {
        .elements = {
            1.0, 0.0, 5.0,
            2.0, 1.0, 6.0,
            3.0, 4.0, 0.0
        }
    };

    CM_Matrix3F64 diagonal = {
        .elements = {
            2.0, 0.0, 0.0,
            0.0, 3.0, 0.0,
            0.0, 0.0, 4.0
        }
    };

    CM_Matrix3F64 zero = CM_Matrix3_ZeroF64();
    CM_Matrix3F64 identity = CM_Matrix3_IdentityF64();

    for (size_t i = 0; i < 9; ++i)
        assert(zero.elements[i] == 0.0);

    assert(identity.elements[0] == 1.0);
    assert(identity.elements[4] == 1.0);
    assert(identity.elements[8] == 1.0);

    assert(identity.elements[1] == 0.0);
    assert(identity.elements[3] == 0.0);

    CM_Matrix3F64 sum = CM_Matrix3_AddF64(a, diagonal);
    assert(sum.elements[0] == 3.0);
    assert(sum.elements[4] == 4.0);

    CM_Matrix3F64 difference =
        CM_Matrix3_SubtractF64(a, diagonal);

    assert(difference.elements[0] == -1.0);
    assert(difference.elements[4] == -2.0);

    CM_Matrix3F64 scaled =
        CM_Matrix3_MultiplyScalarF64(a, 2.0);

    assert(scaled.elements[0] == 2.0);
    assert(scaled.elements[4] == 2.0);
    assert(scaled.elements[8] == 0.0);

    CM_Matrix3F64 product =
        CM_Matrix3_MultiplyF64(a, diagonal);

    assert(product.elements[0] == 2.0);
    assert(product.elements[1] == 0.0);
    assert(product.elements[2] == 10.0);
    assert(product.elements[3] == 6.0);
    assert(product.elements[4] == 3.0);
    assert(product.elements[5] == 18.0);
    assert(product.elements[6] == 12.0);
    assert(product.elements[7] == 16.0);
    assert(product.elements[8] == 0.0);

    CM_Matrix3F64 transposed =
        CM_Matrix3_TransposeF64(a);

    assert(transposed.elements[1] == 2.0);
    assert(transposed.elements[3] == 0.0);
    assert(transposed.elements[6] == 5.0);

    assert(CM_Matrix3_DeterminantF64(a) == 1.0);

    CM_Matrix3F64 inverse = CM_Matrix3_InverseF64(a);

    assert(inverse.elements[0] == -24.0);
    assert(inverse.elements[1] == 20.0);
    assert(inverse.elements[2] == -5.0);
    assert(inverse.elements[3] == 18.0);
    assert(inverse.elements[4] == -15.0);
    assert(inverse.elements[5] == 4.0);
    assert(inverse.elements[6] == 5.0);
    assert(inverse.elements[7] == -4.0);
    assert(inverse.elements[8] == 1.0);

    CM_Vector3F64 vector = {1.0, 2.0, 3.0};

    CM_Vector3F64 transformed =
        CM_Matrix3_MultiplyVectorF64(a, vector);

    assert(transformed.x == 14.0);
    assert(transformed.y == 14.0);
    assert(transformed.z == 17.0);

    CM_Matrix3F64 singular = CM_Matrix3_ZeroF64();

    CM_Matrix3F64 singularInverse =
        CM_Matrix3_InverseF64(singular);

    for (size_t i = 0; i < 9; ++i)
        assert(singularInverse.elements[i] == 0.0);
}

static void TestMatrix4F32(void)
{
    CM_Matrix4F32 a = {
        .elements = {
            1.0f, 2.0f, 3.0f, 4.0f,
            5.0f, 6.0f, 7.0f, 8.0f,
            9.0f, 10.0f, 11.0f, 12.0f,
            13.0f, 14.0f, 15.0f, 16.0f
        }
    };

    CM_Matrix4F32 b = {
        .elements = {
            2.0f, 3.0f, 4.0f, 5.0f,
            6.0f, 7.0f, 8.0f, 9.0f,
            10.0f, 11.0f, 12.0f, 13.0f,
            14.0f, 15.0f, 16.0f, 17.0f
        }
    };

    CM_Matrix4F32 zero = CM_Matrix4_ZeroF32();
    CM_Matrix4F32 identity = CM_Matrix4_IdentityF32();

    for (size_t i = 0; i < 16; ++i)
        assert(zero.elements[i] == 0.0f);

    for (size_t i = 0; i < 16; ++i)
    {
        const CM_Float32 expected =
            (i % 5 == 0) ? 1.0f : 0.0f;

        assert(identity.elements[i] == expected);
    }

    CM_Matrix4F32 sum = CM_Matrix4_AddF32(a, b);

    assert(sum.elements[0] == 3.0f);
    assert(sum.elements[5] == 13.0f);
    assert(sum.elements[15] == 33.0f);

    CM_Matrix4F32 difference =
        CM_Matrix4_SubtractF32(b, a);

    assert(difference.elements[0] == 1.0f);
    assert(difference.elements[5] == 1.0f);
    assert(difference.elements[15] == 1.0f);

    CM_Matrix4F32 scaled =
        CM_Matrix4_MultiplyScalarF32(a, 2.0f);

    assert(scaled.elements[0] == 2.0f);
    assert(scaled.elements[5] == 12.0f);
    assert(scaled.elements[15] == 32.0f);

    CM_Matrix4F32 product =
        CM_Matrix4_MultiplyF32(a, identity);

    for (size_t i = 0; i < 16; ++i)
        assert(product.elements[i] == a.elements[i]);

    CM_Matrix4F32 transposed =
        CM_Matrix4_TransposeF32(a);

    assert(transposed.elements[0] == 1.0f);
    assert(transposed.elements[1] == 5.0f);
    assert(transposed.elements[4] == 2.0f);
    assert(transposed.elements[10] == 11.0f);
    assert(transposed.elements[15] == 16.0f);

    CM_Matrix4F32 diagonal = {
        .elements = {
            2.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 3.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 4.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 5.0f
        }
    };

    assert(CM_Matrix4_DeterminantF32(diagonal) == 120.0f);

    CM_Matrix4F32 inverse =
        CM_Matrix4_InverseF32(diagonal);

    assert(fabsf(inverse.elements[0] - 0.5f) < 0.000001f);
    assert(fabsf(inverse.elements[5] - (1.0f / 3.0f)) < 0.000001f);
    assert(fabsf(inverse.elements[10] - 0.25f) < 0.000001f);
    assert(fabsf(inverse.elements[15] - 0.2f) < 0.000001f);

    CM_Matrix4F32 productCheck =
        CM_Matrix4_MultiplyF32(diagonal, inverse);

    for (size_t i = 0; i < 16; ++i)
    {
        const CM_Float32 expected =
            (i % 5 == 0) ? 1.0f : 0.0f;

        assert(fabsf(productCheck.elements[i] - expected) < 0.000001f);
    }

    CM_Vector4F32 vector = {
        1.0f, 2.0f, 3.0f, 4.0f
    };

    CM_Vector4F32 transformed =
        CM_Matrix4_MultiplyVectorF32(diagonal, vector);

    assert(transformed.x == 2.0f);
    assert(transformed.y == 6.0f);
    assert(transformed.z == 12.0f);
    assert(transformed.w == 20.0f);
}


static void TestMatrix4F64(void)
{
    CM_Matrix4F64 a = {
        .elements = {
            1.0, 2.0, 3.0, 4.0,
            5.0, 6.0, 7.0, 8.0,
            9.0, 10.0, 11.0, 12.0,
            13.0, 14.0, 15.0, 16.0
        }
    };

    CM_Matrix4F64 b = {
        .elements = {
            2.0, 3.0, 4.0, 5.0,
            6.0, 7.0, 8.0, 9.0,
            10.0, 11.0, 12.0, 13.0,
            14.0, 15.0, 16.0, 17.0
        }
    };

    CM_Matrix4F64 zero = CM_Matrix4_ZeroF64();
    CM_Matrix4F64 identity = CM_Matrix4_IdentityF64();

    for (size_t i = 0; i < 16; ++i)
        assert(zero.elements[i] == 0.0);

    for (size_t i = 0; i < 16; ++i)
    {
        const CM_Float64 expected =
            (i % 5 == 0) ? 1.0 : 0.0;

        assert(identity.elements[i] == expected);
    }

    CM_Matrix4F64 sum = CM_Matrix4_AddF64(a, b);

    assert(sum.elements[0] == 3.0);
    assert(sum.elements[5] == 13.0);
    assert(sum.elements[15] == 33.0);

    CM_Matrix4F64 difference =
        CM_Matrix4_SubtractF64(b, a);

    assert(difference.elements[0] == 1.0);
    assert(difference.elements[5] == 1.0);
    assert(difference.elements[15] == 1.0);

    CM_Matrix4F64 scaled =
        CM_Matrix4_MultiplyScalarF64(a, 2.0);

    assert(scaled.elements[0] == 2.0);
    assert(scaled.elements[5] == 12.0);
    assert(scaled.elements[15] == 32.0);

    CM_Matrix4F64 product =
        CM_Matrix4_MultiplyF64(a, identity);

    for (size_t i = 0; i < 16; ++i)
        assert(product.elements[i] == a.elements[i]);

    CM_Matrix4F64 transposed =
        CM_Matrix4_TransposeF64(a);

    assert(transposed.elements[0] == 1.0);
    assert(transposed.elements[1] == 5.0);
    assert(transposed.elements[4] == 2.0);
    assert(transposed.elements[10] == 11.0);
    assert(transposed.elements[15] == 16.0);

    CM_Matrix4F64 diagonal = {
        .elements = {
            2.0, 0.0, 0.0, 0.0,
            0.0, 3.0, 0.0, 0.0,
            0.0, 0.0, 4.0, 0.0,
            0.0, 0.0, 0.0, 5.0
        }
    };

    assert(CM_Matrix4_DeterminantF64(diagonal) == 120.0);

    CM_Matrix4F64 inverse =
        CM_Matrix4_InverseF64(diagonal);

    assert(fabs(inverse.elements[0] - 0.5) < 0.000001);
    assert(fabs(inverse.elements[5] - (1.0 / 3.0)) < 0.000001);
    assert(fabs(inverse.elements[10] - 0.25) < 0.000001);
    assert(fabs(inverse.elements[15] - 0.2) < 0.000001);

    CM_Matrix4F64 productCheck =
        CM_Matrix4_MultiplyF64(diagonal, inverse);

    for (size_t i = 0; i < 16; ++i)
    {
        const CM_Float64 expected =
            (i % 5 == 0) ? 1.0 : 0.0;

        assert(fabs(productCheck.elements[i] - expected) < 0.000000000001);
    }

    CM_Vector4F64 vector = {
        1.0, 2.0, 3.0, 4.0
    };

    CM_Vector4F64 transformed =
        CM_Matrix4_MultiplyVectorF64(diagonal, vector);

    assert(transformed.x == 2.0);
    assert(transformed.y == 6.0);
    assert(transformed.z == 12.0);
    assert(transformed.w == 20.0);
}

int main(void)
{
    TestMatrix2F32();
    TestMatrix2F64();

    TestMatrix3F32();
    TestMatrix3F64();

    TestMatrix4F32();
    TestMatrix4F64();

    return 0;
}
