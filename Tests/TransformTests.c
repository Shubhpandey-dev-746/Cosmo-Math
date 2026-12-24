
#include "CosmoMath/Transform/Transform.h"

#include <math.h>
#include <stdio.h>
#include <float.h>

#define CHECK(condition, code) \
    do { if (!(condition)) return (code); } while (0)

static bool NearF32(CM_Float32 a, CM_Float32 b)
{
    return fabsf(a - b) <= 1.0e-4f;
}

static bool NearF64(CM_Float64 a, CM_Float64 b)
{
    return fabs(a - b) <= 1.0e-10;
}

/* ============================================================
 * Transform 2D F32
 * ============================================================ */

static int TestTransform2F32(void)
{
    CM_Transform2F32 identity = CM_Transform2_IdentityF32();

    CHECK(CM_Transform2_IsValidF32(identity), 1);
    CHECK(NearF32(identity.position.x, 0.0f), 2);
    CHECK(NearF32(identity.position.y, 0.0f), 3);
    CHECK(NearF32(identity.rotation, 0.0f), 4);
    CHECK(NearF32(identity.scale.x, 1.0f), 5);
    CHECK(NearF32(identity.scale.y, 1.0f), 6);

    /* Matrix */

    CM_Transform2F32 transform = {
        .position = {10.0f, 20.0f},
        .rotation = 1.57079632679f,
        .scale = {2.0f, 3.0f}
    };

    CM_Matrix3F32 matrix;

    CHECK(CM_Transform2_ToMatrixF32(transform, &matrix), 7);

    CHECK(NearF32(matrix.elements[6], 10.0f), 8);
    CHECK(NearF32(matrix.elements[7], 20.0f), 9);
    CHECK(NearF32(matrix.elements[8], 1.0f), 10);

    /* Point */

    CM_Vector2F32 point = {1.0f, 2.0f};
    CM_Vector2F32 result;

    CHECK(CM_Transform2_TransformPointF32(
        transform, point, &result), 11);

    CHECK(NearF32(result.x, 4.0f), 12);
    CHECK(NearF32(result.y, 22.0f), 13);

    /* Direction must ignore translation */

    CM_Vector2F32 direction = {1.0f, 2.0f};

    CHECK(CM_Transform2_TransformDirectionF32(
        transform, direction, &result), 14);

    CHECK(NearF32(result.x, -6.0f), 15);
    CHECK(NearF32(result.y, 2.0f), 16);

    /* Composition */

    CM_Transform2F32 parent = {
        .position = {10.0f, 20.0f},
        .rotation = 0.0f,
        .scale = {2.0f, 2.0f}
    };

    CM_Transform2F32 local = {
        .position = {1.0f, 2.0f},
        .rotation = 0.0f,
        .scale = {3.0f, 4.0f}
    };

    CM_Transform2F32 combined;

    CHECK(CM_Transform2_CombineF32(
        parent, local, &combined), 17);

    CHECK(NearF32(combined.position.x, 12.0f), 18);
    CHECK(NearF32(combined.position.y, 24.0f), 19);
    CHECK(NearF32(combined.scale.x, 6.0f), 20);
    CHECK(NearF32(combined.scale.y, 8.0f), 21);

    /* Inverse */

    CM_Transform2F32 invertible = {
        .position = {5.0f, -3.0f},
        .rotation = 0.0f,
        .scale = {2.0f, 4.0f}
    };

    CM_Transform2F32 inverse;

    CHECK(CM_Transform2_InverseF32(invertible, &inverse), 22);

    CM_Transform2F32 roundTrip;

    CHECK(CM_Transform2_CombineF32(
        invertible, inverse, &roundTrip), 23);

    CHECK(NearF32(roundTrip.position.x, 0.0f), 24);
    CHECK(NearF32(roundTrip.position.y, 0.0f), 25);
    CHECK(NearF32(roundTrip.scale.x, 1.0f), 26);
    CHECK(NearF32(roundTrip.scale.y, 1.0f), 27);

    /* Matrix inverse residual */

    CM_Matrix3F32 originalMatrix;
    CM_Matrix3F32 inverseMatrix;
    CM_Matrix3F32 identityMatrix;

    CHECK(CM_Transform2_ToMatrixF32(
        invertible, &originalMatrix), 305);

    CHECK(CM_Transform2_ToMatrixF32(
        inverse, &inverseMatrix), 306);

    identityMatrix = CM_Matrix3_MultiplyF32(originalMatrix, inverseMatrix);

    CM_Matrix3F32 expectedIdentity =
        CM_Matrix3_IdentityF32();

    for (int i = 0; i < 9; ++i)
    {
        if (!NearF32(
            identityMatrix.elements[i],
            expectedIdentity.elements[i]))
        {
            printf(
                "Residual mismatch [%d]: actual=%g expected=%g\n",
                i,
                (double)identityMatrix.elements[i],
                (double)expectedIdentity.elements[i]);

            return 308;
        }
    }

    /* Invalid zero-scale inverse */

    invertible.scale.x = 0.0f;

    inverse.position.x = 123.0f;

    CHECK(!CM_Transform2_InverseF32(invertible, &inverse), 28);
    CHECK(NearF32(inverse.position.x, 123.0f), 29);

    /* Small but invertible scale */

    CM_Transform2F32 smallScale = {
        .position = {0.0f, 0.0f},
        .rotation = 0.0f,
        .scale = {1.0e-20f, 1.0f}
    };

    CM_Transform2F32 smallInverse;

    CHECK(CM_Transform2_InverseF32(
        smallScale, &smallInverse), 300);

    CHECK(
        smallInverse.scale.x > 9.9e19f &&
        smallInverse.scale.x < 1.01e20f,
        301);

    CM_Transform2F32 smallRoundTrip;

    CHECK(CM_Transform2_CombineF32(
        smallScale, smallInverse, &smallRoundTrip), 302);

    CHECK(NearF32(smallRoundTrip.scale.x, 1.0f), 303);
    CHECK(NearF32(smallRoundTrip.scale.y, 1.0f), 304);

    /* Rotated small uniform scale */

    CM_Transform2F32 rotatedSmall = {
        .position = {0.0f, 0.0f},
        .rotation = 0.7853981633974483f,
        .scale = {1.0e-20f, 1.0e-20f}
    };

    CHECK(CM_Transform2_InverseF32(
        rotatedSmall, &inverse), 380);

    CHECK(CM_Transform2_CombineF32(
        rotatedSmall, inverse, &roundTrip), 381);

    CHECK(NearF32(roundTrip.scale.x, 1.0f), 382);
    CHECK(NearF32(roundTrip.scale.y, 1.0f), 383);

    /* Invalid transform: NaN */

    CM_Transform2F32 invalid = CM_Transform2_IdentityF32();
    invalid.position.x = NAN;

    CHECK(!CM_Transform2_IsValidF32(invalid), 55);

    CM_Matrix3F32 invalidMatrix;

    CHECK(!CM_Transform2_ToMatrixF32(invalid, &invalidMatrix), 56);

    /* Null output pointers */

    CHECK(!CM_Transform2_ToMatrixF32(identity, NULL), 57);
    CHECK(!CM_Transform2_TransformPointF32(
        identity, point, NULL), 58);
    CHECK(!CM_Transform2_TransformDirectionF32(
        identity, direction, NULL), 59);
    CHECK(!CM_Transform2_CombineF32(
        identity, identity, NULL), 60);
    CHECK(!CM_Transform2_InverseF32(identity, NULL), 61);

    /* Infinite scale */

    invalid = identity;
    invalid.scale.y = INFINITY;

    CHECK(!CM_Transform2_IsValidF32(invalid), 62);

    /* F32 numerical overflow and output preservation */

    CM_Transform2F32 extreme = CM_Transform2_IdentityF32();
    extreme.scale.x = 3.0e38f;

    result = (CM_Vector2F32){123.0f, 456.0f};

    CHECK(!CM_Transform2_TransformPointF32(
        extreme, (CM_Vector2F32){2.0f, 1.0f}, &result), 71);
    CHECK(NearF32(result.x, 123.0f), 72);
    CHECK(NearF32(result.y, 456.0f), 73);

    result = (CM_Vector2F32){123.0f, 456.0f};

    CHECK(!CM_Transform2_TransformDirectionF32(
        extreme, (CM_Vector2F32){2.0f, 1.0f}, &result), 74);
    CHECK(NearF32(result.x, 123.0f), 75);
    CHECK(NearF32(result.y, 456.0f), 76);

    CM_Transform2F32 extremeParent = CM_Transform2_IdentityF32();
    CM_Transform2F32 extremeLocal = CM_Transform2_IdentityF32();

    extremeParent.position.x = 3.0e38f;
    extremeLocal.position.x = 3.0e38f;

    combined = (CM_Transform2F32){
        .position = {123.0f, 456.0f},
        .rotation = 0.0f,
        .scale = {789.0f, 987.0f}
    };

    CHECK(!CM_Transform2_CombineF32(
        extremeParent, extremeLocal, &combined), 77);
    CHECK(NearF32(combined.position.x, 123.0f), 78);

    extreme = CM_Transform2_IdentityF32();
    extreme.scale.x = 1.0e-39f;

    inverse = (CM_Transform2F32){
        .position = {123.0f, 456.0f},
        .rotation = 0.0f,
        .scale = {789.0f, 987.0f}
    };

    CHECK(!CM_Transform2_InverseF32(extreme, &inverse), 79);
    CHECK(NearF32(inverse.position.x, 123.0f), 80);
    CHECK(NearF32(inverse.scale.x, 789.0f), 81);

    return 0;
}

