
#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdbool.h>

#include "CosmoMath/Geometry/Geometry.h"

static int CM_Test_Line2_PointAtParameterF32(void)
{
    CM_Line2F32 line = {
        .origin = { 2.0f, 3.0f },
        .direction = { 4.0f, 2.0f }
    };

    CM_Point2F32 result = { 0.0f, 0.0f };

    if (!CM_Line2_PointAtParameterF32(line, 2.0f, &result))
        return 1;

    if (result.x != 10.0f || result.y != 7.0f)
        return 1;

    /* Negative Parameter */
    if (!CM_Line2_PointAtParameterF32(line, -1.0f, &result))
        return 1;

    if (result.x != -2.0f || result.y != 1.0f)
            return 1;

    /* Zero Parameter */

    if (!CM_Line2_PointAtParameterF32(line, 0.0f, &result))
        return 1;

    if (result.x != 2.0f || result.y != 3.0f)
        return 1;

    /* Zero Direction */

    CM_Line2F32 invalid_line = {
        .origin = { 2.0f, 3.0f },
        .direction = { 0.0f, 0.0f }
    };

    if (CM_Line2_PointAtParameterF32(invalid_line, 1.0f, &result))
        return 1;

    /* NULL Result */

    if (CM_Line2_PointAtParameterF32(line, 1.0f, NULL))
        return 1;

    /* NaN Parameter */

    if (CM_Line2_PointAtParameterF32(line, NAN, &result))
        return 1;

    /* Infinity Parameter */

    if (CM_Line2_PointAtParameterF32(line, INFINITY, &result))
        return 1;

    /* NaN Origin */

    CM_Line2F32 nan_line = line;
    nan_line.origin.x = NAN;

    if (CM_Line2_PointAtParameterF32(nan_line, 1.0f, &result))
        return 1;

    /* Infinite Direction */

    CM_Line2F32 infinite_line = line;
    infinite_line.direction.y = INFINITY;

    if (CM_Line2_PointAtParameterF32(infinite_line, 1.0f, &result))
        return 1;

    /* Output Must Remain Unchanged On Failure */

    result = (CM_Point2F32){ 123.0f, 456.0f };

    if (CM_Line2_PointAtParameterF32(invalid_line, 1.0f, &result))
        return 1;

    if (result.x != 123.0f || result.y != 456.0f)
        return 1;

    /* Result Overflow */

    CM_Line2F32 overflow_line = {
        .origin = { FLT_MAX, 0.0f },
        .direction = { FLT_MAX, 0.0f }
    };

    if (CM_Line2_PointAtParameterF32(overflow_line, 1.0f, &result))
        return 1;

    if (result.x != 123.0f || result.y != 456.0f)
        return 1;

    return 0;
}

static int CM_Test_Line2_PointAtParameterF64(void)
{
    CM_Line2F64 line = {
        .origin = { 2.0, 3.0 },
        .direction = { 4.0, 2.0 }
    };

    CM_Point2F64 result = { 0.0, 0.0 };

    if (!CM_Line2_PointAtParameterF64(line, 2.0, &result))
        return 1;

    if (result.x != 10.0 || result.y != 7.0)
        return 1;

    /* Negative Parameter */

    if (!CM_Line2_PointAtParameterF64(line, -1.0, &result))
        return 1;

    if (result.x != -2.0 || result.y != 1.0)
        return 1;

    /* Zero Parameter */

    if (!CM_Line2_PointAtParameterF64(line, 0.0, &result))
        return 1;

    if (result.x != 2.0 || result.y != 3.0)
        return 1;

    /* Zero Direction */

    CM_Line2F64 invalid_line = {
        .origin = { 2.0, 3.0 },
        .direction = { 0.0, 0.0 }
    };

    if (CM_Line2_PointAtParameterF64(invalid_line, 1.0, &result))
        return 1;

    /* NULL Result */

    if (CM_Line2_PointAtParameterF64(line, 1.0, NULL))
        return 1;

    /* NaN Parameter */

    if (CM_Line2_PointAtParameterF64(line, NAN, &result))
        return 1;

    /* Infinity Parameter */

    if (CM_Line2_PointAtParameterF64(line, INFINITY, &result))
        return 1;

    /* NaN Origin */

    CM_Line2F64 nan_line = line;
    nan_line.origin.x = NAN;

    if (CM_Line2_PointAtParameterF64(nan_line, 1.0, &result))
        return 1;

    /* Infinite Direction */

    CM_Line2F64 infinite_line = line;
    infinite_line.direction.y = INFINITY;

    if (CM_Line2_PointAtParameterF64(infinite_line, 1.0, &result))
        return 1;

    return 0;
}

static int CM_Test_Line3_PointAtParameterF32(void)
{
    CM_Line3F32 line = {
        .origin = { 2.0f, 3.0f, 4.0f },
        .direction = { 4.0f, 2.0f, 3.0f }
    };

    CM_Point3F32 result = { 0.0f, 0.0f, 0.0f };

    if (!CM_Line3_PointAtParameterF32(line, 2.0f, &result))
        return 1;

    if (result.x != 10.0f ||
        result.y != 7.0f ||
        result.z != 10.0f)
        return 1;

    /* Negative Parameter */

    if (!CM_Line3_PointAtParameterF32(line, -1.0f, &result))
        return 1;

    if (result.x != -2.0f ||
        result.y != 1.0f ||
        result.z != 1.0f)
        return 1;

    /* Zero Parameter */

    if (!CM_Line3_PointAtParameterF32(line, 0.0f, &result))
        return 1;

    if (result.x != 2.0f ||
        result.y != 3.0f ||
        result.z != 4.0f)
        return 1;

    /* Zero Direction */

    CM_Line3F32 invalid_line = {
        .origin = { 2.0f, 3.0f, 4.0f },
        .direction = { 0.0f, 0.0f, 0.0f }
    };

    if (CM_Line3_PointAtParameterF32(invalid_line, 1.0f, &result))
        return 1;

    /* NULL Result */

    if (CM_Line3_PointAtParameterF32(line, 1.0f, NULL))
        return 1;

    /* NaN Parameter */

    if (CM_Line3_PointAtParameterF32(line, NAN, &result))
        return 1;

    /* Infinity Parameter */

    if (CM_Line3_PointAtParameterF32(line, INFINITY, &result))
        return 1;

    /* NaN Origin */

    CM_Line3F32 nan_line = line;
    nan_line.origin.z = NAN;

    if (CM_Line3_PointAtParameterF32(nan_line, 1.0f, &result))
        return 1;

    /* Infinite Direction */

    CM_Line3F32 infinite_line = line;
    infinite_line.direction.y = INFINITY;

    if (CM_Line3_PointAtParameterF32(infinite_line, 1.0f, &result))
        return 1;

    /* Output Must Remain Unchanged On Failure */

    result = (CM_Point3F32){ 123.0f, 456.0f, 789.0f };

    if (CM_Line3_PointAtParameterF32(invalid_line, 1.0f, &result))
        return 1;

    if (result.x != 123.0f ||
        result.y != 456.0f ||
        result.z != 789.0f)
        return 1;

    /* Result Overflow */

    CM_Line3F32 overflow_line = {
        .origin = { FLT_MAX, 0.0f, 0.0f },
        .direction = { FLT_MAX, 0.0f, 0.0f }
    };

    if (CM_Line3_PointAtParameterF32(overflow_line, 1.0f, &result))
        return 1;

    if (result.x != 123.0f ||
        result.y != 456.0f ||
        result.z != 789.0f)
        return 1;

    return 0;
}

static int CM_Test_Line3_PointAtParameterF64(void)
{
    CM_Line3F64 line = {
        .origin = { 2.0, 3.0, 4.0 },
        .direction = { 4.0, 2.0, 3.0 }
    };

    CM_Point3F64 result = { 0.0, 0.0, 0.0 };

    if (!CM_Line3_PointAtParameterF64(line, 2.0, &result))
        return 1;

    if (result.x != 10.0 ||
        result.y != 7.0 ||
        result.z != 10.0)
        return 1;

    /* Negative Parameter */

    if (!CM_Line3_PointAtParameterF64(line, -1.0, &result))
        return 1;

    if (result.x != -2.0 ||
        result.y != 1.0 ||
        result.z != 1.0)
        return 1;

    /* Zero Parameter */

    if (!CM_Line3_PointAtParameterF64(line, 0.0, &result))
        return 1;

    if (result.x != 2.0 ||
        result.y != 3.0 ||
        result.z != 4.0)
        return 1;

    /* Zero Direction */

    CM_Line3F64 invalid_line = {
        .origin = { 2.0, 3.0, 4.0 },
        .direction = { 0.0, 0.0, 0.0 }
    };

    if (CM_Line3_PointAtParameterF64(invalid_line, 1.0, &result))
        return 1;

    /* NULL Result */

    if (CM_Line3_PointAtParameterF64(line, 1.0, NULL))
        return 1;

    /* NaN Parameter */

    if (CM_Line3_PointAtParameterF64(line, NAN, &result))
        return 1;

    /* Infinity Parameter */

    if (CM_Line3_PointAtParameterF64(line, INFINITY, &result))
        return 1;

    /* NaN Origin */

    CM_Line3F64 nan_line = line;
    nan_line.origin.z = NAN;

    if (CM_Line3_PointAtParameterF64(nan_line, 1.0, &result))
        return 1;

    /* Infinite Direction */

    CM_Line3F64 infinite_line = line;
    infinite_line.direction.y = INFINITY;

    if (CM_Line3_PointAtParameterF64(infinite_line, 1.0, &result))
        return 1;

    /* Output Must Remain Unchanged On Failure */

    result = (CM_Point3F64){ 123.0, 456.0, 789.0 };

    if (CM_Line3_PointAtParameterF64(invalid_line, 1.0, &result))
        return 1;

    if (result.x != 123.0 ||
        result.y != 456.0 ||
        result.z != 789.0)
        return 1;

    /* Result Overflow */

    CM_Line3F64 overflow_line = {
        .origin = { DBL_MAX, 0.0, 0.0 },
        .direction = { DBL_MAX, 0.0, 0.0 }
    };

    if (CM_Line3_PointAtParameterF64(overflow_line, 1.0, &result))
        return 1;

    if (result.x != 123.0 ||
        result.y != 456.0 ||
        result.z != 789.0)
        return 1;

    return 0;
}

static int CM_Test_Line2_ClosestPointF32(void)
{
    CM_Line2F32 line =
    {
        .origin = { 0.0f, 0.0f },
        .direction = { 1.0f, 0.0f }
    };

    CM_Point2F32 point = { 3.0f, 4.0f };
    CM_Point2F32 result = { -1.0f, -1.0f };

    if (!CM_Line2_ClosestPointF32(line, point, &result))
        return 1;

    if (fabsf(result.x - 3.0f) > 0.0001f ||
        fabsf(result.y - 0.0f) > 0.0001f)
        return 1;

    /* Negative projection */

    point = (CM_Point2F32){ -3.0f, 4.0f };

    if (!CM_Line2_ClosestPointF32(line, point, &result))
        return 1;

    if (fabsf(result.x - (-3.0f)) > 0.0001f ||
        fabsf(result.y) > 0.0001f)
        return 1;

    /* Zero direction */

    CM_Line2F32 invalid_line = line;
    invalid_line.direction = (CM_Vector2F32){ 0.0f, 0.0f };

    result = (CM_Point2F32){ 10.0f, 20.0f };

    if (CM_Line2_ClosestPointF32(invalid_line, point, &result))
        return 1;

    if (result.x != 10.0f || result.y != 20.0f)
        return 1;

    /* Null result */

    if (CM_Line2_ClosestPointF32(line, point, NULL))
        return 1;

    /* NaN input */

    point.x = NAN;

    if (CM_Line2_ClosestPointF32(line, point, &result))
        return 1;

    if (result.x != 10.0f || result.y != 20.0f)
        return 1;

    /* Infinite direction */

    point = (CM_Point2F32){ -3.0f, 4.0f };

    invalid_line = line;
    invalid_line.direction.x = INFINITY;

    if (CM_Line2_ClosestPointF32(invalid_line, point, &result))
        return 1;

    /* Large direction components */

    line.direction = (CM_Vector2F32){ FLT_MAX, FLT_MAX };
    point = (CM_Point2F32){ 10.0f, 0.0f };

    if (!CM_Line2_ClosestPointF32(line, point, &result))
        return 1;

    if (fabsf(result.x - 5.0f) > 0.001f ||
        fabsf(result.y - 5.0f) > 0.001f)
        return 1;

    /* Very small direction components */

    line.direction = (CM_Vector2F32){ FLT_TRUE_MIN, 0.0f };
    point = (CM_Point2F32){ 3.0f, 4.0f };

    if (!CM_Line2_ClosestPointF32(line, point, &result))
        return 1;

    if (fabsf(result.x - 3.0f) > 0.001f ||
        fabsf(result.y) > 0.001f)
        return 1;

    return 0;
}

static int CM_Test_Line2_ClosestPointF64(void)
{
    CM_Line2F64 line =
    {
        .origin = { 0.0, 0.0 },
        .direction = { 1.0, 0.0 }
    };

    CM_Point2F64 point = { 3.0, 4.0 };
    CM_Point2F64 result = { -1.0, -1.0 };

    if (!CM_Line2_ClosestPointF64(line, point, &result))
        return 1;

    if (fabs(result.x - 3.0) > 0.0000000001 ||
        fabs(result.y) > 0.0000000001)
        return 1;

    /* Negative projection */

    point = (CM_Point2F64){ -3.0, 4.0 };

    if (!CM_Line2_ClosestPointF64(line, point, &result))
        return 1;

    if (fabs(result.x - (-3.0)) > 0.0000000001 ||
        fabs(result.y) > 0.0000000001)
        return 1;

    /* Zero direction */

    CM_Line2F64 invalid_line = line;
    invalid_line.direction = (CM_Vector2F64){ 0.0, 0.0 };

    result = (CM_Point2F64){ 10.0, 20.0 };

    if (CM_Line2_ClosestPointF64(invalid_line, point, &result))
        return 1;

    if (result.x != 10.0 || result.y != 20.0)
        return 1;

    /* Null output */

    if (CM_Line2_ClosestPointF64(line, point, NULL))
        return 1;

    /* NaN input */

    point.x = NAN;

    if (CM_Line2_ClosestPointF64(line, point, &result))
        return 1;

    if (result.x != 10.0 || result.y != 20.0)
        return 1;

    /* Infinite direction */

    point = (CM_Point2F64){ -3.0, 4.0 };
    invalid_line = line;
    invalid_line.direction.x = INFINITY;

    if (CM_Line2_ClosestPointF64(invalid_line, point, &result))
        return 1;

    /* Large direction */

    line.direction = (CM_Vector2F64){ DBL_MAX, DBL_MAX };
    point = (CM_Point2F64){ 10.0, 0.0 };

    if (!CM_Line2_ClosestPointF64(line, point, &result))
        return 1;

    if (fabs(result.x - 5.0) > 0.0000000001 ||
        fabs(result.y - 5.0) > 0.0000000001)
        return 1;

    /* Very small direction */

    line.direction = (CM_Vector2F64){ DBL_TRUE_MIN, 0.0 };
    point = (CM_Point2F64){ 3.0, 4.0 };

    if (!CM_Line2_ClosestPointF64(line, point, &result))
        return 1;

    if (fabs(result.x - 3.0) > 0.0000000001 ||
        fabs(result.y) > 0.0000000001)
        return 1;

    return 0;
}

static int CM_Test_Line3_ClosestPointF32(void)
{
    CM_Line3F32 line =
    {
        .origin = { 0.0f, 0.0f, 0.0f },
        .direction = { 1.0f, 0.0f, 0.0f }
    };

    CM_Point3F32 point = { 3.0f, 4.0f, 5.0f };
    CM_Point3F32 result = { -1.0f, -1.0f, -1.0f };

    if (!CM_Line3_ClosestPointF32(line, point, &result))
        return 1;

    if (fabsf(result.x - 3.0f) > 0.0001f ||
        fabsf(result.y) > 0.0001f ||
        fabsf(result.z) > 0.0001f)
        return 1;

    /* Negative projection */

    point = (CM_Point3F32){ -3.0f, 4.0f, 5.0f };

    if (!CM_Line3_ClosestPointF32(line, point, &result))
        return 1;

    if (fabsf(result.x - (-3.0f)) > 0.0001f ||
        fabsf(result.y) > 0.0001f ||
        fabsf(result.z) > 0.0001f)
        return 1;

    /* Zero direction */

    CM_Line3F32 invalid_line = line;
    invalid_line.direction = (CM_Vector3F32){ 0.0f, 0.0f, 0.0f };

    result = (CM_Point3F32){ 10.0f, 20.0f, 30.0f };

    if (CM_Line3_ClosestPointF32(invalid_line, point, &result))
        return 1;

    if (result.x != 10.0f ||
        result.y != 20.0f ||
        result.z != 30.0f)
        return 1;

    /* Null output */

    if (CM_Line3_ClosestPointF32(line, point, NULL))
        return 1;

    /* NaN input */

    point.x = NAN;

    if (CM_Line3_ClosestPointF32(line, point, &result))
        return 1;

    if (result.x != 10.0f ||
        result.y != 20.0f ||
        result.z != 30.0f)
        return 1;

    /* Infinite direction */

    point = (CM_Point3F32){ -3.0f, 4.0f, 5.0f };
    invalid_line = line;
    invalid_line.direction.z = INFINITY;

    if (CM_Line3_ClosestPointF32(invalid_line, point, &result))
        return 1;

    /* Large direction */

    line.direction = (CM_Vector3F32){ FLT_MAX, FLT_MAX, FLT_MAX };
    point = (CM_Point3F32){ 9.0f, 0.0f, 0.0f };

    if (!CM_Line3_ClosestPointF32(line, point, &result))
        return 1;

    if (fabsf(result.x - 3.0f) > 0.001f ||
        fabsf(result.y - 3.0f) > 0.001f ||
        fabsf(result.z - 3.0f) > 0.001f)
        return 1;

    /* Very small direction */

    line.direction = (CM_Vector3F32){ FLT_TRUE_MIN, 0.0f, 0.0f };
    point = (CM_Point3F32){ 3.0f, 4.0f, 5.0f };

    if (!CM_Line3_ClosestPointF32(line, point, &result))
        return 1;

    if (fabsf(result.x - 3.0f) > 0.001f ||
        fabsf(result.y) > 0.001f ||
        fabsf(result.z) > 0.001f)
        return 1;

    return 0;
}

static int CM_Test_Line2_DistanceToPointF32(void)
{
    CM_Line2F32 line =
    {
        .origin = { 0.0f, 0.0f },
        .direction = { 1.0f, 0.0f }
    };

    CM_Point2F32 point = { 3.0f, 4.0f };
    CM_Float32 result = -1.0f;

    /* Basic Distance */

    if (!CM_Line2_DistanceToPointF32(line, point, &result))
        return 1;

    if (fabsf(result - 4.0f) > 0.0001f)
        return 1;

    /* Negative Projection */

    point = (CM_Point2F32){ -3.0f, 4.0f };

    if (!CM_Line2_DistanceToPointF32(line, point, &result))
        return 1;

    if (fabsf(result - 4.0f) > 0.0001f)
        return 1;

    /* Zero Direction */

    CM_Line2F32 invalid_line = line;
    invalid_line.direction = (CM_Vector2F32){ 0.0f, 0.0f };

    result = -1.0f;

    if (CM_Line2_DistanceToPointF32(invalid_line, point, &result))
        return 1;

    if (result != -1.0f)
        return 1;

    /* Null Output */

    if (CM_Line2_DistanceToPointF32(line, point, NULL))
        return 1;

    /* NaN Input */

    point.x = NAN;

    if (CM_Line2_DistanceToPointF32(line, point, &result))
        return 1;

    if (result != -1.0f)
        return 1;

    /* Infinite Input */

    point = (CM_Point2F32){ INFINITY, 4.0f };

    if (CM_Line2_DistanceToPointF32(line, point, &result))
        return 1;

    if (result != -1.0f)
        return 1;

    return 0;
}

static int CM_Test_Line3_ClosestPointF64(void)
{
    CM_Line3F64 line =
    {
        .origin = { 0.0, 0.0, 0.0 },
        .direction = { 1.0, 0.0, 0.0 }
    };

    CM_Point3F64 point = { 3.0, 4.0, 5.0 };
    CM_Point3F64 result = { -1.0, -1.0, -1.0 };

    if (!CM_Line3_ClosestPointF64(line, point, &result))
        return 1;

    if (fabs(result.x - 3.0) > 0.0000000001 ||
        fabs(result.y) > 0.0000000001 ||
        fabs(result.z) > 0.0000000001)
        return 1;

    /* Negative projection */

    point = (CM_Point3F64){ -3.0, 4.0, 5.0 };

    if (!CM_Line3_ClosestPointF64(line, point, &result))
        return 1;

    if (fabs(result.x - (-3.0)) > 0.0000000001 ||
        fabs(result.y) > 0.0000000001 ||
        fabs(result.z) > 0.0000000001)
        return 1;

    /* Zero direction */

    CM_Line3F64 invalid_line = line;
    invalid_line.direction = (CM_Vector3F64){ 0.0, 0.0, 0.0 };

    result = (CM_Point3F64){ 10.0, 20.0, 30.0 };

    if (CM_Line3_ClosestPointF64(invalid_line, point, &result))
        return 1;

    if (result.x != 10.0 ||
        result.y != 20.0 ||
        result.z != 30.0)
        return 1;

    /* Null output */

    if (CM_Line3_ClosestPointF64(line, point, NULL))
        return 1;

    /* NaN input */

    point.x = NAN;

    if (CM_Line3_ClosestPointF64(line, point, &result))
        return 1;

    if (result.x != 10.0 ||
        result.y != 20.0 ||
        result.z != 30.0)
        return 1;

    /* Infinite direction */

    point = (CM_Point3F64){ -3.0, 4.0, 5.0 };
    invalid_line = line;
    invalid_line.direction.z = INFINITY;

    if (CM_Line3_ClosestPointF64(invalid_line, point, &result))
        return 1;

    /* Large direction */

    line.direction = (CM_Vector3F64){ DBL_MAX, DBL_MAX, DBL_MAX };
    point = (CM_Point3F64){ 9.0, 0.0, 0.0 };

    if (!CM_Line3_ClosestPointF64(line, point, &result))
        return 1;

    if (fabs(result.x - 3.0) > 0.0000000001 ||
        fabs(result.y - 3.0) > 0.0000000001 ||
        fabs(result.z - 3.0) > 0.0000000001)
        return 1;

    /* Very small direction */

    line.direction = (CM_Vector3F64){ DBL_TRUE_MIN, 0.0, 0.0 };
    point = (CM_Point3F64){ 3.0, 4.0, 5.0 };

    if (!CM_Line3_ClosestPointF64(line, point, &result))
        return 1;

    if (fabs(result.x - 3.0) > 0.0000000001 ||
        fabs(result.y) > 0.0000000001 ||
        fabs(result.z) > 0.0000000001)
        return 1;

    return 0;
}

static int CM_Test_Line2_DistanceToPointF64(void)
{
    CM_Line2F64 line =
    {
        .origin = { 0.0, 0.0 },
        .direction = { 1.0, 0.0 }
    };

    CM_Point2F64 point = { 3.0, 4.0 };
    CM_Float64 result = -1.0;

    /* Basic Distance */
    if (!CM_Line2_DistanceToPointF64(line, point, &result))
        return 1;

    if (fabs(result - 4.0) > 0.0000000001)
        return 1;

    /* Negative Projection */
    point = (CM_Point2F64){ -3.0, 4.0 };

    if (!CM_Line2_DistanceToPointF64(line, point, &result))
        return 1;

    if (fabs(result - 4.0) > 0.0000000001)
        return 1;

    /* Zero Direction */
    CM_Line2F64 invalid_line = line;
    invalid_line.direction = (CM_Vector2F64){ 0.0, 0.0 };

    result = -1.0;

    if (CM_Line2_DistanceToPointF64(invalid_line, point, &result))
        return 1;

    if (result != -1.0)
        return 1;

    /* Null Output */
    if (CM_Line2_DistanceToPointF64(line, point, NULL))
        return 1;

    /* NaN Input */
    point.x = NAN;

    if (CM_Line2_DistanceToPointF64(line, point, &result))
        return 1;

    if (result != -1.0)
        return 1;

    /* Infinite Input */
    point = (CM_Point2F64){ INFINITY, 4.0 };

    if (CM_Line2_DistanceToPointF64(line, point, &result))
        return 1;

    if (result != -1.0)
        return 1;

    return 0;
}

