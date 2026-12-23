
#include <math.h>
#include <float.h>

#include "CosmoMath/Geometry/Circle.h"

/* Circle Constants */

#define CM_CIRCLE_PI 3.14159265358979323846

/* Circumference */

bool CM_Circle_CircumferenceF32(CM_CircleF32 circle, CM_Float32* result)
{
    if (result == NULL ||
        !isfinite(circle.radius) ||
        circle.radius < 0.0f)
        return false;

    double circumference = 2.0 * CM_CIRCLE_PI * (double)circle.radius;

    if (!isfinite(circumference) || circumference > FLT_MAX)
        return false;

    *result = (CM_Float32)circumference;
    return true;
}

bool CM_Circle_CircumferenceF64(CM_CircleF64 circle, CM_Float64* result)
{
    if (result == NULL ||
        !isfinite(circle.radius) ||
        circle.radius < 0.0)
        return false;

    double circumference = 2.0 * CM_CIRCLE_PI * circle.radius;

    if (!isfinite(circumference))
        return false;

    *result = circumference;
    return true;
}

/* Area */

bool CM_Circle_AreaF32(CM_CircleF32 circle, CM_Float32* result)
{
    if (result == NULL ||
        !isfinite(circle.radius) ||
        circle.radius < 0.0f)
        return false;

    double radius = (double)circle.radius;
    double area = CM_CIRCLE_PI * radius * radius;

    if (!isfinite(area) || area > FLT_MAX)
        return false;

    *result = (CM_Float32)area;
    return true;
}

bool CM_Circle_AreaF64(CM_CircleF64 circle, CM_Float64* result)
{
    if (result == NULL ||
        !isfinite(circle.radius) ||
        circle.radius < 0.0)
        return false;

    double area = CM_CIRCLE_PI * circle.radius * circle.radius;

    if (!isfinite(area))
        return false;

    *result = area;
    return true;
}

/* Contains Point */

bool CM_Circle_ContainsPointF32(CM_CircleF32 circle, CM_Point2F32 point)
{
    if (!isfinite(circle.center.x) ||
        !isfinite(circle.center.y) ||
        !isfinite(circle.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        circle.radius < 0.0f)
        return false;

    double dx = (double)point.x - circle.center.x;
    double dy = (double)point.y - circle.center.y;
    double radius = circle.radius;

    return hypot(dx, dy) <= radius;
}

bool CM_Circle_ContainsPointF64(CM_CircleF64 circle, CM_Point2F64 point)
{
    if (!isfinite(circle.center.x) ||
        !isfinite(circle.center.y) ||
        !isfinite(circle.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        circle.radius < 0.0)
        return false;

    double dx = point.x - circle.center.x;
    double dy = point.y - circle.center.y;

    return hypot(dx, dy) <= circle.radius;
}

/* Closest Point */

bool CM_Circle_ClosestPointF32(
    CM_CircleF32 circle,
    CM_Point2F32 point,
    CM_Point2F32* result)
{
    if (result == NULL ||
        !isfinite(circle.center.x) ||
        !isfinite(circle.center.y) ||
        !isfinite(circle.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        circle.radius < 0.0f)
        return false;

    double dx = (double)point.x - circle.center.x;
    double dy = (double)point.y - circle.center.y;
    double distance = hypot(dx, dy);

    CM_Point2F32 output;

    if (distance == 0.0)
    {
        output.x = circle.center.x + circle.radius;
        output.y = circle.center.y;
    }
    else
    {
        output.x = (CM_Float32)(circle.center.x +
            (double)circle.radius * dx / distance);

        output.y = (CM_Float32)(circle.center.y +
            (double)circle.radius * dy / distance);
    }

    if (!isfinite(output.x) || !isfinite(output.y))
        return false;

    *result = output;
    return true;
}

bool CM_Circle_ClosestPointF64(
    CM_CircleF64 circle,
    CM_Point2F64 point,
    CM_Point2F64* result)
{
    if (result == NULL ||
        !isfinite(circle.center.x) ||
        !isfinite(circle.center.y) ||
        !isfinite(circle.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        circle.radius < 0.0)
        return false;

    double dx = point.x - circle.center.x;
    double dy = point.y - circle.center.y;

    if (!isfinite(dx) || !isfinite(dy))
        return false;

    CM_Point2F64 output;

    if (dx == 0.0 && dy == 0.0)
    {
        output.x = circle.center.x + circle.radius;
        output.y = circle.center.y;
    }
    else
    {
        double scale = fmax(fabs(dx), fabs(dy));

        double normalized_x = dx / scale;
        double normalized_y = dy / scale;

        double normalized_length = hypot(normalized_x, normalized_y);

        output.x = circle.center.x +
            circle.radius * (normalized_x / normalized_length);

        output.y = circle.center.y +
            circle.radius * (normalized_y / normalized_length);
    }

    if (!isfinite(output.x) || !isfinite(output.y))
        return false;

    *result = output;
    return true;
}

/* Distance To Point */

bool CM_Circle_DistanceToPointF32(
    CM_CircleF32 circle,
    CM_Point2F32 point,
    CM_Float32* result)
{
    if (result == NULL ||
        !isfinite(circle.center.x) ||
        !isfinite(circle.center.y) ||
        !isfinite(circle.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        circle.radius < 0.0f)
        return false;

    double dx = (double)point.x - circle.center.x;
    double dy = (double)point.y - circle.center.y;

    double radial_distance = hypot(dx, dy);
    double distance = fabs(radial_distance - (double)circle.radius);

    if (!isfinite(distance) || distance > FLT_MAX)
        return false;

    *result = (CM_Float32)distance;
    return true;
}

bool CM_Circle_DistanceToPointF64(
    CM_CircleF64 circle,
    CM_Point2F64 point,
    CM_Float64* result)
{
    if (result == NULL ||
        !isfinite(circle.center.x) ||
        !isfinite(circle.center.y) ||
        !isfinite(circle.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        circle.radius < 0.0)
        return false;

    double dx = point.x - circle.center.x;
    double dy = point.y - circle.center.y;

    if (!isfinite(dx) || !isfinite(dy))
        return false;

    double radial_distance = hypot(dx, dy);
    double distance = fabs(radial_distance - circle.radius);

    if (!isfinite(distance))
        return false;

    *result = distance;
    return true;
}
