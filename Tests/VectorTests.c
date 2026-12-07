
#include "CosmoMath/Vector/Vector.h"

#include <assert.h>
#include <stdio.h>

static void TestVector2F32Constants(void)
{
    CM_Vector2F32 zero = CM_Vector2_ZeroF32();
    assert(zero.x == 0.0f && zero.y == 0.0f);

    CM_Vector2F32 one = CM_Vector2_OneF32();
    assert(one.x == 1.0f && one.y == 1.0f);

    CM_Vector2F32 unitX = CM_Vector2_UnitXF32();
    assert(unitX.x == 1.0f && unitX.y == 0.0f);

    CM_Vector2F32 unitY = CM_Vector2_UnitYF32();
    assert(unitY.x == 0.0f && unitY.y == 1.0f);

    CM_Vector2F32 negativeUnitX = CM_Vector2_NegativeUnitXF32();
    assert(negativeUnitX.x == -1.0f && negativeUnitX.y == 0.0f);

    CM_Vector2F32 negativeUnitY = CM_Vector2_NegativeUnitYF32();
    assert(negativeUnitY.x == 0.0f && negativeUnitY.y == -1.0f);
}

static void TestVector2F64Constants(void)
{
    CM_Vector2F64 zero = CM_Vector2_ZeroF64();
    assert(zero.x == 0.0 && zero.y == 0.0);

    CM_Vector2F64 one = CM_Vector2_OneF64();
    assert(one.x == 1.0 && one.y == 1.0);

    CM_Vector2F64 unitX = CM_Vector2_UnitXF64();
    assert(unitX.x == 1.0 && unitX.y == 0.0);

    CM_Vector2F64 unitY = CM_Vector2_UnitYF64();
    assert(unitY.x == 0.0 && unitY.y == 1.0);

    CM_Vector2F64 negativeUnitX = CM_Vector2_NegativeUnitXF64();
    assert(negativeUnitX.x == -1.0 && negativeUnitX.y == 0.0);

    CM_Vector2F64 negativeUnitY = CM_Vector2_NegativeUnitYF64();
    assert(negativeUnitY.x == 0.0 && negativeUnitY.y == -1.0);
}

static void TestVector3F32Constants(void)
{
    CM_Vector3F32 zero = CM_Vector3_ZeroF32();
    assert(zero.x == 0.0f && zero.y == 0.0f && zero.z == 0.0f);

    CM_Vector3F32 one = CM_Vector3_OneF32();
    assert(one.x == 1.0f && one.y == 1.0f && one.z == 1.0f);

    CM_Vector3F32 unitX = CM_Vector3_UnitXF32();
    assert(unitX.x == 1.0f && unitX.y == 0.0f && unitX.z == 0.0f);

    CM_Vector3F32 unitY = CM_Vector3_UnitYF32();
    assert(unitY.x == 0.0f && unitY.y == 1.0f && unitY.z == 0.0f);

    CM_Vector3F32 unitZ = CM_Vector3_UnitZF32();
    assert(unitZ.x == 0.0f && unitZ.y == 0.0f && unitZ.z == 1.0f);

    CM_Vector3F32 negativeUnitX = CM_Vector3_NegativeUnitXF32();
    assert(negativeUnitX.x == -1.0f && negativeUnitX.y == 0.0f && negativeUnitX.z == 0.0f);

    CM_Vector3F32 negativeUnitY = CM_Vector3_NegativeUnitYF32();
    assert(negativeUnitY.x == 0.0f && negativeUnitY.y == -1.0f && negativeUnitY.z == 0.0f);

    CM_Vector3F32 negativeUnitZ = CM_Vector3_NegativeUnitZF32();
    assert(negativeUnitZ.x == 0.0f && negativeUnitZ.y == 0.0f && negativeUnitZ.z == -1.0f);
}


static void TestVector3F64Constants(void)
{
    CM_Vector3F64 zero = CM_Vector3_ZeroF64();
    assert(zero.x == 0.0 && zero.y == 0.0 && zero.z == 0.0);

    CM_Vector3F64 one = CM_Vector3_OneF64();
    assert(one.x == 1.0 && one.y == 1.0 && one.z == 1.0);

    CM_Vector3F64 unitX = CM_Vector3_UnitXF64();
    assert(unitX.x == 1.0 && unitX.y == 0.0 && unitX.z == 0.0);

    CM_Vector3F64 unitY = CM_Vector3_UnitYF64();
    assert(unitY.x == 0.0 && unitY.y == 1.0 && unitY.z == 0.0);

    CM_Vector3F64 unitZ = CM_Vector3_UnitZF64();
    assert(unitZ.x == 0.0 && unitZ.y == 0.0 && unitZ.z == 1.0);

    CM_Vector3F64 negativeUnitX = CM_Vector3_NegativeUnitXF64();
    assert(negativeUnitX.x == -1.0 && negativeUnitX.y == 0.0 && negativeUnitX.z == 0.0);

    CM_Vector3F64 negativeUnitY = CM_Vector3_NegativeUnitYF64();
    assert(negativeUnitY.x == 0.0 && negativeUnitY.y == -1.0 && negativeUnitY.z == 0.0);

    CM_Vector3F64 negativeUnitZ = CM_Vector3_NegativeUnitZF64();
    assert(negativeUnitZ.x == 0.0 && negativeUnitZ.y == 0.0 && negativeUnitZ.z == -1.0);
}


