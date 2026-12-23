
#include "CosmoMath/Geometry/Triangle.h"

#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>


/* Internal Triangle Helpers */

static bool CM_Triangle_IsFinite2(
    CM_Float64 x,
    CM_Float64 y
)
{
    return isfinite(x) && isfinite(y);
}

static bool CM_Triangle_IsFinite3(
    CM_Float64 x,
    CM_Float64 y,
    CM_Float64 z
)
{
    return isfinite(x) &&
           isfinite(y) &&
           isfinite(z);
}

static CM_Float64 CM_Triangle_Length2(
    CM_Float64 x,
    CM_Float64 y
)
{
    return hypot(x, y);
}

static CM_Float64 CM_Triangle_Length3(
    CM_Float64 x,
    CM_Float64 y,
    CM_Float64 z
)
{
    return hypot(hypot(x, y), z);
}

static bool CM_Triangle_StoreF32(
    CM_Float64 value,
    CM_Float32* result
)
{
    if (result == NULL || !isfinite(value))
        return false;

    if (value > FLT_MAX || value < -FLT_MAX)
        return false;

    CM_Float32 temp = (CM_Float32)value;

    if (!isfinite(temp))
        return false;

    *result = temp;
    return true;
}

static bool CM_Triangle_StoreF64(
    CM_Float64 value,
    CM_Float64* result
)
{
    if (result == NULL || !isfinite(value))
        return false;

    *result = value;
    return true;
}


/* 2D Triangle Validation - F32 */

bool CM_Triangle2_IsValidF32(CM_Triangle2F32 triangle)
{
    return
        CM_Triangle_IsFinite2(triangle.a.x, triangle.a.y) &&
        CM_Triangle_IsFinite2(triangle.b.x, triangle.b.y) &&
        CM_Triangle_IsFinite2(triangle.c.x, triangle.c.y);
}

/* 2D Triangle Validation - F64 */

bool CM_Triangle2_IsValidF64(CM_Triangle2F64 triangle)
{
    return
        CM_Triangle_IsFinite2(triangle.a.x, triangle.a.y) &&
        CM_Triangle_IsFinite2(triangle.b.x, triangle.b.y) &&
        CM_Triangle_IsFinite2(triangle.c.x, triangle.c.y);
}

/* 2D Triangle Area - F64 */

bool CM_Triangle2_AreaF64(
    CM_Triangle2F64 triangle,
    CM_Float64* result
)
{
    if (result == NULL || !CM_Triangle2_IsValidF64(triangle))
        return false;

    CM_Float64 abx = triangle.b.x - triangle.a.x;
    CM_Float64 aby = triangle.b.y - triangle.a.y;
    CM_Float64 acx = triangle.c.x - triangle.a.x;
    CM_Float64 acy = triangle.c.y - triangle.a.y;

    CM_Float64 scale = fmax(
        fmax(fabs(abx), fabs(aby)),
        fmax(fabs(acx), fabs(acy))
    );

    if (!isfinite(scale) || scale == 0.0)
        return false;

    abx /= scale;
    aby /= scale;
    acx /= scale;
    acy /= scale;

    CM_Float64 cross = abx * acy - aby * acx;
    CM_Float64 normalized_area = 0.5 * fabs(cross);

    if (normalized_area == 0.0)
        return false;

    if (scale > sqrt(DBL_MAX / normalized_area))
        return false;

    CM_Float64 area = normalized_area * scale * scale;

    return CM_Triangle_StoreF64(area, result);
}


bool CM_Triangle2_AreaF32(
    CM_Triangle2F32 triangle,
    CM_Float32* result
)
{
    if (result == NULL || !CM_Triangle2_IsValidF32(triangle))
        return false;

    CM_Float64 abx =
        (CM_Float64)triangle.b.x - triangle.a.x;
    CM_Float64 aby =
        (CM_Float64)triangle.b.y - triangle.a.y;

    CM_Float64 acx =
        (CM_Float64)triangle.c.x - triangle.a.x;
    CM_Float64 acy =
        (CM_Float64)triangle.c.y - triangle.a.y;

    CM_Float64 scale = fmax(
        fmax(fabs(abx), fabs(aby)),
        fmax(fabs(acx), fabs(acy))
    );

    if (!isfinite(scale) || scale == 0.0)
        return false;

    abx /= scale;
    aby /= scale;
    acx /= scale;
    acy /= scale;

    CM_Float64 cross = abx * acy - aby * acx;

    if (cross == 0.0)
        return false;

    CM_Float64 normalized_area = 0.5 * fabs(cross);

    if (scale > sqrt((CM_Float64)FLT_MAX / normalized_area))
        return false;

    CM_Float64 area =
        normalized_area * scale * scale;

    return CM_Triangle_StoreF32(area, result);
}


/* 2D Triangle Perimeter - F32 */

bool CM_Triangle2_PerimeterF32(
    CM_Triangle2F32 triangle,
    CM_Float32* result
)
{
    if (result == NULL || !CM_Triangle2_IsValidF32(triangle))
        return false;

    CM_Float64 ab = CM_Triangle_Length2(
        (CM_Float64)triangle.b.x - triangle.a.x,
        (CM_Float64)triangle.b.y - triangle.a.y
    );

    CM_Float64 bc = CM_Triangle_Length2(
        (CM_Float64)triangle.c.x - triangle.b.x,
        (CM_Float64)triangle.c.y - triangle.b.y
    );

    CM_Float64 ca = CM_Triangle_Length2(
        (CM_Float64)triangle.a.x - triangle.c.x,
        (CM_Float64)triangle.a.y - triangle.c.y
    );

    CM_Float64 perimeter = ab + bc + ca;

    return CM_Triangle_StoreF32(perimeter, result);
}

/* 2D Triangle Perimeter - F64 */

bool CM_Triangle2_PerimeterF64(
    CM_Triangle2F64 triangle,
    CM_Float64* result
)
{
    if (result == NULL || !CM_Triangle2_IsValidF64(triangle))
        return false;

    CM_Float64 ab = CM_Triangle_Length2(
        triangle.b.x - triangle.a.x,
        triangle.b.y - triangle.a.y
    );

    CM_Float64 bc = CM_Triangle_Length2(
        triangle.c.x - triangle.b.x,
        triangle.c.y - triangle.b.y
    );

    CM_Float64 ca = CM_Triangle_Length2(
        triangle.a.x - triangle.c.x,
        triangle.a.y - triangle.c.y
    );

    CM_Float64 perimeter = ab + bc + ca;

    return CM_Triangle_StoreF64(perimeter, result);
}

/* 2D Triangle Centroid - F32 */

