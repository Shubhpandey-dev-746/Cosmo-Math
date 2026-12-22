
#ifndef COSMOMATH_GEOMETRY_RAY_H
#define COSMOMATH_GEOMETRY_RAY_H

#include "CosmoMath/Geometry/Point.h"

/*
 * 2D Ray Types
 */

typedef struct
{
    CM_Point2F32 origin;
    CM_Vector2F32 direction;
} CM_Ray2F32;

typedef struct
{
    CM_Point2F64 origin;
    CM_Vector2F64 direction;
} CM_Ray2F64;

/*
 * 3D Ray Types
 */

typedef struct
{
    CM_Point3F32 origin;
    CM_Vector3F32 direction;
} CM_Ray3F32;

typedef struct
{
    CM_Point3F64 origin;
    CM_Vector3F64 direction;
} CM_Ray3F64;

/*
 * Ray Point At Parameter Operations
 */

bool CM_Ray2_PointAtParameterF32(
    CM_Ray2F32 ray,
    CM_Float32 t,
    CM_Point2F32* result
);

bool CM_Ray2_PointAtParameterF64(
    CM_Ray2F64 ray,
    CM_Float64 t,
    CM_Point2F64* result
);

bool CM_Ray3_PointAtParameterF32(
    CM_Ray3F32 ray,
    CM_Float32 t,
    CM_Point3F32* result
);

bool CM_Ray3_PointAtParameterF64(
    CM_Ray3F64 ray,
    CM_Float64 t,
    CM_Point3F64* result
);

/*
 * Ray Closest Point Operations
 */

bool CM_Ray2_ClosestPointF32(
    CM_Ray2F32 ray,
    CM_Point2F32 point,
    CM_Point2F32* result
);

bool CM_Ray2_ClosestPointF64(
    CM_Ray2F64 ray,
    CM_Point2F64 point,
    CM_Point2F64* result
);

bool CM_Ray3_ClosestPointF32(
    CM_Ray3F32 ray,
    CM_Point3F32 point,
    CM_Point3F32* result
);

bool CM_Ray3_ClosestPointF64(
    CM_Ray3F64 ray,
    CM_Point3F64 point,
    CM_Point3F64* result
);

/*
 * Ray Distance To Point Operations
 */

bool CM_Ray2_DistanceToPointF32(
    CM_Ray2F32 ray,
    CM_Point2F32 point,
    CM_Float32* result
);

bool CM_Ray2_DistanceToPointF64(
    CM_Ray2F64 ray,
    CM_Point2F64 point,
    CM_Float64* result
);

bool CM_Ray3_DistanceToPointF32(
    CM_Ray3F32 ray,
    CM_Point3F32 point,
    CM_Float32* result
);

bool CM_Ray3_DistanceToPointF64(
    CM_Ray3F64 ray,
    CM_Point3F64 point,
    CM_Float64* result
);

#endif /* COSMOMATH_GEOMETRY_RAY_H */
