
#ifndef COSMOMATH_GEOMETRY_CIRCLE_H
#define COSMOMATH_GEOMETRY_CIRCLE_H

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

#endif /* COSMOMATH_GEOMETRY_CIRCLE_H */