bool CM_Triangle2_CentroidF32(
    CM_Triangle2F32 triangle,
    CM_Point2F32* result
)
{
    if (result == NULL || !CM_Triangle2_IsValidF32(triangle))
        return false;

    CM_Float64 x =
        ((CM_Float64)triangle.a.x +
         triangle.b.x +
         triangle.c.x) / 3.0;

    CM_Float64 y =
        ((CM_Float64)triangle.a.y +
         triangle.b.y +
         triangle.c.y) / 3.0;

    if (!isfinite(x) || !isfinite(y) ||
        fabs(x) > FLT_MAX || fabs(y) > FLT_MAX)
        return false;

    CM_Point2F32 temp = {
        (CM_Float32)x,
        (CM_Float32)y
    };

    *result = temp;
    return true;
}

/* 2D Triangle Centroid - F64 */

bool CM_Triangle2_CentroidF64(
    CM_Triangle2F64 triangle,
    CM_Point2F64* result
)
{
    if (result == NULL || !CM_Triangle2_IsValidF64(triangle))
        return false;

    CM_Point2F64 temp = {
        triangle.a.x / 3.0 +
        triangle.b.x / 3.0 +
        triangle.c.x / 3.0,

        triangle.a.y / 3.0 +
        triangle.b.y / 3.0 +
        triangle.c.y / 3.0
    };

    if (!isfinite(temp.x) || !isfinite(temp.y))
        return false;

    *result = temp;
    return true;
}


/* 2D Triangle Barycentric Coordinates - F32 */

bool CM_Triangle2_BarycentricCoordinatesF32(
    CM_Triangle2F32 triangle,
    CM_Point2F32 point,
    CM_Vector3F32* result
)
{
    if (result == NULL ||
        !CM_Triangle2_IsValidF32(triangle) ||
        !CM_Triangle_IsFinite2(point.x, point.y))
        return false;

    const CM_Float64 abx =
        (CM_Float64)triangle.b.x - triangle.a.x;
    const CM_Float64 aby =
        (CM_Float64)triangle.b.y - triangle.a.y;
    const CM_Float64 acx =
        (CM_Float64)triangle.c.x - triangle.a.x;
    const CM_Float64 acy =
        (CM_Float64)triangle.c.y - triangle.a.y;

    const CM_Float64 apx =
        (CM_Float64)point.x - triangle.a.x;
    const CM_Float64 apy =
        (CM_Float64)point.y - triangle.a.y;

    const CM_Float64 geometry_scale = fmax(
        fmax(fabs(abx), fabs(aby)),
        fmax(fabs(acx), fabs(acy))
    );

    const CM_Float64 point_scale =
        fmax(fabs(apx), fabs(apy));

    if (!isfinite(geometry_scale) || geometry_scale == 0.0)
        return false;

    const CM_Float64 query_scale =
        fmax(geometry_scale, point_scale);

    const CM_Float64 ratio =
        geometry_scale / query_scale;

    if (!isfinite(ratio) || ratio == 0.0)
        return false;

    const CM_Float64 bx = abx / geometry_scale;
    const CM_Float64 by = aby / geometry_scale;
    const CM_Float64 cx = acx / geometry_scale;
    const CM_Float64 cy = acy / geometry_scale;

    const CM_Float64 px = apx / query_scale;
    const CM_Float64 py = apy / query_scale;

    const CM_Float64 denominator = bx * cy - by * cx;

    if (!isfinite(denominator) || denominator == 0.0)
        return false;

    const CM_Float64 beta =
        (px * cy - py * cx) / denominator;

    const CM_Float64 gamma =
        (bx * py - by * px) / denominator;

    const CM_Float64 v = beta / ratio;
    const CM_Float64 w = gamma / ratio;
    const CM_Float64 u = 1.0 - v - w;

    if (!isfinite(u) || !isfinite(v) || !isfinite(w) ||
        fabs(u) > FLT_MAX ||
        fabs(v) > FLT_MAX ||
        fabs(w) > FLT_MAX)
        return false;

    const CM_Vector3F32 temp = {
        (CM_Float32)u,
        (CM_Float32)v,
        (CM_Float32)w
    };

    *result = temp;
    return true;
}

/* 2D Triangle Barycentric Coordinates - F64 */

bool CM_Triangle2_BarycentricCoordinatesF64(
    CM_Triangle2F64 triangle,
    CM_Point2F64 point,
    CM_Vector3F64* result
)
{
    if (result == NULL ||
        !CM_Triangle2_IsValidF64(triangle) ||
        !CM_Triangle_IsFinite2(point.x, point.y))
        return false;

    const CM_Float64 abx = triangle.b.x - triangle.a.x;
    const CM_Float64 aby = triangle.b.y - triangle.a.y;
    const CM_Float64 acx = triangle.c.x - triangle.a.x;
    const CM_Float64 acy = triangle.c.y - triangle.a.y;

    const CM_Float64 apx = point.x - triangle.a.x;
    const CM_Float64 apy = point.y - triangle.a.y;

    const CM_Float64 geometry_scale = fmax(
        fmax(fabs(abx), fabs(aby)),
        fmax(fabs(acx), fabs(acy))
    );

    const CM_Float64 point_scale =
        fmax(fabs(apx), fabs(apy));

    if (!isfinite(geometry_scale) || geometry_scale == 0.0)
        return false;

    const CM_Float64 query_scale =
        fmax(geometry_scale, point_scale);

    const CM_Float64 ratio =
        geometry_scale / query_scale;

    if (!isfinite(ratio) || ratio == 0.0)
        return false;

    const CM_Float64 bx = abx / geometry_scale;
    const CM_Float64 by = aby / geometry_scale;
    const CM_Float64 cx = acx / geometry_scale;
    const CM_Float64 cy = acy / geometry_scale;

    const CM_Float64 px = apx / query_scale;
    const CM_Float64 py = apy / query_scale;

    const CM_Float64 denominator = bx * cy - by * cx;

    if (!isfinite(denominator) || denominator == 0.0)
        return false;

    const CM_Float64 beta =
        (px * cy - py * cx) / denominator;

    const CM_Float64 gamma =
        (bx * py - by * px) / denominator;

    const CM_Float64 v = beta / ratio;
    const CM_Float64 w = gamma / ratio;
    const CM_Float64 u = 1.0 - v - w;

    if (!isfinite(u) || !isfinite(v) || !isfinite(w))
        return false;

    const CM_Vector3F64 temp = { u, v, w };

    *result = temp;
    return true;
}

/* Internal 2D Closest Point Helper */

