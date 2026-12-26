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

    printf("Passed: %d\n", gTestsPassed);
    printf("Failed: %d\n", gTestsFailed);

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
        TEST_ASSERT(
            operations->backend ==
            CM_VectorSIMD_SelectBackend(&detected)
        );
    }

    return gTestsFailed == 0 ? 0 : 1;
}