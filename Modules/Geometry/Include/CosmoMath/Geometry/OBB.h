
#ifndef COSMOMATH_GEOMETRY_OBB_H
#define COSMOMATH_GEOMETRY_OBB_H

#include "CosmoMath/Geometry/Point.h"
#include "CosmoMath/Quaternion/Quaternion.h"

/*
 * 2D OBB Types
 */

typedef struct
{
    CM_Point2F32 center;
    CM_Vector2F32 half_extents;
    CM_Float32 rotation;
} CM_OBB2F32;

typedef struct
{
    CM_Point2F64 center;
    CM_Vector2F64 half_extents;
    CM_Float64 rotation;
} CM_OBB2F64;

/*
 * 3D OBB Types
 */

typedef struct
{
    CM_Point3F32 center;
    CM_Vector3F32 half_extents;
    CM_QuaternionF32 orientation;
} CM_OBB3F32;

typedef struct
{
    CM_Point3F64 center;
    CM_Vector3F64 half_extents;
    CM_QuaternionF64 orientation;
} CM_OBB3F64;

#endif /* COSMOMATH_GEOMETRY_OBB_H */