static bool CM_Triangle2_ClosestPoint(
    CM_Float64 ax, CM_Float64 ay,
    CM_Float64 bx, CM_Float64 by,
    CM_Float64 cx, CM_Float64 cy,
    CM_Float64 px, CM_Float64 py,
    CM_Float64* result_x,
    CM_Float64* result_y
)
{
    if (result_x == NULL || result_y == NULL)
        return false;

    if (!CM_Triangle_IsFinite2(ax, ay) ||
        !CM_Triangle_IsFinite2(bx, by) ||
        !CM_Triangle_IsFinite2(cx, cy) ||
        !CM_Triangle_IsFinite2(px, py))
        return false;

    const CM_Float64 vx[3] = { ax, bx, cx };
    const CM_Float64 vy[3] = { ay, by, cy };

    CM_Float64 best_distance = INFINITY;
    CM_Float64 best_x = 0.0;
    CM_Float64 best_y = 0.0;

    for (int i = 0; i < 3; ++i)
    {
        const int j = (i + 1) % 3;

        const CM_Float64 dx = vx[j] - vx[i];
        const CM_Float64 dy = vy[j] - vy[i];

        if (!isfinite(dx) || !isfinite(dy))
            continue;

        const CM_Float64 edge_scale =
            fmax(fabs(dx), fabs(dy));

        CM_Float64 t = 0.0;

        if (edge_scale > 0.0)
        {
            const CM_Float64 sx = dx / edge_scale;
            const CM_Float64 sy = dy / edge_scale;

            const CM_Float64 length_squared =
                sx * sx + sy * sy;

            const CM_Float64 qx = px - vx[i];
            const CM_Float64 qy = py - vy[i];

            if (!isfinite(qx) || !isfinite(qy))
                continue;

            const CM_Float64 point_scale =
                fmax(fabs(qx), fabs(qy));

            if (point_scale > 0.0)
            {
                const CM_Float64 dot =
                    (qx / point_scale) * sx +
                    (qy / point_scale) * sy;

                const CM_Float64 ratio =
                    (point_scale / edge_scale) *
                    (dot / length_squared);

                if (ratio >= 1.0)
                    t = 1.0;
                else if (ratio > 0.0)
                    t = ratio;
            }
        }

        const CM_Float64 closest_x =
            vx[i] + t * dx;

        const CM_Float64 closest_y =
            vy[i] + t * dy;

        if (!isfinite(closest_x) || !isfinite(closest_y))
            continue;

        const CM_Float64 distance =
            hypot(px - closest_x, py - closest_y);

        if (isfinite(distance) && distance < best_distance)
        {
            best_distance = distance;
            best_x = closest_x;
            best_y = closest_y;
        }
    }

    if (!isfinite(best_distance))
        return false;

    *result_x = best_x;
    *result_y = best_y;

    return true;
}


/* 2D Triangle Contains Point - F32 */

bool CM_Triangle2_ContainsPointF32(
    CM_Triangle2F32 triangle,
    CM_Point2F32 point
)
{
    CM_Vector3F32 barycentric;

    if (!CM_Triangle2_BarycentricCoordinatesF32(
            triangle, point, &barycentric))
        return false;

    const CM_Float32 tolerance = 8.0f * FLT_EPSILON;

    return
        barycentric.x >= -tolerance &&
        barycentric.y >= -tolerance &&
        barycentric.z >= -tolerance;
}

/* 2D Triangle Contains Point - F64 */

bool CM_Triangle2_ContainsPointF64(
    CM_Triangle2F64 triangle,
    CM_Point2F64 point
)
{
    CM_Vector3F64 barycentric;

    if (!CM_Triangle2_BarycentricCoordinatesF64(
            triangle, point, &barycentric))
        return false;

    const CM_Float64 tolerance = 32.0 * DBL_EPSILON;

    return
        barycentric.x >= -tolerance &&
        barycentric.y >= -tolerance &&
        barycentric.z >= -tolerance;
}

/* 2D Triangle Closest Point - F32 */

bool CM_Triangle2_ClosestPointF32(
    CM_Triangle2F32 triangle,
    CM_Point2F32 point,
    CM_Point2F32* result
)
{
    if (result == NULL ||
        !CM_Triangle2_IsValidF32(triangle) ||
        !CM_Triangle_IsFinite2(point.x, point.y))
        return false;

    CM_Float64 x, y;

    if (!CM_Triangle2_ClosestPoint(
            triangle.a.x, triangle.a.y,
            triangle.b.x, triangle.b.y,
            triangle.c.x, triangle.c.y,
            point.x, point.y,
            &x, &y))
        return false;

    if (fabs(x) > FLT_MAX || fabs(y) > FLT_MAX)
        return false;

    CM_Point2F32 temp = {
        (CM_Float32)x,
        (CM_Float32)y
    };

    *result = temp;
    return true;
}

/* 2D Triangle Closest Point - F64 */

bool CM_Triangle2_ClosestPointF64(
    CM_Triangle2F64 triangle,
    CM_Point2F64 point,
    CM_Point2F64* result
)
{
    if (result == NULL ||
        !CM_Triangle2_IsValidF64(triangle) ||
        !CM_Triangle_IsFinite2(point.x, point.y))
        return false;

    CM_Float64 x, y;

    if (!CM_Triangle2_ClosestPoint(
            triangle.a.x, triangle.a.y,
            triangle.b.x, triangle.b.y,
            triangle.c.x, triangle.c.y,
            point.x, point.y,
            &x, &y))
        return false;

    CM_Point2F64 temp = { x, y };

    *result = temp;
    return true;
}


/* 2D Triangle Distance To Point - F32 */

bool CM_Triangle2_DistanceToPointF32(
    CM_Triangle2F32 triangle,
    CM_Point2F32 point,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    CM_Point2F32 closest;

    if (!CM_Triangle2_ClosestPointF32(
            triangle, point, &closest))
        return false;

    CM_Float64 dx =
        (CM_Float64)point.x - closest.x;

    CM_Float64 dy =
        (CM_Float64)point.y - closest.y;

    CM_Float64 distance = CM_Triangle_Length2(dx, dy);

    return CM_Triangle_StoreF32(distance, result);
}

/* 2D Triangle Distance To Point - F64 */

bool CM_Triangle2_DistanceToPointF64(
    CM_Triangle2F64 triangle,
    CM_Point2F64 point,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    CM_Point2F64 closest;

    if (!CM_Triangle2_ClosestPointF64(
            triangle, point, &closest))
        return false;

    CM_Float64 dx = point.x - closest.x;
    CM_Float64 dy = point.y - closest.y;

    CM_Float64 distance = CM_Triangle_Length2(dx, dy);

    return CM_Triangle_StoreF64(distance, result);
}


/* 3D Triangle Validation - F32 */

bool CM_Triangle3_IsValidF32(CM_Triangle3F32 triangle)
{
    return
        CM_Triangle_IsFinite3(
            triangle.a.x, triangle.a.y, triangle.a.z) &&
        CM_Triangle_IsFinite3(
            triangle.b.x, triangle.b.y, triangle.b.z) &&
        CM_Triangle_IsFinite3(
            triangle.c.x, triangle.c.y, triangle.c.z);
}