/* ============================================================
 * Transform 2D F64
 * ============================================================ */

static int TestTransform2F64(void)
{
    CM_Transform2F64 identity = CM_Transform2_IdentityF64();

    CHECK(CM_Transform2_IsValidF64(identity), 30);
    CHECK(NearF64(identity.scale.x, 1.0), 31);
    CHECK(NearF64(identity.scale.y, 1.0), 32);

    CM_Transform2F64 transform = {
        .position = {10.0, 20.0},
        .rotation = 1.5707963267948966,
        .scale = {2.0, 3.0}
    };

    CM_Matrix3F64 matrix;

    CHECK(CM_Transform2_ToMatrixF64(transform, &matrix), 33);
    CHECK(NearF64(matrix.elements[6], 10.0), 34);
    CHECK(NearF64(matrix.elements[7], 20.0), 35);

    CM_Vector2F64 point = {1.0, 2.0};
    CM_Vector2F64 result;

    CHECK(CM_Transform2_TransformPointF64(
        transform, point, &result), 36);

    CHECK(NearF64(result.x, 4.0), 37);
    CHECK(NearF64(result.y, 22.0), 38);

    CM_Vector2F64 direction = {1.0, 2.0};

    CHECK(CM_Transform2_TransformDirectionF64(
        transform, direction, &result), 39);

    CHECK(NearF64(result.x, -6.0), 40);
    CHECK(NearF64(result.y, 2.0), 41);

    /* Composition */

    CM_Transform2F64 parent = {
        .position = {10.0, 20.0},
        .rotation = 0.0,
        .scale = {2.0, 2.0}
    };

    CM_Transform2F64 local = {
        .position = {1.0, 2.0},
        .rotation = 0.0,
        .scale = {3.0, 4.0}
    };

    CM_Transform2F64 combined;

    CHECK(CM_Transform2_CombineF64(
        parent, local, &combined), 42);

    CHECK(NearF64(combined.position.x, 12.0), 43);
    CHECK(NearF64(combined.position.y, 24.0), 44);
    CHECK(NearF64(combined.scale.x, 6.0), 45);
    CHECK(NearF64(combined.scale.y, 8.0), 46);

    /* Inverse */

    CM_Transform2F64 invertible = {
        .position = {5.0, -3.0},
        .rotation = 0.0,
        .scale = {2.0, 4.0}
    };

    CM_Transform2F64 inverse;

    CHECK(CM_Transform2_InverseF64(
        invertible, &inverse), 47);

    CM_Transform2F64 roundTrip;

    CHECK(CM_Transform2_CombineF64(
        invertible, inverse, &roundTrip), 48);

    CHECK(NearF64(roundTrip.position.x, 0.0), 49);
    CHECK(NearF64(roundTrip.position.y, 0.0), 50);
    CHECK(NearF64(roundTrip.scale.x, 1.0), 51);
    CHECK(NearF64(roundTrip.scale.y, 1.0), 52);

    /* Matrix inverse residual */

    CM_Matrix3F64 originalMatrix;
    CM_Matrix3F64 inverseMatrix;
    CM_Matrix3F64 identityMatrix;

    CHECK(CM_Transform2_ToMatrixF64(
        invertible, &originalMatrix), 394);

    CHECK(CM_Transform2_ToMatrixF64(
        inverse, &inverseMatrix), 395);

    identityMatrix = CM_Matrix3_MultiplyF64(
        originalMatrix,
        inverseMatrix);

    CM_Matrix3F64 expectedIdentity =
        CM_Matrix3_IdentityF64();

    for (int i = 0; i < 9; ++i)
    {
        CHECK(NearF64(
            identityMatrix.elements[i],
            expectedIdentity.elements[i]), 396);
    }

    /* Invalid zero-scale inverse */

    invertible.scale.x = 0.0;
    inverse.position.x = 123.0;

    CHECK(!CM_Transform2_InverseF64(invertible, &inverse), 53);
    CHECK(NearF64(inverse.position.x, 123.0), 54);

    /* Small but invertible scale */

    CM_Transform2F64 smallScale = {
        .position = {0.0, 0.0},
        .rotation = 0.0,
        .scale = {1.0e-200, 1.0}
    };

    CM_Transform2F64 smallInverse;

    CHECK(CM_Transform2_InverseF64(
        smallScale, &smallInverse), 310);

    CHECK(
        smallInverse.scale.x > 9.9e199 &&
        smallInverse.scale.x < 1.01e200,
        311);

    CM_Transform2F64 smallRoundTrip;

    CHECK(CM_Transform2_CombineF64(
        smallScale, smallInverse, &smallRoundTrip), 312);

    CHECK(NearF64(smallRoundTrip.scale.x, 1.0), 313);
    CHECK(NearF64(smallRoundTrip.scale.y, 1.0), 314);

    /* Rotated small uniform scale */

    CM_Transform2F64 rotatedSmall = {
        .position = {0.0, 0.0},
        .rotation = 0.7853981633974483,
        .scale = {1.0e-200, 1.0e-200}
    };

    CHECK(CM_Transform2_InverseF64(
        rotatedSmall, &inverse), 390);

    CHECK(CM_Transform2_CombineF64(
        rotatedSmall, inverse, &roundTrip), 391);

    CHECK(NearF64(roundTrip.scale.x, 1.0), 392);
    CHECK(NearF64(roundTrip.scale.y, 1.0), 393);

    /* Invalid transform: NaN */

    CM_Transform2F64 invalid = CM_Transform2_IdentityF64();
    invalid.position.x = NAN;

    CHECK(!CM_Transform2_IsValidF64(invalid), 63);

    CM_Matrix3F64 invalidMatrix;

    CHECK(!CM_Transform2_ToMatrixF64(invalid, &invalidMatrix), 64);

    /* Null output pointers */

    CHECK(!CM_Transform2_ToMatrixF64(identity, NULL), 65);
    CHECK(!CM_Transform2_TransformPointF64(
        identity, point, NULL), 66);
    CHECK(!CM_Transform2_TransformDirectionF64(
        identity, direction, NULL), 67);
    CHECK(!CM_Transform2_CombineF64(
        identity, identity, NULL), 68);
    CHECK(!CM_Transform2_InverseF64(identity, NULL), 69);

    /* Infinite scale */

    invalid = identity;
    invalid.scale.y = INFINITY;

    CHECK(!CM_Transform2_IsValidF64(invalid), 70);

    /* F64 numerical overflow and output preservation */

    CM_Transform2F64 extreme = CM_Transform2_IdentityF64();
    extreme.scale.x = 1.0e308;

    result = (CM_Vector2F64){123.0, 456.0};

    CHECK(!CM_Transform2_TransformPointF64(
        extreme, (CM_Vector2F64){2.0, 1.0}, &result), 82);
    CHECK(NearF64(result.x, 123.0), 83);
    CHECK(NearF64(result.y, 456.0), 84);

    result = (CM_Vector2F64){123.0, 456.0};

    CHECK(!CM_Transform2_TransformDirectionF64(
        extreme, (CM_Vector2F64){2.0, 1.0}, &result), 85);
    CHECK(NearF64(result.x, 123.0), 86);
    CHECK(NearF64(result.y, 456.0), 87);

    CM_Transform2F64 extremeParent = CM_Transform2_IdentityF64();
    CM_Transform2F64 extremeLocal = CM_Transform2_IdentityF64();

    extremeParent.position.x = 1.0e308;
    extremeLocal.position.x = 1.0e308;

    combined = (CM_Transform2F64){
        .position = {123.0, 456.0},
        .rotation = 0.0,
        .scale = {789.0, 987.0}
    };

    CHECK(!CM_Transform2_CombineF64(
        extremeParent, extremeLocal, &combined), 88);
    CHECK(NearF64(combined.position.x, 123.0), 89);

    extreme = CM_Transform2_IdentityF64();
    extreme.scale.x = 1.0e-309;

    inverse = (CM_Transform2F64){
        .position = {123.0, 456.0},
        .rotation = 0.0,
        .scale = {789.0, 987.0}
    };

    CHECK(!CM_Transform2_InverseF64(extreme, &inverse), 90);
    CHECK(NearF64(inverse.position.x, 123.0), 91);
    CHECK(NearF64(inverse.scale.x, 789.0), 92);

    return 0;
}


