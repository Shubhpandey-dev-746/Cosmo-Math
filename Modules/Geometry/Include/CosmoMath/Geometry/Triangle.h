
#ifndef COSMOMATH_GEOMETRY_TRIANGLE_H
#define COSMOMATH_GEOMETRY_TRIANGLE_H

#include "CosmoMath/Geometry/Point.h"

/* 2D Triangle Types */

typedef struct
{
    CM_Point2F32 a;
    CM_Point2F32 b;
    CM_Point2F32 c;
} CM_Triangle2F32;

typedef struct
{
    CM_Point2F64 a;
    CM_Point2F64 b;
    CM_Point2F64 c;
} CM_Triangle2F64;

/* 3D Triangle Types */

typedef struct
{
    CM_Point3F32 a;
    CM_Point3F32 b;
    CM_Point3F32 c;
} CM_Triangle3F32;

typedef struct
{
    CM_Point3F64 a;
    CM_Point3F64 b;
    CM_Point3F64 c;
} CM_Triangle3F64;

/* 2D Triangle Operations - F32 */

bool CM_Triangle2_IsValidF32(CM_Triangle2F32 triangle);
bool CM_Triangle2_AreaF32(CM_Triangle2F32 triangle, CM_Float32* result);
bool CM_Triangle2_PerimeterF32(CM_Triangle2F32 triangle, CM_Float32* result);
bool CM_Triangle2_CentroidF32(CM_Triangle2F32 triangle, CM_Point2F32* result);
bool CM_Triangle2_ContainsPointF32(CM_Triangle2F32 triangle, CM_Point2F32 point);
bool CM_Triangle2_ClosestPointF32(CM_Triangle2F32 triangle, CM_Point2F32 point, CM_Point2F32* result);
bool CM_Triangle2_DistanceToPointF32(CM_Triangle2F32 triangle, CM_Point2F32 point, CM_Float32* result);
bool CM_Triangle2_BarycentricCoordinatesF32(CM_Triangle2F32 triangle, CM_Point2F32 point, CM_Vector3F32* result);

/* 2D Triangle Operations - F64 */

bool CM_Triangle2_IsValidF64(CM_Triangle2F64 triangle);
bool CM_Triangle2_AreaF64(CM_Triangle2F64 triangle, CM_Float64* result);
bool CM_Triangle2_PerimeterF64(CM_Triangle2F64 triangle, CM_Float64* result);
bool CM_Triangle2_CentroidF64(CM_Triangle2F64 triangle, CM_Point2F64* result);
bool CM_Triangle2_ContainsPointF64(CM_Triangle2F64 triangle, CM_Point2F64 point);
bool CM_Triangle2_ClosestPointF64(CM_Triangle2F64 triangle, CM_Point2F64 point, CM_Point2F64* result);
bool CM_Triangle2_DistanceToPointF64(CM_Triangle2F64 triangle, CM_Point2F64 point, CM_Float64* result);
bool CM_Triangle2_BarycentricCoordinatesF64(CM_Triangle2F64 triangle, CM_Point2F64 point, CM_Vector3F64* result);

/* 3D Triangle Operations - F32 */

bool CM_Triangle3_IsValidF32(CM_Triangle3F32 triangle);
bool CM_Triangle3_AreaF32(CM_Triangle3F32 triangle, CM_Float32* result);
bool CM_Triangle3_PerimeterF32(CM_Triangle3F32 triangle, CM_Float32* result);
bool CM_Triangle3_CentroidF32(CM_Triangle3F32 triangle, CM_Point3F32* result);
bool CM_Triangle3_ContainsPointF32(CM_Triangle3F32 triangle, CM_Point3F32 point);
bool CM_Triangle3_ClosestPointF32(CM_Triangle3F32 triangle, CM_Point3F32 point, CM_Point3F32* result);
bool CM_Triangle3_DistanceToPointF32(CM_Triangle3F32 triangle, CM_Point3F32 point, CM_Float32* result);
bool CM_Triangle3_BarycentricCoordinatesF32(CM_Triangle3F32 triangle, CM_Point3F32 point, CM_Vector3F32* result);
bool CM_Triangle3_NormalF32(CM_Triangle3F32 triangle, CM_Vector3F32* result);

/* 3D Triangle Operations - F64 */

bool CM_Triangle3_IsValidF64(CM_Triangle3F64 triangle);
bool CM_Triangle3_AreaF64(CM_Triangle3F64 triangle, CM_Float64* result);
bool CM_Triangle3_PerimeterF64(CM_Triangle3F64 triangle, CM_Float64* result);
bool CM_Triangle3_CentroidF64(CM_Triangle3F64 triangle, CM_Point3F64* result);
bool CM_Triangle3_ContainsPointF64(CM_Triangle3F64 triangle, CM_Point3F64 point);
bool CM_Triangle3_ClosestPointF64(CM_Triangle3F64 triangle, CM_Point3F64 point, CM_Point3F64* result);
bool CM_Triangle3_DistanceToPointF64(CM_Triangle3F64 triangle, CM_Point3F64 point, CM_Float64* result);
bool CM_Triangle3_BarycentricCoordinatesF64(CM_Triangle3F64 triangle, CM_Point3F64 point, CM_Vector3F64* result);
bool CM_Triangle3_NormalF64(CM_Triangle3F64 triangle, CM_Vector3F64* result);

#endif /* COSMOMATH_GEOMETRY_TRIANGLE_H */