/* 3D Triangle Validation - F64 */

bool CM_Triangle3_IsValidF64(CM_Triangle3F64 triangle)
{
    return
        CM_Triangle_IsFinite3(
            triangle.a.x, triangle.a.y, triangle.a.z) &&
        CM_Triangle_IsFinite3(
            triangle.b.x, triangle.b.y, triangle.b.z) &&
        CM_Triangle_IsFinite3(
            triangle.c.x, triangle.c.y, triangle.c.z);
}

/* 3D Triangle Area - F32 */

bool CM_Triangle3_AreaF32(
    CM_Triangle3F32 triangle,
    CM_Float32* result
)
{
    if (result == NULL || !CM_Triangle3_IsValidF32(triangle))
        return false;

    CM_Float64 abx = (CM_Float64)triangle.b.x - triangle.a.x;
    CM_Float64 aby = (CM_Float64)triangle.b.y - triangle.a.y;
    CM_Float64 abz = (CM_Float64)triangle.b.z - triangle.a.z;

    CM_Float64 acx = (CM_Float64)triangle.c.x - triangle.a.x;
    CM_Float64 acy = (CM_Float64)triangle.c.y - triangle.a.y;
    CM_Float64 acz = (CM_Float64)triangle.c.z - triangle.a.z;

    CM_Float64 scale = fmax(
        fmax(fmax(fabs(abx), fabs(aby)), fabs(abz)),
        fmax(fmax(fabs(acx), fabs(acy)), fabs(acz))
    );

    if (!isfinite(scale) || scale == 0.0)
        return false;

    abx /= scale;
    aby /= scale;
    abz /= scale;

    acx /= scale;
    acy /= scale;
    acz /= scale;

    CM_Float64 nx = aby * acz - abz * acy;
    CM_Float64 ny = abz * acx - abx * acz;
    CM_Float64 nz = abx * acy - aby * acx;

    CM_Float64 normalized_area =
        0.5 * CM_Triangle_Length3(nx, ny, nz);

    if (normalized_area == 0.0)
        return false;

    if (scale > sqrt((CM_Float64)FLT_MAX / normalized_area))
        return false;

    CM_Float64 area =
        normalized_area * scale * scale;

    return CM_Triangle_StoreF32(area, result);
}

/* 3D Triangle Area - F64 */

bool CM_Triangle3_AreaF64(
    CM_Triangle3F64 triangle,
    CM_Float64* result
)
{
    if (result == NULL || !CM_Triangle3_IsValidF64(triangle))
        return false;

    CM_Float64 abx = triangle.b.x - triangle.a.x;
    CM_Float64 aby = triangle.b.y - triangle.a.y;
    CM_Float64 abz = triangle.b.z - triangle.a.z;

    CM_Float64 acx = triangle.c.x - triangle.a.x;
    CM_Float64 acy = triangle.c.y - triangle.a.y;
    CM_Float64 acz = triangle.c.z - triangle.a.z;

    CM_Float64 scale = fmax(
        fmax(fmax(fabs(abx), fabs(aby)), fabs(abz)),
        fmax(fmax(fabs(acx), fabs(acy)), fabs(acz))
    );

    if (!isfinite(scale) || scale == 0.0)
        return false;

    abx /= scale;
    aby /= scale;
    abz /= scale;

    acx /= scale;
    acy /= scale;
    acz /= scale;

    CM_Float64 nx = aby * acz - abz * acy;
    CM_Float64 ny = abz * acx - abx * acz;
    CM_Float64 nz = abx * acy - aby * acx;

    CM_Float64 normalized_area =
        0.5 * CM_Triangle_Length3(nx, ny, nz);

    if (normalized_area == 0.0)
        return false;

    if (scale > sqrt(DBL_MAX / normalized_area))
        return false;

    CM_Float64 area =
        normalized_area * scale * scale;

    return CM_Triangle_StoreF64(area, result);
}


/* 3D Triangle Perimeter - F32 */

bool CM_Triangle3_PerimeterF32(
    CM_Triangle3F32 triangle,
    CM_Float32* result
)
{
    if (result == NULL || !CM_Triangle3_IsValidF32(triangle))
        return false;

    CM_Float64 ab = CM_Triangle_Length3(
        (CM_Float64)triangle.b.x - triangle.a.x,
        (CM_Float64)triangle.b.y - triangle.a.y,
        (CM_Float64)triangle.b.z - triangle.a.z
    );

    CM_Float64 bc = CM_Triangle_Length3(
        (CM_Float64)triangle.c.x - triangle.b.x,
        (CM_Float64)triangle.c.y - triangle.b.y,
        (CM_Float64)triangle.c.z - triangle.b.z
    );

    CM_Float64 ca = CM_Triangle_Length3(
        (CM_Float64)triangle.a.x - triangle.c.x,
        (CM_Float64)triangle.a.y - triangle.c.y,
        (CM_Float64)triangle.a.z - triangle.c.z
    );

    return CM_Triangle_StoreF32(ab + bc + ca, result);
}

/* 3D Triangle Perimeter - F64 */

bool CM_Triangle3_PerimeterF64(
    CM_Triangle3F64 triangle,
    CM_Float64* result
)
{
    if (result == NULL || !CM_Triangle3_IsValidF64(triangle))
        return false;

    CM_Float64 ab = CM_Triangle_Length3(
        triangle.b.x - triangle.a.x,
        triangle.b.y - triangle.a.y,
        triangle.b.z - triangle.a.z
    );

    CM_Float64 bc = CM_Triangle_Length3(
        triangle.c.x - triangle.b.x,
        triangle.c.y - triangle.b.y,
        triangle.c.z - triangle.b.z
    );

    CM_Float64 ca = CM_Triangle_Length3(
        triangle.a.x - triangle.c.x,
        triangle.a.y - triangle.c.y,
        triangle.a.z - triangle.c.z
    );

    return CM_Triangle_StoreF64(ab + bc + ca, result);
}

/* 3D Triangle Centroid - F32 */

bool CM_Triangle3_CentroidF32(
    CM_Triangle3F32 triangle,
    CM_Point3F32* result
)
{
    if (result == NULL || !CM_Triangle3_IsValidF32(triangle))
        return false;

    CM_Point3F32 temp = {
        (CM_Float32)(
            ((CM_Float64)triangle.a.x +
             triangle.b.x + triangle.c.x) / 3.0
        ),
        (CM_Float32)(
            ((CM_Float64)triangle.a.y +
             triangle.b.y + triangle.c.y) / 3.0
        ),
        (CM_Float32)(
            ((CM_Float64)triangle.a.z +
             triangle.b.z + triangle.c.z) / 3.0
        )
    };

    if (!CM_Triangle_IsFinite3(temp.x, temp.y, temp.z))
        return false;

    *result = temp;
    return true;
}

