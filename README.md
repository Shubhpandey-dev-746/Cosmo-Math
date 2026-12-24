# Cosmo-Math

**Ultra-fast, IEEE-754 compliant C/SIMD mathematics library (~2ns latency) built for Game Engines, Space Simulations, and NPC AI systems.**

> **Status:** Active Development (`v0.1.0-alpha`) — `Core`, `Scalar`, `Vector`, `Matrix`, `Quaternion`, and `Geometry` are live; **Transform** module is up next.

---

## Key Highlights

- **Sub-2ns Performance:** Hardware-accelerated SIMD operations built in C with zero external bloat and C++ compatibility.
- **Strict IEEE-754 Edge-Case Safety:** Deterministic handling of `NaN`, `Infinity`, signed zero (`-0.0`), subnormals, and extreme `FLT_MAX`/`DBL_MAX` values without silent overflows.
- **Dual Precision:** First-class `CM_Float32` (`F32`) and `CM_Float64` (`F64`) support across every module (essential for large-scale space coordinates).
- **Modular CMake Architecture:** Clean separation of modules so game engines and simulations only link what they need.

---

## Modules & Roadmap

| Module | Status | Documentation | Description |
| :--- | :--- | :--- | :--- |
| **Core** | ✅ Ready | [Core Docs](Modules/Core/README.md) | Fundamental types (`CM_Float32`, `CM_Float64`), alignment, and platform macros |
| **Scalar** | ✅ Ready | [Scalar Docs](Modules/Scalar/README.md) | `Min`, `Max`, `Clamp`, `Abs`, `Lerp`, and IEEE-754 float classification |
| **Vector** | ✅ Ready | [Vector Docs](Modules/Vector/README.md) | `Vector2`, `Vector3`, `Vector4` arithmetic, dot/cross, length, distance, `Lerp`/`Nlerp`/`Slerp` |
| **Matrix** | ✅ Ready | [Matrix Docs](Modules/Matrix/README.md) | Matrix operations, determinants, inverses, and linear transformations |
| **Quaternion** | ✅ Ready | [Quaternion Docs](Modules/Quaternion/README.md) | 3D rotations, spherical interpolation (`Slerp`), and Euler/Matrix conversions |
| **Geometry** | ✅ Ready | [Geometry Docs](Modules/Geometry/README.md) | Rays, planes, AABBs, bounding spheres, and spatial intersection tests |
| **Transform** | ✅ Ready | [Transform Docs](modules/Transform/README.md) | Unified 3D spatial transforms, parent-child hierarchies, and camera projections |

---

## Quick Example

```c
#include "CosmoMath/Scalar/Scalar.h"
#include "CosmoMath/Vector/Vector.h"

int main(void) {
    CM_Vector3F32 posA = { 10.0f, 20.0f, 30.0f };
    CM_Vector3F32 posB = { 40.0f, 60.0f, 90.0f };

    CM_Float32 dist = CM_Vector3_DistanceF32(posA, posB);
    CM_Vector3F32 mid = CM_Vector3_LerpF32(posA, posB, 0.5f);
    CM_Vector3F32 dir = CM_Vector3_NormalizeF32(mid);

    return 0;
}
