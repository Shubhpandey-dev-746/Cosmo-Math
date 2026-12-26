#include <stdio.h>
#include <stdbool.h>

#include "VectorSIMD.h"

static int gTestsPassed = 0;
static int gTestsFailed = 0;

#define TEST_ASSERT(condition)                         \
    do                                                 \
    {                                                  \
        if (condition)                                 \
        {                                              \
            ++gTestsPassed;                            \
        }                                              \
        else                                           \
        {                                              \
            ++gTestsFailed;                            \
            printf("FAILED: %s:%d: %s\n",               \
                   __FILE__, __LINE__, #condition);     \
        }                                              \
    } while (0)

int main(void)
{
    printf("CosmoMath Vector SIMD Tests\n");

    /* Capability detection must reject NULL. */
    TEST_ASSERT(
        CM_VectorSIMD_DetectCapabilities(NULL) == false
    );

    /* Non-scalar backends require capability information. */
    TEST_ASSERT(
        CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_SSE2,
            NULL
        ) == false
    );

    TEST_ASSERT(
        CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_AVX2,
            NULL
        ) == false
    );

    /* Scalar backend must always be available. */
    TEST_ASSERT(
        CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_SCALAR,
            NULL
        ) == true
    );

    CM_VectorSIMDCapabilities capabilities = { 0 };

    /* SSE2 and SSE4.1 hardware support. */
    capabilities.sse2 = true;
    capabilities.sse41 = true;

    TEST_ASSERT(
        CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_SSE2,
            &capabilities
        ) == true
    );

    TEST_ASSERT(
        CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_SSE41,
            &capabilities
        ) == true
    );

    /* AVX2 hardware alone is not sufficient. */
    capabilities.avx2 = true;
    capabilities.avxOSState = false;

    TEST_ASSERT(
        CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_AVX2,
            &capabilities
        ) == false
    );

    /* AVX2 requires both CPU and OS support. */
    capabilities.avxOSState = true;

    TEST_ASSERT(
        CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_AVX2,
            &capabilities
        ) == true
    );

    CM_VectorSIMDCapabilities selection = { 0 };

    /* No SIMD support -> Scalar. */
    TEST_ASSERT(
        CM_VectorSIMD_SelectBackend(&selection) ==
        CM_VECTOR_SIMD_BACKEND_SCALAR
    );

    /* SSE2 available. */
    selection.sse2 = true;

    TEST_ASSERT(
        CM_VectorSIMD_SelectBackend(&selection) ==
        CM_VECTOR_SIMD_BACKEND_SSE2
    );

    /* SSE4.1 has higher priority than SSE2. */
    selection.sse41 = true;

    TEST_ASSERT(
        CM_VectorSIMD_SelectBackend(&selection) ==
        CM_VECTOR_SIMD_BACKEND_SSE41
    );

    /* AVX2 requires OS state too. */
    selection.avx2 = true;
    selection.avxOSState = false;

    TEST_ASSERT(
        CM_VectorSIMD_SelectBackend(&selection) ==
        CM_VECTOR_SIMD_BACKEND_SSE41
    );

    selection.avxOSState = true;

    TEST_ASSERT(
        CM_VectorSIMD_SelectBackend(&selection) ==
        CM_VECTOR_SIMD_BACKEND_AVX2
    );

    /* NULL capability information is invalid. */
    TEST_ASSERT(
        CM_VectorSIMD_SelectBackend(NULL) ==
        CM_VECTOR_SIMD_BACKEND_UNSUPPORTED
    );

    CM_VectorSIMDCapabilities detected = { 0 };

    /* Actual platform capability detection. */
    TEST_ASSERT(
        CM_VectorSIMD_DetectCapabilities(&detected) == true
    );

    /* AUTO mode must return a valid backend descriptor. */
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    TEST_ASSERT(operations != NULL);

    if (operations != NULL)
    {
        TEST_ASSERT(operations->backend == CM_VECTOR_SIMD_BACKEND_SCALAR);

        /* Vector2 F32 */
        TEST_ASSERT(operations->addVector2F32 != NULL);
        TEST_ASSERT(operations->subtractVector2F32 != NULL);
        TEST_ASSERT(operations->negateVector2F32 != NULL);

        /* Vector2 F64 */
        TEST_ASSERT(operations->addVector2F64 != NULL);
        TEST_ASSERT(operations->subtractVector2F64 != NULL);
        TEST_ASSERT(operations->negateVector2F64 != NULL);

        /* Vector3 F32 */
        TEST_ASSERT(operations->addVector3F32 != NULL);
        TEST_ASSERT(operations->subtractVector3F32 != NULL);
        TEST_ASSERT(operations->negateVector3F32 != NULL);

        /* Vector3 F64 */
        TEST_ASSERT(operations->addVector3F64 != NULL);
        TEST_ASSERT(operations->subtractVector3F64 != NULL);
        TEST_ASSERT(operations->negateVector3F64 != NULL);

        /* Vector4 F32 */
        TEST_ASSERT(operations->addVector4F32 != NULL);
        TEST_ASSERT(operations->subtractVector4F32 != NULL);
        TEST_ASSERT(operations->negateVector4F32 != NULL);

        /* Vector4 F64 */
        TEST_ASSERT(operations->addVector4F64 != NULL);
        TEST_ASSERT(operations->subtractVector4F64 != NULL);
        TEST_ASSERT(operations->negateVector4F64 != NULL);

        /* Vector2 F32 */
        CM_Vector2F32 v2f32a = { 1.0f, 2.0f };
        CM_Vector2F32 v2f32b = { 3.0f, 4.0f };

        CM_Vector2F32 v2f32 = operations->addVector2F32(v2f32a, v2f32b);
        TEST_ASSERT(v2f32.x == 4.0f && v2f32.y == 6.0f);

        v2f32 = operations->subtractVector2F32(v2f32b, v2f32a);
        TEST_ASSERT(v2f32.x == 2.0f && v2f32.y == 2.0f);

        v2f32 = operations->negateVector2F32(v2f32a);
        TEST_ASSERT(v2f32.x == -1.0f && v2f32.y == -2.0f);

        /* Vector2 F64 */
        CM_Vector2F64 v2f64a = { 1.0, 2.0 };
        CM_Vector2F64 v2f64b = { 3.0, 4.0 };

        CM_Vector2F64 v2f64 = operations->addVector2F64(v2f64a, v2f64b);
        TEST_ASSERT(v2f64.x == 4.0 && v2f64.y == 6.0);

        v2f64 = operations->subtractVector2F64(v2f64b, v2f64a);
        TEST_ASSERT(v2f64.x == 2.0 && v2f64.y == 2.0);

        v2f64 = operations->negateVector2F64(v2f64a);
        TEST_ASSERT(v2f64.x == -1.0 && v2f64.y == -2.0);

        /* Vector3 F32 */
        CM_Vector3F32 v3f32a = { 1.0f, 2.0f, 3.0f };
        CM_Vector3F32 v3f32b = { 4.0f, 5.0f, 6.0f };

        CM_Vector3F32 v3f32 = operations->addVector3F32(v3f32a, v3f32b);
        TEST_ASSERT(v3f32.x == 5.0f && v3f32.y == 7.0f && v3f32.z == 9.0f);

        v3f32 = operations->subtractVector3F32(v3f32b, v3f32a);
        TEST_ASSERT(v3f32.x == 3.0f && v3f32.y == 3.0f && v3f32.z == 3.0f);

        v3f32 = operations->negateVector3F32(v3f32a);
        TEST_ASSERT(v3f32.x == -1.0f && v3f32.y == -2.0f && v3f32.z == -3.0f);

        /* Vector3 F64 */
        CM_Vector3F64 v3f64a = { 1.0, 2.0, 3.0 };
        CM_Vector3F64 v3f64b = { 4.0, 5.0, 6.0 };

        CM_Vector3F64 v3f64 = operations->addVector3F64(v3f64a, v3f64b);
        TEST_ASSERT(v3f64.x == 5.0 && v3f64.y == 7.0 && v3f64.z == 9.0);

        v3f64 = operations->subtractVector3F64(v3f64b, v3f64a);
        TEST_ASSERT(v3f64.x == 3.0 && v3f64.y == 3.0 && v3f64.z == 3.0);

        v3f64 = operations->negateVector3F64(v3f64a);
        TEST_ASSERT(v3f64.x == -1.0 && v3f64.y == -2.0 && v3f64.z == -3.0);

        /* Vector4 F32 */
        CM_Vector4F32 v4f32a = { 1.0f, 2.0f, 3.0f, 4.0f };
        CM_Vector4F32 v4f32b = { 5.0f, 6.0f, 7.0f, 8.0f };

        CM_Vector4F32 v4f32 = operations->addVector4F32(v4f32a, v4f32b);
        TEST_ASSERT(v4f32.x == 6.0f && v4f32.y == 8.0f &&
                    v4f32.z == 10.0f && v4f32.w == 12.0f);

        v4f32 = operations->subtractVector4F32(v4f32b, v4f32a);
        TEST_ASSERT(v4f32.x == 4.0f && v4f32.y == 4.0f &&
                    v4f32.z == 4.0f && v4f32.w == 4.0f);

        v4f32 = operations->negateVector4F32(v4f32a);
        TEST_ASSERT(v4f32.x == -1.0f && v4f32.y == -2.0f &&
                    v4f32.z == -3.0f && v4f32.w == -4.0f);

        /* Vector4 F64 */
        CM_Vector4F64 v4f64a = { 1.0, 2.0, 3.0, 4.0 };
        CM_Vector4F64 v4f64b = { 5.0, 6.0, 7.0, 8.0 };

        CM_Vector4F64 v4f64 = operations->addVector4F64(v4f64a, v4f64b);
        TEST_ASSERT(v4f64.x == 6.0 && v4f64.y == 8.0 &&
                    v4f64.z == 10.0 && v4f64.w == 12.0);

        v4f64 = operations->subtractVector4F64(v4f64b, v4f64a);
        TEST_ASSERT(v4f64.x == 4.0 && v4f64.y == 4.0 &&
                    v4f64.z == 4.0 && v4f64.w == 4.0);

        v4f64 = operations->negateVector4F64(v4f64a);
        TEST_ASSERT(v4f64.x == -1.0 && v4f64.y == -2.0 &&
                    v4f64.z == -3.0 && v4f64.w == -4.0);
}

    printf("\nPassed: %d\n", gTestsPassed);
    printf("Failed: %d\n", gTestsFailed);

    return gTestsFailed == 0 ? 0 : 1;
}