/* 3D Triangle Centroid - F64 */

bool CM_Triangle3_CentroidF64(
    CM_Triangle3F64 triangle,
    CM_Point3F64* result
)
{
    if (result == NULL || !CM_Triangle3_IsValidF64(triangle))
        return false;

    CM_Point3F64 temp = {
        triangle.a.x / 3.0 +
        triangle.b.x / 3.0 +
        triangle.c.x / 3.0,

        triangle.a.y / 3.0 +
        triangle.b.y / 3.0 +
        triangle.c.y / 3.0,

        triangle.a.z / 3.0 +
        triangle.b.z / 3.0 +
        triangle.c.z / 3.0
    };

    if (!CM_Triangle_IsFinite3(temp.x, temp.y, temp.z))
        return false;

    *result = temp;
    return true;
}


/* 3D Triangle Normal - F32 */

bool CM_Triangle3_NormalF32(
    CM_Triangle3F32 triangle,
    CM_Vector3F32* result
)
{
    if (result == NULL || !CM_Triangle3_IsValidF32(triangle))
        return false;

    CM_Float64 abx = (CM_Float64)triangle.b.x - triangle.a.x;
    CM_Float64 aby = (CM_Float64)triangle.b.y - triangle.a.y;
    CM_Float64 abz = (CM_Float64)triangle.b.z - triangle.a.z;

    CM_Float64 acx = (CM_Float64)triangle.c.x - triangle.a.x;
    CM_Float64 acy = (CM_Float64)triangle.c.y - triangle.a.y;
    CM_Float64 acz = (CM_Float64)triangle.c.z - triangle.a.z;

    CM_Float64 scale = fmax(
        fmax(fmax(fabs(abx), fabs(aby)), fabs(abz)),
        fmax(fmax(fabs(acx), fabs(acy)), fabs(acz))
    );

    if (!isfinite(scale) || scale == 0.0)
        return false;

    abx /= scale;
    aby /= scale;
    abz /= scale;

    acx /= scale;
    acy /= scale;
    acz /= scale;

    CM_Float64 nx = aby * acz - abz * acy;
    CM_Float64 ny = abz * acx - abx * acz;
    CM_Float64 nz = abx * acy - aby * acx;

    CM_Float64 length = CM_Triangle_Length3(nx, ny, nz);

    if (length == 0.0 || !isfinite(length))
        return false;

    CM_Vector3F32 temp = {
        (CM_Float32)(nx / length),
        (CM_Float32)(ny / length),
        (CM_Float32)(nz / length)
    };

    *result = temp;
    return true;
}

/* 3D Triangle Normal - F64 */

bool CM_Triangle3_NormalF64(
    CM_Triangle3F64 triangle,
    CM_Vector3F64* result
)
{
    if (result == NULL || !CM_Triangle3_IsValidF64(triangle))
        return false;

    CM_Float64 abx = triangle.b.x - triangle.a.x;
    CM_Float64 aby = triangle.b.y - triangle.a.y;
    CM_Float64 abz = triangle.b.z - triangle.a.z;

    CM_Float64 acx = triangle.c.x - triangle.a.x;
    CM_Float64 acy = triangle.c.y - triangle.a.y;
    CM_Float64 acz = triangle.c.z - triangle.a.z;

    CM_Float64 scale = fmax(
        fmax(fmax(fabs(abx), fabs(aby)), fabs(abz)),
        fmax(fmax(fabs(acx), fabs(acy)), fabs(acz))
    );

    if (!isfinite(scale) || scale == 0.0)
        return false;

    abx /= scale;
    aby /= scale;
    abz /= scale;

    acx /= scale;
    acy /= scale;
    acz /= scale;

    CM_Float64 nx = aby * acz - abz * acy;
    CM_Float64 ny = abz * acx - abx * acz;
    CM_Float64 nz = abx * acy - aby * acx;

    CM_Float64 length = CM_Triangle_Length3(nx, ny, nz);

    if (length == 0.0 || !isfinite(length))
        return false;

    CM_Vector3F64 temp = {
        nx / length,
        ny / length,
        nz / length
    };

    *result = temp;
    return true;
}


/* 3D Triangle Barycentric Coordinates - F32 */

bool CM_Triangle3_BarycentricCoordinatesF32(
    CM_Triangle3F32 triangle,
    CM_Point3F32 point,
    CM_Vector3F32* result
)
{
    if (result == NULL ||
        !CM_Triangle3_IsValidF32(triangle) ||
        !CM_Triangle_IsFinite3(point.x, point.y, point.z))
        return false;

    const CM_Float64 AB[3] = {
        (CM_Float64)triangle.b.x - triangle.a.x,
        (CM_Float64)triangle.b.y - triangle.a.y,
        (CM_Float64)triangle.b.z - triangle.a.z
    };

    const CM_Float64 AC[3] = {
        (CM_Float64)triangle.c.x - triangle.a.x,
        (CM_Float64)triangle.c.y - triangle.a.y,
        (CM_Float64)triangle.c.z - triangle.a.z
    };

    const CM_Float64 AP[3] = {
        (CM_Float64)point.x - triangle.a.x,
        (CM_Float64)point.y - triangle.a.y,
        (CM_Float64)point.z - triangle.a.z
    };

    CM_Float64 geometry_scale = 0.0;
    CM_Float64 point_scale = 0.0;

    for (int i = 0; i < 3; ++i)
    {
        geometry_scale = fmax(
            geometry_scale,
            fmax(fabs(AB[i]), fabs(AC[i]))
        );

        point_scale = fmax(point_scale, fabs(AP[i]));
    }

    if (!isfinite(geometry_scale) ||
        geometry_scale == 0.0 ||
        !isfinite(point_scale))
        return false;

    const CM_Float64 query_scale =
        fmax(geometry_scale, point_scale);

    const CM_Float64 ratio =
        geometry_scale / query_scale;

    if (!isfinite(ratio) || ratio == 0.0)
        return false;

    CM_Float64 B[3];
    CM_Float64 C[3];
    CM_Float64 P[3];

    for (int i = 0; i < 3; ++i)
    {
        B[i] = AB[i] / geometry_scale;
        C[i] = AC[i] / geometry_scale;
        P[i] = AP[i] / query_scale;
    }

    const CM_Float64 nx = B[1] * C[2] - B[2] * C[1];
    const CM_Float64 ny = B[2] * C[0] - B[0] * C[2];
    const CM_Float64 nz = B[0] * C[1] - B[1] * C[0];

    const CM_Float64 denominator =
        nx * nx + ny * ny + nz * nz;

    if (!isfinite(denominator) || denominator <= 0.0)
        return false;

    const CM_Float64 d00 =
        B[0] * B[0] + B[1] * B[1] + B[2] * B[2];

    const CM_Float64 d01 =
        B[0] * C[0] + B[1] * C[1] + B[2] * C[2];

    const CM_Float64 d11 =
        C[0] * C[0] + C[1] * C[1] + C[2] * C[2];

    const CM_Float64 d20 =
        P[0] * B[0] + P[1] * B[1] + P[2] * B[2];

    const CM_Float64 d21 =
        P[0] * C[0] + P[1] * C[1] + P[2] * C[2];

    const CM_Float64 beta =
        (d11 * d20 - d01 * d21) / denominator;

    const CM_Float64 gamma =
        (d00 * d21 - d01 * d20) / denominator;

    const CM_Float64 v = beta / ratio;
    const CM_Float64 w = gamma / ratio;
    const CM_Float64 u = 1.0 - v - w;

    if (!isfinite(u) || !isfinite(v) || !isfinite(w) ||
        fabs(u) > FLT_MAX ||
        fabs(v) > FLT_MAX ||
        fabs(w) > FLT_MAX)
        return false;

    const CM_Vector3F32 temp = {
        (CM_Float32)u,
        (CM_Float32)v,
        (CM_Float32)w
    };

    *result = temp;
    return true;
}

