
#include <assert.h>
#include <float.h>
#include <math.h>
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

    return 0;
}
