# Scalar Module

## Overview

The Scalar module provides fundamental scalar mathematical operations for single floating-point values.

It supports both `CM_Float32` and `CM_Float64` data types and provides a consistent API for common mathematical operations.

The module is designed to be reusable across different applications, including game engines, simulations, graphics systems, and other mathematical software.

All public functions are declared in:

`Include/CosmoMath/Scalar/Scalar.h`

Their implementations are located in:

`Source/Scalar.c`

## Features

The Scalar module provides the following capabilities:

- **Minimum and Maximum:** Find the smaller or larger of two floating-point values.
- **Clamping:** Restrict a value within a specified minimum and maximum range.
- **Absolute Value:** Calculate the non-negative magnitude of a floating-point value.
- **Linear Interpolation:** Interpolate between two values using a specified interpolation factor.
- **Floating-Point Classification:** Check whether a value is finite or NaN.

### Key Characteristics

- Supports both 32-bit and 64-bit floating-point operations.
- Provides a consistent naming convention across its public APIs.
- Handles NaN values explicitly in operations where applicable.
- Defines deterministic signed-zero behavior for minimum and maximum operations.
- Supports interpolation and extrapolation without automatically clamping the interpolation factor.

## Supported Data Types

The Scalar module supports two floating-point data types provided by the Core module.

| Data Type | Description |
|---|---|
| `CM_Float32` | 32-bit floating-point type |
| `CM_Float64` | 64-bit floating-point type |

Each scalar operation is available in both Float32 and Float64 variants, providing consistent functionality across different precision requirements.

The type definitions are provided by:

`CosmoMath/Core/Types.h`

## Function Groups

The Scalar module organizes its public functions into the following groups.

### 1. Minimum

Returns the smaller of two floating-point values.

**Available Functions:**
- `CM_Scalar_MinF32`
- `CM_Scalar_MinF64`

### 2. Maximum

Returns the larger of two floating-point values.

**Available Functions:**
- `CM_Scalar_MaxF32`
- `CM_Scalar_MaxF64`

### 3. Clamp

Restricts a floating-point value within a specified minimum and maximum range.

**Available Functions:**
- `CM_Scalar_ClampF32`
- `CM_Scalar_ClampF64`

### 4. Absolute Value

Returns the absolute value of a floating-point number.

**Available Functions:**
- `CM_Scalar_AbsF32`
- `CM_Scalar_AbsF64`

### 5. Linear Interpolation

Calculates an interpolated value between two floating-point values using an interpolation factor.

**Available Functions:**
- `CM_Scalar_LerpF32`
- `CM_Scalar_LerpF64`

### 6. Floating-Point Classification

Provides functions to check whether a floating-point value is finite or NaN.

**Available Functions:**
- `CM_Scalar_IsFiniteF32`
- `CM_Scalar_IsFiniteF64`
- `CM_Scalar_IsNaNF32`
- `CM_Scalar_IsNaNF64`

## Function Behaviour and Special Cases

### NaN Handling

- `Min` and `Max` return NaN if either input is NaN.
- `Clamp` returns NaN if the value or either boundary is NaN.
- `Clamp` also returns NaN when the minimum boundary is greater than the maximum boundary.
- `IsNaN` returns `true` only when the input is NaN.

### Signed Zero Handling

The `Min` and `Max` functions define consistent behaviour when comparing positive and negative zero.

- `Min` prefers negative zero (`-0.0`).
- `Max` prefers positive zero (`+0.0`).

The `Abs` functions return a non-negative result, including positive zero for negative-zero input.

### Clamping Behaviour

- Values below the minimum boundary are clamped to the minimum.
- Values above the maximum boundary are clamped to the maximum.
- Values already within the range remain unchanged.
- Infinite boundaries are supported.

### Linear Interpolation Behaviour

- A factor of `0` returns the first endpoint exactly.
- A factor of `1` returns the second endpoint exactly.
- Factors outside the `[0, 1]` range are supported.
- The interpolation factor is not automatically clamped.

### Floating-Point Classification

- `IsFinite` returns `true` for finite values.
- It returns `false` for NaN and positive or negative infinity.
- `IsNaN` checks specifically for NaN values.

## Usage Examples

### Including the Scalar Header

To use the Scalar module, include its public header:

```c
#include "CosmoMath/Scalar/Scalar.h"
```

### Basic Scalar Operations

```c
#include "CosmoMath/Scalar/Scalar.h"

void ScalarExample(void)
{
    /* Minimum and Maximum */
    CM_Float32 minValue = CM_Scalar_MinF32(5.0f, 3.0f);
    CM_Float32 maxValue = CM_Scalar_MaxF32(5.0f, 3.0f);

    /* Clamp */
    CM_Float32 clamped = CM_Scalar_ClampF32(15.0f, 0.0f, 10.0f);

    /* Absolute Value */
    CM_Float32 absolute = CM_Scalar_AbsF32(-8.0f);

    /* Linear Interpolation */
    CM_Float32 interpolated = CM_Scalar_LerpF32(0.0f, 100.0f, 0.5f);

    /* Floating-Point Classification */
    bool finite = CM_Scalar_IsFiniteF32(25.0f);
    bool nan = CM_Scalar_IsNaNF32(25.0f);
}
```

### Float64 Operations

The same operations are available for 64-bit floating-point values using the corresponding `F64` functions.

For example:

```c
CM_Float64 result = CM_Scalar_LerpF64(0.0, 100.0, 0.5);
```

### Example Results

| Operation | Result |
|---|---:|
| `MinF32(5.0f, 3.0f)` | `3.0f` |
| `MaxF32(5.0f, 3.0f)` | `5.0f` |
| `ClampF32(15.0f, 0.0f, 10.0f)` | `10.0f` |
| `AbsF32(-8.0f)` | `8.0f` |
| `LerpF32(0.0f, 100.0f, 0.5f)` | `50.0f` |

These examples demonstrate the basic usage of the Scalar module. All operations are available in both Float32 and Float64 variants.

## Module File Structure

The Scalar module follows a simple separation between public declarations and implementation.

```text
Scalar/
├── CMakeLists.txt
├── Include/
│   └── CosmoMath/
│       └── Scalar/
│           └── Scalar.h
└── Source/
    └── Scalar.c
```

### Header File

**`Include/CosmoMath/Scalar/Scalar.h`**

- Contains public function declarations.
- Defines the API available to applications using the module.
- Includes Doxygen documentation for public functions.
- Includes the required Core type definitions.

### Source File

**`Source/Scalar.c`**

- Contains the implementation of the Scalar functions.
- Uses standard C math functionality where required.
- Implements the Float32 and Float64 variants.

### Build Configuration

**`CMakeLists.txt`**

- Defines the Scalar module's build configuration.
- Integrates the module into the CosmoMath build system.

## Dependencies

The Scalar module depends on the Core module for its fundamental floating-point type definitions.

### Internal Dependencies

- **Core Module:** Provides `CM_Float32` and `CM_Float64` through `CosmoMath/Core/Types.h`.

### Standard Library Dependencies

- **`math.h`:** Provides standard mathematical and floating-point classification functions used by the implementation.
- **`stdbool.h`:** Provides the C Boolean type used by the public API.

The Scalar module does not depend on the Vector module or any external third-party mathematics library.

### Dependency Relationship

```text
Scalar Module
     |
     v
  Core Module
```

The Core module provides the foundational types required by Scalar, keeping the module independent of higher-level mathematical modules.