/* ============================================================
 * Transform3D F32 Tests
 * ============================================================ */

static int TestTransform3F32(void)
{
    /* Identity */

    CM_Transform3F32 identity = CM_Transform3_IdentityF32();

    CHECK(CM_Transform3_IsValidF32(identity), 100);

    CHECK(NearF32(identity.position.x, 0.0f), 101);
    CHECK(NearF32(identity.rotation.w, 1.0f), 102);
    CHECK(NearF32(identity.scale.x, 1.0f), 103);

    /* Rotation: 90 degrees around Z */

    const CM_Float32 half = 0.7071067811865475f;

    CM_Transform3F32 transform = {
        .position = {10.0f, 20.0f, 30.0f},
        .rotation = {0.0f, 0.0f, half, half},
        .scale = {2.0f, 3.0f, 4.0f}
    };

    CHECK(CM_Transform3_IsValidF32(transform), 104);

    /* Matrix */

    CM_Matrix4F32 matrix;

    CHECK(CM_Transform3_ToMatrixF32(transform, &matrix), 105);

    CHECK(NearF32(matrix.elements[12], 10.0f), 106);
    CHECK(NearF32(matrix.elements[13], 20.0f), 107);
    CHECK(NearF32(matrix.elements[14], 30.0f), 108);

    /* Point */

    CM_Vector3F32 point = {1.0f, 2.0f, 3.0f};
    CM_Vector3F32 result;

    CHECK(CM_Transform3_TransformPointF32(
        transform, point, &result), 109);

    CHECK(NearF32(result.x, 4.0f), 110);
    CHECK(NearF32(result.y, 22.0f), 111);
    CHECK(NearF32(result.z, 42.0f), 112);

    /* Direction: translation must not apply */

    CM_Vector3F32 direction = {1.0f, 2.0f, 3.0f};

    CHECK(CM_Transform3_TransformDirectionF32(
        transform, direction, &result), 113);

    CHECK(NearF32(result.x, -6.0f), 114);
    CHECK(NearF32(result.y, 2.0f), 115);
    CHECK(NearF32(result.z, 12.0f), 116);

    /* Composition */

    CM_Transform3F32 parent = {
        .position = {10.0f, 20.0f, 30.0f},
        .rotation = {0.0f, 0.0f, 0.0f, 1.0f},
        .scale = {2.0f, 2.0f, 2.0f}
    };

    CM_Transform3F32 local = {
        .position = {1.0f, 2.0f, 3.0f},
        .rotation = {0.0f, 0.0f, 0.0f, 1.0f},
        .scale = {3.0f, 4.0f, 5.0f}
    };

    CM_Transform3F32 combined;

    CHECK(CM_Transform3_CombineF32(
        parent, local, &combined), 117);

    CHECK(NearF32(combined.position.x, 12.0f), 118);
    CHECK(NearF32(combined.position.y, 24.0f), 119);
    CHECK(NearF32(combined.position.z, 36.0f), 120);

    CHECK(NearF32(combined.scale.x, 6.0f), 121);
    CHECK(NearF32(combined.scale.y, 8.0f), 122);
    CHECK(NearF32(combined.scale.z, 10.0f), 123);

    /* Negative scale / reflection */

    CM_Transform3F32 reflected = {
        .position = {3.0f, -2.0f, 5.0f},
        .rotation = {0.0f, 0.0f, 0.0f, 1.0f},
        .scale = {-2.0f, 3.0f, 4.0f}
    };

    CM_Transform3F32 reflectedResult;

    CM_Matrix4F32 reflectedMatrix;
    CM_Matrix4F32 reconstructedMatrix;

    CHECK(CM_Transform3_ToMatrixF32(
        reflected, &reflectedMatrix), 146);

    CHECK(CM_Transform3_CombineF32(
        identity, reflected, &reflectedResult), 147);

    CHECK(CM_Transform3_ToMatrixF32(
        reflectedResult, &reconstructedMatrix), 148);

    for (int i = 0; i < 16; ++i)
    {
        CHECK(NearF32(
            reflectedMatrix.elements[i],
            reconstructedMatrix.elements[i]), 149);
    }

    /* Inverse and round-trip */

    CM_Transform3F32 invertible = {
        .position = {5.0f, -3.0f, 2.0f},
        .rotation = {0.0f, 0.0f, 0.0f, 1.0f},
        .scale = {2.0f, 4.0f, 8.0f}
    };

    CM_Transform3F32 inverse;
    CM_Transform3F32 roundTrip;

    CHECK(CM_Transform3_InverseF32(
        invertible, &inverse), 124);

    CHECK(CM_Transform3_CombineF32(
        invertible, inverse, &roundTrip), 125);

    CHECK(NearF32(roundTrip.position.x, 0.0f), 126);
    CHECK(NearF32(roundTrip.position.y, 0.0f), 127);
    CHECK(NearF32(roundTrip.position.z, 0.0f), 128);

    CHECK(NearF32(roundTrip.scale.x, 1.0f), 129);
    CHECK(NearF32(roundTrip.scale.y, 1.0f), 130);
    CHECK(NearF32(roundTrip.scale.z, 1.0f), 131);

    /* Small but invertible scale */

    CM_Transform3F32 smallScale = {
        .position = {0.0f, 0.0f, 0.0f},
        .rotation = {0.0f, 0.0f, 0.0f, 1.0f},
        .scale = {1.0e-20f, 1.0f, 1.0f}
    };

    CHECK(CM_Transform3_InverseF32(
        smallScale, &inverse), 320);

    CHECK(
        inverse.scale.x > 9.9e19f &&
        inverse.scale.x < 1.01e20f,
        321);

    CHECK(CM_Transform3_CombineF32(
        smallScale, inverse, &roundTrip), 322);

    CHECK(NearF32(roundTrip.scale.x, 1.0f), 323);
    CHECK(NearF32(roundTrip.scale.y, 1.0f), 324);
    CHECK(NearF32(roundTrip.scale.z, 1.0f), 325);

    /* Rotated small uniform scale */

    CM_Transform3F32 rotatedSmall = {
        .position = {0.0f, 0.0f, 0.0f},
        .rotation = {
            0.0f,
            0.0f,
            0.3826834324f,
            0.9238795325f
        },
        .scale = {1.0e-20f, 1.0e-20f, 1.0e-20f}
    };

    CHECK(CM_Transform3_InverseF32(
        rotatedSmall, &inverse), 360);

    CHECK(CM_Transform3_CombineF32(
        rotatedSmall, inverse, &roundTrip), 361);

    CHECK(NearF32(roundTrip.scale.x, 1.0f), 362);
    CHECK(NearF32(roundTrip.scale.y, 1.0f), 363);
    CHECK(NearF32(roundTrip.scale.z, 1.0f), 364);

    /* Ill-conditioned scale */

    CM_Transform3F32 illConditioned = {
        .position = {0.0f, 0.0f, 0.0f},
        .rotation = {0.0f, 0.0f, 0.0f, 1.0f},
        .scale = {1.0e-12f, 1.0f, 1.0e12f}
    };

    CHECK(CM_Transform3_InverseF32(
        illConditioned, &inverse), 340);

    CHECK(NearF32(inverse.scale.x, 1.0e12f), 341);
    CHECK(NearF32(inverse.scale.y, 1.0f), 342);
    CHECK(NearF32(inverse.scale.z, 1.0e-12f), 343);

    CHECK(CM_Transform3_CombineF32(
        illConditioned, inverse, &roundTrip), 344);

    CHECK(NearF32(roundTrip.scale.x, 1.0f), 345);
    CHECK(NearF32(roundTrip.scale.y, 1.0f), 346);
    CHECK(NearF32(roundTrip.scale.z, 1.0f), 347);

    /* Rotated inverse: uniform scale */

    CM_Transform3F32 rotatedUniform = {
        .position = {4.0f, -2.0f, 7.0f},
        .rotation = {
            0.0f,
            0.0f,
            0.3826834324f,
            0.9238795325f
        },
        .scale = {2.0f, 2.0f, 2.0f}
    };

    CHECK(CM_Transform3_InverseF32(
        rotatedUniform, &inverse), 170);

    CHECK(CM_Transform3_CombineF32(
        rotatedUniform, inverse, &roundTrip), 171);

    CHECK(CM_Transform3_ToMatrixF32(
        roundTrip, &reconstructedMatrix), 172);

    for (int i = 0; i < 16; ++i)
    {
        CHECK(NearF32(
            reconstructedMatrix.elements[i],
            CM_Matrix4_IdentityF32().elements[i]), 173);
    }

    /* Rotated inverse: non-uniform scale may introduce shear */

    CM_Transform3F32 rotatedNonUniform = rotatedUniform;
    rotatedNonUniform.scale = (CM_Vector3F32){2.0f, 3.0f, 4.0f};

    CHECK(!CM_Transform3_InverseF32(
        rotatedNonUniform, &inverse), 174);

    /* Zero scale is valid, but not invertible */

    CM_Transform3F32 zeroScale = identity;
    zeroScale.scale.x = 0.0f;

    CHECK(CM_Transform3_IsValidF32(zeroScale), 132);

    CHECK(CM_Transform3_ToMatrixF32(
        zeroScale, &matrix), 133);

    inverse.position.x = 123.0f;

    CHECK(!CM_Transform3_InverseF32(
        zeroScale, &inverse), 134);

    CHECK(NearF32(inverse.position.x, 123.0f), 135);

    /* Zero-scale composition */

    CM_Transform3F32 zeroScaleCases[] = {
        {
            .position = {1.0f, 2.0f, 3.0f},
            .rotation = {0.0f, 0.0f, 0.0f, 1.0f},
            .scale = {0.0f, 2.0f, 3.0f}
        },
        {
            .position = {1.0f, 2.0f, 3.0f},
            .rotation = {0.0f, 0.0f, 0.0f, 1.0f},
            .scale = {2.0f, 0.0f, 3.0f}
        },
        {
            .position = {1.0f, 2.0f, 3.0f},
            .rotation = {0.0f, 0.0f, 0.0f, 1.0f},
            .scale = {2.0f, 3.0f, 0.0f}
        }
    };

    for (int i = 0; i < 3; ++i)
    {
        CM_Matrix4F32 original;
        CM_Matrix4F32 reconstructed;

        CHECK(CM_Transform3_ToMatrixF32(
            zeroScaleCases[i], &original), 150 + i);

        CHECK(CM_Transform3_CombineF32(
            identity, zeroScaleCases[i], &combined), 153 + i);

        CHECK(CM_Transform3_ToMatrixF32(
            combined, &reconstructed), 156 + i);

        for (int j = 0; j < 16; ++j)
        {
            CHECK(NearF32(
                original.elements[j],
                reconstructed.elements[j]), 159 + i);
        }
    }

    /* Shear rejection */

    CM_Transform3F32 shearParent = {
        .position = {0.0f, 0.0f, 0.0f},
        .rotation = {0.0f, 0.0f, 0.0f, 1.0f},
        .scale = {2.0f, 1.0f, 1.0f}
    };

    CM_Transform3F32 shearLocal = {
        .position = {0.0f, 0.0f, 0.0f},
                .rotation = {
            0.0f,
            0.0f,
            0.3826834324f,
            0.9238795325f
        },
        .scale = {1.0f, 1.0f, 1.0f}
    };

    combined.position.x = 123.0f;

    CHECK(!CM_Transform3_CombineF32(
        shearParent, shearLocal, &combined), 136);

    CHECK(NearF32(combined.position.x, 123.0f), 137);

    /* Invalid quaternion */

    CM_Transform3F32 invalid = identity;
    invalid.rotation = (CM_QuaternionF32){0.0f, 0.0f, 0.0f, 0.0f};

    CHECK(!CM_Transform3_IsValidF32(invalid), 138);

    /* Non-finite input */

    invalid = identity;
    invalid.position.x = NAN;

    CHECK(!CM_Transform3_IsValidF32(invalid), 139);

    invalid = identity;
    invalid.scale.y = INFINITY;

    CHECK(!CM_Transform3_IsValidF32(invalid), 140);

    /* F32 output overflow and output preservation */

    CM_Transform3F32 overflowTransform = identity;
    overflowTransform.scale.x = 3.0e38f;

    CM_Vector3F32 overflowPoint = {2.0f, 0.0f, 0.0f};
    CM_Vector3F32 overflowDirection = {2.0f, 0.0f, 0.0f};

    CM_Vector3F32 preservedOutput = {
        123.0f, 456.0f, 789.0f
    };

    CHECK(!CM_Transform3_TransformPointF32(
        overflowTransform,
        overflowPoint,
        &preservedOutput), 146);

    CHECK(NearF32(preservedOutput.x, 123.0f), 147);
    CHECK(NearF32(preservedOutput.y, 456.0f), 148);
    CHECK(NearF32(preservedOutput.z, 789.0f), 149);

    CHECK(!CM_Transform3_TransformDirectionF32(
        overflowTransform,
        overflowDirection,
        &preservedOutput), 150);

    CHECK(NearF32(preservedOutput.x, 123.0f), 151);
    CHECK(NearF32(preservedOutput.y, 456.0f), 152);
    CHECK(NearF32(preservedOutput.z, 789.0f), 153);

    /* F32 Combine overflow and output preservation */

    CM_Transform3F32 overflowParent = identity;
    CM_Transform3F32 overflowLocal = identity;

    overflowParent.position.x = 3.0e38f;
    overflowLocal.position.x = 3.0e38f;

    CM_Transform3F32 preservedTransform = identity;
    preservedTransform.position.x = 123.0f;

    CHECK(!CM_Transform3_CombineF32(
        overflowParent,
        overflowLocal,
        &preservedTransform), 154);

    CHECK(NearF32(
        preservedTransform.position.x, 123.0f), 155);

    /* F32 Inverse overflow and output preservation */

    CM_Transform3F32 tinyScaleTransform = identity;
    tinyScaleTransform.scale.x = 1.0e-39f;

    CM_Transform3F32 preservedInverse = identity;
    preservedInverse.position.x = 123.0f;
    preservedInverse.scale.x = 456.0f;

    CHECK(!CM_Transform3_InverseF32(
        tinyScaleTransform,
        &preservedInverse), 156);

    CHECK(NearF32(
        preservedInverse.position.x, 123.0f), 157);

    CHECK(NearF32(
        preservedInverse.scale.x, 456.0f), 158);

    /* Null output pointers */

    CHECK(!CM_Transform3_ToMatrixF32(identity, NULL), 141);

    CHECK(!CM_Transform3_TransformPointF32(
        identity, point, NULL), 142);

    CHECK(!CM_Transform3_TransformDirectionF32(
        identity, direction, NULL), 143);

    CHECK(!CM_Transform3_CombineF32(
        identity, identity, NULL), 144);

    CHECK(!CM_Transform3_InverseF32(identity, NULL), 145);

    return 0;
}