/* 3D Triangle Barycentric Coordinates - F64 */

bool CM_Triangle3_BarycentricCoordinatesF64(
    CM_Triangle3F64 triangle,
    CM_Point3F64 point,
    CM_Vector3F64* result
)
{
    if (result == NULL ||
        !CM_Triangle3_IsValidF64(triangle) ||
        !CM_Triangle_IsFinite3(point.x, point.y, point.z))
        return false;

    const CM_Float64 AB[3] = {
        triangle.b.x - triangle.a.x,
        triangle.b.y - triangle.a.y,
        triangle.b.z - triangle.a.z
    };

    const CM_Float64 AC[3] = {
        triangle.c.x - triangle.a.x,
        triangle.c.y - triangle.a.y,
        triangle.c.z - triangle.a.z
    };

    const CM_Float64 AP[3] = {
        point.x - triangle.a.x,
        point.y - triangle.a.y,
        point.z - triangle.a.z
    };

    CM_Float64 geometry_scale = 0.0;
    CM_Float64 point_scale = 0.0;

    for (int i = 0; i < 3; ++i)
    {
        if (!isfinite(AB[i]) ||
            !isfinite(AC[i]) ||
            !isfinite(AP[i]))
            return false;

        geometry_scale = fmax(
            geometry_scale,
            fmax(fabs(AB[i]), fabs(AC[i]))
        );

        point_scale = fmax(point_scale, fabs(AP[i]));
    }

    if (geometry_scale == 0.0)
        return false;

    const CM_Float64 query_scale =
        fmax(geometry_scale, point_scale);

    const CM_Float64 ratio =
        geometry_scale / query_scale;

    if (ratio == 0.0 || !isfinite(ratio))
        return false;

    CM_Float64 B[3];
    CM_Float64 C[3];
    CM_Float64 P[3];

    for (int i = 0; i < 3; ++i)
    {
        B[i] = AB[i] / geometry_scale;
        C[i] = AC[i] / geometry_scale;
        P[i] = AP[i] / query_scale;
    }

    const CM_Float64 N[3] = {
        B[1] * C[2] - B[2] * C[1],
        B[2] * C[0] - B[0] * C[2],
        B[0] * C[1] - B[1] * C[0]
    };

    const CM_Float64 denominator =
        N[0] * N[0] +
        N[1] * N[1] +
        N[2] * N[2];

    if (denominator <= 0.0 || !isfinite(denominator))
        return false;

    const CM_Float64 d00 =
        B[0] * B[0] +
        B[1] * B[1] +
        B[2] * B[2];

    const CM_Float64 d01 =
        B[0] * C[0] +
        B[1] * C[1] +
        B[2] * C[2];

    const CM_Float64 d11 =
        C[0] * C[0] +
        C[1] * C[1] +
        C[2] * C[2];

    const CM_Float64 d20 =
        P[0] * B[0] +
        P[1] * B[1] +
        P[2] * B[2];

    const CM_Float64 d21 =
        P[0] * C[0] +
        P[1] * C[1] +
        P[2] * C[2];

    const CM_Float64 beta =
        (d11 * d20 - d01 * d21) / denominator;

    const CM_Float64 gamma =
        (d00 * d21 - d01 * d20) / denominator;

    const CM_Float64 v = beta / ratio;
    const CM_Float64 w = gamma / ratio;
    const CM_Float64 u = 1.0 - v - w;

    if (!isfinite(u) ||
        !isfinite(v) ||
        !isfinite(w))
        return false;

    const CM_Vector3F64 temp = {
        u, v, w
    };

    *result = temp;

    return true;
}

/* 3D Triangle Contains Point - F32 */

bool CM_Triangle3_ContainsPointF32(
    CM_Triangle3F32 triangle,
    CM_Point3F32 point
)
{
    if (!CM_Triangle3_IsValidF32(triangle) ||
        !CM_Triangle_IsFinite3(point.x, point.y, point.z))
        return false;

    CM_Vector3F32 normal;

    if (!CM_Triangle3_NormalF32(triangle, &normal))
        return false;

    CM_Float64 abx = (CM_Float64)triangle.b.x - triangle.a.x;
    CM_Float64 aby = (CM_Float64)triangle.b.y - triangle.a.y;
    CM_Float64 abz = (CM_Float64)triangle.b.z - triangle.a.z;

    CM_Float64 acx = (CM_Float64)triangle.c.x - triangle.a.x;
    CM_Float64 acy = (CM_Float64)triangle.c.y - triangle.a.y;
    CM_Float64 acz = (CM_Float64)triangle.c.z - triangle.a.z;

    CM_Float64 scale = fmax(
        CM_Triangle_Length3(abx, aby, abz),
        CM_Triangle_Length3(acx, acy, acz)
    );

    CM_Float64 apx = (CM_Float64)point.x - triangle.a.x;
    CM_Float64 apy = (CM_Float64)point.y - triangle.a.y;
    CM_Float64 apz = (CM_Float64)point.z - triangle.a.z;

    if (!isfinite(scale) || !isfinite(apx) ||
        !isfinite(apy) || !isfinite(apz) || scale == 0.0)
        return false;

    CM_Float64 plane_distance =
        apx * normal.x + apy * normal.y + apz * normal.z;

    CM_Float64 tolerance = 32.0 * FLT_EPSILON * scale;

    if (!isfinite(plane_distance) ||
        fabs(plane_distance) > tolerance)
        return false;

    CM_Vector3F32 barycentric;

    if (!CM_Triangle3_BarycentricCoordinatesF32(
            triangle, point, &barycentric))
        return false;

    const CM_Float64 barycentric_tolerance = 32.0 * FLT_EPSILON;

    return barycentric.x >= -barycentric_tolerance &&
           barycentric.y >= -barycentric_tolerance &&
           barycentric.z >= -barycentric_tolerance;
}

