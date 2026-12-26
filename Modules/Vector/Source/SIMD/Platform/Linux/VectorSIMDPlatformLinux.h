#ifndef COSMOMATH_VECTOR_SIMD_PLATFORM_LINUX_H
#define COSMOMATH_VECTOR_SIMD_PLATFORM_LINUX_H

#include "VectorSIMD.h"

#ifdef __cplusplus
extern "C" {
#endif

bool CM_VectorSIMD_PlatformDetectCapabilities(
    CM_VectorSIMDCapabilities* capabilities
);

#ifdef __cplusplus
}
#endif

#endif /* COSMOMATH_VECTOR_SIMD_PLATFORM_LINUX_H */