static void TestVector4F32Constants(void)
{
    CM_Vector4F32 zero = CM_Vector4_ZeroF32();
    assert(zero.x == 0.0f && zero.y == 0.0f && zero.z == 0.0f && zero.w == 0.0f);

    CM_Vector4F32 one = CM_Vector4_OneF32();
    assert(one.x == 1.0f && one.y == 1.0f && one.z == 1.0f && one.w == 1.0f);

    CM_Vector4F32 unitX = CM_Vector4_UnitXF32();
    assert(unitX.x == 1.0f && unitX.y == 0.0f && unitX.z == 0.0f && unitX.w == 0.0f);

    CM_Vector4F32 unitY = CM_Vector4_UnitYF32();
    assert(unitY.x == 0.0f && unitY.y == 1.0f && unitY.z == 0.0f && unitY.w == 0.0f);

    CM_Vector4F32 unitZ = CM_Vector4_UnitZF32();
    assert(unitZ.x == 0.0f && unitZ.y == 0.0f && unitZ.z == 1.0f && unitZ.w == 0.0f);

    CM_Vector4F32 unitW = CM_Vector4_UnitWF32();
    assert(unitW.x == 0.0f && unitW.y == 0.0f && unitW.z == 0.0f && unitW.w == 1.0f);

    CM_Vector4F32 negativeUnitX = CM_Vector4_NegativeUnitXF32();
    assert(negativeUnitX.x == -1.0f && negativeUnitX.y == 0.0f && negativeUnitX.z == 0.0f && negativeUnitX.w == 0.0f);

    CM_Vector4F32 negativeUnitY = CM_Vector4_NegativeUnitYF32();
    assert(negativeUnitY.x == 0.0f && negativeUnitY.y == -1.0f && negativeUnitY.z == 0.0f && negativeUnitY.w == 0.0f);

    CM_Vector4F32 negativeUnitZ = CM_Vector4_NegativeUnitZF32();
    assert(negativeUnitZ.x == 0.0f && negativeUnitZ.y == 0.0f && negativeUnitZ.z == -1.0f && negativeUnitZ.w == 0.0f);

    CM_Vector4F32 negativeUnitW = CM_Vector4_NegativeUnitWF32();
    assert(negativeUnitW.x == 0.0f && negativeUnitW.y == 0.0f && negativeUnitW.z == 0.0f && negativeUnitW.w == -1.0f);
}


static void TestVector4F64Constants(void)
{
    CM_Vector4F64 zero = CM_Vector4_ZeroF64();
    assert(zero.x == 0.0 && zero.y == 0.0 && zero.z == 0.0 && zero.w == 0.0);

    CM_Vector4F64 one = CM_Vector4_OneF64();
    assert(one.x == 1.0 && one.y == 1.0 && one.z == 1.0 && one.w == 1.0);

    CM_Vector4F64 unitX = CM_Vector4_UnitXF64();
    assert(unitX.x == 1.0 && unitX.y == 0.0 && unitX.z == 0.0 && unitX.w == 0.0);

    CM_Vector4F64 unitY = CM_Vector4_UnitYF64();
    assert(unitY.x == 0.0 && unitY.y == 1.0 && unitY.z == 0.0 && unitY.w == 0.0);

    CM_Vector4F64 unitZ = CM_Vector4_UnitZF64();
    assert(unitZ.x == 0.0 && unitZ.y == 0.0 && unitZ.z == 1.0 && unitZ.w == 0.0);

    CM_Vector4F64 unitW = CM_Vector4_UnitWF64();
    assert(unitW.x == 0.0 && unitW.y == 0.0 && unitW.z == 0.0 && unitW.w == 1.0);

    CM_Vector4F64 negativeUnitX = CM_Vector4_NegativeUnitXF64();
    assert(negativeUnitX.x == -1.0 && negativeUnitX.y == 0.0 && negativeUnitX.z == 0.0 && negativeUnitX.w == 0.0);

    CM_Vector4F64 negativeUnitY = CM_Vector4_NegativeUnitYF64();
    assert(negativeUnitY.x == 0.0 && negativeUnitY.y == -1.0 && negativeUnitY.z == 0.0 && negativeUnitY.w == 0.0);

    CM_Vector4F64 negativeUnitZ = CM_Vector4_NegativeUnitZF64();
    assert(negativeUnitZ.x == 0.0 && negativeUnitZ.y == 0.0 && negativeUnitZ.z == -1.0 && negativeUnitZ.w == 0.0);

    CM_Vector4F64 negativeUnitW = CM_Vector4_NegativeUnitWF64();
    assert(negativeUnitW.x == 0.0 && negativeUnitW.y == 0.0 && negativeUnitW.z == 0.0 && negativeUnitW.w == -1.0);
}

int main(void)
{
    TestVector2F32Constants();
    TestVector2F64Constants();
    TestVector3F32Constants();
    TestVector3F64Constants();
    TestVector4F32Constants();
    TestVector4F64Constants();

    printf("Vector tests passed.\n");

    return 0;
}