/* 3D Triangle Contains Point - F64 */

bool CM_Triangle3_ContainsPointF64(
    CM_Triangle3F64 triangle,
    CM_Point3F64 point
)
{
    if (!CM_Triangle3_IsValidF64(triangle) ||
        !CM_Triangle_IsFinite3(point.x, point.y, point.z))
        return false;

    CM_Vector3F64 normal;

    if (!CM_Triangle3_NormalF64(triangle, &normal))
        return false;

    CM_Float64 abx = triangle.b.x - triangle.a.x;
    CM_Float64 aby = triangle.b.y - triangle.a.y;
    CM_Float64 abz = triangle.b.z - triangle.a.z;

    CM_Float64 acx = triangle.c.x - triangle.a.x;
    CM_Float64 acy = triangle.c.y - triangle.a.y;
    CM_Float64 acz = triangle.c.z - triangle.a.z;

    CM_Float64 scale = fmax(
        CM_Triangle_Length3(abx, aby, abz),
        CM_Triangle_Length3(acx, acy, acz)
    );

    CM_Float64 apx = point.x - triangle.a.x;
    CM_Float64 apy = point.y - triangle.a.y;
    CM_Float64 apz = point.z - triangle.a.z;

    if (!isfinite(scale) || !isfinite(apx) ||
        !isfinite(apy) || !isfinite(apz) || scale == 0.0)
        return false;

    CM_Float64 plane_distance =
        apx * normal.x + apy * normal.y + apz * normal.z;

    CM_Float64 tolerance = 64.0 * DBL_EPSILON * scale;

    if (!isfinite(plane_distance) ||
        fabs(plane_distance) > tolerance)
        return false;

    CM_Vector3F64 barycentric;

    if (!CM_Triangle3_BarycentricCoordinatesF64(
            triangle, point, &barycentric))
        return false;

    const CM_Float64 barycentric_tolerance = 64.0 * DBL_EPSILON;

    return barycentric.x >= -barycentric_tolerance &&
           barycentric.y >= -barycentric_tolerance &&
           barycentric.z >= -barycentric_tolerance;
}

static bool CM_Triangle3_ClosestPoint(
    double ax, double ay, double az,
    double bx, double by, double bz,
    double cx, double cy, double cz,
    double px, double py, double pz,
    double* result_x,
    double* result_y,
    double* result_z
)
{
    if (result_x == NULL || result_y == NULL || result_z == NULL)
        return false;

    const double inputs[] = {
        ax, ay, az, bx, by, bz,
        cx, cy, cz, px, py, pz
    };

    for (int i = 0; i < 12; ++i)
    {
        if (!isfinite(inputs[i]))
            return false;
    }

    /*
     * Work in coordinates relative to A.
     */

    const double AB[3] = {
        bx - ax, by - ay, bz - az
    };

    const double AC[3] = {
        cx - ax, cy - ay, cz - az
    };

    const double AP[3] = {
        px - ax, py - ay, pz - az
    };

    for (int i = 0; i < 3; ++i)
    {
        if (!isfinite(AB[i]) ||
            !isfinite(AC[i]) ||
            !isfinite(AP[i]))
            return false;
    }

    double geometry_scale = 0.0;
    double point_scale = 0.0;

    for (int i = 0; i < 3; ++i)
    {
        geometry_scale = fmax(
            geometry_scale,
            fmax(fabs(AB[i]), fabs(AC[i]))
        );

        point_scale = fmax(point_scale, fabs(AP[i]));
    }

    if (geometry_scale == 0.0)
    {
        *result_x = ax;
        *result_y = ay;
        *result_z = az;
        return true;
    }

    /*
     * Independently normalize triangle geometry and query point.
     */

    const double qscale = fmax(geometry_scale, point_scale);
    const double ratio = geometry_scale / qscale;

    double B[3];
    double C[3];
    double P[3];

    for (int i = 0; i < 3; ++i)
    {
        B[i] = AB[i] / geometry_scale;
        C[i] = AC[i] / geometry_scale;
        P[i] = AP[i] / qscale;
    }

    /*
     * Triangle normal and degeneracy test.
     */

    const double N[3] = {
        B[1] * C[2] - B[2] * C[1],
        B[2] * C[0] - B[0] * C[2],
        B[0] * C[1] - B[1] * C[0]
    };

    const double normal_length = hypot(
        hypot(N[0], N[1]),
        N[2]
    );

    if (!isfinite(normal_length))
        return false;

    const bool degenerate = normal_length == 0.0;

    double best_Q[3] = { 0.0, 0.0, 0.0 };

    double best_score = -INFINITY;
    double best_dot_pq = -INFINITY;
    double best_dot_qq = INFINITY;

    bool found = false;

    /*
     * For a non-degenerate triangle, test its plane projection.
     */

    if (!degenerate)
    {
        const double d00 =
            B[0] * B[0] +
            B[1] * B[1] +
            B[2] * B[2];

        const double d01 =
            B[0] * C[0] +
            B[1] * C[1] +
            B[2] * C[2];

        const double d11 =
            C[0] * C[0] +
            C[1] * C[1] +
            C[2] * C[2];

        const double d20 =
            P[0] * B[0] +
            P[1] * B[1] +
            P[2] * B[2];

        const double d21 =
            P[0] * C[0] +
            P[1] * C[1] +
            P[2] * C[2];

        const double denominator =
            normal_length * normal_length;

        if (denominator > 0.0 && isfinite(denominator))
        {
            const double beta =
                (d11 * d20 - d01 * d21) / denominator;

            const double gamma =
                (d00 * d21 - d01 * d20) / denominator;

            if (isfinite(beta) && isfinite(gamma) &&
                beta >= 0.0 && gamma >= 0.0 &&
                beta <= ratio && gamma <= ratio &&
                beta <= ratio - gamma)
            {
                const double v = beta / ratio;
                const double w = gamma / ratio;

                best_Q[0] = B[0] * v + C[0] * w;
                best_Q[1] = B[1] * v + C[1] * w;
                best_Q[2] = B[2] * v + C[2] * w;

                best_dot_pq =
                    P[0] * best_Q[0] +
                    P[1] * best_Q[1] +
                    P[2] * best_Q[2];

                best_dot_qq =
                    best_Q[0] * best_Q[0] +
                    best_Q[1] * best_Q[1] +
                    best_Q[2] * best_Q[2];

                best_score =
                    2.0 * best_dot_pq -
                    ratio * best_dot_qq;

                if (!isfinite(best_score))
                    return false;

                if (!isfinite(best_dot_pq) ||
                    !isfinite(best_dot_qq))
                    return false;

                found = true;
            }
        }
    }

    /*
     * Evaluate all three edges.
     *
     * Compare candidates lexicographically:
     * 1. Prefer the greater dot(P, Q).
     * 2. If equal, prefer the smaller dot(Q, Q).
     *
     * This avoids losing small geometric differences when
     * the query point is extremely far from the triangle.
     */

    const double vertices[3][3] = {
        { 0.0, 0.0, 0.0 },
        { B[0], B[1], B[2] },
        { C[0], C[1], C[2] }
    };

    for (int edge = 0; edge < 3; ++edge)
    {
        const double* S = vertices[edge];
        const double* T = vertices[(edge + 1) % 3];

        double E[3];

        for (int i = 0; i < 3; ++i)
            E[i] = T[i] - S[i];

        const double length_squared =
            E[0] * E[0] +
            E[1] * E[1] +
            E[2] * E[2];

        if (length_squared == 0.0)
            continue;

        /*
         * Calculate projection numerator without subtracting
         * nearly equal values before the dot product.
         */

        const double numerator =
            P[0] * E[0] +
            P[1] * E[1] +
            P[2] * E[2] -
            ratio * (
                S[0] * E[0] +
                S[1] * E[1] +
                S[2] * E[2]
            );

        const double limit = ratio * length_squared;

        if (!isfinite(numerator) || !isfinite(limit))
            return false;

        double t;

        if (numerator <= 0.0)
            t = 0.0;
        else if (numerator >= limit)
            t = 1.0;
        else
            t = numerator / limit;

        double Q[3];

        for (int i = 0; i < 3; ++i)
            Q[i] = S[i] + t * E[i];

        const double dot_pq =
            P[0] * Q[0] +
            P[1] * Q[1] +
            P[2] * Q[2];

        const double dot_qq =
            Q[0] * Q[0] +
            Q[1] * Q[1] +
            Q[2] * Q[2];

        const double score =
            2.0 * dot_pq -
            ratio * dot_qq;

        if (!isfinite(score) ||
            !isfinite(dot_pq) ||
            !isfinite(dot_qq))
            return false;

        if (!found ||
            score > best_score ||
            (score == best_score &&
             (dot_pq > best_dot_pq ||
              (dot_pq == best_dot_pq &&
               dot_qq < best_dot_qq))))
        {
            best_score = score;
            best_dot_pq = dot_pq;
            best_dot_qq = dot_qq;

            for (int i = 0; i < 3; ++i)
                best_Q[i] = Q[i];

            found = true;
        }
    }

    if (!found)
        return false;

    /*
     * Convert the local result back to world coordinates.
     * Keep caller outputs unchanged until all checks pass.
     */

    const double final_x = ax + best_Q[0] * geometry_scale;
    const double final_y = ay + best_Q[1] * geometry_scale;
    const double final_z = az + best_Q[2] * geometry_scale;

    if (!isfinite(final_x) ||
        !isfinite(final_y) ||
        !isfinite(final_z))
        return false;

    *result_x = final_x;
    *result_y = final_y;
    *result_z = final_z;

    return true;
}