static int CM_Test_Line3_DistanceToPointF32(void)
{
    CM_Line3F32 line =
    {
        .origin = { 0.0f, 0.0f, 0.0f },
        .direction = { 1.0f, 0.0f, 0.0f }
    };

    CM_Point3F32 point = { 3.0f, 4.0f, 5.0f };
    CM_Float32 result = -1.0f;

    /* Basic Distance */
    if (!CM_Line3_DistanceToPointF32(line, point, &result))
        return 1;

    if (fabsf(result - sqrtf(41.0f)) > 0.0001f)
        return 1;

    /* Negative Projection */
    point = (CM_Point3F32){ -3.0f, 4.0f, 5.0f };

    if (!CM_Line3_DistanceToPointF32(line, point, &result))
        return 1;

    if (fabsf(result - sqrtf(41.0f)) > 0.0001f)
        return 1;

    /* Zero Direction */
    CM_Line3F32 invalid_line = line;
    invalid_line.direction = (CM_Vector3F32){ 0.0f, 0.0f, 0.0f };

    result = -1.0f;

    if (CM_Line3_DistanceToPointF32(invalid_line, point, &result))
        return 1;

    if (result != -1.0f)
        return 1;

    /* Null Output */
    if (CM_Line3_DistanceToPointF32(line, point, NULL))
        return 1;

    /* NaN Input */
    point.x = NAN;

    if (CM_Line3_DistanceToPointF32(line, point, &result))
        return 1;

    if (result != -1.0f)
        return 1;

    /* Infinite Input */
    point = (CM_Point3F32){ INFINITY, 4.0f, 5.0f };

    if (CM_Line3_DistanceToPointF32(line, point, &result))
        return 1;

    if (result != -1.0f)
        return 1;

    return 0;
}

static int CM_Test_Line3_DistanceToPointF64(void)
{
    CM_Line3F64 line =
    {
        .origin = { 0.0, 0.0, 0.0 },
        .direction = { 1.0, 0.0, 0.0 }
    };

    CM_Point3F64 point = { 3.0, 4.0, 5.0 };
    CM_Float64 result = -1.0;

    /* Basic Distance */
    if (!CM_Line3_DistanceToPointF64(line, point, &result))
        return 1;

    if (fabs(result - sqrt(41.0)) > 0.0000000001)
        return 1;

    /* Negative Projection */
    point = (CM_Point3F64){ -3.0, 4.0, 5.0 };

    if (!CM_Line3_DistanceToPointF64(line, point, &result))
        return 1;

    if (fabs(result - sqrt(41.0)) > 0.0000000001)
        return 1;

    /* Zero Direction */
    CM_Line3F64 invalid_line = line;
    invalid_line.direction = (CM_Vector3F64){ 0.0, 0.0, 0.0 };

    result = -1.0;

    if (CM_Line3_DistanceToPointF64(invalid_line, point, &result))
        return 1;

    if (result != -1.0)
        return 1;

    /* Null Output */
    if (CM_Line3_DistanceToPointF64(line, point, NULL))
        return 1;

    /* NaN Input */
    point.x = NAN;

    if (CM_Line3_DistanceToPointF64(line, point, &result))
        return 1;

    if (result != -1.0)
        return 1;

    /* Infinite Input */
    point = (CM_Point3F64){ INFINITY, 4.0, 5.0 };

    if (CM_Line3_DistanceToPointF64(line, point, &result))
        return 1;

    if (result != -1.0)
        return 1;

    return 0;
}

static int CM_Test_Ray2_PointAtParameterF32(void)
{
    CM_Ray2F32 ray = {
        .origin = { 2.0f, 3.0f },
        .direction = { 4.0f, 2.0f }
    };

    CM_Point2F32 result = { 0.0f, 0.0f };

    /* Normal positive parameter */

    assert(CM_Ray2_PointAtParameterF32(ray, 2.0f, &result));
    assert(fabsf(result.x - 10.0f) < 0.0001f);
    assert(fabsf(result.y - 7.0f) < 0.0001f);

    /* Zero parameter */

    assert(CM_Ray2_PointAtParameterF32(ray, 0.0f, &result));
    assert(fabsf(result.x - 2.0f) < 0.0001f);
    assert(fabsf(result.y - 3.0f) < 0.0001f);

    /* Negative parameter */

    result = (CM_Point2F32){ 99.0f, 99.0f };

    assert(!CM_Ray2_PointAtParameterF32(ray, -1.0f, &result));
    assert(result.x == 99.0f);
    assert(result.y == 99.0f);

    /* Zero direction */

    CM_Ray2F32 zero_ray = {
        .origin = { 1.0f, 2.0f },
        .direction = { 0.0f, 0.0f }
    };

    assert(!CM_Ray2_PointAtParameterF32(zero_ray, 1.0f, &result));

    /* NULL result */

    assert(!CM_Ray2_PointAtParameterF32(ray, 1.0f, NULL));

    /* NaN parameter */

    assert(!CM_Ray2_PointAtParameterF32(ray, NAN, &result));

    /* Infinite parameter */

    assert(!CM_Ray2_PointAtParameterF32(ray, INFINITY, &result));

    return 0;
}

static int CM_Test_Ray2_PointAtParameterF64(void)
{
    CM_Ray2F64 ray = {
        .origin = { 2.0, 3.0 },
        .direction = { 4.0, 2.0 }
    };

    CM_Point2F64 result = { 0.0, 0.0 };

    /* Normal positive parameter */

    assert(CM_Ray2_PointAtParameterF64(ray, 2.0, &result));
    assert(fabs(result.x - 10.0) < 0.0000001);
    assert(fabs(result.y - 7.0) < 0.0000001);

    /* Zero parameter */

    assert(CM_Ray2_PointAtParameterF64(ray, 0.0, &result));
    assert(fabs(result.x - 2.0) < 0.0000001);
    assert(fabs(result.y - 3.0) < 0.0000001);

    /* Negative parameter */

    result = (CM_Point2F64){ 99.0, 99.0 };

    assert(!CM_Ray2_PointAtParameterF64(ray, -1.0, &result));
    assert(result.x == 99.0);
    assert(result.y == 99.0);

    /* Zero direction */

    CM_Ray2F64 zero_ray = {
        .origin = { 1.0, 2.0 },
        .direction = { 0.0, 0.0 }
    };

    assert(!CM_Ray2_PointAtParameterF64(zero_ray, 1.0, &result));

    /* NULL result */

    assert(!CM_Ray2_PointAtParameterF64(ray, 1.0, NULL));

    /* NaN parameter */

    assert(!CM_Ray2_PointAtParameterF64(ray, NAN, &result));

    /* Infinite parameter */

    assert(!CM_Ray2_PointAtParameterF64(ray, INFINITY, &result));

    return 0;
}

static int CM_Test_Ray3_PointAtParameterF32(void)
{
    CM_Ray3F32 ray = {
        .origin = { 2.0f, 3.0f, 4.0f },
        .direction = { 4.0f, 2.0f, 3.0f }
    };

    CM_Point3F32 result = { 0.0f, 0.0f, 0.0f };

    /* Normal positive parameter */

    assert(CM_Ray3_PointAtParameterF32(ray, 2.0f, &result));
    assert(fabsf(result.x - 10.0f) < 0.0001f);
    assert(fabsf(result.y - 7.0f) < 0.0001f);
    assert(fabsf(result.z - 10.0f) < 0.0001f);

    /* Zero parameter */

    assert(CM_Ray3_PointAtParameterF32(ray, 0.0f, &result));
    assert(result.x == 2.0f);
    assert(result.y == 3.0f);
    assert(result.z == 4.0f);

    /* Negative parameter */

    result = (CM_Point3F32){ 99.0f, 99.0f, 99.0f };

    assert(!CM_Ray3_PointAtParameterF32(ray, -1.0f, &result));
    assert(result.x == 99.0f);
    assert(result.y == 99.0f);
    assert(result.z == 99.0f);

    /* Zero direction */

    CM_Ray3F32 zero_ray = {
        .origin = { 1.0f, 2.0f, 3.0f },
        .direction = { 0.0f, 0.0f, 0.0f }
    };

    assert(!CM_Ray3_PointAtParameterF32(zero_ray, 1.0f, &result));

    /* NULL result */

    assert(!CM_Ray3_PointAtParameterF32(ray, 1.0f, NULL));

    /* NaN parameter */

    assert(!CM_Ray3_PointAtParameterF32(ray, NAN, &result));

    /* Infinite parameter */

    assert(!CM_Ray3_PointAtParameterF32(ray, INFINITY, &result));

    return 0;
}

static int CM_Test_Ray3_PointAtParameterF64(void)
{
    CM_Ray3F64 ray = {
        .origin = { 2.0, 3.0, 4.0 },
        .direction = { 4.0, 2.0, 3.0 }
    };

    CM_Point3F64 result = { 0.0, 0.0, 0.0 };

    /* Normal positive parameter */

    assert(CM_Ray3_PointAtParameterF64(ray, 2.0, &result));
    assert(fabs(result.x - 10.0) < 0.0000001);
    assert(fabs(result.y - 7.0) < 0.0000001);
    assert(fabs(result.z - 10.0) < 0.0000001);

    /* Zero parameter */

    assert(CM_Ray3_PointAtParameterF64(ray, 0.0, &result));
    assert(result.x == 2.0);
    assert(result.y == 3.0);
    assert(result.z == 4.0);

    /* Negative parameter */

    result = (CM_Point3F64){ 99.0, 99.0, 99.0 };

    assert(!CM_Ray3_PointAtParameterF64(ray, -1.0, &result));
    assert(result.x == 99.0);
    assert(result.y == 99.0);
    assert(result.z == 99.0);

    /* Zero direction */

    CM_Ray3F64 zero_ray = {
        .origin = { 1.0, 2.0, 3.0 },
        .direction = { 0.0, 0.0, 0.0 }
    };

    assert(!CM_Ray3_PointAtParameterF64(zero_ray, 1.0, &result));

    /* NULL result */

    assert(!CM_Ray3_PointAtParameterF64(ray, 1.0, NULL));

    /* NaN parameter */

    assert(!CM_Ray3_PointAtParameterF64(ray, NAN, &result));

    /* Infinite parameter */

    assert(!CM_Ray3_PointAtParameterF64(ray, INFINITY, &result));

    return 0;
}

static int CM_Test_Ray2_ClosestPointF32(void)
{
    CM_Ray2F32 ray = {
        .origin = { 0.0f, 0.0f },
        .direction = { 1.0f, 0.0f }
    };

    CM_Point2F32 result = { 0.0f, 0.0f };

    /* Point above ray */

    CM_Point2F32 point = { 3.0f, 4.0f };

    assert(CM_Ray2_ClosestPointF32(ray, point, &result));
    assert(fabsf(result.x - 3.0f) < 0.0001f);
    assert(fabsf(result.y - 0.0f) < 0.0001f);

    /* Negative projection: closest point is origin */

    point = (CM_Point2F32){ -3.0f, 4.0f };

    assert(CM_Ray2_ClosestPointF32(ray, point, &result));
    assert(result.x == 0.0f);
    assert(result.y == 0.0f);

    /* Point at origin */

    point = (CM_Point2F32){ 0.0f, 0.0f };

    assert(CM_Ray2_ClosestPointF32(ray, point, &result));
    assert(result.x == 0.0f);
    assert(result.y == 0.0f);

    /* Zero direction */

    CM_Ray2F32 zero_ray = {
        .origin = { 1.0f, 2.0f },
        .direction = { 0.0f, 0.0f }
    };

    assert(!CM_Ray2_ClosestPointF32(zero_ray, point, &result));

    /* NULL result */

    assert(!CM_Ray2_ClosestPointF32(ray, point, NULL));

    /* NaN input */

    point.x = NAN;
    assert(!CM_Ray2_ClosestPointF32(ray, point, &result));

    /* Infinite input */

    point.x = INFINITY;
    assert(!CM_Ray2_ClosestPointF32(ray, point, &result));

    return 0;
}

static int CM_Test_Ray2_ClosestPointF64(void)
{
    CM_Ray2F64 ray = {
        .origin = { 0.0, 0.0 },
        .direction = { 1.0, 0.0 }
    };

    CM_Point2F64 result = { 0.0, 0.0 };
    CM_Point2F64 point = { 3.0, 4.0 };

    /* Point above ray */

    assert(CM_Ray2_ClosestPointF64(ray, point, &result));
    assert(fabs(result.x - 3.0) < 0.0000001);
    assert(fabs(result.y - 0.0) < 0.0000001);

    /* Negative projection */

    point = (CM_Point2F64){ -3.0, 4.0 };

    assert(CM_Ray2_ClosestPointF64(ray, point, &result));
    assert(result.x == 0.0);
    assert(result.y == 0.0);

    /* Zero direction */

    CM_Ray2F64 zero_ray = {
        .origin = { 0.0, 0.0 },
        .direction = { 0.0, 0.0 }
    };

    assert(!CM_Ray2_ClosestPointF64(zero_ray, point, &result));

    /* NULL result */

    assert(!CM_Ray2_ClosestPointF64(ray, point, NULL));

    /* NaN input */

    point.x = NAN;
    assert(!CM_Ray2_ClosestPointF64(ray, point, &result));

    /* Infinite input */

    point.x = INFINITY;
    assert(!CM_Ray2_ClosestPointF64(ray, point, &result));

    return 0;
}

static int CM_Test_Ray3_ClosestPointF32(void)
{
    CM_Ray3F32 ray = {
        .origin = { 0.0f, 0.0f, 0.0f },
        .direction = { 1.0f, 0.0f, 0.0f }
    };

    CM_Point3F32 result = { 0.0f, 0.0f, 0.0f };
    CM_Point3F32 point = { 3.0f, 4.0f, 5.0f };

    /* Point above ray */

    assert(CM_Ray3_ClosestPointF32(ray, point, &result));
    assert(fabsf(result.x - 3.0f) < 0.0001f);
    assert(fabsf(result.y) < 0.0001f);
    assert(fabsf(result.z) < 0.0001f);

    /* Negative projection */

    point = (CM_Point3F32){ -3.0f, 4.0f, 5.0f };

    assert(CM_Ray3_ClosestPointF32(ray, point, &result));
    assert(result.x == 0.0f);
    assert(result.y == 0.0f);
    assert(result.z == 0.0f);

    /* Zero direction */

    CM_Ray3F32 zero_ray = {
        .origin = { 0.0f, 0.0f, 0.0f },
        .direction = { 0.0f, 0.0f, 0.0f }
    };

    assert(!CM_Ray3_ClosestPointF32(zero_ray, point, &result));

    /* NULL result */

    assert(!CM_Ray3_ClosestPointF32(ray, point, NULL));

    /* NaN input */

    point.x = NAN;
    assert(!CM_Ray3_ClosestPointF32(ray, point, &result));

    /* Infinite input */

    point.x = INFINITY;
    assert(!CM_Ray3_ClosestPointF32(ray, point, &result));

    return 0;
}

static int CM_Test_Ray3_ClosestPointF64(void)
{
    CM_Ray3F64 ray = {
        .origin = { 0.0, 0.0, 0.0 },
        .direction = { 1.0, 0.0, 0.0 }
    };

    CM_Point3F64 result = { 0.0, 0.0, 0.0 };
    CM_Point3F64 point = { 3.0, 4.0, 5.0 };

    /* Point above ray */

    assert(CM_Ray3_ClosestPointF64(ray, point, &result));
    assert(fabs(result.x - 3.0) < 0.0000001);
    assert(fabs(result.y) < 0.0000001);
    assert(fabs(result.z) < 0.0000001);

    /* Negative projection */

    point = (CM_Point3F64){ -3.0, 4.0, 5.0 };

    assert(CM_Ray3_ClosestPointF64(ray, point, &result));
    assert(result.x == 0.0);
    assert(result.y == 0.0);
    assert(result.z == 0.0);

    /* Zero direction */

    CM_Ray3F64 zero_ray = {
        .origin = { 0.0, 0.0, 0.0 },
        .direction = { 0.0, 0.0, 0.0 }
    };

    assert(!CM_Ray3_ClosestPointF64(zero_ray, point, &result));

    /* NULL result */

    assert(!CM_Ray3_ClosestPointF64(ray, point, NULL));

    /* NaN input */

    point.x = NAN;
    assert(!CM_Ray3_ClosestPointF64(ray, point, &result));

    /* Infinite input */

    point.x = INFINITY;
    assert(!CM_Ray3_ClosestPointF64(ray, point, &result));

    return 0;
}

static int CM_Test_Ray2_DistanceToPointF32(void)
{
    CM_Ray2F32 ray = {
        .origin = { 0.0f, 0.0f },
        .direction = { 1.0f, 0.0f }
    };

    CM_Float32 result = 0.0f;

    /* Point above ray: distance = 4 */

    CM_Point2F32 point = { 3.0f, 4.0f };

    assert(CM_Ray2_DistanceToPointF32(ray, point, &result));
    assert(fabsf(result - 4.0f) < 0.0001f);

    /* Negative projection: closest point is origin */

    point = (CM_Point2F32){ -3.0f, 4.0f };

    assert(CM_Ray2_DistanceToPointF32(ray, point, &result));
    assert(fabsf(result - 5.0f) < 0.0001f);

    /* Zero direction */

    CM_Ray2F32 zero_ray = {
        .origin = { 0.0f, 0.0f },
        .direction = { 0.0f, 0.0f }
    };

    assert(!CM_Ray2_DistanceToPointF32(zero_ray, point, &result));

    /* NULL result */

    assert(!CM_Ray2_DistanceToPointF32(ray, point, NULL));

    /* NaN input */

    point.x = NAN;
    assert(!CM_Ray2_DistanceToPointF32(ray, point, &result));

    /* Infinite input */

    point.x = INFINITY;
    assert(!CM_Ray2_DistanceToPointF32(ray, point, &result));

    return 0;
}

static int CM_Test_Ray2_DistanceToPointF64(void)
{
    CM_Ray2F64 ray = {
        .origin = { 0.0, 0.0 },
        .direction = { 1.0, 0.0 }
    };

    CM_Float64 result = 0.0;
    CM_Point2F64 point = { 3.0, 4.0 };

    /* Point above ray: distance = 4 */

    assert(CM_Ray2_DistanceToPointF64(ray, point, &result));
    assert(fabs(result - 4.0) < 0.0000001);

    /* Negative projection: closest point is origin */

    point = (CM_Point2F64){ -3.0, 4.0 };

    assert(CM_Ray2_DistanceToPointF64(ray, point, &result));
    assert(fabs(result - 5.0) < 0.0000001);

    /* Zero direction */

    CM_Ray2F64 zero_ray = {
        .origin = { 0.0, 0.0 },
        .direction = { 0.0, 0.0 }
    };

    assert(!CM_Ray2_DistanceToPointF64(zero_ray, point, &result));

    /* NULL result */

    assert(!CM_Ray2_DistanceToPointF64(ray, point, NULL));

    /* NaN input */

    point.x = NAN;
    assert(!CM_Ray2_DistanceToPointF64(ray, point, &result));

    /* Infinite input */

    point.x = INFINITY;
    assert(!CM_Ray2_DistanceToPointF64(ray, point, &result));

    return 0;
}

static int CM_Test_Ray3_DistanceToPointF32(void)
{
    CM_Ray3F32 ray = {
        .origin = { 0.0f, 0.0f, 0.0f },
        .direction = { 1.0f, 0.0f, 0.0f }
    };

    CM_Float32 result = 0.0f;
    CM_Point3F32 point = { 3.0f, 4.0f, 5.0f };

    /* Distance = sqrt(4^2 + 5^2) = sqrt(41) */

    assert(CM_Ray3_DistanceToPointF32(ray, point, &result));
    assert(fabsf(result - sqrtf(41.0f)) < 0.0001f);

    /* Negative projection: closest point is origin */

    point = (CM_Point3F32){ -3.0f, 4.0f, 5.0f };

    assert(CM_Ray3_DistanceToPointF32(ray, point, &result));
    assert(fabsf(result - sqrtf(50.0f)) < 0.0001f);

    /* Zero direction */

    CM_Ray3F32 zero_ray = {
        .origin = { 0.0f, 0.0f, 0.0f },
        .direction = { 0.0f, 0.0f, 0.0f }
    };

    assert(!CM_Ray3_DistanceToPointF32(zero_ray, point, &result));

    /* NULL result */

    assert(!CM_Ray3_DistanceToPointF32(ray, point, NULL));

    /* NaN input */

    point.x = NAN;
    assert(!CM_Ray3_DistanceToPointF32(ray, point, &result));

    /* Infinite input */

    point.x = INFINITY;
    assert(!CM_Ray3_DistanceToPointF32(ray, point, &result));

    return 0;
}

static int CM_Test_Ray3_DistanceToPointF64(void)
{
    CM_Ray3F64 ray = {
        .origin = { 0.0, 0.0, 0.0 },
        .direction = { 1.0, 0.0, 0.0 }
    };

    CM_Float64 result = 0.0;
    CM_Point3F64 point = { 3.0, 4.0, 5.0 };

    /* Distance = sqrt(41) */

    assert(CM_Ray3_DistanceToPointF64(ray, point, &result));
    assert(fabs(result - sqrt(41.0)) < 0.0000001);

    /* Negative projection: closest point is origin */

    point = (CM_Point3F64){ -3.0, 4.0, 5.0 };

    assert(CM_Ray3_DistanceToPointF64(ray, point, &result));
    assert(fabs(result - sqrt(50.0)) < 0.0000001);

    /* Zero direction */

    CM_Ray3F64 zero_ray = {
        .origin = { 0.0, 0.0, 0.0 },
        .direction = { 0.0, 0.0, 0.0 }
    };

    assert(!CM_Ray3_DistanceToPointF64(zero_ray, point, &result));

    /* NULL result */

    assert(!CM_Ray3_DistanceToPointF64(ray, point, NULL));

    /* NaN input */

    point.x = NAN;
    assert(!CM_Ray3_DistanceToPointF64(ray, point, &result));

    /* Infinite input */

    point.x = INFINITY;
    assert(!CM_Ray3_DistanceToPointF64(ray, point, &result));

    return 0;
}

static int CM_Test_Sphere_VolumeF32(void)
{
    CM_SphereF32 sphere = {
        .center = { 0.0f, 0.0f, 0.0f },
        .radius = 3.0f
    };

    CM_Float32 result = -1.0f;

    /* Normal Volume */

    if (!CM_Sphere_VolumeF32(sphere, &result))
        return 1;

    if (fabsf(result - 113.0973355f) > 0.001f)
        return 1;

    /* Zero Radius */

    sphere.radius = 0.0f;

    if (!CM_Sphere_VolumeF32(sphere, &result))
        return 1;

    if (result != 0.0f)
        return 1;

    /* Negative Radius */

    sphere.radius = -1.0f;
    result = 123.0f;

    if (CM_Sphere_VolumeF32(sphere, &result))
        return 1;

    if (result != 123.0f)
        return 1;

    /* NULL Result */

    sphere.radius = 3.0f;

    if (CM_Sphere_VolumeF32(sphere, NULL))
        return 1;

    /* NaN Radius */

    sphere.radius = NAN;

    if (CM_Sphere_VolumeF32(sphere, &result))
        return 1;

    /* Infinite Radius */

    sphere.radius = INFINITY;

    if (CM_Sphere_VolumeF32(sphere, &result))
        return 1;

    /* NaN Center */

    sphere.radius = 3.0f;
    sphere.center.x = NAN;

    if (CM_Sphere_VolumeF32(sphere, &result))
        return 1;

    /* Infinite Center */

    sphere.center.x = INFINITY;

    if (CM_Sphere_VolumeF32(sphere, &result))
        return 1;

    /* Near Maximum Valid Radius */

    sphere.center.x = 0.0f;
    sphere.center.y = 0.0f;
    sphere.center.z = 0.0f;

    sphere.radius = (CM_Float32)(
        cbrt(
            (CM_Float64)FLT_MAX /
            ((4.0 / 3.0) * 3.14159265358979323846)
        ) * 0.99
    );

    if (!CM_Sphere_VolumeF32(sphere, &result))
        return 1;

    if (!isfinite(result) || result <= 0.0f)
        return 1;

    /* Very Small Radius */

    sphere.radius = FLT_MIN;

    if (!CM_Sphere_VolumeF32(sphere, &result))
        return 1;

    if (result < 0.0f)
        return 1;

    /* Output Must Remain Unchanged On Failure */

    sphere.center.x = 0.0f;
    sphere.radius = -1.0f;
    result = 456.0f;

    if (CM_Sphere_VolumeF32(sphere, &result))
        return 1;

    if (result != 456.0f)
        return 1;

    return 0;
}

static int CM_Test_Sphere_VolumeF64(void)
{
    CM_SphereF64 sphere = {
        .center = { 0.0, 0.0, 0.0 },
        .radius = 3.0
    };

    CM_Float64 result = -1.0;

    /* Normal Volume */

    if (!CM_Sphere_VolumeF64(sphere, &result))
        return 1;

    if (fabs(result - 113.09733552923255) > 0.000001)
        return 1;

    /* Zero Radius */

    sphere.radius = 0.0;

    if (!CM_Sphere_VolumeF64(sphere, &result))
        return 1;

    if (result != 0.0)
        return 1;

    /* Negative Radius */

    sphere.radius = -1.0;
    result = 123.0;

    if (CM_Sphere_VolumeF64(sphere, &result))
        return 1;

    if (result != 123.0)
        return 1;

    /* NULL Result */

    sphere.radius = 3.0;

    if (CM_Sphere_VolumeF64(sphere, NULL))
        return 1;

    /* NaN Radius */

    sphere.radius = NAN;

    if (CM_Sphere_VolumeF64(sphere, &result))
        return 1;

    /* Infinite Radius */

    sphere.radius = INFINITY;

    if (CM_Sphere_VolumeF64(sphere, &result))
        return 1;

    /* NaN Center */

    sphere.radius = 3.0;
    sphere.center.x = NAN;

    if (CM_Sphere_VolumeF64(sphere, &result))
        return 1;

    /* Infinite Center */

    sphere.center.x = INFINITY;

    if (CM_Sphere_VolumeF64(sphere, &result))
        return 1;

    /* Near Maximum Valid Radius */

    sphere.center.x = 0.0;
    sphere.center.y = 0.0;
    sphere.center.z = 0.0;

    sphere.radius = cbrt(
        DBL_MAX /
        ((4.0 / 3.0) * 3.14159265358979323846)
    ) * 0.99;

    if (!CM_Sphere_VolumeF64(sphere, &result))
        return 1;

    if (!isfinite(result) || result <= 0.0)
        return 1;

    /* Very Small Radius */

    sphere.radius = DBL_MIN;

    if (!CM_Sphere_VolumeF64(sphere, &result))
        return 1;

    if (result < 0.0)
        return 1;

    /* Overflow */

    sphere.center.x = 0.0;
    sphere.radius = DBL_MAX;
    result = 456.0;

    if (CM_Sphere_VolumeF64(sphere, &result))
        return 1;

    if (result != 456.0)
        return 1;

    return 0;
}

