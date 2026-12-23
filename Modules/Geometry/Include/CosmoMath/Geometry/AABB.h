
#ifndef COSMOMATH_GEOMETRY_AABB_H
#define COSMOMATH_GEOMETRY_AABB_H

#include <stdbool.h>

#include "CosmoMath/Geometry/Point.h"

/*
 * 2D AABB Types
 */

typedef struct
{
    CM_Point2F32 min;
    CM_Point2F32 max;
} CM_AABB2F32;

typedef struct
{
    CM_Point2F64 min;
    CM_Point2F64 max;
} CM_AABB2F64;

/*
 * 3D AABB Types
 */

typedef struct
{
    CM_Point3F32 min;
    CM_Point3F32 max;
} CM_AABB3F32;

typedef struct
{
    CM_Point3F64 min;
    CM_Point3F64 max;
} CM_AABB3F64;

/*
 * AABB Validation
 */

bool CM_AABB2_IsValidF32(CM_AABB2F32 box);
bool CM_AABB2_IsValidF64(CM_AABB2F64 box);

bool CM_AABB3_IsValidF32(CM_AABB3F32 box);
bool CM_AABB3_IsValidF64(CM_AABB3F64 box);

/*
 * Size
 */

bool CM_AABB2_SizeF32(CM_AABB2F32 box, CM_Point2F32* result);
bool CM_AABB2_SizeF64(CM_AABB2F64 box, CM_Point2F64* result);

bool CM_AABB3_SizeF32(CM_AABB3F32 box, CM_Point3F32* result);
bool CM_AABB3_SizeF64(CM_AABB3F64 box, CM_Point3F64* result);

/*
 * Center
 */

bool CM_AABB2_CenterF32(CM_AABB2F32 box, CM_Point2F32* result);
bool CM_AABB2_CenterF64(CM_AABB2F64 box, CM_Point2F64* result);

bool CM_AABB3_CenterF32(CM_AABB3F32 box, CM_Point3F32* result);
bool CM_AABB3_CenterF64(CM_AABB3F64 box, CM_Point3F64* result);

/*
 * Area / Volume
 */

bool CM_AABB2_AreaF32(CM_AABB2F32 box, CM_Float32* result);
bool CM_AABB2_AreaF64(CM_AABB2F64 box, CM_Float64* result);

bool CM_AABB3_VolumeF32(CM_AABB3F32 box, CM_Float32* result);
bool CM_AABB3_VolumeF64(CM_AABB3F64 box, CM_Float64* result);

/*
 * Contains Point
 */

bool CM_AABB2_ContainsPointF32(CM_AABB2F32 box, CM_Point2F32 point);
bool CM_AABB2_ContainsPointF64(CM_AABB2F64 box, CM_Point2F64 point);

bool CM_AABB3_ContainsPointF32(CM_AABB3F32 box, CM_Point3F32 point);
bool CM_AABB3_ContainsPointF64(CM_AABB3F64 box, CM_Point3F64 point);

/*
 * Closest Point
 */

bool CM_AABB2_ClosestPointF32(CM_AABB2F32 box, CM_Point2F32 point, CM_Point2F32* result);
bool CM_AABB2_ClosestPointF64(CM_AABB2F64 box, CM_Point2F64 point, CM_Point2F64* result);

bool CM_AABB3_ClosestPointF32(CM_AABB3F32 box, CM_Point3F32 point, CM_Point3F32* result);
bool CM_AABB3_ClosestPointF64(CM_AABB3F64 box, CM_Point3F64 point, CM_Point3F64* result);

/*
 * Distance To Point
 */

bool CM_AABB2_DistanceToPointF32(CM_AABB2F32 box, CM_Point2F32 point, CM_Float32* result);
bool CM_AABB2_DistanceToPointF64(CM_AABB2F64 box, CM_Point2F64 point, CM_Float64* result);

bool CM_AABB3_DistanceToPointF32(CM_AABB3F32 box, CM_Point3F32 point, CM_Float32* result);
bool CM_AABB3_DistanceToPointF64(CM_AABB3F64 box, CM_Point3F64 point, CM_Float64* result);

/*
 * Contains AABB
 */

bool CM_AABB2_ContainsAABB_F32(CM_AABB2F32 a, CM_AABB2F32 b);
bool CM_AABB2_ContainsAABB_F64(CM_AABB2F64 a, CM_AABB2F64 b);

bool CM_AABB3_ContainsAABB_F32(CM_AABB3F32 a, CM_AABB3F32 b);
bool CM_AABB3_ContainsAABB_F64(CM_AABB3F64 a, CM_AABB3F64 b);

/*
 * Intersects AABB
 */

bool CM_AABB2_IntersectsAABB_F32(CM_AABB2F32 a, CM_AABB2F32 b);
bool CM_AABB2_IntersectsAABB_F64(CM_AABB2F64 a, CM_AABB2F64 b);

bool CM_AABB3_IntersectsAABB_F32(CM_AABB3F32 a, CM_AABB3F32 b);
bool CM_AABB3_IntersectsAABB_F64(CM_AABB3F64 a, CM_AABB3F64 b);

/*
 * Merge AABB
 */

bool CM_AABB2_MergeF32(CM_AABB2F32 a, CM_AABB2F32 b, CM_AABB2F32* result);
bool CM_AABB2_MergeF64(CM_AABB2F64 a, CM_AABB2F64 b, CM_AABB2F64* result);

bool CM_AABB3_MergeF32(CM_AABB3F32 a, CM_AABB3F32 b, CM_AABB3F32* result);
bool CM_AABB3_MergeF64(CM_AABB3F64 a, CM_AABB3F64 b, CM_AABB3F64* result);

#endif /* COSMOMATH_GEOMETRY_AABB_H */