/* 3D Triangle Closest Point - F32 */

bool CM_Triangle3_ClosestPointF32(
    CM_Triangle3F32 triangle,
    CM_Point3F32 point,
    CM_Point3F32* result
)
{
    if (result == NULL ||
        !CM_Triangle3_IsValidF32(triangle) ||
        !CM_Triangle_IsFinite3(point.x, point.y, point.z))
        return false;

    double x, y, z;

    if (!CM_Triangle3_ClosestPoint(
            triangle.a.x, triangle.a.y, triangle.a.z,
            triangle.b.x, triangle.b.y, triangle.b.z,
            triangle.c.x, triangle.c.y, triangle.c.z,
            point.x, point.y, point.z,
            &x, &y, &z))
        return false;

    if (!isfinite(x) || !isfinite(y) || !isfinite(z) ||
        fabs(x) > FLT_MAX || fabs(y) > FLT_MAX ||
        fabs(z) > FLT_MAX)
        return false;

    CM_Point3F32 temp = {
        (CM_Float32)x,
        (CM_Float32)y,
        (CM_Float32)z
    };

    *result = temp;
    return true;
}

/* 3D Triangle Closest Point - F64 */

bool CM_Triangle3_ClosestPointF64(
    CM_Triangle3F64 triangle,
    CM_Point3F64 point,
    CM_Point3F64* result
)
{
    if (result == NULL ||
        !CM_Triangle3_IsValidF64(triangle) ||
        !CM_Triangle_IsFinite3(point.x, point.y, point.z))
        return false;

    double x, y, z;

    if (!CM_Triangle3_ClosestPoint(
            triangle.a.x, triangle.a.y, triangle.a.z,
            triangle.b.x, triangle.b.y, triangle.b.z,
            triangle.c.x, triangle.c.y, triangle.c.z,
            point.x, point.y, point.z,
            &x, &y, &z))
        return false;

    if (!isfinite(x) || !isfinite(y) || !isfinite(z))
        return false;

    CM_Point3F64 temp = { x, y, z };

    *result = temp;
    return true;
}


/* 3D Triangle Distance To Point - F32 */

bool CM_Triangle3_DistanceToPointF32(
    CM_Triangle3F32 triangle,
    CM_Point3F32 point,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    CM_Point3F32 closest;

    if (!CM_Triangle3_ClosestPointF32(
            triangle, point, &closest))
        return false;

    const double dx = (double)point.x - closest.x;
    const double dy = (double)point.y - closest.y;
    const double dz = (double)point.z - closest.z;

    const double distance = CM_Triangle_Length3(dx, dy, dz);

    return CM_Triangle_StoreF32(distance, result);
}

/* 3D Triangle Distance To Point - F64 */

bool CM_Triangle3_DistanceToPointF64(
    CM_Triangle3F64 triangle,
    CM_Point3F64 point,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    CM_Point3F64 closest;

    if (!CM_Triangle3_ClosestPointF64(
            triangle, point, &closest))
        return false;

    const double dx = point.x - closest.x;
    const double dy = point.y - closest.y;
    const double dz = point.z - closest.z;

    const double distance = CM_Triangle_Length3(dx, dy, dz);

    return CM_Triangle_StoreF64(distance, result);
}
