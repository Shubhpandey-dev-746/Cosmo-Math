
#ifndef COSMOMATH_GEOMETRY_OBB_H
#define COSMOMATH_GEOMETRY_OBB_H

#include <stdbool.h>

#include "CosmoMath/Geometry/Point.h"
#include "CosmoMath/Quaternion/Quaternion.h"

/* 2D OBB Types */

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

/* 3D OBB Types */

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

/* Validation */

bool CM_OBB2_IsValidF32(CM_OBB2F32 box);
bool CM_OBB2_IsValidF64(CM_OBB2F64 box);

bool CM_OBB3_IsValidF32(CM_OBB3F32 box);
bool CM_OBB3_IsValidF64(CM_OBB3F64 box);

/* Point Containment */

bool CM_OBB2_ContainsPointF32(
    CM_OBB2F32 box,
    CM_Point2F32 point
);

bool CM_OBB2_ContainsPointF64(
    CM_OBB2F64 box,
    CM_Point2F64 point
);

bool CM_OBB3_ContainsPointF32(
    CM_OBB3F32 box,
    CM_Point3F32 point
);

bool CM_OBB3_ContainsPointF64(
    CM_OBB3F64 box,
    CM_Point3F64 point
);

/* Closest Point */

bool CM_OBB2_ClosestPointF32(
    CM_OBB2F32 box,
    CM_Point2F32 point,
    CM_Point2F32* result
);

bool CM_OBB2_ClosestPointF64(
    CM_OBB2F64 box,
    CM_Point2F64 point,
    CM_Point2F64* result
);

bool CM_OBB3_ClosestPointF32(
    CM_OBB3F32 box,
    CM_Point3F32 point,
    CM_Point3F32* result
);

bool CM_OBB3_ClosestPointF64(
    CM_OBB3F64 box,
    CM_Point3F64 point,
    CM_Point3F64* result
);

/* Distance To Point */

bool CM_OBB2_DistanceToPointF32(
    CM_OBB2F32 box,
    CM_Point2F32 point,
    CM_Float32* result
);

bool CM_OBB2_DistanceToPointF64(
    CM_OBB2F64 box,
    CM_Point2F64 point,
    CM_Float64* result
);

bool CM_OBB3_DistanceToPointF32(
    CM_OBB3F32 box,
    CM_Point3F32 point,
    CM_Float32* result
);

bool CM_OBB3_DistanceToPointF64(
    CM_OBB3F64 box,
    CM_Point3F64 point,
    CM_Float64* result
);

/* OBB Containment */

bool CM_OBB2_ContainsOBB_F32(
    CM_OBB2F32 a,
    CM_OBB2F32 b
);

bool CM_OBB2_ContainsOBB_F64(
    CM_OBB2F64 a,
    CM_OBB2F64 b
);

bool CM_OBB3_ContainsOBB_F32(
    CM_OBB3F32 a,
    CM_OBB3F32 b
);

bool CM_OBB3_ContainsOBB_F64(
    CM_OBB3F64 a,
    CM_OBB3F64 b
);

/* OBB Intersection */

bool CM_OBB2_IntersectsOBB_F32(
    CM_OBB2F32 a,
    CM_OBB2F32 b
);

bool CM_OBB2_IntersectsOBB_F64(
    CM_OBB2F64 a,
    CM_OBB2F64 b
);

bool CM_OBB3_IntersectsOBB_F32(
    CM_OBB3F32 a,
    CM_OBB3F32 b
);

bool CM_OBB3_IntersectsOBB_F64(
    CM_OBB3F64 a,
    CM_OBB3F64 b
);

#endif /* COSMOMATH_GEOMETRY_OBB_H */