static int CM_Test_Sphere_SurfaceAreaF32(void)
{
    CM_SphereF32 sphere = {
        .center = { 0.0f, 0.0f, 0.0f },
        .radius = 3.0f
    };

    CM_Float32 result = -1.0f;

    /* Normal Surface Area */

    if (!CM_Sphere_SurfaceAreaF32(sphere, &result))
        return 1;

    if (fabsf(result - 113.0973355f) > 0.001f)
        return 1;

    /* Zero Radius */

    sphere.radius = 0.0f;

    if (!CM_Sphere_SurfaceAreaF32(sphere, &result))
        return 1;

    if (result != 0.0f)
        return 1;

    /* Negative Radius */

    sphere.radius = -1.0f;
    result = 123.0f;

    if (CM_Sphere_SurfaceAreaF32(sphere, &result))
        return 1;

    if (result != 123.0f)
        return 1;

    /* NULL Result */

    sphere.radius = 3.0f;

    if (CM_Sphere_SurfaceAreaF32(sphere, NULL))
        return 1;

    /* NaN Radius */

    sphere.radius = NAN;

    if (CM_Sphere_SurfaceAreaF32(sphere, &result))
        return 1;

    /* Infinite Radius */

    sphere.radius = INFINITY;

    if (CM_Sphere_SurfaceAreaF32(sphere, &result))
        return 1;

    /* NaN Center */

    sphere.radius = 3.0f;
    sphere.center.x = NAN;

    if (CM_Sphere_SurfaceAreaF32(sphere, &result))
        return 1;

    /* Infinite Center */

    sphere.center.x = INFINITY;

    if (CM_Sphere_SurfaceAreaF32(sphere, &result))
        return 1;

    /* Near Maximum Valid Radius */

    sphere.center.x = 0.0f;
    sphere.center.y = 0.0f;
    sphere.center.z = 0.0f;

    sphere.radius = (CM_Float32)(
        sqrt(
            (CM_Float64)FLT_MAX /
            (4.0 * 3.14159265358979323846)
        ) * 0.99
    );

    if (!CM_Sphere_SurfaceAreaF32(sphere, &result))
        return 1;

    if (!isfinite(result) || result <= 0.0f)
        return 1;

    /* Very Small Radius */

    sphere.radius = FLT_MIN;

    if (!CM_Sphere_SurfaceAreaF32(sphere, &result))
        return 1;

    if (result < 0.0f)
        return 1;

    /* Overflow */

    sphere.center.x = 0.0f;
    sphere.radius = FLT_MAX;
    result = 456.0f;

    if (CM_Sphere_SurfaceAreaF32(sphere, &result))
        return 1;

    if (result != 456.0f)
        return 1;

    return 0;
}

static int CM_Test_Sphere_SurfaceAreaF64(void)
{
    CM_SphereF64 sphere = {
        .center = { 0.0, 0.0, 0.0 },
        .radius = 3.0
    };

    CM_Float64 result = -1.0;

    /* Normal Surface Area */

    if (!CM_Sphere_SurfaceAreaF64(sphere, &result))
        return 1;

    if (fabs(result - 113.09733552923255) > 0.000001)
        return 1;

    /* Zero Radius */

    sphere.radius = 0.0;

    if (!CM_Sphere_SurfaceAreaF64(sphere, &result))
        return 1;

    if (result != 0.0)
        return 1;

    /* Negative Radius */

    sphere.radius = -1.0;
    result = 123.0;

    if (CM_Sphere_SurfaceAreaF64(sphere, &result))
        return 1;

    if (result != 123.0)
        return 1;

    /* NULL Result */

    sphere.radius = 3.0;

    if (CM_Sphere_SurfaceAreaF64(sphere, NULL))
        return 1;

    /* NaN Radius */

    sphere.radius = NAN;

    if (CM_Sphere_SurfaceAreaF64(sphere, &result))
        return 1;

    /* Infinite Radius */

    sphere.radius = INFINITY;

    if (CM_Sphere_SurfaceAreaF64(sphere, &result))
        return 1;

    /* NaN Center */

    sphere.radius = 3.0;
    sphere.center.x = NAN;

    if (CM_Sphere_SurfaceAreaF64(sphere, &result))
        return 1;

    /* Infinite Center */

    sphere.center.x = INFINITY;

    if (CM_Sphere_SurfaceAreaF64(sphere, &result))
        return 1;

    /* Near Maximum Valid Radius */

    sphere.center.x = 0.0;
    sphere.center.y = 0.0;
    sphere.center.z = 0.0;

    sphere.radius = sqrt(
        DBL_MAX /
        (4.0 * 3.14159265358979323846)
    ) * 0.99;

    if (!CM_Sphere_SurfaceAreaF64(sphere, &result))
        return 1;

    if (!isfinite(result) || result <= 0.0)
        return 1;

    /* Very Small Radius */

    sphere.radius = DBL_MIN;

    if (!CM_Sphere_SurfaceAreaF64(sphere, &result))
        return 1;

    if (result < 0.0)
        return 1;

    /* Overflow */

    sphere.center.x = 0.0;
    sphere.radius = DBL_MAX;
    result = 456.0;

    if (CM_Sphere_SurfaceAreaF64(sphere, &result))
        return 1;

    if (result != 456.0)
        return 1;

    return 0;
}

static int CM_Test_Sphere_ContainsPointF32(void)
{
    CM_SphereF32 sphere = {
        .center = { 0.0f, 0.0f, 0.0f },
        .radius = 3.0f
    };

    CM_Point3F32 point = { 0.0f, 0.0f, 0.0f };

    /* Point At Center */

    if (!CM_Sphere_ContainsPointF32(sphere, point))
        return 1;

    /* Point Inside */

    point.x = 1.0f;

    if (!CM_Sphere_ContainsPointF32(sphere, point))
        return 1;

    /* Point On Surface */

    point.x = 3.0f;

    if (!CM_Sphere_ContainsPointF32(sphere, point))
        return 1;

    /* Point Outside */

    point.x = 4.0f;

    if (CM_Sphere_ContainsPointF32(sphere, point))
        return 1;

    /* Negative Radius */

    sphere.radius = -1.0f;

    if (CM_Sphere_ContainsPointF32(sphere, point))
        return 1;

    /* NaN Radius */

    sphere.radius = NAN;

    if (CM_Sphere_ContainsPointF32(sphere, point))
        return 1;

    /* Infinite Radius */

    sphere.radius = INFINITY;

    if (CM_Sphere_ContainsPointF32(sphere, point))
        return 1;

    /* NaN Point */

    sphere.radius = 3.0f;
    point.x = NAN;

    if (CM_Sphere_ContainsPointF32(sphere, point))
        return 1;

    /* Infinite Point */

    point.x = INFINITY;

    if (CM_Sphere_ContainsPointF32(sphere, point))
        return 1;

    /* NaN Center */

    point.x = 0.0f;
    sphere.center.x = NAN;

    if (CM_Sphere_ContainsPointF32(sphere, point))
        return 1;

    return 0;
}

