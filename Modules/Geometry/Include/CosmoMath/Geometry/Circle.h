
#ifndef COSMOMATH_GEOMETRY_CIRCLE_H
#define COSMOMATH_GEOMETRY_CIRCLE_H

#include <stdbool.h>
#include "CosmoMath/Geometry/Point.h"

/* 2D Circle Types */

typedef struct
{
    CM_Point2F32 center;
    CM_Float32 radius;
} CM_CircleF32;

typedef struct
{
    CM_Point2F64 center;
    CM_Float64 radius;
} CM_CircleF64;

/* 3D Circle Types */

typedef struct
{
    CM_Point3F32 center;
    CM_Vector3F32 normal;
    CM_Float32 radius;
} CM_Circle3F32;

typedef struct
{
    CM_Point3F64 center;
    CM_Vector3F64 normal;
    CM_Float64 radius;
} CM_Circle3F64;

/* 2D Circle Operations */

/*
 * Calculates the circumference of a circle.
 * Requires a finite, non-negative radius.
 */
bool CM_Circle_CircumferenceF32(CM_CircleF32 circle, CM_Float32* result);
bool CM_Circle_CircumferenceF64(CM_CircleF64 circle, CM_Float64* result);

/*
 * Calculates the area of a circle.
 * Requires a finite, non-negative radius.
 */
bool CM_Circle_AreaF32(CM_CircleF32 circle, CM_Float32* result);
bool CM_Circle_AreaF64(CM_CircleF64 circle, CM_Float64* result);

/*
 * Checks whether a point lies inside or on the circle's boundary.
 * Returns false for invalid input.
 */
bool CM_Circle_ContainsPointF32(CM_CircleF32 circle, CM_Point2F32 point);
bool CM_Circle_ContainsPointF64(CM_CircleF64 circle, CM_Point2F64 point);

/*
 * Calculates the closest point on the circle's circumference.
 * For a point at the center, uses the positive X direction.
 */
bool CM_Circle_ClosestPointF32(CM_CircleF32 circle, CM_Point2F32 point, CM_Point2F32* result);
bool CM_Circle_ClosestPointF64(CM_CircleF64 circle, CM_Point2F64 point, CM_Point2F64* result);

/*
 * Calculates the distance from a point to the circle's circumference.
 */
bool CM_Circle_DistanceToPointF32(CM_CircleF32 circle, CM_Point2F32 point, CM_Float32* result);
bool CM_Circle_DistanceToPointF64(CM_CircleF64 circle, CM_Point2F64 point, CM_Float64* result);

#endif /* COSMOMATH_GEOMETRY_CIRCLE_H */
