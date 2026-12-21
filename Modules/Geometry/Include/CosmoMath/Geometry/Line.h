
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

/* Line2 Operations - F32 */

bool CM_Line2_PointAtParameterF32(
    CM_Line2F32 line,
    CM_Float32 t,
    CM_Point2F32* result
);

bool CM_Line2_ClosestPointF32(
    CM_Line2F32 line,
    CM_Point2F32 point,
    CM_Point2F32* result
);

bool CM_Line2_DistanceToPointF32(
    CM_Line2F32 line,
    CM_Point2F32 point,
    CM_Float32* result
);

/* Line2 Operations - F64 */

bool CM_Line2_PointAtParameterF64(
    CM_Line2F64 line,
    CM_Float64 t,
    CM_Point2F64* result
);

bool CM_Line2_ClosestPointF64(
    CM_Line2F64 line,
    CM_Point2F64 point,
    CM_Point2F64* result
);

bool CM_Line2_DistanceToPointF64(
    CM_Line2F64 line,
    CM_Point2F64 point,
    CM_Float64* result
);

/* Line3 Operations - F32 */

bool CM_Line3_PointAtParameterF32(
    CM_Line3F32 line,
    CM_Float32 t,
    CM_Point3F32* result
);

bool CM_Line3_ClosestPointF32(
    CM_Line3F32 line,
    CM_Point3F32 point,
    CM_Point3F32* result
);

bool CM_Line3_DistanceToPointF32(
    CM_Line3F32 line,
    CM_Point3F32 point,
    CM_Float32* result
);

/* Line3 Operations - F64 */

bool CM_Line3_PointAtParameterF64(
    CM_Line3F64 line,
    CM_Float64 t,
    CM_Point3F64* result
);

bool CM_Line3_ClosestPointF64(
    CM_Line3F64 line,
    CM_Point3F64 point,
    CM_Point3F64* result
);

bool CM_Line3_DistanceToPointF64(
    CM_Line3F64 line,
    CM_Point3F64 point,
    CM_Float64* result
);

#endif /* COSMOMATH_GEOMETRY_LINE_H */