static int CM_Test_Sphere_ContainsPointF64(void)
{
    CM_SphereF64 sphere = {
        .center = { 0.0, 0.0, 0.0 },
        .radius = 3.0
    };

    CM_Point3F64 point = { 0.0, 0.0, 0.0 };

    /* Point At Center */

    if (!CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    /* Point Inside */

    point.x = 1.0;

    if (!CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    /* Point On Surface */

    point.x = 3.0;

    if (!CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    /* Point Outside */

    point.x = 4.0;

    if (CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    /* Negative Radius */

    sphere.radius = -1.0;

    if (CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    /* NaN Radius */

    sphere.radius = NAN;

    if (CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    /* Infinite Radius */

    sphere.radius = INFINITY;

    if (CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    /* NaN Point */

    sphere.radius = 3.0;
    point.x = NAN;

    if (CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    /* Infinite Point */

    point.x = INFINITY;

    if (CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    /* NaN Center */

    point.x = 0.0;
    sphere.center.x = NAN;

    if (CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    /* Extreme Coordinate Difference */

    sphere.center.x = -DBL_MAX;
    sphere.center.y = 0.0;
    sphere.center.z = 0.0;
    sphere.radius = DBL_MAX;

    point.x = DBL_MAX;
    point.y = 0.0;
    point.z = 0.0;

    if (CM_Sphere_ContainsPointF64(sphere, point))
        return 1;

    return 0;
}

static int CM_Test_Sphere_ClosestPointF32(void)
{
    CM_SphereF32 sphere = {
        .center = { 0.0f, 0.0f, 0.0f },
        .radius = 3.0f
    };

    CM_Point3F32 point = { 6.0f, 0.0f, 0.0f };
    CM_Point3F32 result = { -1.0f, -1.0f, -1.0f };

    /* Point Along Positive X */

    if (!CM_Sphere_ClosestPointF32(sphere, point, &result))
        return 1;

    if (fabsf(result.x - 3.0f) > 0.0001f ||
        fabsf(result.y) > 0.0001f ||
        fabsf(result.z) > 0.0001f)
        return 1;

    /* Point Along Positive Y */

    point = (CM_Point3F32){ 0.0f, 4.0f, 0.0f };

    if (!CM_Sphere_ClosestPointF32(sphere, point, &result))
        return 1;

    if (fabsf(result.x) > 0.0001f ||
        fabsf(result.y - 3.0f) > 0.0001f ||
        fabsf(result.z) > 0.0001f)
        return 1;

    /* Point At Center: Deterministic Positive X */

    point = (CM_Point3F32){ 0.0f, 0.0f, 0.0f };

    if (!CM_Sphere_ClosestPointF32(sphere, point, &result))
        return 1;

    if (fabsf(result.x - 3.0f) > 0.0001f ||
        fabsf(result.y) > 0.0001f ||
        fabsf(result.z) > 0.0001f)
        return 1;

    /* Zero Radius */

    sphere.radius = 0.0f;

    if (!CM_Sphere_ClosestPointF32(sphere, point, &result))
        return 1;

    if (result.x != 0.0f || result.y != 0.0f || result.z != 0.0f)
        return 1;

    /* Negative Radius */

    sphere.radius = -1.0f;
    result = (CM_Point3F32){ 123.0f, 123.0f, 123.0f };

    if (CM_Sphere_ClosestPointF32(sphere, point, &result))
        return 1;

    if (result.x != 123.0f || result.y != 123.0f || result.z != 123.0f)
        return 1;

    /* NULL Result */

    sphere.radius = 3.0f;

    if (CM_Sphere_ClosestPointF32(sphere, point, NULL))
        return 1;

    /* NaN Point */

    point.x = NAN;

    if (CM_Sphere_ClosestPointF32(sphere, point, &result))
        return 1;

    /* Infinite Point */

    point.x = INFINITY;

    if (CM_Sphere_ClosestPointF32(sphere, point, &result))
        return 1;

    /* Extreme Coordinate Overflow */

    sphere.center.x = FLT_MAX;
    sphere.center.y = 0.0f;
    sphere.center.z = 0.0f;
    sphere.radius = FLT_MAX;

    point = sphere.center;

    result.x = 123.0f;
    result.y = 456.0f;
    result.z = 789.0f;

    if (CM_Sphere_ClosestPointF32(sphere, point, &result))
        return 1;

    if (result.x != 123.0f ||
        result.y != 456.0f ||
        result.z != 789.0f)
        return 1;

    return 0;
}

static int CM_Test_Sphere_ClosestPointF64(void)
{
    CM_SphereF64 sphere = {
        .center = { 0.0, 0.0, 0.0 },
        .radius = 3.0
    };

    CM_Point3F64 point = { 6.0, 0.0, 0.0 };
    CM_Point3F64 result = { -1.0, -1.0, -1.0 };

    /* Point Along Positive X */

    if (!CM_Sphere_ClosestPointF64(sphere, point, &result))
        return 1;

    if (fabs(result.x - 3.0) > 0.000001 ||
        fabs(result.y) > 0.000001 ||
        fabs(result.z) > 0.000001)
        return 1;

    /* Point Along Positive Y */

    point = (CM_Point3F64){ 0.0, 4.0, 0.0 };

    if (!CM_Sphere_ClosestPointF64(sphere, point, &result))
        return 1;

    if (fabs(result.x) > 0.000001 ||
        fabs(result.y - 3.0) > 0.000001 ||
        fabs(result.z) > 0.000001)
        return 1;

    /* Point At Center: Deterministic Positive X */

    point = (CM_Point3F64){ 0.0, 0.0, 0.0 };

    if (!CM_Sphere_ClosestPointF64(sphere, point, &result))
        return 1;

    if (fabs(result.x - 3.0) > 0.000001 ||
        fabs(result.y) > 0.000001 ||
        fabs(result.z) > 0.000001)
        return 1;

    /* Zero Radius */

    sphere.radius = 0.0;

    if (!CM_Sphere_ClosestPointF64(sphere, point, &result))
        return 1;

    if (result.x != 0.0 || result.y != 0.0 || result.z != 0.0)
        return 1;

    /* Negative Radius */

    sphere.radius = -1.0;
    result = (CM_Point3F64){ 123.0, 123.0, 123.0 };

    if (CM_Sphere_ClosestPointF64(sphere, point, &result))
        return 1;

    if (result.x != 123.0 || result.y != 123.0 || result.z != 123.0)
        return 1;

    /* NULL Result */

    sphere.radius = 3.0;

    if (CM_Sphere_ClosestPointF64(sphere, point, NULL))
        return 1;

    /* NaN Point */

    point.x = NAN;

    if (CM_Sphere_ClosestPointF64(sphere, point, &result))
        return 1;

    /* Infinite Point */

    point.x = INFINITY;

    if (CM_Sphere_ClosestPointF64(sphere, point, &result))
        return 1;

    /* Extreme Coordinate Overflow */

    sphere.center.x = DBL_MAX;
    sphere.center.y = 0.0;
    sphere.center.z = 0.0;
    sphere.radius = DBL_MAX;

    point = sphere.center;

    result.x = 123.0;
    result.y = 456.0;
    result.z = 789.0;

    if (CM_Sphere_ClosestPointF64(sphere, point, &result))
        return 1;

    if (result.x != 123.0 ||
        result.y != 456.0 ||
        result.z != 789.0)
        return 1;

    return 0;
}

static int CM_Test_Sphere_DistanceToPointF32(void)
{
    CM_SphereF32 sphere = {
        .center = { 0.0f, 0.0f, 0.0f },
        .radius = 3.0f
    };

    CM_Point3F32 point = { 6.0f, 0.0f, 0.0f };
    CM_Float32 result = -1.0f;

    /* Point Outside: Distance = 3 */

    if (!CM_Sphere_DistanceToPointF32(sphere, point, &result))
        return 1;

    if (fabsf(result - 3.0f) > 0.0001f)
        return 1;

    /* Point On Surface: Distance = 0 */

    point.x = 3.0f;

    if (!CM_Sphere_DistanceToPointF32(sphere, point, &result))
        return 1;

    if (result != 0.0f)
        return 1;

    /* Point Inside: Distance = 0 */

    point.x = 1.0f;

    if (!CM_Sphere_DistanceToPointF32(sphere, point, &result))
        return 1;

    if (result != 0.0f)
        return 1;

    /* Point At Center: Distance = 0 */

    point.x = 0.0f;

    if (!CM_Sphere_DistanceToPointF32(sphere, point, &result))
        return 1;

    if (result != 0.0f)
        return 1;

    /* Zero Radius */

    sphere.radius = 0.0f;
    point.x = 4.0f;

    if (!CM_Sphere_DistanceToPointF32(sphere, point, &result))
        return 1;

    if (fabsf(result - 4.0f) > 0.0001f)
        return 1;

    /* Negative Radius */

    sphere.radius = -1.0f;
    result = 123.0f;

    if (CM_Sphere_DistanceToPointF32(sphere, point, &result))
        return 1;

    if (result != 123.0f)
        return 1;

    /* NULL Result */

    sphere.radius = 3.0f;

    if (CM_Sphere_DistanceToPointF32(sphere, point, NULL))
        return 1;

    /* NaN Point */

    point.x = NAN;

    if (CM_Sphere_DistanceToPointF32(sphere, point, &result))
        return 1;

    /* Infinite Point */

    point.x = INFINITY;

    if (CM_Sphere_DistanceToPointF32(sphere, point, &result))
        return 1;

    return 0;
}

static int CM_Test_Sphere_DistanceToPointF64(void)
{
    CM_SphereF64 sphere = {
        .center = { 0.0, 0.0, 0.0 },
        .radius = 3.0
    };

    CM_Point3F64 point = { 6.0, 0.0, 0.0 };
    CM_Float64 result = -1.0;

    /* Point Outside: Distance = 3 */

    if (!CM_Sphere_DistanceToPointF64(sphere, point, &result))
        return 1;

    if (fabs(result - 3.0) > 0.000001)
        return 1;

    /* Point On Surface: Distance = 0 */

    point.x = 3.0;

    if (!CM_Sphere_DistanceToPointF64(sphere, point, &result))
        return 1;

    if (result != 0.0)
        return 1;

    /* Point Inside: Distance = 0 */

    point.x = 1.0;

    if (!CM_Sphere_DistanceToPointF64(sphere, point, &result))
        return 1;

    if (result != 0.0)
        return 1;

    /* Point At Center: Distance = 0 */

    point.x = 0.0;

    if (!CM_Sphere_DistanceToPointF64(sphere, point, &result))
        return 1;

    if (result != 0.0)
        return 1;

    /* Zero Radius */

    sphere.radius = 0.0;
    point.x = 4.0;

    if (!CM_Sphere_DistanceToPointF64(sphere, point, &result))
        return 1;

    if (fabs(result - 4.0) > 0.000001)
        return 1;

    /* Negative Radius */

    sphere.radius = -1.0;
    result = 123.0;

    if (CM_Sphere_DistanceToPointF64(sphere, point, &result))
        return 1;

    if (result != 123.0)
        return 1;

    /* NULL Result */

    sphere.radius = 3.0;

    if (CM_Sphere_DistanceToPointF64(sphere, point, NULL))
        return 1;

    /* NaN Point */

    point.x = NAN;

    if (CM_Sphere_DistanceToPointF64(sphere, point, &result))
        return 1;

    /* Infinite Point */

    point.x = INFINITY;

    if (CM_Sphere_DistanceToPointF64(sphere, point, &result))
        return 1;

    /* Extreme Coordinate Difference */

    sphere.center.x = -DBL_MAX;
    sphere.center.y = 0.0;
    sphere.center.z = 0.0;
    sphere.radius = 1.0;

    point.x = DBL_MAX;
    point.y = 0.0;
    point.z = 0.0;

    result = 789.0;

    if (CM_Sphere_DistanceToPointF64(sphere, point, &result))
        return 1;

    if (result != 789.0)
        return 1;

    return 0;
}

static int CM_Test_Sphere_ContainsSphereF32(void)
{
    CM_SphereF32 sphere = {
        .center = { 0.0f, 0.0f, 0.0f },
        .radius = 5.0f
    };

    CM_SphereF32 other = {
        .center = { 1.0f, 0.0f, 0.0f },
        .radius = 2.0f
    };

    /* Fully Inside */

    if (!CM_Sphere_ContainsSphereF32(sphere, other))
        return 1;

    /* Exactly Touching Internally */

    other.center.x = 3.0f;
    other.radius = 2.0f;

    if (!CM_Sphere_ContainsSphereF32(sphere, other))
        return 1;

    /* Outside */

    other.center.x = 4.0f;
    other.radius = 2.0f;

    if (CM_Sphere_ContainsSphereF32(sphere, other))
        return 1;

    /* Equal Spheres */

    other.center.x = 0.0f;
    other.radius = 5.0f;

    if (!CM_Sphere_ContainsSphereF32(sphere, other))
        return 1;

    /* Larger Other Sphere */

    other.radius = 6.0f;

    if (CM_Sphere_ContainsSphereF32(sphere, other))
        return 1;

    /* Negative Radius */

    other.radius = -1.0f;

    if (CM_Sphere_ContainsSphereF32(sphere, other))
        return 1;

    /* NaN Radius */

    other.radius = NAN;

    if (CM_Sphere_ContainsSphereF32(sphere, other))
        return 1;

    /* Infinite Radius */

    other.radius = INFINITY;

    if (CM_Sphere_ContainsSphereF32(sphere, other))
        return 1;

    /* NaN Center */

    other.radius = 1.0f;
    other.center.x = NAN;

    if (CM_Sphere_ContainsSphereF32(sphere, other))
        return 1;

    /* Infinite Center */

    other.center.x = INFINITY;

    if (CM_Sphere_ContainsSphereF32(sphere, other))
        return 1;

    return 0;
}

static int CM_Test_Sphere_ContainsSphereF64(void)
{
    CM_SphereF64 sphere = {
        .center = { 0.0, 0.0, 0.0 },
        .radius = 5.0
    };

    CM_SphereF64 other = {
        .center = { 1.0, 0.0, 0.0 },
        .radius = 2.0
    };

    /* Fully Inside */

    if (!CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    /* Exactly Touching Internally */

    other.center.x = 3.0;

    if (!CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    /* Outside */

    other.center.x = 4.0;

    if (CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    /* Equal Spheres */

    other.center.x = 0.0;
    other.radius = 5.0;

    if (!CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    /* Larger Other Sphere */

    other.radius = 6.0;

    if (CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    /* Negative Radius */

    other.radius = -1.0;

    if (CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    /* NaN Radius */

    other.radius = NAN;

    if (CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    /* Infinite Radius */

    other.radius = INFINITY;

    if (CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    /* NaN Center */

    other.radius = 1.0;
    other.center.x = NAN;

    if (CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    /* Infinite Center */

    other.center.x = INFINITY;

    if (CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    /* Extreme Coordinate Difference */

    sphere.center.x = -DBL_MAX;
    sphere.center.y = 0.0;
    sphere.center.z = 0.0;
    sphere.radius = DBL_MAX;

    other.center.x = DBL_MAX;
    other.center.y = 0.0;
    other.center.z = 0.0;
    other.radius = 0.0;

    if (CM_Sphere_ContainsSphereF64(sphere, other))
        return 1;

    return 0;
}


static int CM_Test_Sphere_IntersectsSphereF32(void)
{
    CM_SphereF32 sphere = {
        .center = { 0.0f, 0.0f, 0.0f },
        .radius = 5.0f
    };

    CM_SphereF32 other = {
        .center = { 8.0f, 0.0f, 0.0f },
        .radius = 5.0f
    };

    /* Overlapping Spheres */

    other.center.x = 8.0f;

    if (!CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* Exactly Touching Externally */

    other.center.x = 10.0f;

    if (!CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* Separated Spheres */

    other.center.x = 10.1f;

    if (CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* One Sphere Inside Another */

    other.center.x = 1.0f;
    other.radius = 1.0f;

    if (!CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* Concentric Spheres */

    other.center.x = 0.0f;

    if (!CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* Zero Radius, Same Center */

    sphere.radius = 0.0f;
    other.radius = 0.0f;

    if (!CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* Zero Radius, Different Centers */

    other.center.x = 1.0f;

    if (CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* Negative Radius */

    other.radius = -1.0f;

    if (CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* NaN Radius */

    other.radius = NAN;

    if (CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* Infinite Radius */

    other.radius = INFINITY;

    if (CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* NaN Center */

    other.radius = 1.0f;
    other.center.x = NAN;

    if (CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    /* Infinite Center */

    other.center.x = INFINITY;

    if (CM_Sphere_IntersectsSphereF32(sphere, other))
        return 1;

    return 0;
}


static int CM_Test_Sphere_IntersectsSphereF64(void)
{
    CM_SphereF64 sphere = {
        .center = { 0.0, 0.0, 0.0 },
        .radius = 5.0
    };

    CM_SphereF64 other = {
        .center = { 8.0, 0.0, 0.0 },
        .radius = 5.0
    };

    /* Overlapping Spheres */

    if (!CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* Exactly Touching Externally */

    other.center.x = 10.0;

    if (!CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* Separated Spheres */

    other.center.x = 10.1;

    if (CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* One Sphere Inside Another */

    other.center.x = 1.0;
    other.radius = 1.0;

    if (!CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* Concentric Spheres */

    other.center.x = 0.0;

    if (!CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* Zero Radius, Same Center */

    sphere.radius = 0.0;
    other.radius = 0.0;

    if (!CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* Zero Radius, Different Centers */

    other.center.x = 1.0;

    if (CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* Negative Radius */

    other.radius = -1.0;

    if (CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* NaN Radius */

    other.radius = NAN;

    if (CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* Infinite Radius */

    other.radius = INFINITY;

    if (CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* NaN Center */

    other.radius = 1.0;
    other.center.x = NAN;

    if (CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* Infinite Center */

    other.center.x = INFINITY;

    if (CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    /* Radius Sum Overflow — Tangent Spheres */

    sphere.center.x = 0.0;
    sphere.center.y = 0.0;
    sphere.center.z = 0.0;
    sphere.radius = DBL_MAX / 2.0;

    other.center.x = DBL_MAX;
    other.center.y = 0.0;
    other.center.z = 0.0;
    other.radius = DBL_MAX / 2.0;

    if (!CM_Sphere_IntersectsSphereF64(sphere, other))
        return 1;

    return 0;
}

static int CM_Test_Plane_SignedDistanceToPointF32(void)
{
    CM_PlaneF32 plane = {
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 1.0f, 0.0f}
    };

    CM_Float32 result = -1.0f;

    /* Point Above Plane */

    if (!CM_Plane_SignedDistanceToPointF32(
        plane,
        (CM_Point3F32){0.0f, 5.0f, 0.0f},
        &result
    ))
        return 1;

    if (fabsf(result - 5.0f) > 0.0001f)
        return 1;

    /* Point Below Plane */

    if (!CM_Plane_SignedDistanceToPointF32(
        plane,
        (CM_Point3F32){0.0f, -3.0f, 0.0f},
        &result
    ))
        return 1;

    if (fabsf(result + 3.0f) > 0.0001f)
        return 1;

    /* Point On Plane */

    if (!CM_Plane_SignedDistanceToPointF32(
        plane,
        (CM_Point3F32){2.0f, 0.0f, 4.0f},
        &result
    ))
        return 1;

    if (result != 0.0f)
        return 1;

    /* Non-Unit Normal */

    plane.normal.y = 5.0f;

    if (!CM_Plane_SignedDistanceToPointF32(
        plane,
        (CM_Point3F32){0.0f, 4.0f, 0.0f},
        &result
    ))
        return 1;

    if (fabsf(result - 4.0f) > 0.0001f)
        return 1;

    /* Large Normal */

    plane.normal = (CM_Vector3F32){0.0f, FLT_MAX, 0.0f};

    if (!CM_Plane_SignedDistanceToPointF32(
        plane,
        (CM_Point3F32){0.0f, 4.0f, 0.0f},
        &result
    ))
        return 1;

    if (fabsf(result - 4.0f) > 0.0001f)
        return 1;

    /* Zero Normal */

    plane.normal = (CM_Vector3F32){0.0f, 0.0f, 0.0f};
    result = -1.0f;

    if (CM_Plane_SignedDistanceToPointF32(
        plane,
        (CM_Point3F32){0.0f, 2.0f, 0.0f},
        &result
    ))
        return 1;

    if (result != -1.0f)
        return 1;

    /* Signed Distance Overflow */

    plane.point = (CM_Point3F32){-FLT_MAX, 0.0f, 0.0f};
    plane.normal = (CM_Vector3F32){1.0f, 0.0f, 0.0f};

    result = -1.0f;

    if (CM_Plane_SignedDistanceToPointF32(
        plane,
        (CM_Point3F32){FLT_MAX, 0.0f, 0.0f},
        &result
    ))
        return 1;

    /* Output Must Remain Unchanged */

    if (result != -1.0f)
        return 1;

    return 0;
}

static int CM_Test_Plane_SignedDistanceToPointF64(void)
{
    CM_PlaneF64 plane = {
        .point = {0.0, 0.0, 0.0},
        .normal = {0.0, 1.0, 0.0}
    };

    CM_Float64 result = -1.0;

    /* Point Above Plane */

    if (!CM_Plane_SignedDistanceToPointF64(
        plane,
        (CM_Point3F64){0.0, 5.0, 0.0},
        &result
    ))
        return 1;

    if (fabs(result - 5.0) > 1e-10)
        return 1;

    /* Point Below Plane */

    if (!CM_Plane_SignedDistanceToPointF64(
        plane,
        (CM_Point3F64){0.0, -3.0, 0.0},
        &result
    ))
        return 1;

    if (fabs(result + 3.0) > 1e-10)
        return 1;

    /* Point On Plane */

    if (!CM_Plane_SignedDistanceToPointF64(
        plane,
        (CM_Point3F64){2.0, 0.0, 4.0},
        &result
    ))
        return 1;

    if (result != 0.0)
        return 1;

    /* Non-Unit Normal */

    plane.normal.y = 5.0;

    if (!CM_Plane_SignedDistanceToPointF64(
        plane,
        (CM_Point3F64){0.0, 4.0, 0.0},
        &result
    ))
        return 1;

    if (fabs(result - 4.0) > 1e-10)
        return 1;

    /* Large Normal */

    plane.normal = (CM_Vector3F64){0.0, DBL_MAX, 0.0};

    if (!CM_Plane_SignedDistanceToPointF64(
        plane,
        (CM_Point3F64){0.0, 4.0, 0.0},
        &result
    ))
        return 1;

    if (fabs(result - 4.0) > 1e-10)
        return 1;

    /* Zero Normal */

    plane.normal = (CM_Vector3F64){0.0, 0.0, 0.0};
    result = -1.0;

    if (CM_Plane_SignedDistanceToPointF64(
        plane,
        (CM_Point3F64){0.0, 2.0, 0.0},
        &result
    ))
        return 1;

    if (result != -1.0)
        return 1;

    /* Coordinate Subtraction Overflow */

    plane.point = (CM_Point3F64){-DBL_MAX, 0.0, 0.0};
    plane.normal = (CM_Vector3F64){1.0, 0.0, 0.0};

    result = -123.0;

    if (CM_Plane_SignedDistanceToPointF64(
        plane,
        (CM_Point3F64){DBL_MAX, 0.0, 0.0},
        &result
    ))
        return 1;

    /* Output Must Remain Unchanged */

    if (result != -123.0)
        return 1;

    /* Signed Distance Overflow */

    plane.point = (CM_Point3F64){0.0, 0.0, 0.0};
    plane.normal = (CM_Vector3F64){1.0, 1.0, 1.0};

    result = -1.0;

    if (CM_Plane_SignedDistanceToPointF64(
        plane,
        (CM_Point3F64){DBL_MAX, DBL_MAX, DBL_MAX},
        &result
    ))
        return 1;

    /* Output Must Remain Unchanged */

    if (result != -1.0)
        return 1;

    return 0;
}

static int CM_Test_Plane_DistanceToPointF32(void)
{
    CM_PlaneF32 plane = {
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 1.0f, 0.0f}
    };

    CM_Float32 result = -1.0f;

    /* Point Above Plane */

    if (!CM_Plane_DistanceToPointF32(
        plane,
        (CM_Point3F32){0.0f, 5.0f, 0.0f},
        &result
    ))
        return 1;

    if (fabsf(result - 5.0f) > 0.0001f)
        return 1;

    /* Point Below Plane */

    if (!CM_Plane_DistanceToPointF32(
        plane,
        (CM_Point3F32){0.0f, -3.0f, 0.0f},
        &result
    ))
        return 1;

    if (fabsf(result - 3.0f) > 0.0001f)
        return 1;

    /* Point On Plane */

    if (!CM_Plane_DistanceToPointF32(
        plane,
        (CM_Point3F32){2.0f, 0.0f, 4.0f},
        &result
    ))
        return 1;

    if (result != 0.0f)
        return 1;

    /* Non-Unit Normal */

    plane.normal = (CM_Vector3F32){0.0f, 5.0f, 0.0f};

    if (!CM_Plane_DistanceToPointF32(
        plane,
        (CM_Point3F32){0.0f, -4.0f, 0.0f},
        &result
    ))
        return 1;

    if (fabsf(result - 4.0f) > 0.0001f)
        return 1;

    /* Zero Normal */

    plane.normal = (CM_Vector3F32){0.0f, 0.0f, 0.0f};
    result = -1.0f;

    if (CM_Plane_DistanceToPointF32(
        plane,
        (CM_Point3F32){0.0f, 2.0f, 0.0f},
        &result
    ))
        return 1;

    if (result != -1.0f)
        return 1;

    return 0;
}

static int CM_Test_Plane_DistanceToPointF64(void)
{
    CM_PlaneF64 plane = {
        .point = {0.0, 0.0, 0.0},
        .normal = {0.0, 1.0, 0.0}
    };

    CM_Float64 result = -1.0;

    /* Point Above Plane */

    if (!CM_Plane_DistanceToPointF64(
        plane,
        (CM_Point3F64){0.0, 5.0, 0.0},
        &result
    ))
        return 1;

    if (fabs(result - 5.0) > 1e-10)
        return 1;

    /* Point Below Plane */

    if (!CM_Plane_DistanceToPointF64(
        plane,
        (CM_Point3F64){0.0, -3.0, 0.0},
        &result
    ))
        return 1;

    if (fabs(result - 3.0) > 1e-10)
        return 1;

    /* Point On Plane */

    if (!CM_Plane_DistanceToPointF64(
        plane,
        (CM_Point3F64){2.0, 0.0, 4.0},
        &result
    ))
        return 1;

    if (result != 0.0)
        return 1;

    /* Non-Unit Normal */

    plane.normal = (CM_Vector3F64){0.0, 5.0, 0.0};

    if (!CM_Plane_DistanceToPointF64(
        plane,
        (CM_Point3F64){0.0, -4.0, 0.0},
        &result
    ))
        return 1;

    if (fabs(result - 4.0) > 1e-10)
        return 1;

    /* Zero Normal */

    plane.normal = (CM_Vector3F64){0.0, 0.0, 0.0};
    result = -1.0;

    if (CM_Plane_DistanceToPointF64(
        plane,
        (CM_Point3F64){0.0, 2.0, 0.0},
        &result
    ))
        return 1;

    if (result != -1.0)
        return 1;

    return 0;
}

static int CM_Test_Plane_ClosestPointF32(void)
{
    CM_PlaneF32 plane = {
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 1.0f, 0.0f}
    };

    CM_Point3F32 result = {-1.0f, -1.0f, -1.0f};

    /* Point Above Plane */

    if (!CM_Plane_ClosestPointF32(
        plane,
        (CM_Point3F32){2.0f, 5.0f, 3.0f},
        &result
    ))
        return 1;

    if (fabsf(result.x - 2.0f) > 0.0001f ||
        fabsf(result.y) > 0.0001f ||
        fabsf(result.z - 3.0f) > 0.0001f)
        return 1;

    /* Point Below Plane */

    if (!CM_Plane_ClosestPointF32(
        plane,
        (CM_Point3F32){4.0f, -3.0f, 6.0f},
        &result
    ))
        return 1;

    if (fabsf(result.x - 4.0f) > 0.0001f ||
        fabsf(result.y) > 0.0001f ||
        fabsf(result.z - 6.0f) > 0.0001f)
        return 1;

    /* Non-Unit Normal */

    plane.normal.y = 5.0f;

    if (!CM_Plane_ClosestPointF32(
        plane,
        (CM_Point3F32){1.0f, 4.0f, 2.0f},
        &result
    ))
        return 1;

    if (fabsf(result.x - 1.0f) > 0.0001f ||
        fabsf(result.y) > 0.0001f ||
        fabsf(result.z - 2.0f) > 0.0001f)
        return 1;

    /* Large Coordinates With Finite Projection */

    plane.point = (CM_Point3F32){0.0f, 0.0f, 0.0f};
    plane.normal = (CM_Vector3F32){1.0f, 1.0f, 0.0f};

    result = (CM_Point3F32){-1.0f, -1.0f, -1.0f};

    if (!CM_Plane_ClosestPointF32(
        plane,
        (CM_Point3F32){FLT_MAX, FLT_MAX, 0.0f},
        &result
    ))
        return 1;

    if (result.x != 0.0f ||
        result.y != 0.0f ||
        result.z != 0.0f)
        return 1;

    /* Large Point With Small Plane Offset */
    plane.point = (CM_Point3F32){1.0f, 0.0f, 0.0f};
    plane.normal = (CM_Vector3F32){1.0f, 0.0f, 0.0f};

    if (!CM_Plane_ClosestPointF32(
        plane,
        (CM_Point3F32){FLT_MAX, 0.0f, 0.0f},
        &result))
        return 1;

    if (result.x != 1.0f ||
        result.y != 0.0f ||
        result.z != 0.0f)
        return 1;

    /* Oblique Plane With Translated Origin */

    plane.point = (CM_Point3F32){1.0f, 2.0f, 3.0f};
    plane.normal = (CM_Vector3F32){1.0f, 2.0f, 2.0f};

    if (!CM_Plane_ClosestPointF32(
        plane,
        (CM_Point3F32){4.0f, 6.0f, 3.0f},
        &result
    ))
        return 1;

    if (fabsf(result.x - 25.0f / 9.0f) > 1e-5f ||
        fabsf(result.y - 32.0f / 9.0f) > 1e-5f ||
        fabsf(result.z - 5.0f / 9.0f) > 1e-5f)
        return 1;

    /* Point Already On Plane */

    if (!CM_Plane_ClosestPointF32(
        plane,
        (CM_Point3F32){1.0f, 2.0f, 3.0f},
        &result
    ))
        return 1;

    if (fabsf(result.x - 1.0f) > 0.0001f ||
        fabsf(result.y - 2.0f) > 0.0001f ||
        fabsf(result.z - 3.0f) > 0.0001f)
        return 1;

    /* Zero Normal */

    plane.normal = (CM_Vector3F32){0.0f, 0.0f, 0.0f};
    result = (CM_Point3F32){-1.0f, -1.0f, -1.0f};

    if (CM_Plane_ClosestPointF32(
        plane,
        (CM_Point3F32){0.0f, 2.0f, 0.0f},
        &result
    ))
        return 1;

    /* Output Must Remain Unchanged */

    if (result.x != -1.0f ||
        result.y != -1.0f ||
        result.z != -1.0f)
        return 1;

    /* NULL Result Pointer */

    if (CM_Plane_ClosestPointF32(
        plane,
        (CM_Point3F32){0.0f, 2.0f, 0.0f},
        NULL
    ))
        return 1;

    /* NaN Input */

    plane.normal = (CM_Vector3F32){0.0f, 1.0f, 0.0f};
    result = (CM_Point3F32){-1.0f, -1.0f, -1.0f};

    if (CM_Plane_ClosestPointF32(
        plane,
        (CM_Point3F32){NAN, 2.0f, 0.0f},
        &result
    ))
        return 1;

    /* Output Must Remain Unchanged */

    if (result.x != -1.0f ||
        result.y != -1.0f ||
        result.z != -1.0f)
        return 1;

    return 0;
}

static int CM_Test_Plane_ClosestPointF64(void)
{
    CM_PlaneF64 plane = {
        .point = {0.0, 0.0, 0.0},
        .normal = {0.0, 1.0, 0.0}
    };

    CM_Point3F64 result = {-1.0, -1.0, -1.0};

    /* Point Above Plane */

    if (!CM_Plane_ClosestPointF64(
        plane,
        (CM_Point3F64){2.0, 5.0, 3.0},
        &result
    ))
        return 1;

    if (fabs(result.x - 2.0) > 1e-10 ||
        fabs(result.y) > 1e-10 ||
        fabs(result.z - 3.0) > 1e-10)
        return 1;

    /* Point Below Plane */

    if (!CM_Plane_ClosestPointF64(
        plane,
        (CM_Point3F64){4.0, -3.0, 6.0},
        &result
    ))
        return 1;

    if (fabs(result.x - 4.0) > 1e-10 ||
        fabs(result.y) > 1e-10 ||
        fabs(result.z - 6.0) > 1e-10)
        return 1;

    /* Non-Unit Normal */

    plane.normal.y = 5.0;

    if (!CM_Plane_ClosestPointF64(
        plane,
        (CM_Point3F64){1.0, 4.0, 2.0},
        &result
    ))
        return 1;

    if (fabs(result.x - 1.0) > 1e-10 ||
        fabs(result.y) > 1e-10 ||
        fabs(result.z - 2.0) > 1e-10)
        return 1;

    /* Oblique Plane With Translated Origin */

    plane.point = (CM_Point3F64){1.0, 2.0, 3.0};
    plane.normal = (CM_Vector3F64){1.0, 2.0, 2.0};

    if (!CM_Plane_ClosestPointF64(
        plane,
        (CM_Point3F64){4.0, 6.0, 3.0},
        &result
    ))
        return 1;

    if (fabs(result.x - 25.0 / 9.0) > 1e-10 ||
        fabs(result.y - 32.0 / 9.0) > 1e-10 ||
        fabs(result.z - 5.0 / 9.0) > 1e-10)
        return 1;

    /* Point Already On Plane */

    if (!CM_Plane_ClosestPointF64(
        plane,
        (CM_Point3F64){1.0, 2.0, 3.0},
        &result
    ))
        return 1;

    if (fabs(result.x - 1.0) > 1e-10 ||
        fabs(result.y - 2.0) > 1e-10 ||
        fabs(result.z - 3.0) > 1e-10)
        return 1;

    /* Zero Normal */

    plane.normal = (CM_Vector3F64){0.0, 0.0, 0.0};
    result = (CM_Point3F64){-1.0, -1.0, -1.0};

    if (CM_Plane_ClosestPointF64(
        plane,
        (CM_Point3F64){0.0, 2.0, 0.0},
        &result
    ))
        return 1;

    /* Output Must Remain Unchanged */

    if (result.x != -1.0 ||
        result.y != -1.0 ||
        result.z != -1.0)
        return 1;

    /* Large Coordinates With Finite Projection */

    plane.point = (CM_Point3F64){0.0, 0.0, 0.0};
    plane.normal = (CM_Vector3F64){1.0, 1.0, 0.0};

    result = (CM_Point3F64){-1.0, -1.0, -1.0};

    if (!CM_Plane_ClosestPointF64(
        plane,
        (CM_Point3F64){DBL_MAX, DBL_MAX, 0.0},
        &result
    ))
        return 1;

    /* Expected Projection: Origin */

    if (result.x != 0.0 ||
        result.y != 0.0 ||
        result.z != 0.0)
        return 1;

    /* Large Point With Small Plane Offset */
    plane.point = (CM_Point3F64){1.0, 0.0, 0.0};
    plane.normal = (CM_Vector3F64){1.0, 0.0, 0.0};

    if (!CM_Plane_ClosestPointF64(
        plane,
        (CM_Point3F64){DBL_MAX, 0.0, 0.0},
        &result))
        return 1;

    if (result.x != 1.0 ||
        result.y != 0.0 ||
        result.z != 0.0)
        return 1;

    /* NULL Result Pointer */

    if (CM_Plane_ClosestPointF64(
        plane,
        (CM_Point3F64){0.0, 2.0, 0.0},
        NULL
    ))
        return 1;

    /* NaN Input */

    plane.normal = (CM_Vector3F64){0.0, 1.0, 0.0};
    result = (CM_Point3F64){-1.0, -1.0, -1.0};

    if (CM_Plane_ClosestPointF64(
        plane,
        (CM_Point3F64){NAN, 2.0, 0.0},
        &result
    ))
        return 1;

    /* Output Must Remain Unchanged */

    if (result.x != -1.0 ||
        result.y != -1.0 ||
        result.z != -1.0)
        return 1;

    return 0;
}

static int CM_Test_Plane_ContainsPointF32(void)
{
    CM_PlaneF32 plane = {
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 1.0f, 0.0f}
    };

    /* Point Exactly On Plane */

    if (!CM_Plane_ContainsPointF32(
        plane,
        (CM_Point3F32){2.0f, 0.0f, 3.0f},
        0.0f
    ))
        return 1;

    /* Point Within Tolerance */

    if (!CM_Plane_ContainsPointF32(
        plane,
        (CM_Point3F32){0.0f, 0.05f, 0.0f},
        0.1f
    ))
        return 1;

    /* Point Exactly At Tolerance Boundary */

    if (!CM_Plane_ContainsPointF32(
        plane,
        (CM_Point3F32){0.0f, 0.1f, 0.0f},
        0.1f
    ))
        return 1;

    /* Point Outside Tolerance */

    if (CM_Plane_ContainsPointF32(
        plane,
        (CM_Point3F32){0.0f, 0.2f, 0.0f},
        0.1f
    ))
        return 1;

    /* Negative Tolerance */

    if (CM_Plane_ContainsPointF32(
        plane,
        (CM_Point3F32){0.0f, 0.0f, 0.0f},
        -1.0f
    ))
        return 1;

    /* NaN Tolerance */

    if (CM_Plane_ContainsPointF32(
        plane,
        (CM_Point3F32){0.0f, 0.0f, 0.0f},
        NAN
    ))
        return 1;

    /* Infinite Tolerance */

    if (CM_Plane_ContainsPointF32(
        plane,
        (CM_Point3F32){0.0f, 0.0f, 0.0f},
        INFINITY
    ))
        return 1;

    /* Zero Normal */

    plane.normal = (CM_Vector3F32){0.0f, 0.0f, 0.0f};

    if (CM_Plane_ContainsPointF32(
        plane,
        (CM_Point3F32){0.0f, 0.0f, 0.0f},
        0.1f
    ))
        return 1;

    return 0;
}

static int CM_Test_Plane_ContainsPointF64(void)
{
    CM_PlaneF64 plane = {
        .point = {0.0, 0.0, 0.0},
        .normal = {0.0, 1.0, 0.0}
    };

    /* Point Exactly On Plane */

    if (!CM_Plane_ContainsPointF64(
        plane,
        (CM_Point3F64){2.0, 0.0, 3.0},
        0.0
    ))
        return 1;

    /* Point Within Tolerance */

    if (!CM_Plane_ContainsPointF64(
        plane,
        (CM_Point3F64){0.0, 0.05, 0.0},
        0.1
    ))
        return 1;

    /* Point Exactly At Tolerance Boundary */

    if (!CM_Plane_ContainsPointF64(
        plane,
        (CM_Point3F64){0.0, 0.1, 0.0},
        0.1
    ))
        return 1;

    /* Point Outside Tolerance */

    if (CM_Plane_ContainsPointF64(
        plane,
        (CM_Point3F64){0.0, 0.2, 0.0},
        0.1
    ))
        return 1;

    /* Negative Tolerance */

    if (CM_Plane_ContainsPointF64(
        plane,
        (CM_Point3F64){0.0, 0.0, 0.0},
        -1.0
    ))
        return 1;

    /* NaN Tolerance */

    if (CM_Plane_ContainsPointF64(
        plane,
        (CM_Point3F64){0.0, 0.0, 0.0},
        NAN
    ))
        return 1;

    /* Infinite Tolerance */

    if (CM_Plane_ContainsPointF64(
        plane,
        (CM_Point3F64){0.0, 0.0, 0.0},
        INFINITY
    ))
        return 1;

    /* Zero Normal */

    plane.normal = (CM_Vector3F64){0.0, 0.0, 0.0};

    if (CM_Plane_ContainsPointF64(
        plane,
        (CM_Point3F64){0.0, 0.0, 0.0},
        0.1
    ))
        return 1;

    return 0;
}

static int CM_Test_Plane_ProjectPointF32(void)
{
    CM_PlaneF32 plane = {
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 2.0f, 0.0f}
    };

    CM_Point3F32 result = {-1.0f, -1.0f, -1.0f};

    /* Project Point Above Plane */
    if (!CM_Plane_ProjectPointF32(
        plane, (CM_Point3F32){2.0f, 5.0f, 3.0f}, &result))
        return 1;

    if (fabsf(result.x - 2.0f) > 1e-5f ||
        fabsf(result.y) > 1e-5f ||
        fabsf(result.z - 3.0f) > 1e-5f)
        return 1;

    /* Zero Normal */
    plane.normal = (CM_Vector3F32){0.0f, 0.0f, 0.0f};
    result = (CM_Point3F32){-1.0f, -1.0f, -1.0f};

    if (CM_Plane_ProjectPointF32(
        plane, (CM_Point3F32){2.0f, 5.0f, 3.0f}, &result))
        return 1;

    /* Null Result Pointer */
    plane.normal = (CM_Vector3F32){0.0f, 2.0f, 0.0f};

    if (CM_Plane_ProjectPointF32(
        plane, (CM_Point3F32){2.0f, 5.0f, 3.0f}, NULL))
        return 1;

    /* Output Must Remain Unchanged */
    if (result.x != -1.0f || result.y != -1.0f || result.z != -1.0f)
        return 1;

    return 0;
}

static int CM_Test_Plane_ProjectPointF64(void)
{
    CM_PlaneF64 plane = {
        .point = {0.0, 0.0, 0.0},
        .normal = {0.0, 2.0, 0.0}
    };

    CM_Point3F64 result = {-1.0, -1.0, -1.0};

    /* Project Point Above Plane */
    if (!CM_Plane_ProjectPointF64(
        plane, (CM_Point3F64){2.0, 5.0, 3.0}, &result))
        return 1;

    if (fabs(result.x - 2.0) > 1e-12 ||
        fabs(result.y) > 1e-12 ||
        fabs(result.z - 3.0) > 1e-12)
        return 1;

    /* Zero Normal */
    plane.normal = (CM_Vector3F64){0.0, 0.0, 0.0};
    result = (CM_Point3F64){-1.0, -1.0, -1.0};

    if (CM_Plane_ProjectPointF64(
        plane, (CM_Point3F64){2.0, 5.0, 3.0}, &result))
        return 1;

    /* Null Result Pointer */
    plane.normal = (CM_Vector3F64){0.0, 2.0, 0.0};

    if (CM_Plane_ProjectPointF64(
        plane, (CM_Point3F64){2.0, 5.0, 3.0}, NULL))
        return 1;

    /* Output Must Remain Unchanged */
    if (result.x != -1.0 || result.y != -1.0 || result.z != -1.0)
        return 1;

    return 0;
}

static int CM_Test_Circle_F32(void)
{
    CM_CircleF32 circle = {
        .center = { 2.0f, 3.0f },
        .radius = 5.0f
    };

    CM_Float32 result = -1.0f;
    CM_Point2F32 point;
    CM_Point2F32 output = { -99.0f, -99.0f };

    /* Circumference */

    if (!CM_Circle_CircumferenceF32(circle, &result))
        return 1;

    if (fabsf(result - 10.0f * (float)acos(-1.0)) > 0.0001f)
        return 2;

    /* Area */

    if (!CM_Circle_AreaF32(circle, &result))
        return 3;

    if (fabsf(result - 25.0f * (float)acos(-1.0)) > 0.0001f)
        return 4;

    /* Contains Point */

    point = (CM_Point2F32){ 2.0f, 3.0f };

    if (!CM_Circle_ContainsPointF32(circle, point))
        return 5;

    point = (CM_Point2F32){ 7.0f, 3.0f };

    if (!CM_Circle_ContainsPointF32(circle, point))
        return 6;

    point = (CM_Point2F32){ 8.0f, 3.0f };

    if (CM_Circle_ContainsPointF32(circle, point))
        return 7;

    /* Closest Point */

    point = (CM_Point2F32){ 12.0f, 3.0f };

    if (!CM_Circle_ClosestPointF32(circle, point, &output))
        return 8;

    if (fabsf(output.x - 7.0f) > 0.0001f ||
        fabsf(output.y - 3.0f) > 0.0001f)
        return 9;

    /* Point At Center */

    point = circle.center;

    if (!CM_Circle_ClosestPointF32(circle, point, &output))
        return 10;

    if (fabsf(output.x - 7.0f) > 0.0001f ||
        fabsf(output.y - 3.0f) > 0.0001f)
        return 11;

    /* Distance To Point */

    point = (CM_Point2F32){ 10.0f, 3.0f };

    if (!CM_Circle_DistanceToPointF32(circle, point, &result))
        return 12;

    if (fabsf(result - 3.0f) > 0.0001f)
        return 13;

    /* Zero Radius */

    circle.radius = 0.0f;

    if (!CM_Circle_AreaF32(circle, &result) || result != 0.0f)
        return 14;

    /* Negative Radius */

    circle.radius = -1.0f;
    result = 123.0f;

    if (CM_Circle_AreaF32(circle, &result))
        return 15;

    if (result != 123.0f)
        return 16;

    /* NULL Output */

    circle.radius = 5.0f;

    if (CM_Circle_AreaF32(circle, NULL))
        return 17;

    /* Invalid Radius */

    circle.radius = INFINITY;

    if (CM_Circle_CircumferenceF32(circle, &result))
        return 18;

    circle.radius = 5.0f;

    /* Invalid Center */

    circle.center.x = NAN;

    if (CM_Circle_ContainsPointF32(circle, point))
        return 19;

    output = (CM_Point2F32){ -99.0f, -99.0f };

    if (CM_Circle_ClosestPointF32(circle, point, &output))
        return 20;

    if (output.x != -99.0f || output.y != -99.0f)
        return 21;

    circle.center.x = 2.0f;

    /* Invalid Point */

    point.x = INFINITY;

    if (CM_Circle_ContainsPointF32(circle, point))
        return 22;

    if (CM_Circle_ClosestPointF32(circle, point, &output))
        return 23;

    /* NULL Output Pointers */

    point = (CM_Point2F32){ 10.0f, 3.0f };

    if (CM_Circle_ClosestPointF32(circle, point, NULL))
        return 24;

    if (CM_Circle_DistanceToPointF32(circle, point, NULL))
        return 25;

    /* Zero Radius */

    circle.radius = 0.0f;
    point = circle.center;

    if (!CM_Circle_ContainsPointF32(circle, point))
        return 26;

    if (!CM_Circle_ClosestPointF32(circle, point, &output))
        return 27;

    if (output.x != circle.center.x || output.y != circle.center.y)
        return 28;

    if (!CM_Circle_DistanceToPointF32(circle, point, &result))
        return 29;

    if (result != 0.0f)
        return 30;

    /* Closest Point Overflow */

    circle.center = (CM_Point2F32){ FLT_MAX, 0.0f };
    circle.radius = FLT_MAX;

    point = (CM_Point2F32){ FLT_MAX, 0.0f };
    output = (CM_Point2F32){ -99.0f, -99.0f };

    if (CM_Circle_ClosestPointF32(circle, point, &output))
        return 31;

    if (output.x != -99.0f || output.y != -99.0f)
        return 32;

    return 0;
}

static int CM_Test_Circle_F64(void)
{
    CM_CircleF64 circle = {
        .center = { 2.0, 3.0 },
        .radius = 5.0
    };

    CM_Float64 result = -1.0;
    CM_Point2F64 point;
    CM_Point2F64 output = { -99.0, -99.0 };

    /* Circumference */

    if (!CM_Circle_CircumferenceF64(circle, &result))
        return 1;

    if (fabs(result - 10.0 * acos(-1.0)) > 1e-12)
        return 2;

    /* Area */

    if (!CM_Circle_AreaF64(circle, &result))
        return 3;

    if (fabs(result - 25.0 * acos(-1.0)) > 1e-12)
        return 4;

    /* Contains Point */

    point = (CM_Point2F64){ 2.0, 3.0 };

    if (!CM_Circle_ContainsPointF64(circle, point))
        return 5;

    point = (CM_Point2F64){ 7.0, 3.0 };

    if (!CM_Circle_ContainsPointF64(circle, point))
        return 6;

    point = (CM_Point2F64){ 8.0, 3.0 };

    if (CM_Circle_ContainsPointF64(circle, point))
        return 7;

    /* Closest Point */

    point = (CM_Point2F64){ 12.0, 3.0 };

    if (!CM_Circle_ClosestPointF64(circle, point, &output))
        return 8;

    if (fabs(output.x - 7.0) > 1e-12 ||
        fabs(output.y - 3.0) > 1e-12)
        return 9;

    /* Point At Center */

    point = circle.center;

    if (!CM_Circle_ClosestPointF64(circle, point, &output))
        return 10;

    if (fabs(output.x - 7.0) > 1e-12 ||
        fabs(output.y - 3.0) > 1e-12)
        return 11;

    /* Distance To Point */

    point = (CM_Point2F64){ 10.0, 3.0 };

    if (!CM_Circle_DistanceToPointF64(circle, point, &result))
        return 12;

    if (fabs(result - 3.0) > 1e-12)
        return 13;

    /* Zero Radius */

    circle.radius = 0.0;

    if (!CM_Circle_AreaF64(circle, &result) || result != 0.0)
        return 14;

    /* Negative Radius */

    circle.radius = -1.0;
    result = 123.0;

    if (CM_Circle_AreaF64(circle, &result))
        return 15;

    if (result != 123.0)
        return 16;

    /* NULL Output */

    circle.radius = 5.0;

    if (CM_Circle_AreaF64(circle, NULL))
        return 17;

    /* Invalid Radius */

    circle.radius = INFINITY;

    if (CM_Circle_CircumferenceF64(circle, &result))
        return 18;

    circle.radius = 5.0;

    /* Invalid Center */

    circle.center.x = NAN;

    if (CM_Circle_ContainsPointF64(circle, point))
        return 19;

    output = (CM_Point2F64){ -99.0, -99.0 };

    if (CM_Circle_ClosestPointF64(circle, point, &output))
        return 20;

    if (output.x != -99.0 || output.y != -99.0)
        return 21;

    circle.center.x = 2.0;

    /* Invalid Point */

    point.x = INFINITY;

    if (CM_Circle_ContainsPointF64(circle, point))
        return 22;

    if (CM_Circle_ClosestPointF64(circle, point, &output))
        return 23;

    /* NULL Output Pointers */

    point = (CM_Point2F64){ 10.0, 3.0 };

    if (CM_Circle_ClosestPointF64(circle, point, NULL))
        return 24;

    if (CM_Circle_DistanceToPointF64(circle, point, NULL))
        return 25;

    /* Zero Radius */

    circle.radius = 0.0;
    point = circle.center;

    if (!CM_Circle_ContainsPointF64(circle, point))
        return 26;

    if (!CM_Circle_ClosestPointF64(circle, point, &output))
        return 27;

    if (output.x != circle.center.x || output.y != circle.center.y)
        return 28;

    if (!CM_Circle_DistanceToPointF64(circle, point, &result))
        return 29;

    if (result != 0.0)
        return 30;

    /* Large Finite Coordinates */

    circle.center = (CM_Point2F64){ 0.0, 0.0 };
    circle.radius = 1.0;

    point = (CM_Point2F64){ DBL_MAX, DBL_MAX };

    output = (CM_Point2F64){ -99.0, -99.0 };

    if (!CM_Circle_ClosestPointF64(circle, point, &output))
        return 31;

    if (!isfinite(output.x) || !isfinite(output.y))
        return 32;

    if (fabs(hypot(output.x, output.y) - 1.0) > 1e-12)
        return 33;

    return 0;
}

static int CM_Test_Triangle2_F32(void)
{
    const CM_Triangle2F32 triangle = {
        .a = { 0.0f, 0.0f },
        .b = { 4.0f, 0.0f },
        .c = { 0.0f, 3.0f }
    };

    CM_Float32 scalar = -1.0f;
    CM_Point2F32 point;
    CM_Point2F32 closest = { -99.0f, -99.0f };
    CM_Point2F32 centroid = { -99.0f, -99.0f };
    CM_Vector3F32 barycentric = { -99.0f, -99.0f, -99.0f };

    /* Validation */

    if (!CM_Triangle2_IsValidF32(triangle))
        return 1;

    /* Area */

    if (!CM_Triangle2_AreaF32(triangle, &scalar))
        return 2;

    if (fabsf(scalar - 6.0f) > 0.0001f)
        return 3;

    /* Perimeter */

    if (!CM_Triangle2_PerimeterF32(triangle, &scalar))
        return 4;

    if (fabsf(scalar - 12.0f) > 0.0001f)
        return 5;

    /* Centroid */

    if (!CM_Triangle2_CentroidF32(triangle, &centroid))
        return 6;

    if (fabsf(centroid.x - (4.0f / 3.0f)) > 0.0001f ||
        fabsf(centroid.y - 1.0f) > 0.0001f)
        return 7;

    /* Barycentric Coordinates */

    point = (CM_Point2F32){ 1.0f, 1.0f };

    if (!CM_Triangle2_BarycentricCoordinatesF32(
            triangle, point, &barycentric))
        return 8;

    if (fabsf(barycentric.x - (5.0f / 12.0f)) > 0.0001f ||
        fabsf(barycentric.y - 0.25f) > 0.0001f ||
        fabsf(barycentric.z - (1.0f / 3.0f)) > 0.0001f)
        return 9;

    /* Contains Point */

    if (!CM_Triangle2_ContainsPointF32(triangle, point))
        return 10;

    point = (CM_Point2F32){ 5.0f, 5.0f };

    if (CM_Triangle2_ContainsPointF32(triangle, point))
        return 11;

    /* Boundary and Near-Outside Cases */

    point = (CM_Point2F32){ 0.0f, 0.0f };

    if (!CM_Triangle2_ContainsPointF32(triangle, point))
        return 18;

    point = (CM_Point2F32){ 2.0f, 0.0f };

    if (!CM_Triangle2_ContainsPointF32(triangle, point))
        return 19;

    point = (CM_Point2F32){ 2.0f, -0.001f };

    if (CM_Triangle2_ContainsPointF32(triangle, point))
        return 20;

    /* Closest Point */

    point = (CM_Point2F32){ 5.0f, 0.0f };

    if (!CM_Triangle2_ClosestPointF32(triangle, point, &closest))
        return 12;

    if (fabsf(closest.x - 4.0f) > 0.0001f ||
        fabsf(closest.y) > 0.0001f)
        return 13;

    /* Distance */

    if (!CM_Triangle2_DistanceToPointF32(triangle, point, &scalar))
        return 14;

    if (fabsf(scalar - 1.0f) > 0.0001f)
        return 15;

    /* Distant Point Barycentric Regression */

    point = (CM_Point2F32){ 1.0e30f, 1.0e30f };

    if (!CM_Triangle2_BarycentricCoordinatesF32(
            (CM_Triangle2F32){
                .a = { 0.0f, 0.0f },
                .b = { 1.0f, 0.0f },
                .c = { 0.0f, 1.0f }
            },
            point,
            &barycentric))
        return 16;

    if (fabsf(barycentric.x + 2.0e30f) > 1.0e25f ||
        fabsf(barycentric.y - 1.0e30f) > 1.0e25f ||
        fabsf(barycentric.z - 1.0e30f) > 1.0e25f)
        return 17;

    return 0;
}

static int CM_Test_Triangle2_F64(void)
{
    const CM_Triangle2F64 triangle = {
        .a = { 0.0, 0.0 },
        .b = { 4.0, 0.0 },
        .c = { 0.0, 3.0 }
    };

    CM_Float64 scalar = -1.0;
    CM_Point2F64 point;
    CM_Point2F64 closest = { -99.0, -99.0 };
    CM_Point2F64 centroid = { -99.0, -99.0 };
    CM_Vector3F64 barycentric = { -99.0, -99.0, -99.0 };

    /* Validation */

    if (!CM_Triangle2_IsValidF64(triangle))
        return 1;

    /* Area */

    if (!CM_Triangle2_AreaF64(triangle, &scalar))
        return 2;

    if (fabs(scalar - 6.0) > 1e-10)
        return 3;

    /* Perimeter */

    if (!CM_Triangle2_PerimeterF64(triangle, &scalar))
        return 4;

    if (fabs(scalar - 12.0) > 1e-10)
        return 5;

    /* Centroid */

    if (!CM_Triangle2_CentroidF64(triangle, &centroid))
        return 6;

    if (fabs(centroid.x - (4.0 / 3.0)) > 1e-10 ||
        fabs(centroid.y - 1.0) > 1e-10)
        return 7;

    /* Barycentric Coordinates */

    point = (CM_Point2F64){ 1.0, 1.0 };

    if (!CM_Triangle2_BarycentricCoordinatesF64(
            triangle, point, &barycentric))
        return 8;

    if (fabs(barycentric.x - (5.0 / 12.0)) > 1e-10 ||
        fabs(barycentric.y - 0.25) > 1e-10 ||
        fabs(barycentric.z - (1.0 / 3.0)) > 1e-10)
        return 9;

    /* Contains Point */

    if (!CM_Triangle2_ContainsPointF64(triangle, point))
        return 10;

    point = (CM_Point2F64){ 5.0, 5.0 };

    if (CM_Triangle2_ContainsPointF64(triangle, point))
        return 11;

    /* Boundary and Near-Outside Cases */

    point = (CM_Point2F64){ 0.0, 0.0 };

    if (!CM_Triangle2_ContainsPointF64(triangle, point))
        return 18;

    point = (CM_Point2F64){ 2.0, 0.0 };

    if (!CM_Triangle2_ContainsPointF64(triangle, point))
        return 19;

    point = (CM_Point2F64){ 2.0, -0.000000001 };

    if (CM_Triangle2_ContainsPointF64(triangle, point))
        return 20;

    /* Closest Point */

    point = (CM_Point2F64){ 5.0, 0.0 };

    if (!CM_Triangle2_ClosestPointF64(triangle, point, &closest))
        return 12;

    if (fabs(closest.x - 4.0) > 1e-10 ||
        fabs(closest.y) > 1e-10)
        return 13;

    /* Distance */

    if (!CM_Triangle2_DistanceToPointF64(triangle, point, &scalar))
        return 14;

    if (fabs(scalar - 1.0) > 1e-10)
        return 15;

    /* Distant Point Barycentric Regression */

    point = (CM_Point2F64){ 1.0e150, 1.0e150 };

    if (!CM_Triangle2_BarycentricCoordinatesF64(
            (CM_Triangle2F64){
                .a = { 0.0, 0.0 },
                .b = { 1.0, 0.0 },
                .c = { 0.0, 1.0 }
            },
            point,
            &barycentric))
        return 16;

    if (fabs(barycentric.x + 2.0e150) > 1.0e145 ||
        fabs(barycentric.y - 1.0e150) > 1.0e145 ||
        fabs(barycentric.z - 1.0e150) > 1.0e145)
        return 17;

    return 0;
}

static int CM_Test_Triangle3_F32(void)
{
    const CM_Triangle3F32 triangle = {
        .a = { 0.0f, 0.0f, 0.0f },
        .b = { 4.0f, 0.0f, 0.0f },
        .c = { 0.0f, 3.0f, 0.0f }
    };

    CM_Float32 scalar = -1.0f;
    CM_Point3F32 point;
    CM_Point3F32 closest = { -99.0f, -99.0f, -99.0f };
    CM_Point3F32 centroid = { -99.0f, -99.0f, -99.0f };
    CM_Vector3F32 normal = { -99.0f, -99.0f, -99.0f };
    CM_Vector3F32 barycentric = { -99.0f, -99.0f, -99.0f };

    /* Validation */

    if (!CM_Triangle3_IsValidF32(triangle))
        return 1;

    /* Area */

    if (!CM_Triangle3_AreaF32(triangle, &scalar))
        return 2;

    if (fabsf(scalar - 6.0f) > 0.0001f)
        return 3;

    /* Perimeter */

    if (!CM_Triangle3_PerimeterF32(triangle, &scalar))
        return 4;

    if (fabsf(scalar - 12.0f) > 0.0001f)
        return 5;

    /* Centroid */

    if (!CM_Triangle3_CentroidF32(triangle, &centroid))
        return 6;

    if (fabsf(centroid.x - (4.0f / 3.0f)) > 0.0001f ||
        fabsf(centroid.y - 1.0f) > 0.0001f ||
        fabsf(centroid.z) > 0.0001f)
        return 7;

    /* Normal */

    if (!CM_Triangle3_NormalF32(triangle, &normal))
        return 8;

    if (fabsf(normal.x) > 0.0001f ||
        fabsf(normal.y) > 0.0001f ||
        fabsf(normal.z - 1.0f) > 0.0001f)
        return 9;

    /* Barycentric Coordinates */

    point = (CM_Point3F32){ 1.0f, 1.0f, 0.0f };

    if (!CM_Triangle3_BarycentricCoordinatesF32(
            triangle, point, &barycentric))
        return 10;

    if (fabsf(barycentric.x - (5.0f / 12.0f)) > 0.0001f ||
        fabsf(barycentric.y - 0.25f) > 0.0001f ||
        fabsf(barycentric.z - (1.0f / 3.0f)) > 0.0001f)
        return 11;

    /* Contains Point */

    if (!CM_Triangle3_ContainsPointF32(triangle, point))
        return 12;

    point = (CM_Point3F32){ 1.0f, 1.0f, 1.0f };

    if (CM_Triangle3_ContainsPointF32(triangle, point))
        return 13;

    /* Boundary and Near-Outside Cases */

    point = (CM_Point3F32){ 0.0f, 0.0f, 0.0f };

    if (!CM_Triangle3_ContainsPointF32(triangle, point))
        return 20;

    point = (CM_Point3F32){ 2.0f, 0.0f, 0.0f };

    if (!CM_Triangle3_ContainsPointF32(triangle, point))
        return 21;

    point = (CM_Point3F32){ 2.0f, -0.001f, 0.0f };

    if (CM_Triangle3_ContainsPointF32(triangle, point))
        return 22;

    /* Closest Point */

    point = (CM_Point3F32){ 5.0f, 0.0f, 2.0f };

    if (!CM_Triangle3_ClosestPointF32(triangle, point, &closest))
        return 14;

    if (fabsf(closest.x - 4.0f) > 0.0001f ||
        fabsf(closest.y) > 0.0001f ||
        fabsf(closest.z) > 0.0001f)
        return 15;

    /* Distance */

    if (!CM_Triangle3_DistanceToPointF32(triangle, point, &scalar))
        return 16;

    if (fabsf(scalar - sqrtf(5.0f)) > 0.0001f)
        return 17;

    /* Distant Point Barycentric Regression */

    point = (CM_Point3F32){ 1.0e30f, 1.0e30f, 0.0f };

    if (!CM_Triangle3_BarycentricCoordinatesF32(
            (CM_Triangle3F32){
                .a = { 0.0f, 0.0f, 0.0f },
                .b = { 1.0f, 0.0f, 0.0f },
                .c = { 0.0f, 1.0f, 0.0f }
            },
            point,
            &barycentric))
        return 18;

    if (fabsf(barycentric.x + 2.0e30f) > 1.0e25f ||
        fabsf(barycentric.y - 1.0e30f) > 1.0e25f ||
        fabsf(barycentric.z - 1.0e30f) > 1.0e25f)
        return 19;

    return 0;
}

static int CM_Test_Triangle3_F64(void)
{
    const CM_Triangle3F64 triangle = {
        .a = { 0.0, 0.0, 0.0 },
        .b = { 4.0, 0.0, 0.0 },
        .c = { 0.0, 3.0, 0.0 }
    };

    CM_Float64 scalar = -1.0;
    CM_Point3F64 point;
    CM_Point3F64 closest = { -99.0, -99.0, -99.0 };
    CM_Point3F64 centroid = { -99.0, -99.0, -99.0 };
    CM_Vector3F64 normal = { -99.0, -99.0, -99.0 };
    CM_Vector3F64 barycentric = { -99.0, -99.0, -99.0 };

    /* Validation */

    if (!CM_Triangle3_IsValidF64(triangle))
        return 1;

    /* Area */

    if (!CM_Triangle3_AreaF64(triangle, &scalar))
        return 2;

    if (fabs(scalar - 6.0) > 1e-10)
        return 3;

    /* Perimeter */

    if (!CM_Triangle3_PerimeterF64(triangle, &scalar))
        return 4;

    if (fabs(scalar - 12.0) > 1e-10)
        return 5;

    /* Centroid */

    if (!CM_Triangle3_CentroidF64(triangle, &centroid))
        return 6;

    if (fabs(centroid.x - (4.0 / 3.0)) > 1e-10 ||
        fabs(centroid.y - 1.0) > 1e-10 ||
        fabs(centroid.z) > 1e-10)
        return 7;

    /* Normal */

    if (!CM_Triangle3_NormalF64(triangle, &normal))
        return 8;

    if (fabs(normal.x) > 1e-10 ||
        fabs(normal.y) > 1e-10 ||
        fabs(normal.z - 1.0) > 1e-10)
        return 9;

    /* Barycentric Coordinates */

    point = (CM_Point3F64){ 1.0, 1.0, 0.0 };

    if (!CM_Triangle3_BarycentricCoordinatesF64(
            triangle, point, &barycentric))
        return 10;

    if (fabs(barycentric.x - (5.0 / 12.0)) > 1e-10 ||
        fabs(barycentric.y - 0.25) > 1e-10 ||
        fabs(barycentric.z - (1.0 / 3.0)) > 1e-10)
        return 11;

    /* Contains Point */

    if (!CM_Triangle3_ContainsPointF64(triangle, point))
        return 12;

    point = (CM_Point3F64){ 1.0, 1.0, 1.0 };

    if (CM_Triangle3_ContainsPointF64(triangle, point))
        return 13;

    /* Boundary and Near-Outside Cases */

    point = (CM_Point3F64){ 0.0, 0.0, 0.0 };

    if (!CM_Triangle3_ContainsPointF64(triangle, point))
        return 20;

    point = (CM_Point3F64){ 2.0, 0.0, 0.0 };

    if (!CM_Triangle3_ContainsPointF64(triangle, point))
        return 21;

    point = (CM_Point3F64){ 2.0, -0.000000001, 0.0 };

    if (CM_Triangle3_ContainsPointF64(triangle, point))
        return 22;

    /* Closest Point */

    point = (CM_Point3F64){ 5.0, 0.0, 2.0 };

    if (!CM_Triangle3_ClosestPointF64(triangle, point, &closest))
        return 14;

    if (fabs(closest.x - 4.0) > 1e-10 ||
        fabs(closest.y) > 1e-10 ||
        fabs(closest.z) > 1e-10)
        return 15;

    /* Distance */

    if (!CM_Triangle3_DistanceToPointF64(triangle, point, &scalar))
        return 16;

    if (fabs(scalar - sqrt(5.0)) > 1e-10)
        return 17;

    /* Distant Point Barycentric Regression */

    point = (CM_Point3F64){ 1.0e150, 1.0e150, 0.0 };

    if (!CM_Triangle3_BarycentricCoordinatesF64(
            (CM_Triangle3F64){
                .a = { 0.0, 0.0, 0.0 },
                .b = { 1.0, 0.0, 0.0 },
                .c = { 0.0, 1.0, 0.0 }
            },
            point,
            &barycentric))
        return 18;

    if (fabs(barycentric.x + 2.0e150) > 1.0e145 ||
        fabs(barycentric.y - 1.0e150) > 1.0e145 ||
        fabs(barycentric.z - 1.0e150) > 1.0e145)
        return 19;

    return 0;
}

static int CM_Test_Triangle_InvalidInputs(void)
{
    const CM_Triangle2F64 valid2 = {
        .a = { 0.0, 0.0 },
        .b = { 4.0, 0.0 },
        .c = { 0.0, 3.0 }
    };

    const CM_Triangle3F64 valid3 = {
        .a = { 0.0, 0.0, 0.0 },
        .b = { 4.0, 0.0, 0.0 },
        .c = { 0.0, 3.0, 0.0 }
    };

    const CM_Triangle2F64 degenerate2 = {
        .a = { 0.0, 0.0 },
        .b = { 1.0, 1.0 },
        .c = { 2.0, 2.0 }
    };

    const CM_Triangle3F64 degenerate3 = {
        .a = { 0.0, 0.0, 0.0 },
        .b = { 1.0, 1.0, 1.0 },
        .c = { 2.0, 2.0, 2.0 }
    };

    CM_Float64 scalar = 123.0;
    CM_Point2F64 point2 = { 1.0, 1.0 };
    CM_Point2F64 output2 = { -99.0, -99.0 };
    CM_Point3F64 point3 = { 1.0, 1.0, 0.0 };
    CM_Point3F64 output3 = { -99.0, -99.0, -99.0 };
    CM_Vector3F64 barycentric = { -99.0, -99.0, -99.0 };
    CM_Vector3F64 normal = { -99.0, -99.0, -99.0 };

    /* NULL Outputs */

    if (CM_Triangle2_AreaF64(valid2, NULL))
        return 1;

    if (CM_Triangle3_AreaF64(valid3, NULL))
        return 2;

    if (CM_Triangle2_CentroidF64(valid2, NULL))
        return 3;

    if (CM_Triangle3_CentroidF64(valid3, NULL))
        return 4;

    if (CM_Triangle2_ClosestPointF64(valid2, point2, NULL))
        return 5;

    if (CM_Triangle3_ClosestPointF64(valid3, point3, NULL))
        return 6;

    /* Degenerate Triangle Measurements */

    if (CM_Triangle2_AreaF64(degenerate2, &scalar))
        return 7;

    if (CM_Triangle2_BarycentricCoordinatesF64(
            degenerate2, point2, &barycentric))
        return 8;

    if (CM_Triangle3_AreaF64(degenerate3, &scalar))
        return 9;

    if (CM_Triangle3_NormalF64(degenerate3, &normal))
        return 10;

    if (CM_Triangle3_BarycentricCoordinatesF64(
            degenerate3, point3, &barycentric))
        return 11;

    /* Output Preservation */

    scalar = 123.0;

    if (CM_Triangle2_AreaF64(degenerate2, &scalar))
        return 12;

    if (scalar != 123.0)
        return 13;

    output2 = (CM_Point2F64){ -99.0, -99.0 };

    if (!CM_Triangle2_ClosestPointF64(
            degenerate2, point2, &output2))
        return 14;

    if (fabs(output2.x - 1.0) > 1e-10 ||
        fabs(output2.y - 1.0) > 1e-10)
        return 15;

    output3 = (CM_Point3F64){ -99.0, -99.0, -99.0 };

    if (!CM_Triangle3_ClosestPointF64(
            degenerate3, point3, &output3))
        return 16;

    if (fabs(output3.x - (2.0 / 3.0)) > 1e-10 ||
        fabs(output3.y - (2.0 / 3.0)) > 1e-10 ||
        fabs(output3.z - (2.0 / 3.0)) > 1e-10)
        return 17;

    /* All-zero 3D Triangle */

    const CM_Triangle3F64 zero3 = {
        .a = { 0.0, 0.0, 0.0 },
        .b = { 0.0, 0.0, 0.0 },
        .c = { 0.0, 0.0, 0.0 }
    };

    const CM_Point3F64 zero_point = { 0.0, 0.0, 0.0 };

    output3 = (CM_Point3F64){ -99.0, -99.0, -99.0 };

    if (!CM_Triangle3_ClosestPointF64(
            zero3, zero_point, &output3))
        return 20;

    if (output3.x != 0.0 ||
        output3.y != 0.0 ||
        output3.z != 0.0)
        return 21;

    /* Large translation with small triangle dimensions */

    const double offset = 1.0e12;

    const CM_Triangle3F64 translated_tiny = {
        .a = { offset, offset, offset },
        .b = { offset + 0.01, offset, offset },
        .c = { offset, offset + 0.01, offset }
    };

    const CM_Point3F64 translated_point = {
        offset + 0.002,
        offset + 0.002,
        offset + 0.005
    };

    output3 = (CM_Point3F64){ -99.0, -99.0, -99.0 };

    if (!CM_Triangle3_ClosestPointF64(
            translated_tiny, translated_point, &output3))
        return 22;

    if (fabs(output3.x - translated_point.x) > 1e-5 ||
        fabs(output3.y - translated_point.y) > 1e-5 ||
        fabs(output3.z - offset) > 1e-5)
        return 23;

    /* Near-degenerate but non-zero area triangle */

    const CM_Triangle3F64 near_degenerate = {
        .a = { 0.0, 0.0, 0.0 },
        .b = { 1.0, 0.0, 0.0 },
        .c = { 1.0, 1e-12, 0.0 }
    };

    const CM_Point3F64 near_point = {
        0.5, 5e-13, 1.0
    };

    output3 = (CM_Point3F64){ -99.0, -99.0, -99.0 };

    if (!CM_Triangle3_ClosestPointF64(
            near_degenerate, near_point, &output3))
        return 24;

    if (fabs(output3.x - 0.5) > 1e-10 ||
        fabs(output3.y - 5e-13) > 1e-10 ||
        fabs(output3.z) > 1e-10)
        return 25;

    /* Very distant query point */

    const CM_Triangle3F64 distant_triangle = {
        .a = { 0.0, 0.0, 0.0 },
        .b = { 1.0, 0.0, 0.0 },
        .c = { 0.0, 1.0, 0.0 }
    };

    const CM_Point3F64 distant_point = {
        1.0e150, 1.0e150, 1.0e150
    };

    output3 = (CM_Point3F64){ -99.0, -99.0, -99.0 };

    if (!CM_Triangle3_ClosestPointF64(
            distant_triangle, distant_point, &output3))
        return 26;

        if (fabs(output3.x - 0.5) > 1e-10 ||
        fabs(output3.y - 0.5) > 1e-10 ||
        fabs(output3.z) > 1e-10)
    {
        fprintf(stderr,
            "Distant closest point: x=%.17g, y=%.17g, z=%.17g\n",
            output3.x, output3.y, output3.z);

        return 27;
    }

    /* Non-finite Input */

    CM_Triangle2F64 invalid2 = valid2;
    invalid2.a.x = NAN;

    if (CM_Triangle2_IsValidF64(invalid2))
        return 18;

    CM_Triangle3F64 invalid3 = valid3;
    invalid3.b.z = INFINITY;

    if (CM_Triangle3_IsValidF64(invalid3))
        return 19;

    return 0;
}

static int CM_Test_AABB2_F32(void)
{
    CM_AABB2F32 box = {
        .min = { 0.0f, 0.0f },
        .max = { 10.0f, 20.0f }
    };

    CM_Point2F32 point;
    CM_Point2F32 output = { -99.0f, -99.0f };
    CM_Float32 result = -1.0f;

    /* Validation */

    if (!CM_AABB2_IsValidF32(box))
        return 1;

    /* Size */

    if (!CM_AABB2_SizeF32(box, &point))
        return 2;

    if (point.x != 10.0f || point.y != 20.0f)
        return 3;

    /* Center */

    if (!CM_AABB2_CenterF32(box, &point))
        return 4;

    if (point.x != 5.0f || point.y != 10.0f)
        return 5;

    /* Area */

    if (!CM_AABB2_AreaF32(box, &result))
        return 6;

    if (result != 200.0f)
        return 7;

    /* Contains Point */

    if (!CM_AABB2_ContainsPointF32(box, (CM_Point2F32){5.0f, 10.0f}))
        return 8;

    if (!CM_AABB2_ContainsPointF32(box, (CM_Point2F32){0.0f, 0.0f}))
        return 9;

    if (CM_AABB2_ContainsPointF32(box, (CM_Point2F32){11.0f, 10.0f}))
        return 10;

    /* Closest Point */

    if (!CM_AABB2_ClosestPointF32(
            box,
            (CM_Point2F32){15.0f, 25.0f},
            &output))
        return 11;

    if (output.x != 10.0f || output.y != 20.0f)
        return 12;

    /* Distance To Point */

    if (!CM_AABB2_DistanceToPointF32(
            box,
            (CM_Point2F32){13.0f, 24.0f},
            &result))
        return 13;

    if (fabsf(result - 5.0f) > 0.0001f)
        return 14;

    /* Contains AABB */

    CM_AABB2F32 inner = {
        .min = {2.0f, 3.0f},
        .max = {8.0f, 15.0f}
    };

    if (!CM_AABB2_ContainsAABB_F32(box, inner))
        return 15;

    if (CM_AABB2_ContainsAABB_F32(inner, box))
        return 16;

    /* Intersects AABB */

    CM_AABB2F32 touching = {
        .min = {10.0f, 5.0f},
        .max = {15.0f, 15.0f}
    };

    if (!CM_AABB2_IntersectsAABB_F32(box, touching))
        return 17;

    CM_AABB2F32 separate = {
        .min = {11.0f, 21.0f},
        .max = {15.0f, 25.0f}
    };

    if (CM_AABB2_IntersectsAABB_F32(box, separate))
        return 18;

    /* Merge */

    CM_AABB2F32 merged;

    if (!CM_AABB2_MergeF32(box, separate, &merged))
        return 19;

    if (merged.min.x != 0.0f || merged.min.y != 0.0f ||
        merged.max.x != 15.0f || merged.max.y != 25.0f)
        return 20;

    /* Invalid AABB */

    CM_AABB2F32 invalid = {
        .min = {10.0f, 0.0f},
        .max = {0.0f, 20.0f}
    };

    if (CM_AABB2_IsValidF32(invalid))
        return 23;

    result = 123.0f;

    if (CM_AABB2_AreaF32(invalid, &result))
        return 24;

    if (result != 123.0f)
        return 25;

    /* NULL Outputs */

    if (CM_AABB2_SizeF32(box, NULL))
        return 26;

    if (CM_AABB2_CenterF32(box, NULL))
        return 27;

    if (CM_AABB2_AreaF32(box, NULL))
        return 28;

    if (CM_AABB2_ClosestPointF32(
            box, (CM_Point2F32){1.0f, 1.0f}, NULL))
        return 29;

    if (CM_AABB2_DistanceToPointF32(
            box, (CM_Point2F32){1.0f, 1.0f}, NULL))
        return 30;

    if (CM_AABB2_MergeF32(box, inner, NULL))
        return 31;

    /* Invalid Point */

    if (CM_AABB2_ContainsPointF32(
            box, (CM_Point2F32){NAN, 1.0f}))
        return 32;

    if (CM_AABB2_ClosestPointF32(
            box, (CM_Point2F32){INFINITY, 1.0f}, &output))
        return 33;

    return 0;
}


static int CM_Test_AABB2_F64(void)
{
    CM_AABB2F64 box = {
        .min = { 0.0, 0.0 },
        .max = { 10.0, 20.0 }
    };

    CM_Point2F64 point;
    CM_Point2F64 output = { -99.0, -99.0 };
    CM_Float64 result = -1.0;

    /* Validation */

    if (!CM_AABB2_IsValidF64(box))
        return 1;

    /* Size */

    if (!CM_AABB2_SizeF64(box, &point))
        return 2;

    if (point.x != 10.0 || point.y != 20.0)
        return 3;

    /* Center */

    if (!CM_AABB2_CenterF64(box, &point))
        return 4;

    if (point.x != 5.0 || point.y != 10.0)
        return 5;

    /* Area */

    if (!CM_AABB2_AreaF64(box, &result))
        return 6;

    if (result != 200.0)
        return 7;

    /* Contains Point */

    if (!CM_AABB2_ContainsPointF64(box, (CM_Point2F64){5.0, 10.0}))
        return 8;

    if (!CM_AABB2_ContainsPointF64(box, (CM_Point2F64){0.0, 0.0}))
        return 9;

    if (CM_AABB2_ContainsPointF64(box, (CM_Point2F64){11.0, 10.0}))
        return 10;

    /* Closest Point */

    if (!CM_AABB2_ClosestPointF64(
            box,
            (CM_Point2F64){15.0, 25.0},
            &output))
        return 11;

    if (output.x != 10.0 || output.y != 20.0)
        return 12;

    /* Distance To Point */

    if (!CM_AABB2_DistanceToPointF64(
            box,
            (CM_Point2F64){13.0, 24.0},
            &result))
        return 13;

    if (fabs(result - 5.0) > 1e-12)
        return 14;

    /* Contains AABB */

    CM_AABB2F64 inner = {
        .min = {2.0, 3.0},
        .max = {8.0, 15.0}
    };

    if (!CM_AABB2_ContainsAABB_F64(box, inner))
        return 15;

    if (CM_AABB2_ContainsAABB_F64(inner, box))
        return 16;

    /* Intersects AABB */

    CM_AABB2F64 touching = {
        .min = {10.0, 5.0},
        .max = {15.0, 15.0}
    };

    if (!CM_AABB2_IntersectsAABB_F64(box, touching))
        return 17;

    CM_AABB2F64 separate = {
        .min = {11.0, 21.0},
        .max = {15.0, 25.0}
    };

    if (CM_AABB2_IntersectsAABB_F64(box, separate))
        return 18;

    /* Merge */

    CM_AABB2F64 merged;

    if (!CM_AABB2_MergeF64(box, separate, &merged))
        return 19;

    if (merged.min.x != 0.0 || merged.min.y != 0.0 ||
        merged.max.x != 15.0 || merged.max.y != 25.0)
        return 20;

    /* Invalid AABB */

    CM_AABB2F64 invalid = {
        .min = {10.0, 0.0},
        .max = {0.0, 20.0}
    };

    if (CM_AABB2_IsValidF64(invalid))
        return 21;

    result = 123.0;

    if (CM_AABB2_AreaF64(invalid, &result))
        return 22;

    if (result != 123.0)
        return 23;

    /* NULL Outputs */

    if (CM_AABB2_SizeF64(box, NULL))
        return 24;

    if (CM_AABB2_CenterF64(box, NULL))
        return 25;

    if (CM_AABB2_AreaF64(box, NULL))
        return 26;

    if (CM_AABB2_ClosestPointF64(
            box, (CM_Point2F64){1.0, 1.0}, NULL))
        return 27;

    if (CM_AABB2_DistanceToPointF64(
            box, (CM_Point2F64){1.0, 1.0}, NULL))
        return 28;

    if (CM_AABB2_MergeF64(box, inner, NULL))
        return 29;

    /* Invalid Point */

    if (CM_AABB2_ContainsPointF64(
            box, (CM_Point2F64){NAN, 1.0}))
        return 30;

    if (CM_AABB2_ClosestPointF64(
            box, (CM_Point2F64){INFINITY, 1.0}, &output))
        return 31;

    /* Extreme Center */

    CM_AABB2F64 extreme = {
        .min = {-DBL_MAX, -DBL_MAX},
        .max = { DBL_MAX,  DBL_MAX}
    };

    if (!CM_AABB2_CenterF64(extreme, &point))
        return 32;

    if (point.x != 0.0 || point.y != 0.0)
        return 33;

    return 0;
}


static int CM_Test_AABB3_F32(void)
{
    CM_AABB3F32 box = {
        .min = {0.0f, 0.0f, 0.0f},
        .max = {10.0f, 20.0f, 30.0f}
    };

    CM_Point3F32 point;
    CM_Point3F32 output = {-99.0f, -99.0f, -99.0f};
    CM_Float32 result = -1.0f;

    /* Validation */

    if (!CM_AABB3_IsValidF32(box))
        return 1;

    /* Size */

    if (!CM_AABB3_SizeF32(box, &point))
        return 2;

    if (point.x != 10.0f || point.y != 20.0f || point.z != 30.0f)
        return 3;

    /* Center */

    if (!CM_AABB3_CenterF32(box, &point))
        return 4;

    if (point.x != 5.0f || point.y != 10.0f || point.z != 15.0f)
        return 5;

    /* Volume */

    if (!CM_AABB3_VolumeF32(box, &result))
        return 6;

    if (result != 6000.0f)
        return 7;

    /* Contains Point */

    if (!CM_AABB3_ContainsPointF32(box, (CM_Point3F32){5.0f, 10.0f, 15.0f}))
        return 8;

    if (!CM_AABB3_ContainsPointF32(box, (CM_Point3F32){0.0f, 0.0f, 0.0f}))
        return 9;

    if (CM_AABB3_ContainsPointF32(box, (CM_Point3F32){11.0f, 10.0f, 15.0f}))
        return 10;

    /* Closest Point */

    if (!CM_AABB3_ClosestPointF32(
            box,
            (CM_Point3F32){15.0f, 25.0f, 40.0f},
            &output))
        return 11;

    if (output.x != 10.0f || output.y != 20.0f || output.z != 30.0f)
        return 12;

    /* Distance To Point */

    if (!CM_AABB3_DistanceToPointF32(
            box,
            (CM_Point3F32){13.0f, 24.0f, 42.0f},
            &result))
        return 13;

    if (fabsf(result - 13.0f) > 0.0001f)
        return 14;

    /* Contains AABB */

    CM_AABB3F32 inner = {
        .min = {2.0f, 3.0f, 4.0f},
        .max = {8.0f, 15.0f, 25.0f}
    };

    if (!CM_AABB3_ContainsAABB_F32(box, inner))
        return 15;

    if (CM_AABB3_ContainsAABB_F32(inner, box))
        return 16;

    /* Intersects AABB */

    CM_AABB3F32 touching = {
        .min = {10.0f, 5.0f, 5.0f},
        .max = {15.0f, 15.0f, 25.0f}
    };

    if (!CM_AABB3_IntersectsAABB_F32(box, touching))
        return 17;

    CM_AABB3F32 separate = {
        .min = {11.0f, 21.0f, 31.0f},
        .max = {15.0f, 25.0f, 35.0f}
    };

    if (CM_AABB3_IntersectsAABB_F32(box, separate))
        return 18;

    /* Merge */

    CM_AABB3F32 merged;

    if (!CM_AABB3_MergeF32(box, separate, &merged))
        return 19;

    if (merged.min.x != 0.0f || merged.min.y != 0.0f ||
        merged.min.z != 0.0f || merged.max.x != 15.0f ||
        merged.max.y != 25.0f || merged.max.z != 35.0f)
        return 20;

    /* Invalid AABB */

    CM_AABB3F32 invalid = {
        .min = {10.0f, 0.0f, 0.0f},
        .max = {0.0f, 20.0f, 30.0f}
    };

    if (CM_AABB3_IsValidF32(invalid))
        return 21;

    result = 123.0f;

    if (CM_AABB3_VolumeF32(invalid, &result))
        return 22;

    if (result != 123.0f)
        return 23;

    /* NULL Outputs */

    if (CM_AABB3_SizeF32(box, NULL))
        return 24;

    if (CM_AABB3_CenterF32(box, NULL))
        return 25;

    if (CM_AABB3_VolumeF32(box, NULL))
        return 26;

    if (CM_AABB3_ClosestPointF32(
            box, (CM_Point3F32){1.0f, 1.0f, 1.0f}, NULL))
        return 27;

    if (CM_AABB3_DistanceToPointF32(
            box, (CM_Point3F32){1.0f, 1.0f, 1.0f}, NULL))
        return 28;

    if (CM_AABB3_MergeF32(box, inner, NULL))
        return 29;

    /* Invalid Point */

    if (CM_AABB3_ContainsPointF32(
            box, (CM_Point3F32){NAN, 1.0f, 1.0f}))
        return 30;

    if (CM_AABB3_ClosestPointF32(
            box, (CM_Point3F32){1.0f, INFINITY, 1.0f}, &output))
        return 31;

    /* Extreme Center */

    CM_AABB3F32 extreme = {
        .min = {-FLT_MAX, -FLT_MAX, -FLT_MAX},
        .max = { FLT_MAX,  FLT_MAX,  FLT_MAX}
    };

    if (!CM_AABB3_CenterF32(extreme, &point))
        return 32;

    if (point.x != 0.0f || point.y != 0.0f || point.z != 0.0f)
        return 33;

    return 0;
}


static int CM_Test_AABB3_F64(void)
{
    CM_AABB3F64 box = {
        .min = {0.0, 0.0, 0.0},
        .max = {10.0, 20.0, 30.0}
    };

    CM_Point3F64 point;
    CM_Point3F64 output = {-99.0, -99.0, -99.0};
    CM_Float64 result = -1.0;

    /* Validation */

    if (!CM_AABB3_IsValidF64(box))
        return 1;

    /* Size */

    if (!CM_AABB3_SizeF64(box, &point))
        return 2;

    if (point.x != 10.0 || point.y != 20.0 || point.z != 30.0)
        return 3;

    /* Center */

    if (!CM_AABB3_CenterF64(box, &point))
        return 4;

    if (point.x != 5.0 || point.y != 10.0 || point.z != 15.0)
        return 5;

    /* Volume */

    if (!CM_AABB3_VolumeF64(box, &result))
        return 6;

    if (result != 6000.0)
        return 7;

    /* Contains Point */

    if (!CM_AABB3_ContainsPointF64(box, (CM_Point3F64){5.0, 10.0, 15.0}))
        return 8;

    if (!CM_AABB3_ContainsPointF64(box, (CM_Point3F64){0.0, 0.0, 0.0}))
        return 9;

    if (CM_AABB3_ContainsPointF64(box, (CM_Point3F64){11.0, 10.0, 15.0}))
        return 10;

    /* Closest Point */

    if (!CM_AABB3_ClosestPointF64(
            box,
            (CM_Point3F64){15.0, 25.0, 40.0},
            &output))
        return 11;

    if (output.x != 10.0 || output.y != 20.0 || output.z != 30.0)
        return 12;

    /* Distance To Point */

    if (!CM_AABB3_DistanceToPointF64(
            box,
            (CM_Point3F64){13.0, 24.0, 42.0},
            &result))
        return 13;

    if (fabs(result - 13.0) > 1e-12)
        return 14;

    /* Contains AABB */

    CM_AABB3F64 inner = {
        .min = {2.0, 3.0, 4.0},
        .max = {8.0, 15.0, 25.0}
    };

    if (!CM_AABB3_ContainsAABB_F64(box, inner))
        return 15;

    if (CM_AABB3_ContainsAABB_F64(inner, box))
        return 16;

    /* Intersects AABB */

    CM_AABB3F64 touching = {
        .min = {10.0, 5.0, 5.0},
        .max = {15.0, 15.0, 25.0}
    };

    if (!CM_AABB3_IntersectsAABB_F64(box, touching))
        return 17;

    CM_AABB3F64 separate = {
        .min = {11.0, 21.0, 31.0},
        .max = {15.0, 25.0, 35.0}
    };

    if (CM_AABB3_IntersectsAABB_F64(box, separate))
        return 18;

    /* Merge */

    CM_AABB3F64 merged;

    if (!CM_AABB3_MergeF64(box, separate, &merged))
        return 19;

    if (merged.min.x != 0.0 || merged.min.y != 0.0 ||
        merged.min.z != 0.0 || merged.max.x != 15.0 ||
        merged.max.y != 25.0 || merged.max.z != 35.0)
        return 20;

    /* Invalid AABB */

    CM_AABB3F64 invalid = {
        .min = {10.0, 0.0, 0.0},
        .max = {0.0, 20.0, 30.0}
    };

    if (CM_AABB3_IsValidF64(invalid))
        return 21;

    result = 123.0;

    if (CM_AABB3_VolumeF64(invalid, &result))
        return 22;

    if (result != 123.0)
        return 23;

    /* NULL Outputs */

    if (CM_AABB3_SizeF64(box, NULL))
        return 24;

    if (CM_AABB3_CenterF64(box, NULL))
        return 25;

    if (CM_AABB3_VolumeF64(box, NULL))
        return 26;

    if (CM_AABB3_ClosestPointF64(
            box, (CM_Point3F64){1.0, 1.0, 1.0}, NULL))
        return 27;

    if (CM_AABB3_DistanceToPointF64(
            box, (CM_Point3F64){1.0, 1.0, 1.0}, NULL))
        return 28;

    if (CM_AABB3_MergeF64(box, inner, NULL))
        return 29;

    /* Invalid Point */

    if (CM_AABB3_ContainsPointF64(
            box, (CM_Point3F64){NAN, 1.0, 1.0}))
        return 30;

    if (CM_AABB3_ClosestPointF64(
            box, (CM_Point3F64){1.0, INFINITY, 1.0}, &output))
        return 31;

    /* Extreme Center */

    CM_AABB3F64 extreme = {
        .min = {-DBL_MAX, -DBL_MAX, -DBL_MAX},
        .max = { DBL_MAX,  DBL_MAX,  DBL_MAX}
    };

    if (!CM_AABB3_CenterF64(extreme, &point))
        return 32;

    if (point.x != 0.0 || point.y != 0.0 || point.z != 0.0)
        return 33;

    return 0;
}


static int CM_Test_OBB2_F32(void)
{
    CM_OBB2F32 box = {
        .center = { 0.0f, 0.0f },
        .half_extents = { 2.0f, 1.0f },
        .rotation = 0.0f
    };

    CM_Point2F32 result = { 0.0f, 0.0f };
    CM_Float32 distance = -1.0f;

    /* Validation */

    if (!CM_OBB2_IsValidF32(box))
        return 1;

    /* Point Containment */

    if (!CM_OBB2_ContainsPointF32(box, (CM_Point2F32){ 0.0f, 0.0f }))
        return 1;

    if (!CM_OBB2_ContainsPointF32(box, (CM_Point2F32){ 2.0f, 1.0f }))
        return 1;

    if (CM_OBB2_ContainsPointF32(box, (CM_Point2F32){ 3.0f, 0.0f }))
        return 1;

    /* Closest Point */

    if (!CM_OBB2_ClosestPointF32(
            box, (CM_Point2F32){ 4.0f, 0.0f }, &result))
        return 1;

    if (fabsf(result.x - 2.0f) > 0.0001f ||
        fabsf(result.y) > 0.0001f)
        return 1;

    /* Distance To Point */

    if (!CM_OBB2_DistanceToPointF32(
            box, (CM_Point2F32){ 5.0f, 0.0f }, &distance))
        return 1;

    if (fabsf(distance - 3.0f) > 0.0001f)
        return 1;

    /* Point Inside Distance */

    if (!CM_OBB2_DistanceToPointF32(
            box, (CM_Point2F32){ 0.0f, 0.0f }, &distance))
        return 1;

    if (distance != 0.0f)
        return 1;

    /* Contains OBB */

    CM_OBB2F32 inner = {
        .center = { 0.0f, 0.0f },
        .half_extents = { 0.5f, 0.5f },
        .rotation = 0.0f
    };

    if (!CM_OBB2_ContainsOBB_F32(box, inner))
        return 1;

    /* Intersects OBB */

    CM_OBB2F32 touching = {
        .center = { 4.0f, 0.0f },
        .half_extents = { 2.0f, 1.0f },
        .rotation = 0.0f
    };

    if (!CM_OBB2_IntersectsOBB_F32(box, touching))
        return 1;

    CM_OBB2F32 separated = {
        .center = { 4.1f, 0.0f },
        .half_extents = { 2.0f, 1.0f },
        .rotation = 0.0f
    };

    if (CM_OBB2_IntersectsOBB_F32(box, separated))
        return 1;

    /* Rotated OBB */

    CM_OBB2F32 rotated = {
        .center = { 0.0f, 0.0f },
        .half_extents = { 2.0f, 1.0f },
        .rotation = 1.57079632679f
    };

    if (!CM_OBB2_ContainsPointF32(
            rotated, (CM_Point2F32){ 0.0f, 1.5f }))
        return 1;

    if (CM_OBB2_ContainsPointF32(
            rotated, (CM_Point2F32){ 1.5f, 0.0f }))
        return 1;

    /* Invalid Negative Extent */

    CM_OBB2F32 invalid = box;
    invalid.half_extents.x = -1.0f;

    if (CM_OBB2_IsValidF32(invalid))
        return 1;

    /* Invalid NaN Rotation */

    invalid = box;
    invalid.rotation = NAN;

    if (CM_OBB2_IsValidF32(invalid))
        return 1;

    /* NULL Output */

    if (CM_OBB2_ClosestPointF32(
            box, (CM_Point2F32){ 0.0f, 0.0f }, NULL))
        return 1;

    if (CM_OBB2_DistanceToPointF32(
            box, (CM_Point2F32){ 0.0f, 0.0f }, NULL))
        return 1;

    /* Output Preservation On Failure */

    result = (CM_Point2F32){ 123.0f, 456.0f };

    if (CM_OBB2_ClosestPointF32(
            invalid, (CM_Point2F32){ 0.0f, 0.0f }, &result))
        return 1;

    if (result.x != 123.0f || result.y != 456.0f)
        return 1;

    return 0;
}


static int CM_Test_OBB2_F64(void)
{
    CM_OBB2F64 box = {
        .center = { 0.0, 0.0 },
        .half_extents = { 2.0, 1.0 },
        .rotation = 0.0
    };

    CM_Point2F64 result = { 0.0, 0.0 };
    CM_Float64 distance = -1.0;

    /* Validation */

    if (!CM_OBB2_IsValidF64(box))
        return 1;

    /* Point Containment */

    if (!CM_OBB2_ContainsPointF64(box, (CM_Point2F64){ 0.0, 0.0 }))
        return 1;

    if (!CM_OBB2_ContainsPointF64(box, (CM_Point2F64){ 2.0, 1.0 }))
        return 1;

    if (CM_OBB2_ContainsPointF64(box, (CM_Point2F64){ 3.0, 0.0 }))
        return 1;

    /* Closest Point */

    if (!CM_OBB2_ClosestPointF64(
            box, (CM_Point2F64){ 4.0, 0.0 }, &result))
        return 1;

    if (fabs(result.x - 2.0) > 1.0e-12 ||
        fabs(result.y) > 1.0e-12)
        return 1;

    /* Distance To Point */

    if (!CM_OBB2_DistanceToPointF64(
            box, (CM_Point2F64){ 5.0, 0.0 }, &distance))
        return 1;

    if (fabs(distance - 3.0) > 1.0e-12)
        return 1;

    /* Point Inside Distance */

    if (!CM_OBB2_DistanceToPointF64(
            box, (CM_Point2F64){ 0.0, 0.0 }, &distance))
        return 1;

    if (distance != 0.0)
        return 1;

    /* Contains OBB */

    CM_OBB2F64 inner = {
        .center = { 0.0, 0.0 },
        .half_extents = { 0.5, 0.5 },
        .rotation = 0.0
    };

    if (!CM_OBB2_ContainsOBB_F64(box, inner))
        return 1;

    /* Intersects OBB: Touching */

    CM_OBB2F64 touching = {
        .center = { 4.0, 0.0 },
        .half_extents = { 2.0, 1.0 },
        .rotation = 0.0
    };

    if (!CM_OBB2_IntersectsOBB_F64(box, touching))
        return 1;

    /* Intersects OBB: Separated */

    CM_OBB2F64 separated = {
        .center = { 4.1, 0.0 },
        .half_extents = { 2.0, 1.0 },
        .rotation = 0.0
    };

    if (CM_OBB2_IntersectsOBB_F64(box, separated))
        return 1;

    /* Rotated OBB */

    CM_OBB2F64 rotated = {
        .center = { 0.0, 0.0 },
        .half_extents = { 2.0, 1.0 },
        .rotation = 1.5707963267948966
    };

    if (!CM_OBB2_ContainsPointF64(
            rotated, (CM_Point2F64){ 0.0, 1.5 }))
        return 1;

    if (CM_OBB2_ContainsPointF64(
            rotated, (CM_Point2F64){ 1.5, 0.0 }))
        return 1;

    /* Invalid Negative Extent */

    CM_OBB2F64 invalid = box;
    invalid.half_extents.x = -1.0;

    if (CM_OBB2_IsValidF64(invalid))
        return 1;

    /* Invalid NaN Rotation */

    invalid = box;
    invalid.rotation = NAN;

    if (CM_OBB2_IsValidF64(invalid))
        return 1;

    /* NULL Output */

    if (CM_OBB2_ClosestPointF64(
            box, (CM_Point2F64){ 0.0, 0.0 }, NULL))
        return 1;

    if (CM_OBB2_DistanceToPointF64(
            box, (CM_Point2F64){ 0.0, 0.0 }, NULL))
        return 1;

    /* Output Preservation On Failure */

    result = (CM_Point2F64){ 123.0, 456.0 };

    if (CM_OBB2_ClosestPointF64(
            invalid, (CM_Point2F64){ 0.0, 0.0 }, &result))
        return 1;

    if (result.x != 123.0 || result.y != 456.0)
        return 1;

    return 0;
}


static int CM_Test_OBB3_F32(void)
{
    CM_OBB3F32 box = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 2.0f, 1.0f, 1.0f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    CM_Point3F32 result = { 0.0f, 0.0f, 0.0f };
    CM_Float32 distance = -1.0f;

    /* Validation */

    if (!CM_OBB3_IsValidF32(box))
        return 1;

    /* Point Containment */

    if (!CM_OBB3_ContainsPointF32(box, (CM_Point3F32){ 0.0f, 0.0f, 0.0f }))
        return 1;

    if (!CM_OBB3_ContainsPointF32(box, (CM_Point3F32){ 2.0f, 1.0f, 1.0f }))
        return 1;

    if (CM_OBB3_ContainsPointF32(box, (CM_Point3F32){ 3.0f, 0.0f, 0.0f }))
        return 1;

    /* Closest Point */

    if (!CM_OBB3_ClosestPointF32(
            box, (CM_Point3F32){ 4.0f, 0.0f, 0.0f }, &result))
        return 1;

    if (fabsf(result.x - 2.0f) > 0.0001f ||
        fabsf(result.y) > 0.0001f ||
        fabsf(result.z) > 0.0001f)
        return 1;

    /* Distance To Point */

    if (!CM_OBB3_DistanceToPointF32(
            box, (CM_Point3F32){ 5.0f, 0.0f, 0.0f }, &distance))
        return 1;

    if (fabsf(distance - 3.0f) > 0.0001f)
        return 1;

    /* Contains OBB */

    CM_OBB3F32 inner = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 0.5f, 0.5f, 0.5f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    if (!CM_OBB3_ContainsOBB_F32(box, inner))
        return 1;

    /* Intersects OBB: Touching */

    CM_OBB3F32 touching = {
        .center = { 4.0f, 0.0f, 0.0f },
        .half_extents = { 2.0f, 1.0f, 1.0f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    if (!CM_OBB3_IntersectsOBB_F32(box, touching))
        return 1;

    /* Intersects OBB: Separated */

    CM_OBB3F32 separated = touching;
    separated.center.x = 4.1f;

    if (CM_OBB3_IntersectsOBB_F32(box, separated))
        return 1;

    /* Quaternion Rotation: 90 Degrees Around Z */

    CM_OBB3F32 rotated = box;

    rotated.orientation = (CM_QuaternionF32){
        0.0f, 0.0f, 0.70710678118f, 0.70710678118f
    };

    if (!CM_OBB3_ContainsPointF32(
            rotated, (CM_Point3F32){ 0.0f, 1.5f, 0.0f }))
        return 1;

    if (CM_OBB3_ContainsPointF32(
            rotated, (CM_Point3F32){ 1.5f, 0.0f, 0.0f }))
        return 1;

    /* Non-unit Quaternion */

    rotated.orientation = (CM_QuaternionF32){0.0f, 0.0f, 2.0f, 2.0f};

    if (!CM_OBB3_ContainsPointF32(
            rotated, (CM_Point3F32){ 0.0f, 1.5f, 0.0f }))
        return 1;

    /* Invalid Negative Extent */

    CM_OBB3F32 invalid = box;
    invalid.half_extents.x = -1.0f;

    if (CM_OBB3_IsValidF32(invalid))
        return 1;

    /* Invalid Zero Quaternion */

    invalid = box;
    invalid.orientation = (CM_QuaternionF32){0.0f, 0.0f, 0.0f, 0.0f};

    if (CM_OBB3_IsValidF32(invalid))
        return 1;

    /* NULL Output */

    if (CM_OBB3_ClosestPointF32(
            box, (CM_Point3F32){ 0.0f, 0.0f, 0.0f }, NULL))
        return 1;

    if (CM_OBB3_DistanceToPointF32(
            box, (CM_Point3F32){ 0.0f, 0.0f, 0.0f }, NULL))
        return 1;

    /* Output Preservation On Failure */

    result = (CM_Point3F32){ 123.0f, 456.0f, 789.0f };

    if (CM_OBB3_ClosestPointF32(
            invalid, (CM_Point3F32){ 0.0f, 0.0f, 0.0f }, &result))
        return 1;

    if (result.x != 123.0f ||
        result.y != 456.0f ||
        result.z != 789.0f)
        return 1;

    return 0;
}


static int CM_Test_OBB3_F64(void)
{
    CM_OBB3F64 box = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 2.0, 1.0, 1.0 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    CM_Point3F64 result = { 0.0, 0.0, 0.0 };
    CM_Float64 distance = -1.0;

    /* Validation */

    if (!CM_OBB3_IsValidF64(box))
        return 1;

    /* Point Containment */

    if (!CM_OBB3_ContainsPointF64(
            box, (CM_Point3F64){ 0.0, 0.0, 0.0 }))
        return 1;

    if (!CM_OBB3_ContainsPointF64(
            box, (CM_Point3F64){ 2.0, 1.0, 1.0 }))
        return 1;

    if (CM_OBB3_ContainsPointF64(
            box, (CM_Point3F64){ 3.0, 0.0, 0.0 }))
        return 1;

    /* Closest Point */

    if (!CM_OBB3_ClosestPointF64(
            box, (CM_Point3F64){ 4.0, 0.0, 0.0 }, &result))
        return 1;

    if (fabs(result.x - 2.0) > 1.0e-12 ||
        fabs(result.y) > 1.0e-12 ||
        fabs(result.z) > 1.0e-12)
        return 1;

    /* Distance To Point */

    if (!CM_OBB3_DistanceToPointF64(
            box, (CM_Point3F64){ 5.0, 0.0, 0.0 }, &distance))
        return 1;

    if (fabs(distance - 3.0) > 1.0e-12)
        return 1;

    /* Contains OBB */

    CM_OBB3F64 inner = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 0.5, 0.5, 0.5 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    if (!CM_OBB3_ContainsOBB_F64(box, inner))
        return 1;

    /* Intersects OBB: Touching */

    CM_OBB3F64 touching = {
        .center = { 4.0, 0.0, 0.0 },
        .half_extents = { 2.0, 1.0, 1.0 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    if (!CM_OBB3_IntersectsOBB_F64(box, touching))
        return 1;

    /* Intersects OBB: Separated */

    CM_OBB3F64 separated = touching;
    separated.center.x = 4.1;

    if (CM_OBB3_IntersectsOBB_F64(box, separated))
        return 1;

    /* Quaternion Rotation: 90 Degrees Around Z */

    CM_OBB3F64 rotated = box;

    rotated.orientation = (CM_QuaternionF64){
        0.0, 0.0, 0.7071067811865476, 0.7071067811865476
    };

    if (!CM_OBB3_ContainsPointF64(
            rotated, (CM_Point3F64){ 0.0, 1.5, 0.0 }))
        return 1;

    if (CM_OBB3_ContainsPointF64(
            rotated, (CM_Point3F64){ 1.5, 0.0, 0.0 }))
        return 1;

    /* Non-unit Quaternion */

    rotated.orientation = (CM_QuaternionF64){
        0.0, 0.0, 2.0, 2.0
    };

    if (!CM_OBB3_ContainsPointF64(
            rotated, (CM_Point3F64){ 0.0, 1.5, 0.0 }))
        return 1;

    /* Invalid Negative Extent */

    CM_OBB3F64 invalid = box;
    invalid.half_extents.x = -1.0;

    if (CM_OBB3_IsValidF64(invalid))
        return 1;

    /* Invalid Zero Quaternion */

    invalid = box;
    invalid.orientation = (CM_QuaternionF64){
        0.0, 0.0, 0.0, 0.0
    };

    if (CM_OBB3_IsValidF64(invalid))
        return 1;

    /* NULL Output */

    if (CM_OBB3_ClosestPointF64(
            box, (CM_Point3F64){ 0.0, 0.0, 0.0 }, NULL))
        return 1;

    if (CM_OBB3_DistanceToPointF64(
            box, (CM_Point3F64){ 0.0, 0.0, 0.0 }, NULL))
        return 1;

    /* Output Preservation On Failure */

    result = (CM_Point3F64){ 123.0, 456.0, 789.0 };

    if (CM_OBB3_ClosestPointF64(
            invalid, (CM_Point3F64){ 0.0, 0.0, 0.0 }, &result))
        return 1;

    if (result.x != 123.0 ||
        result.y != 456.0 ||
        result.z != 789.0)
        return 1;

    return 0;
}

static int CM_Test_OBB_Containment_EdgeCases(void)
{
    /* 2D F32: Rotated inner box */

    CM_OBB2F32 outer2F32 = {
        .center = { 0.0f, 0.0f },
        .half_extents = { 5.0f, 5.0f },
        .rotation = 0.0f
    };

    CM_OBB2F32 inner2F32 = {
        .center = { 0.0f, 0.0f },
        .half_extents = { 2.0f, 1.0f },
        .rotation = 0.78539816339f
    };

    if (!CM_OBB2_ContainsOBB_F32(outer2F32, inner2F32))
        return 1;

    inner2F32.center.x = 4.0f;

    if (CM_OBB2_ContainsOBB_F32(outer2F32, inner2F32))
        return 2;

    /* 2D F64: Extreme coordinates */

    CM_OBB2F64 outer2F64 = {
        .center = { -1.7e308, 0.0 },
        .half_extents = { 1.7e308, 1.0 },
        .rotation = 0.0
    };

    CM_OBB2F64 inner2F64 = {
        .center = { -1.7e308, 0.0 },
        .half_extents = { 1.0, 0.5 },
        .rotation = 0.0
    };

    if (!CM_OBB2_ContainsOBB_F64(outer2F64, inner2F64))
        return 3;

    /* 2D F64: Opposite-sign centers with rotated containment */
    outer2F64 = (CM_OBB2F64) {
        .center = { -1.7e308, 0.0 },
        .half_extents = { 1.7e308, 1.7e308 },
        .rotation = 0.7853981633974483
    };

    inner2F64 = (CM_OBB2F64) {
        .center = { 1.0e307, 0.0 },
        .half_extents = { 1.0e300, 1.0e300 },
        .rotation = 0.0
    };

    if (!CM_OBB2_ContainsOBB_F64(outer2F64, inner2F64))
        return 7;

    /* 3D F32: Rotated inner box */

    CM_OBB3F32 outer3F32 = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 5.0f, 5.0f, 5.0f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    CM_OBB3F32 inner3F32 = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 2.0f, 1.0f, 1.0f },
        .orientation = {
            0.0f, 0.0f, 0.38268343236f, 0.92387953251f
        }
    };

    if (!CM_OBB3_ContainsOBB_F32(outer3F32, inner3F32))
        return 4;

    inner3F32.center.x = 5.0f;

    if (CM_OBB3_ContainsOBB_F32(outer3F32, inner3F32))
        return 5;

    /* 3D F64: Extreme coordinates */

    CM_OBB3F64 outer3F64 = {
        .center = { -1.7e308, 0.0, 0.0 },
        .half_extents = { 1.7e308, 1.0, 1.0 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    CM_OBB3F64 inner3F64 = {
        .center = { -1.7e308, 0.0, 0.0 },
        .half_extents = { 1.0, 0.5, 0.5 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    if (!CM_OBB3_ContainsOBB_F64(outer3F64, inner3F64))
        return 6;

    /* 3D F64: Opposite-sign extreme coordinates */
    outer3F64 = (CM_OBB3F64) {
        .center = { -1.7e308, 0.0, 0.0 },
        .half_extents = { 1.7e308, 1.7e308, 1.7e308 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    inner3F64 = (CM_OBB3F64) {
        .center = { -1.0e307, 0.0, 0.0 },
        .half_extents = { 1.0e300, 1.0e300, 1.0e300 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    if (!CM_OBB3_ContainsOBB_F64(outer3F64, inner3F64))
        return 8;

    /* 3D F64: Rotated inner box */
    outer3F64 = (CM_OBB3F64) {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 5.0, 5.0, 5.0 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    inner3F64 = (CM_OBB3F64) {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 2.0, 1.0, 1.0 },
        .orientation = {
            0.0, 0.0, 0.3826834323650898, 0.9238795325112867
        }
    };

    if (!CM_OBB3_ContainsOBB_F64(outer3F64, inner3F64))
        return 9;

    inner3F64.center.x = 4.0;

    if (CM_OBB3_ContainsOBB_F64(outer3F64, inner3F64))
        return 10;

    return 0;
}

static int CM_Test_OBB3_CrossAxisSeparation(void)
{
    /*
     * This configuration overlaps on all six face axes,
     * but separates on one edge-edge cross-product axis.
     */

    CM_OBB3F32 a32 = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = {
            0.24934788f, 1.5359669f, 0.25431014f
        },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    CM_OBB3F32 b32 = {
        .center = { 1.02456351f, 1.3941033f, -0.02755975f },
        .half_extents = {
            0.88226821f, 0.46071364f, 0.37944129f
        },
        .orientation = {
            0.44694572f, 0.06207623f,
            0.85797107f, 0.24550298f
        }
    };

    if (!CM_OBB3_IsValidF32(a32) ||
        !CM_OBB3_IsValidF32(b32))
        return 1;

    if (CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 1;

    CM_OBB3F64 a64 = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = {
            0.24934788, 1.5359669, 0.25431014
        },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    CM_OBB3F64 b64 = {
        .center = { 1.02456351, 1.3941033, -0.02755975 },
        .half_extents = {
            0.88226821, 0.46071364, 0.37944129
        },
        .orientation = {
            0.44694572, 0.06207623,
            0.85797107, 0.24550298
        }
    };

    if (!CM_OBB3_IsValidF64(a64) ||
        !CM_OBB3_IsValidF64(b64))
        return 1;

    if (CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 1;

    return 0;
}


static int CM_Test_OBB3_NearParallelCrossAxis(void)
{
    /* F32: nearly parallel long edges. */

    CM_OBB3F32 a32 = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 1000.0f, 0.1f, 0.1f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    CM_OBB3F32 b32 = {
        .center = { 0.0f, 0.0f, 0.15f },
        .half_extents = { 1000.0f, 0.1f, 0.1f },
        .orientation = { 0.0f, 0.0f, 0.0001f, 1.0f }
    };

    /* Overlapping configuration. */
    if (!CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 1;

    /* Face axes overlap, but the edge cross axis separates. */
    b32.center.z = 0.3f;

    if (CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 2;

    /* F64: much smaller angular difference. */

    CM_OBB3F64 a64 = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 1.0e13, 0.1, 0.1 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    CM_OBB3F64 b64 = {
        .center = { 0.0, 0.0, 0.15 },
        .half_extents = { 1.0e13, 0.1, 0.1 },
        .orientation = { 0.0, 0.0, 1.0e-14, 1.0 }
    };

    if (!CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 3;

    b64.center.z = 0.3;

    if (CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 4;

    return 0;
}

static int CM_Test_OBB3_DegenerateExtents(void)
{
    CM_OBB3F32 pointA = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 0.0f, 0.0f, 0.0f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    CM_OBB3F32 pointB = pointA;

    /* Two identical point boxes must intersect. */

    if (!CM_OBB3_IsValidF32(pointA))
        return 1;

    if (!CM_OBB3_IntersectsOBB_F32(pointA, pointB))
        return 2;

    /* A point box separated from the origin must not intersect. */

    pointB.center.x = 1.0f;

    if (CM_OBB3_IntersectsOBB_F32(pointA, pointB))
        return 3;

    /* A flat box must contain points on its surface. */

    CM_OBB3F32 flatBox = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 1.0f, 1.0f, 0.0f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    if (!CM_OBB3_IsValidF32(flatBox))
        return 4;

    if (!CM_OBB3_ContainsPointF32(
            flatBox, (CM_Point3F32){ 0.5f, 0.5f, 0.0f }))
        return 5;

    if (CM_OBB3_ContainsPointF32(
            flatBox, (CM_Point3F32){ 0.5f, 0.5f, 0.01f }))
        return 6;

    /* A line box must contain points along its length. */

    CM_OBB3F32 lineBox = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 2.0f, 0.0f, 0.0f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    if (!CM_OBB3_ContainsPointF32(
            lineBox, (CM_Point3F32){ 1.5f, 0.0f, 0.0f }))
        return 7;

    if (CM_OBB3_ContainsPointF32(
            lineBox, (CM_Point3F32){ 1.5f, 0.01f, 0.0f }))
        return 8;

    /* F64 degenerate cases */

    CM_OBB3F64 pointA64 = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 0.0, 0.0, 0.0 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    CM_OBB3F64 pointB64 = pointA64;

    if (!CM_OBB3_IsValidF64(pointA64))
        return 9;

    if (!CM_OBB3_IntersectsOBB_F64(pointA64, pointB64))
        return 10;

    pointB64.center.x = 1.0;

    if (CM_OBB3_IntersectsOBB_F64(pointA64, pointB64))
        return 11;

    CM_OBB3F64 flatBox64 = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 1.0, 1.0, 0.0 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    if (!CM_OBB3_ContainsPointF64(
            flatBox64, (CM_Point3F64){ 0.5, 0.5, 0.0 }))
        return 12;

    if (CM_OBB3_ContainsPointF64(
            flatBox64, (CM_Point3F64){ 0.5, 0.5, 0.01 }))
        return 13;

    CM_OBB3F64 lineBox64 = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 2.0, 0.0, 0.0 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    if (!CM_OBB3_ContainsPointF64(
            lineBox64, (CM_Point3F64){ 1.5, 0.0, 0.0 }))
        return 14;

    if (CM_OBB3_ContainsPointF64(
            lineBox64, (CM_Point3F64){ 1.5, 0.01, 0.0 }))
        return 15;

    return 0;
}

static int CM_Test_OBB3_SAT_BoundaryCases(void)
{
    CM_OBB3F32 a32 = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 1.0f, 1.0f, 1.0f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    CM_OBB3F32 b32 = a32;

    /* Face-to-face touching. */
    b32.center.x = 2.0f;

    if (!CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 1;

    /* Edge-to-edge touching. */
    b32.center = (CM_Point3F32){ 2.0f, 2.0f, 0.0f };

    if (!CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 2;

    /* Corner-to-corner touching. */
    b32.center = (CM_Point3F32){ 2.0f, 2.0f, 2.0f };

    if (!CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 3;

    /* A clearly separated box must not intersect. */
    b32.center = (CM_Point3F32){ 2.001f, 0.0f, 0.0f };

    if (CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 4;

    /* Nearly parallel orientation with a small rotation. */
    b32.center = (CM_Point3F32){ 1.9f, 0.0f, 0.0f };
    b32.orientation = (CM_QuaternionF32){0.0f, 0.0f, 0.0000005f, 1.0f};

    if (!CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 5;

    /* Repeat boundary checks using F64. */
    CM_OBB3F64 a64 = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 1.0, 1.0, 1.0 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    CM_OBB3F64 b64 = a64;

    b64.center.x = 2.0;

    if (!CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 6;

    b64.center = (CM_Point3F64){ 2.0, 2.0, 0.0 };

    if (!CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 7;

    b64.center = (CM_Point3F64){ 2.0, 2.0, 2.0 };

    if (!CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 8;

    b64.center = (CM_Point3F64){ 2.000000001, 0.0, 0.0 };

    if (CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 9;

    b64.center = (CM_Point3F64){ 1.9, 0.0, 0.0 };
    b64.orientation = (CM_QuaternionF64){0.0, 0.0, 0.0000000000005, 1.0};

    if (!CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 10;

    return 0;
}

static int CM_Test_OBB3_NearParallel(void)
{
    CM_OBB3F32 a32 = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 2.0f, 0.5f, 0.5f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    CM_OBB3F32 b32 = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 2.0f, 0.5f, 0.5f },
        .orientation = {
            0.0f, 0.0f, 0.00000005f, 1.0f
        }
    };

    /* Almost parallel boxes at the same center. */
    if (!CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 1;

    /* Small displacement: still overlapping. */
    b32.center = (CM_Point3F32){ 0.0f, 0.9f, 0.0f };

    if (!CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 2;

    /* Clearly separated along Y. */
    b32.center = (CM_Point3F32){ 0.0f, 1.1f, 0.0f };

    if (CM_OBB3_IntersectsOBB_F32(a32, b32))
        return 3;

    CM_OBB3F64 a64 = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 2.0, 0.5, 0.5 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    CM_OBB3F64 b64 = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 2.0, 0.5, 0.5 },
        .orientation = {
            0.0, 0.0, 0.000000000000005, 1.0
        }
    };

    if (!CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 4;

    b64.center = (CM_Point3F64){ 0.0, 0.9, 0.0 };

    if (!CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 5;

    b64.center = (CM_Point3F64){ 0.0, 1.1, 0.0 };

    if (CM_OBB3_IntersectsOBB_F64(a64, b64))
        return 6;

    return 0;
}

static int CM_Test_OBB2_SAT_EdgeCases(void)
{
    CM_OBB2F32 a32 = {
        .center = { 0.0f, 0.0f },
        .half_extents = { 1.0f, 1.0f },
        .rotation = 0.0f
    };

    CM_OBB2F32 b32 = {
        .center = { 2.0f, 0.0f },
        .half_extents = { 1.0f, 1.0f },
        .rotation = 0.0f
    };

    /* Boundary touching must count as intersection. */

    if (!CM_OBB2_IntersectsOBB_F32(a32, b32))
        return 1;

    /* A small separation must not count as intersection. */

    b32.center.x = 2.001f;

    if (CM_OBB2_IntersectsOBB_F32(a32, b32))
        return 2;

    /* Rotated boxes with overlapping projections. */

    b32.center = (CM_Point2F32){ 1.0f, 0.0f };
    b32.rotation = 0.785398163f;

    if (!CM_OBB2_IntersectsOBB_F32(a32, b32))
        return 3;

    /* Separated rotated boxes. */

    b32.center = (CM_Point2F32){ 4.0f, 4.0f };

    if (CM_OBB2_IntersectsOBB_F32(a32, b32))
        return 4;

    /* Repeat boundary and separation checks with F64. */

    CM_OBB2F64 a64 = {
        .center = { 0.0, 0.0 },
        .half_extents = { 1.0, 1.0 },
        .rotation = 0.0
    };

    CM_OBB2F64 b64 = {
        .center = { 2.0, 0.0 },
        .half_extents = { 1.0, 1.0 },
        .rotation = 0.0
    };

    if (!CM_OBB2_IntersectsOBB_F64(a64, b64))
        return 5;

    b64.center.x = 2.0000001;

    if (CM_OBB2_IntersectsOBB_F64(a64, b64))
        return 6;

    b64.center = (CM_Point2F64){ 1.0, 0.0 };
    b64.rotation = 0.7853981633974483;

    if (!CM_OBB2_IntersectsOBB_F64(a64, b64))
        return 7;

    b64.center = (CM_Point2F64){ 4.0, 4.0 };

    if (CM_OBB2_IntersectsOBB_F64(a64, b64))
        return 8;

    return 0;
}

static int CM_Test_OBB2_OutputSafety(void)
{
    CM_OBB2F32 box32 = {
        .center = { 0.0f, 0.0f },
        .half_extents = { 1.0f, 1.0f },
        .rotation = 0.0f
    };

    CM_Point2F32 point32 = { 2.0f, 0.0f };
    CM_Point2F32 output32 = { 123.0f, 456.0f };

    if (CM_OBB2_ClosestPointF32(box32, point32, NULL))
        return 1;

    CM_OBB2F32 invalid32 = box32;
    invalid32.half_extents.x = -1.0f;

    if (CM_OBB2_ClosestPointF32(invalid32, point32, &output32))
        return 2;

    if (output32.x != 123.0f || output32.y != 456.0f)
        return 3;

    CM_Float32 distance32 = 789.0f;

    if (CM_OBB2_DistanceToPointF32(box32, point32, NULL))
        return 4;

    if (CM_OBB2_DistanceToPointF32(invalid32, point32, &distance32))
        return 5;

    if (distance32 != 789.0f)
        return 6;

    CM_OBB2F64 box64 = {
        .center = { 0.0, 0.0 },
        .half_extents = { 1.0, 1.0 },
        .rotation = 0.0
    };

    CM_Point2F64 point64 = { 2.0, 0.0 };
    CM_Point2F64 output64 = { 123.0, 456.0 };

    if (CM_OBB2_ClosestPointF64(box64, point64, NULL))
        return 7;

    CM_OBB2F64 invalid64 = box64;
    invalid64.half_extents.x = -1.0;

    if (CM_OBB2_ClosestPointF64(invalid64, point64, &output64))
        return 8;

    if (output64.x != 123.0 || output64.y != 456.0)
        return 9;

    CM_Float64 distance64 = 789.0;

    if (CM_OBB2_DistanceToPointF64(box64, point64, NULL))
        return 10;

    if (CM_OBB2_DistanceToPointF64(invalid64, point64, &distance64))
        return 11;

    if (distance64 != 789.0)
        return 12;

    return 0;
}


static int CM_Test_OBB_NonFiniteInputs(void)
{
    CM_OBB2F32 box2 = {
        .center = { 0.0f, 0.0f },
        .half_extents = { 1.0f, 1.0f },
        .rotation = 0.0f
    };

    CM_OBB2F32 invalid2 = box2;
    invalid2.center.x = NAN;

    if (CM_OBB2_IsValidF32(invalid2))
        return 1;

    invalid2 = box2;
    invalid2.rotation = INFINITY;

    if (CM_OBB2_IsValidF32(invalid2))
        return 2;

    CM_OBB3F32 box3 = {
        .center = { 0.0f, 0.0f, 0.0f },
        .half_extents = { 1.0f, 1.0f, 1.0f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    CM_OBB3F32 invalid3 = box3;
    invalid3.center.z = NAN;

    if (CM_OBB3_IsValidF32(invalid3))
        return 3;

    invalid3 = box3;
    invalid3.orientation.w = INFINITY;

    if (CM_OBB3_IsValidF32(invalid3))
        return 4;

    CM_OBB2F64 box2d = {
        .center = { 0.0, 0.0 },
        .half_extents = { 1.0, 1.0 },
        .rotation = 0.0
    };

    CM_OBB2F64 invalid2d = box2d;
    invalid2d.half_extents.y = NAN;

    if (CM_OBB2_IsValidF64(invalid2d))
        return 5;

    invalid2d = box2d;
    invalid2d.rotation = -INFINITY;

    if (CM_OBB2_IsValidF64(invalid2d))
        return 6;

    CM_OBB3F64 box3d = {
        .center = { 0.0, 0.0, 0.0 },
        .half_extents = { 1.0, 1.0, 1.0 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    CM_OBB3F64 invalid3d = box3d;
    invalid3d.half_extents.z = INFINITY;

    if (CM_OBB3_IsValidF64(invalid3d))
        return 7;

    invalid3d = box3d;
    invalid3d.orientation.x = NAN;

    if (CM_OBB3_IsValidF64(invalid3d))
        return 8;

    return 0;
}

static int CM_Test_OBB2_NearParallel(void)
{
    CM_OBB2F32 a32 = {
        .center = { 0.0f, 0.0f },
        .half_extents = { 2.0f, 0.5f },
        .rotation = 0.0f
    };

    CM_OBB2F32 b32 = {
        .center = { 0.0f, 0.0f },
        .half_extents = { 2.0f, 0.5f },
        .rotation = 1.0e-7f
    };

    if (!CM_OBB2_IntersectsOBB_F32(a32, b32))
        return 1;

    b32.center = (CM_Point2F32){ 0.0f, 0.9f };

    if (!CM_OBB2_IntersectsOBB_F32(a32, b32))
        return 2;

    b32.center = (CM_Point2F32){ 0.0f, 1.1f };

    if (CM_OBB2_IntersectsOBB_F32(a32, b32))
        return 3;

    CM_OBB2F64 a64 = {
        .center = { 0.0, 0.0 },
        .half_extents = { 2.0, 0.5 },
        .rotation = 0.0
    };

    CM_OBB2F64 b64 = {
        .center = { 0.0, 0.0 },
        .half_extents = { 2.0, 0.5 },
        .rotation = 1.0e-14
    };

    if (!CM_OBB2_IntersectsOBB_F64(a64, b64))
        return 4;

    b64.center = (CM_Point2F64){ 0.0, 0.9 };

    if (!CM_OBB2_IntersectsOBB_F64(a64, b64))
        return 5;

    b64.center = (CM_Point2F64){ 0.0, 1.1 };

    if (CM_OBB2_IntersectsOBB_F64(a64, b64))
        return 6;

    return 0;
}

static int CM_Test_OBB2_LargeCoordinates(void)
{
    CM_OBB2F32 a32 = {
        .center = { 100000000.0f, 100000000.0f },
        .half_extents = { 16.0f, 16.0f },
        .rotation = 0.0f
    };

    CM_OBB2F32 b32 = {
        .center = { 100000000.0f, 100000000.0f },
        .half_extents = { 16.0f, 16.0f },
        .rotation = 0.5f
    };

    if (!CM_OBB2_IntersectsOBB_F32(a32, b32))
        return 1;

    b32.center.x = 100000128.0f;

    if (CM_OBB2_IntersectsOBB_F32(a32, b32))
        return 2;

    CM_OBB2F64 a64 = {
        .center = { 1.0e150, 1.0e150 },
        .half_extents = { 1.0e140, 1.0e140 },
        .rotation = 0.0
    };

    CM_OBB2F64 b64 = {
        .center = { 1.0e150, 1.0e150 },
        .half_extents = { 1.0e140, 1.0e140 },
        .rotation = 0.5
    };

    if (!CM_OBB2_IntersectsOBB_F64(a64, b64))
        return 3;

    b64.center.x = 1.0e150 + 1.0e141;

    if (CM_OBB2_IntersectsOBB_F64(a64, b64))
        return 4;

    CM_OBB2F64 extremeA = {
        .center = { 0.0, 0.0 },
        .half_extents = { 1.0e308, 1.0e308 },
        .rotation = 0.0
    };

    CM_OBB2F64 extremeB = {
        .center = { 1.0e308, 0.0 },
        .half_extents = { 1.0e308, 1.0e308 },
        .rotation = 0.0
    };

    if (!CM_OBB2_IntersectsOBB_F64(extremeA, extremeB))
        return 5;

    return 0;
}


static int CM_Test_OBB2_F64_ExtremeCoordinates(void)
{
    CM_OBB2F64 a = {
        .center = { -1.7e308, 0.0 },
        .half_extents = { 1.7e308, 1.7e308 },
        .rotation = 0.0
    };

    CM_OBB2F64 b = {
        .center = { 1.7e308, 0.0 },
        .half_extents = { 1.7e308, 1.7e308 },
        .rotation = 0.0
    };

    /* Extreme boxes should intersect at their boundary. */

    if (!CM_OBB2_IntersectsOBB_F64(a, b))
        return 1;

    /*
     * Smaller X extents should produce separation,
     * despite center subtraction overflow.
     */

    a.half_extents.x = 1.0e308;
    b.half_extents.x = 1.0e308;

    if (CM_OBB2_IntersectsOBB_F64(a, b))
        return 2;

    return 0;
}

static int CM_Test_OBB3_F64_ExtremeCoordinates(void)
{
    CM_OBB3F64 a = {
        .center = { -1.7e308, 0.0, 0.0 },
        .half_extents = { 1.7e308, 1.7e308, 1.7e308 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    CM_OBB3F64 b = {
        .center = { 1.7e308, 0.0, 0.0 },
        .half_extents = { 1.7e308, 1.7e308, 1.7e308 },
        .orientation = { 0.0, 0.0, 0.0, 1.0 }
    };

    /* Extreme boxes should intersect at their boundary. */

    if (!CM_OBB3_IntersectsOBB_F64(a, b))
        return 1;

    /*
     * Smaller extents should produce a separation,
     * even though center subtraction overflows.
     */

    a.half_extents.x = 1.0e308;
    b.half_extents.x = 1.0e308;

    if (CM_OBB3_IntersectsOBB_F64(a, b))
        return 2;

    return 0;
}


static int CM_Test_OBB3_F32_ExtremeCoordinates(void)
{
    CM_OBB3F32 a = {
        .center = { -3.0e38f, 0.0f, 0.0f },
        .half_extents = { 3.0e38f, 3.0e38f, 3.0e38f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    CM_OBB3F32 b = {
        .center = { 3.0e38f, 0.0f, 0.0f },
        .half_extents = { 3.0e38f, 3.0e38f, 3.0e38f },
        .orientation = { 0.0f, 0.0f, 0.0f, 1.0f }
    };

    /* Boundary contact. */

    if (!CM_OBB3_IntersectsOBB_F32(a, b))
        return 1;

    /* Separated boxes. */

    a.half_extents.x = 1.0e38f;
    b.half_extents.x = 1.0e38f;

    if (CM_OBB3_IntersectsOBB_F32(a, b))
        return 2;

    return 0;
}

int main(void)
{
    /* Point */
    CM_Point2F32 point2 = {1.0f, 2.0f};
    CM_Point3F32 point3 = {1.0f, 2.0f, 3.0f};

    assert(point2.x == 1.0f);
    assert(point3.z == 3.0f);

    /* Point Midpoint F32 */

    CM_Point2F32 midpoint2f32 = CM_Point2_MidpointF32(
        (CM_Point2F32){2.0f, 4.0f},
        (CM_Point2F32){6.0f, 8.0f}
    );

    assert(midpoint2f32.x == 4.0f);
    assert(midpoint2f32.y == 6.0f);

    CM_Point3F32 midpoint3f32 = CM_Point3_MidpointF32(
        (CM_Point3F32){2.0f, 4.0f, 6.0f},
        (CM_Point3F32){6.0f, 8.0f, 10.0f}
    );

    assert(midpoint3f32.x == 4.0f);
    assert(midpoint3f32.y == 6.0f);
    assert(midpoint3f32.z == 8.0f);

    /* Point Midpoint F64 */

    CM_Point2F64 midpoint2f64 = CM_Point2_MidpointF64(
        (CM_Point2F64){-2.0, -4.0},
        (CM_Point2F64){6.0, 8.0}
    );

    assert(midpoint2f64.x == 2.0);
    assert(midpoint2f64.y == 2.0);

    CM_Point3F64 midpoint3f64 = CM_Point3_MidpointF64(
        (CM_Point3F64){-2.0, 4.0, -6.0},
        (CM_Point3F64){6.0, 8.0, 10.0}
    );

    assert(midpoint3f64.x == 2.0);
    assert(midpoint3f64.y == 6.0);
    assert(midpoint3f64.z == 2.0);

    /* Point Midpoint Extreme F32 */

    CM_Point2F32 extreme2f32 = CM_Point2_MidpointF32(
        (CM_Point2F32){FLT_MAX, -FLT_MAX},
        (CM_Point2F32){FLT_MAX, FLT_MAX}
    );

    assert(extreme2f32.x == FLT_MAX);
    assert(extreme2f32.y == 0.0f);

    /* Point Midpoint Extreme F64 */

    CM_Point2F64 extreme2f64 = CM_Point2_MidpointF64(
        (CM_Point2F64){DBL_MAX, -DBL_MAX},
        (CM_Point2F64){DBL_MAX, DBL_MAX}
    );

    assert(extreme2f64.x == DBL_MAX);
    assert(extreme2f64.y == 0.0);

    /* Line */
    CM_Line2F32 line2 = {
        {0.0f, 0.0f},
        {1.0f, 0.0f}
    };

    assert(line2.direction.x == 1.0f);

    /* Ray */
    CM_Ray3F32 ray3 = {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(ray3.direction.z == 1.0f);

    /* Plane */
    CM_PlaneF32 plane = {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f}
    };

    assert(plane.normal.y == 1.0f);

    /* Triangle */
    CM_Triangle2F32 triangle = {
        {0.0f, 0.0f},
        {1.0f, 0.0f},
        {0.0f, 1.0f}
    };

    assert(triangle.c.y == 1.0f);

    /* Circle */
    CM_CircleF32 circle = {
        {0.0f, 0.0f},
        5.0f
    };

    assert(circle.radius == 5.0f);

    /* Sphere */
    CM_SphereF32 sphere = {
        {0.0f, 0.0f, 0.0f},
        3.0f
    };

    assert(sphere.radius == 3.0f);

    /* AABB */
    CM_AABB3F32 aabb = {
        {-1.0f, -1.0f, -1.0f},
        {1.0f, 1.0f, 1.0f}
    };

    assert(aabb.max.x == 1.0f);

    /* OBB */
    CM_OBB3F32 obb = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 1.0f, 1.0f},
        {0.0f, 0.0f, 0.0f, 1.0f}
    };

    assert(obb.orientation.w == 1.0f);

    assert(CM_Test_Line2_PointAtParameterF32() == 0);
    assert(CM_Test_Line2_PointAtParameterF64() == 0);
    assert(CM_Test_Line3_PointAtParameterF32() == 0);
    assert(CM_Test_Line3_PointAtParameterF64() == 0);

    assert(CM_Test_Line2_ClosestPointF32() == 0);
    assert(CM_Test_Line2_ClosestPointF64() == 0);
    assert(CM_Test_Line3_ClosestPointF32() == 0);
    assert(CM_Test_Line3_ClosestPointF64() == 0);

    assert(CM_Test_Line2_DistanceToPointF32() == 0);
    assert(CM_Test_Line2_DistanceToPointF64() == 0);
    assert(CM_Test_Line3_DistanceToPointF32() == 0);
    assert(CM_Test_Line3_DistanceToPointF64() == 0);

    assert(CM_Test_Ray2_PointAtParameterF32() == 0);
    assert(CM_Test_Ray2_PointAtParameterF64() == 0);
    assert(CM_Test_Ray3_PointAtParameterF32() == 0);
    assert(CM_Test_Ray3_PointAtParameterF64() == 0);

    assert(CM_Test_Ray2_ClosestPointF32() == 0);
    assert(CM_Test_Ray2_ClosestPointF64() == 0);
    assert(CM_Test_Ray3_ClosestPointF32() == 0);
    assert(CM_Test_Ray3_ClosestPointF64() == 0);

    assert(CM_Test_Ray2_DistanceToPointF32() == 0);
    assert(CM_Test_Ray2_DistanceToPointF64() == 0);
    assert(CM_Test_Ray3_DistanceToPointF32() == 0);
    assert(CM_Test_Ray3_DistanceToPointF64() == 0);

    assert(CM_Test_Sphere_VolumeF32() == 0);
    assert(CM_Test_Sphere_VolumeF64() == 0);

    assert(CM_Test_Sphere_SurfaceAreaF32() == 0);
    assert(CM_Test_Sphere_SurfaceAreaF64() == 0);

    assert(CM_Test_Sphere_ContainsPointF32() == 0);
    assert(CM_Test_Sphere_ContainsPointF64() == 0);

    assert(CM_Test_Sphere_ClosestPointF32() == 0);
    assert(CM_Test_Sphere_ClosestPointF64() == 0);

    assert(CM_Test_Sphere_DistanceToPointF32() == 0);
    assert(CM_Test_Sphere_DistanceToPointF64() == 0);

    assert(CM_Test_Sphere_ContainsSphereF32() == 0);
    assert(CM_Test_Sphere_ContainsSphereF64() == 0);

    assert(CM_Test_Sphere_IntersectsSphereF32() == 0);
    assert(CM_Test_Sphere_IntersectsSphereF64() == 0);

    /* Plane */

    assert(CM_Test_Plane_SignedDistanceToPointF32() == 0);
    assert(CM_Test_Plane_SignedDistanceToPointF64() == 0);

    assert(CM_Test_Plane_DistanceToPointF32() == 0);
    assert(CM_Test_Plane_DistanceToPointF64() == 0);

    assert(CM_Test_Plane_ClosestPointF32() == 0);
    assert(CM_Test_Plane_ClosestPointF64() == 0);

    assert(CM_Test_Plane_ContainsPointF32() == 0);
    assert(CM_Test_Plane_ContainsPointF64() == 0);

    assert(CM_Test_Plane_ProjectPointF32() == 0);
    assert(CM_Test_Plane_ProjectPointF64() == 0);

    assert(CM_Test_Circle_F32() == 0);
    assert(CM_Test_Circle_F64() == 0);

    /* AABB */

    assert(CM_Test_AABB2_F32() == 0);
    assert(CM_Test_AABB2_F64() == 0);

    assert(CM_Test_AABB3_F32() == 0);
    assert(CM_Test_AABB3_F64() == 0);

    /* OBB Tests */

    assert(CM_Test_OBB2_F32() == 0);
    assert(CM_Test_OBB2_F64() == 0);

    assert(CM_Test_OBB3_F32() == 0);
    assert(CM_Test_OBB3_F64() == 0);

    assert(CM_Test_OBB3_CrossAxisSeparation() == 0);

    assert(CM_Test_OBB3_DegenerateExtents() == 0);

    assert(CM_Test_OBB2_SAT_EdgeCases() == 0);

    assert(CM_Test_OBB2_OutputSafety() == 0);

    assert(CM_Test_OBB2_NearParallel() == 0);

    assert(CM_Test_OBB2_LargeCoordinates() == 0);

    assert(CM_Test_OBB3_F32_ExtremeCoordinates() == 0);

    assert(CM_Test_OBB3_F64_ExtremeCoordinates() == 0);

    assert(CM_Test_OBB2_F64_ExtremeCoordinates() == 0);

    int containmentResult = CM_Test_OBB_Containment_EdgeCases();

    if (containmentResult != 0)
    {
        fprintf(stderr, "OBB containment edge cases failed: %d\n",
                containmentResult);
        return 1;
    }

    assert(CM_Test_OBB3_SAT_BoundaryCases() == 0);

    assert(CM_Test_OBB3_NearParallel() == 0);
    assert(CM_Test_OBB3_NearParallelCrossAxis() == 0);

    assert(CM_Test_OBB_NonFiniteInputs() == 0);

    int triangle2_f32_result = CM_Test_Triangle2_F32();

    if (triangle2_f32_result != 0)
        fprintf(stderr, "Triangle2 F32 failed: %d\n", triangle2_f32_result);

    assert(triangle2_f32_result == 0);
    assert(CM_Test_Triangle2_F64() == 0);

    assert(CM_Test_Triangle3_F32() == 0);
    assert(CM_Test_Triangle3_F64() == 0);

    int triangle_invalid_result = CM_Test_Triangle_InvalidInputs();

    if (triangle_invalid_result != 0)
        fprintf(stderr, "Triangle InvalidInputs failed: %d\n",
                triangle_invalid_result);

    assert(triangle_invalid_result == 0);

    return 0;
}
