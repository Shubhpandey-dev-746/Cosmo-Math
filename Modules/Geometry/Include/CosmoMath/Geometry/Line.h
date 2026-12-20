
#ifndef COSMOMATH_GEOMETRY_LINE_H
#define COSMOMATH_GEOMETRY_LINE_H

#include "CosmoMath/Geometry/Point.h"

/*
 * 2D Line Types
 */

typedef struct
{
    CM_Point2F32 origin;
    CM_Vector2F32 direction;
} CM_Line2F32;

typedef struct
{
    CM_Point2F64 origin;
    CM_Vector2F64 direction;
} CM_Line2F64;

/*
 * 3D Line Types
 */

typedef struct
{
    CM_Point3F32 origin;
    CM_Vector3F32 direction;
} CM_Line3F32;

typedef struct
{
    CM_Point3F64 origin;
    CM_Vector3F64 direction;
} CM_Line3F64;

#endif /* COSMOMATH_GEOMETRY_LINE_H */