/* ============================================================
 * Transform3D F64 Tests
 * ============================================================ */

static int TestTransform3F64(void)
{
    CM_Transform3F64 identity = CM_Transform3_IdentityF64();

    CHECK(CM_Transform3_IsValidF64(identity), 200);

    CHECK(NearF64(identity.rotation.w, 1.0), 201);
    CHECK(NearF64(identity.scale.z, 1.0), 202);

    const double half = 0.7071067811865475244;

    CM_Transform3F64 transform = {
        .position = {10.0, 20.0, 30.0},
        .rotation = {0.0, 0.0, half, half},
        .scale = {2.0, 3.0, 4.0}
    };

    CHECK(CM_Transform3_IsValidF64(transform), 203);

    CM_Matrix4F64 matrix;

    CHECK(CM_Transform3_ToMatrixF64(transform, &matrix), 204);

    CHECK(NearF64(matrix.elements[12], 10.0), 205);
    CHECK(NearF64(matrix.elements[13], 20.0), 206);
    CHECK(NearF64(matrix.elements[14], 30.0), 207);

    /* Point */

    CM_Vector3F64 point = {1.0, 2.0, 3.0};
    CM_Vector3F64 result;

    CHECK(CM_Transform3_TransformPointF64(
        transform, point, &result), 208);

    CHECK(NearF64(result.x, 4.0), 209);
    CHECK(NearF64(result.y, 22.0), 210);
    CHECK(NearF64(result.z, 42.0), 211);

    /* Direction */

    CM_Vector3F64 direction = {1.0, 2.0, 3.0};

    CHECK(CM_Transform3_TransformDirectionF64(
        transform, direction, &result), 212);

    CHECK(NearF64(result.x, -6.0), 213);
    CHECK(NearF64(result.y, 2.0), 214);
    CHECK(NearF64(result.z, 12.0), 215);

    /* Composition */

    CM_Transform3F64 parent = {
        .position = {10.0, 20.0, 30.0},
        .rotation = {0.0, 0.0, 0.0, 1.0},
        .scale = {2.0, 2.0, 2.0}
    };

    CM_Transform3F64 local = {
        .position = {1.0, 2.0, 3.0},
        .rotation = {0.0, 0.0, 0.0, 1.0},
        .scale = {3.0, 4.0, 5.0}
    };

    CM_Transform3F64 combined;

    CHECK(CM_Transform3_CombineF64(
        parent, local, &combined), 216);

    CHECK(NearF64(combined.position.x, 12.0), 217);
    CHECK(NearF64(combined.position.y, 24.0), 218);
    CHECK(NearF64(combined.position.z, 36.0), 219);

    CHECK(NearF64(combined.scale.x, 6.0), 220);
    CHECK(NearF64(combined.scale.y, 8.0), 221);
    CHECK(NearF64(combined.scale.z, 10.0), 222);

    /* Negative scale / reflection */

    CM_Transform3F64 reflected = {
        .position = {3.0, -2.0, 5.0},
        .rotation = {0.0, 0.0, 0.0, 1.0},
        .scale = {-2.0, 3.0, 4.0}
    };

    CM_Transform3F64 reflectedResult;

    CM_Matrix4F64 reflectedMatrix;
    CM_Matrix4F64 reconstructedMatrix;

    CHECK(CM_Transform3_ToMatrixF64(
        reflected, &reflectedMatrix), 245);

    CHECK(CM_Transform3_CombineF64(
        identity, reflected, &reflectedResult), 246);

    CHECK(CM_Transform3_ToMatrixF64(
        reflectedResult, &reconstructedMatrix), 247);

    for (int i = 0; i < 16; ++i)
    {
        CHECK(NearF64(
            reflectedMatrix.elements[i],
            reconstructedMatrix.elements[i]), 248);
    }

    /* Inverse and round-trip */

    CM_Transform3F64 invertible = {
        .position = {5.0, -3.0, 2.0},
        .rotation = {0.0, 0.0, 0.0, 1.0},
        .scale = {2.0, 4.0, 8.0}
    };

    CM_Transform3F64 inverse;
    CM_Transform3F64 roundTrip;

    CHECK(CM_Transform3_InverseF64(
        invertible, &inverse), 223);

    CHECK(CM_Transform3_CombineF64(
        invertible, inverse, &roundTrip), 224);

    CHECK(NearF64(roundTrip.position.x, 0.0), 225);
    CHECK(NearF64(roundTrip.position.y, 0.0), 226);
    CHECK(NearF64(roundTrip.position.z, 0.0), 227);

    CHECK(NearF64(roundTrip.scale.x, 1.0), 228);
    CHECK(NearF64(roundTrip.scale.y, 1.0), 229);
    CHECK(NearF64(roundTrip.scale.z, 1.0), 230);

    const double quarterSin = 0.3826834323650898;
    const double quarterCos = 0.9238795325112867;

    /* Small but invertible scale */

    CM_Transform3F64 smallScale = {
        .position = {0.0, 0.0, 0.0},
        .rotation = {0.0, 0.0, 0.0, 1.0},
        .scale = {1.0e-200, 1.0, 1.0}
    };

    CHECK(CM_Transform3_InverseF64(
        smallScale, &inverse), 330);

    CHECK(
        inverse.scale.x > 9.9e199 &&
        inverse.scale.x < 1.01e200,
        331);

    CHECK(CM_Transform3_CombineF64(
        smallScale, inverse, &roundTrip), 332);

    CHECK(NearF64(roundTrip.scale.x, 1.0), 333);

    /* Rotated small uniform scale */

    CM_Transform3F64 rotatedSmall = {
        .position = {0.0, 0.0, 0.0},
        .rotation = {0.0, 0.0, quarterSin, quarterCos},
        .scale = {1.0e-200, 1.0e-200, 1.0e-200}
    };

    CHECK(CM_Transform3_InverseF64(
        rotatedSmall, &inverse), 370);

    CHECK(CM_Transform3_CombineF64(
        rotatedSmall, inverse, &roundTrip), 371);

    CHECK(NearF64(roundTrip.scale.x, 1.0), 372);
    CHECK(NearF64(roundTrip.scale.y, 1.0), 373);
    CHECK(NearF64(roundTrip.scale.z, 1.0), 374);

    /* Ill-conditioned scale */

    CM_Transform3F64 illConditioned = {
        .position = {0.0, 0.0, 0.0},
        .rotation = {0.0, 0.0, 0.0, 1.0},
        .scale = {1.0e-100, 1.0, 1.0e100}
    };

    CHECK(CM_Transform3_InverseF64(
        illConditioned, &inverse), 350);

    CHECK(NearF64(inverse.scale.x, 1.0e100), 351);
    CHECK(NearF64(inverse.scale.y, 1.0), 352);
    CHECK(NearF64(inverse.scale.z, 1.0e-100), 353);

    CHECK(CM_Transform3_CombineF64(
        illConditioned, inverse, &roundTrip), 354);

    CHECK(NearF64(roundTrip.scale.x, 1.0), 355);
    CHECK(NearF64(roundTrip.scale.y, 1.0), 356);
    CHECK(NearF64(roundTrip.scale.z, 1.0), 357);

    /* Rotated inverse: uniform scale */

    CM_Transform3F64 rotatedUniform = {
        .position = {4.0, -2.0, 7.0},
        .rotation = {0.0, 0.0, quarterSin, quarterCos},
        .scale = {2.0, 2.0, 2.0}
    };

    CHECK(CM_Transform3_InverseF64(
        rotatedUniform, &inverse), 270);

    CHECK(CM_Transform3_CombineF64(
        rotatedUniform, inverse, &roundTrip), 271);

    CHECK(CM_Transform3_ToMatrixF64(
        roundTrip, &reconstructedMatrix), 272);

    CM_Matrix4F64 identityMatrix =
        CM_Matrix4_IdentityF64();

    for (int i = 0; i < 16; ++i)
    {
        CHECK(NearF64(
            reconstructedMatrix.elements[i],
            identityMatrix.elements[i]), 273);
    }

    /* Rotated inverse: non-uniform scale */

    CM_Transform3F64 rotatedNonUniform = rotatedUniform;
    rotatedNonUniform.scale = (CM_Vector3F64){2.0, 3.0, 4.0};

    CHECK(!CM_Transform3_InverseF64(
        rotatedNonUniform, &inverse), 274);

    /* Zero scale */

    CM_Transform3F64 zeroScale = identity;
    zeroScale.scale.x = 0.0;

    CHECK(CM_Transform3_IsValidF64(zeroScale), 231);
    CHECK(CM_Transform3_ToMatrixF64(zeroScale, &matrix), 232);

    inverse.position.x = 123.0;

    CHECK(!CM_Transform3_InverseF64(
        zeroScale, &inverse), 233);

    CHECK(NearF64(inverse.position.x, 123.0), 234);

    /* Zero-scale composition */

    CM_Transform3F64 zeroScaleCases[] = {
        {
            .position = {1.0, 2.0, 3.0},
            .rotation = {0.0, 0.0, 0.0, 1.0},
            .scale = {0.0, 2.0, 3.0}
        },
        {
            .position = {1.0, 2.0, 3.0},
            .rotation = {0.0, 0.0, 0.0, 1.0},
            .scale = {2.0, 0.0, 3.0}
        },
        {
            .position = {1.0, 2.0, 3.0},
            .rotation = {0.0, 0.0, 0.0, 1.0},
            .scale = {2.0, 3.0, 0.0}
        }
    };

    for (int i = 0; i < 3; ++i)
    {
        CM_Matrix4F64 original;
        CM_Matrix4F64 reconstructed;

        CHECK(CM_Transform3_ToMatrixF64(
            zeroScaleCases[i], &original), 249 + i);

        CHECK(CM_Transform3_CombineF64(
            identity, zeroScaleCases[i], &combined), 252 + i);

        CHECK(CM_Transform3_ToMatrixF64(
            combined, &reconstructed), 255 + i);

        for (int j = 0; j < 16; ++j)
        {
            CHECK(NearF64(
                original.elements[j],
                reconstructed.elements[j]), 258 + i);
        }
    }

    /* Shear rejection */

    CM_Transform3F64 shearParent = {
        .position = {0.0, 0.0, 0.0},
        .rotation = {0.0, 0.0, 0.0, 1.0},
        .scale = {2.0, 1.0, 1.0}
    };

    CM_Transform3F64 shearLocal = {
        .position = {0.0, 0.0, 0.0},
        .rotation = {
            0.0,
            0.0,
            0.3826834323650898,
            0.9238795325112867
        },
.scale = {1.0, 1.0, 1.0}
    };

    combined.position.x = 123.0;

    CHECK(!CM_Transform3_CombineF64(
        shearParent, shearLocal, &combined), 235);

    CHECK(NearF64(combined.position.x, 123.0), 236);

    /* Invalid quaternion */

    CM_Transform3F64 invalid = identity;
    invalid.rotation = (CM_QuaternionF64){0.0, 0.0, 0.0, 0.0};

    CHECK(!CM_Transform3_IsValidF64(invalid), 237);

    /* Non-finite input */

    invalid = identity;
    invalid.position.x = NAN;

    CHECK(!CM_Transform3_IsValidF64(invalid), 238);

    invalid = identity;
    invalid.scale.y = INFINITY;

    CHECK(!CM_Transform3_IsValidF64(invalid), 239);

    /* F64 output overflow and output preservation */

    CM_Transform3F64 overflowTransform = identity;
    overflowTransform.scale.x = 1.0e308;

    CM_Vector3F64 overflowPoint = {2.0, 0.0, 0.0};
    CM_Vector3F64 overflowDirection = {2.0, 0.0, 0.0};

    CM_Vector3F64 preservedOutput = {
        123.0, 456.0, 789.0
    };

    CHECK(!CM_Transform3_TransformPointF64(
        overflowTransform,
        overflowPoint,
        &preservedOutput), 261);

    CHECK(NearF64(preservedOutput.x, 123.0), 262);
    CHECK(NearF64(preservedOutput.y, 456.0), 263);
    CHECK(NearF64(preservedOutput.z, 789.0), 264);

    CHECK(!CM_Transform3_TransformDirectionF64(
        overflowTransform,
        overflowDirection,
        &preservedOutput), 265);

    CHECK(NearF64(preservedOutput.x, 123.0), 266);
    CHECK(NearF64(preservedOutput.y, 456.0), 267);
    CHECK(NearF64(preservedOutput.z, 789.0), 268);

    /* F64 Combine overflow and output preservation */

    CM_Transform3F64 overflowParent = identity;
    CM_Transform3F64 overflowLocal = identity;

    overflowParent.position.x = 1.0e308;
    overflowLocal.position.x = 1.0e308;

    CM_Transform3F64 preservedTransform = identity;
    preservedTransform.position.x = 123.0;

    CHECK(!CM_Transform3_CombineF64(
        overflowParent,
        overflowLocal,
        &preservedTransform), 269);

    CHECK(NearF64(
        preservedTransform.position.x, 123.0), 270);

    /* F64 Inverse overflow and output preservation */

    CM_Transform3F64 tinyScaleTransform = identity;
    tinyScaleTransform.scale.x = 1.0e-309;

    CM_Transform3F64 preservedInverse = identity;
    preservedInverse.position.x = 123.0;
    preservedInverse.scale.x = 456.0;

    CHECK(!CM_Transform3_InverseF64(
        tinyScaleTransform,
        &preservedInverse), 271);

    CHECK(NearF64(
        preservedInverse.position.x, 123.0), 272);

    CHECK(NearF64(
        preservedInverse.scale.x, 456.0), 273);

    /* Null output pointers */

    CHECK(!CM_Transform3_ToMatrixF64(identity, NULL), 240);

    CHECK(!CM_Transform3_TransformPointF64(
        identity, point, NULL), 241);

    CHECK(!CM_Transform3_TransformDirectionF64(
        identity, direction, NULL), 242);

    CHECK(!CM_Transform3_CombineF64(
        identity, identity, NULL), 243);

    CHECK(!CM_Transform3_InverseF64(identity, NULL), 244);

    return 0;
}

int main(void)
{
    int result = TestTransform2F32();

    if (result != 0)
    {
        printf("Transform2F32 failed: %d\n", result);
        return result;
    }

    result = TestTransform2F64();

    if (result != 0)
    {
        printf("Transform2F64 failed: %d\n", result);
        return result;
    }

    printf("Transform tests passed.\n");

    result = TestTransform3F32();

    if (result != 0)
    {
        printf("Transform3F32 failed: %d\n", result);
        return result;
    }

    result = TestTransform3F64();

    if (result != 0)
    {
        printf("Transform3F64 failed: %d\n", result);
        return result;
    }

    return 0;
}
