
#ifndef COSMOMATH_VECTOR_VECTOR_H
#define COSMOMATH_VECTOR_VECTOR_H

#include <stdbool.h>

#include "CosmoMath/Core/Types.h"

/* Vector2 */

typedef struct CM_Vector2F32
{
    CM_Float32 x;
    CM_Float32 y;
} CM_Vector2F32;

typedef struct CM_Vector2F64
{
    CM_Float64 x;
    CM_Float64 y;
} CM_Vector2F64;

/* Vector3 */

typedef struct CM_Vector3F32
{
    CM_Float32 x;
    CM_Float32 y;
    CM_Float32 z;
} CM_Vector3F32;

typedef struct CM_Vector3F64
{
    CM_Float64 x;
    CM_Float64 y;
    CM_Float64 z;
} CM_Vector3F64;

/* Vector4 */

typedef struct CM_Vector4F32
{
    CM_Float32 x;
    CM_Float32 y;
    CM_Float32 z;
    CM_Float32 w;
} CM_Vector4F32;

typedef struct CM_Vector4F64
{
    CM_Float64 x;
    CM_Float64 y;
    CM_Float64 z;
    CM_Float64 w;
} CM_Vector4F64;

/* Vector2 Constants */

CM_Vector2F32 CM_Vector2_ZeroF32(void);
CM_Vector2F32 CM_Vector2_OneF32(void);

CM_Vector2F32 CM_Vector2_UnitXF32(void);
CM_Vector2F32 CM_Vector2_UnitYF32(void);

CM_Vector2F32 CM_Vector2_NegativeUnitXF32(void);
CM_Vector2F32 CM_Vector2_NegativeUnitYF32(void);

CM_Vector2F64 CM_Vector2_ZeroF64(void);
CM_Vector2F64 CM_Vector2_OneF64(void);

CM_Vector2F64 CM_Vector2_UnitXF64(void);
CM_Vector2F64 CM_Vector2_UnitYF64(void);

CM_Vector2F64 CM_Vector2_NegativeUnitXF64(void);
CM_Vector2F64 CM_Vector2_NegativeUnitYF64(void);

/* Vector3 Constants */

CM_Vector3F32 CM_Vector3_ZeroF32(void);
CM_Vector3F32 CM_Vector3_OneF32(void);

CM_Vector3F32 CM_Vector3_UnitXF32(void);
CM_Vector3F32 CM_Vector3_UnitYF32(void);
CM_Vector3F32 CM_Vector3_UnitZF32(void);

CM_Vector3F32 CM_Vector3_NegativeUnitXF32(void);
CM_Vector3F32 CM_Vector3_NegativeUnitYF32(void);
CM_Vector3F32 CM_Vector3_NegativeUnitZF32(void);

CM_Vector3F64 CM_Vector3_ZeroF64(void);
CM_Vector3F64 CM_Vector3_OneF64(void);

CM_Vector3F64 CM_Vector3_UnitXF64(void);
CM_Vector3F64 CM_Vector3_UnitYF64(void);
CM_Vector3F64 CM_Vector3_UnitZF64(void);

CM_Vector3F64 CM_Vector3_NegativeUnitXF64(void);
CM_Vector3F64 CM_Vector3_NegativeUnitYF64(void);
CM_Vector3F64 CM_Vector3_NegativeUnitZF64(void);

/* Vector4 Constants */

CM_Vector4F32 CM_Vector4_ZeroF32(void);
CM_Vector4F32 CM_Vector4_OneF32(void);

CM_Vector4F32 CM_Vector4_UnitXF32(void);
CM_Vector4F32 CM_Vector4_UnitYF32(void);
CM_Vector4F32 CM_Vector4_UnitZF32(void);
CM_Vector4F32 CM_Vector4_UnitWF32(void);

CM_Vector4F32 CM_Vector4_NegativeUnitXF32(void);
CM_Vector4F32 CM_Vector4_NegativeUnitYF32(void);
CM_Vector4F32 CM_Vector4_NegativeUnitZF32(void);
CM_Vector4F32 CM_Vector4_NegativeUnitWF32(void);

CM_Vector4F64 CM_Vector4_ZeroF64(void);
CM_Vector4F64 CM_Vector4_OneF64(void);

CM_Vector4F64 CM_Vector4_UnitXF64(void);
CM_Vector4F64 CM_Vector4_UnitYF64(void);
CM_Vector4F64 CM_Vector4_UnitZF64(void);
CM_Vector4F64 CM_Vector4_UnitWF64(void);

CM_Vector4F64 CM_Vector4_NegativeUnitXF64(void);
CM_Vector4F64 CM_Vector4_NegativeUnitYF64(void);
CM_Vector4F64 CM_Vector4_NegativeUnitZF64(void);
CM_Vector4F64 CM_Vector4_NegativeUnitWF64(void);

#endif
