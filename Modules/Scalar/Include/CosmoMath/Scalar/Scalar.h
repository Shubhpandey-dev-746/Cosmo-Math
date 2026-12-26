/**
 * @file Scalar.h
 * @brief Public API for scalar mathematical operations.
 *
 * @details
 * Provides Float32 and Float64 functions for:
 * - Minimum and maximum
 * - Clamping values
 * - Absolute value
 * - Linear interpolation
 * - Floating-point classification
 *
 * @author Shubh Pandey
 * @date 2026-12-06
 */

#ifndef COSMOMATH_SCALAR_SCALAR_H
#define COSMOMATH_SCALAR_SCALAR_H

#include <stdbool.h>

#include "CosmoMath/Core/Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Minimum */

/**
 * @brief Returns the smaller of two Float32 values.
 *
 * @param a First floating-point value.
 * @param b Second floating-point value.
 *
 * @return The smaller value.
 *         Returns NaN if either input is NaN.
 *
 * @note If both values compare equal and are signed zeros,
 *       negative zero is preferred.
 */

CM_Float32 CM_Scalar_MinF32(CM_Float32 a, CM_Float32 b);

/**
 * @brief Returns the smaller of two Float64 values.
 *
 * @param a First floating-point value.
 * @param b Second floating-point value.
 *
 * @return The smaller value.
 *         Returns NaN if either input is NaN.
 *
 * @note If both values compare equal and are signed zeros,
 *       negative zero is preferred.
 */

CM_Float64 CM_Scalar_MinF64(CM_Float64 a, CM_Float64 b);

/* Maximum */

/**
 * @brief Returns the larger of two Float32 values.
 *
 * @param a First floating-point value.
 * @param b Second floating-point value.
 *
 * @return The larger value.
 *         Returns NaN if either input is NaN.
 *
 * @note If both values compare equal and are signed zeros,
 *       positive zero is preferred.
 */

CM_Float32 CM_Scalar_MaxF32(CM_Float32 a, CM_Float32 b);

/**
 * @brief Returns the larger of two Float64 values.
 *
 * @param a First floating-point value.
 * @param b Second floating-point value.
 *
 * @return The larger value.
 *         Returns NaN if either input is NaN.
 *
 * @note If both values compare equal and are signed zeros,
 *       positive zero is preferred.
 */

CM_Float64 CM_Scalar_MaxF64(CM_Float64 a, CM_Float64 b);

/* Clamp */

/**
 * @brief Clamps a Float32 value within the specified range.
 *
 * @param value The value to clamp.
 * @param min The minimum allowed value.
 * @param max The maximum allowed value.
 *
 * @return The clamped value.
 *         Returns NaN if any input is NaN or min > max.
 */

CM_Float32 CM_Scalar_ClampF32(
    CM_Float32 value, CM_Float32 min, CM_Float32 max);

/**
 * @brief Clamps a Float64 value within the specified range.
 *
 * @param value The value to clamp.
 * @param min The minimum allowed value.
 * @param max The maximum allowed value.
 *
 * @return The clamped value.
 *         Returns NaN if any input is NaN or min > max.
 */

CM_Float64 CM_Scalar_ClampF64(
    CM_Float64 value, CM_Float64 min, CM_Float64 max);

/* Absolute value */

/**
 * @brief Returns the absolute value of a Float32 value.
 *
 * @param value The value to evaluate.
 *
 * @return The absolute value of the input.
 */

CM_Float32 CM_Scalar_AbsF32(CM_Float32 value);

/**
 * @brief Returns the absolute value of a Float64 value.
 *
 * @param value The value to evaluate.
 *
 * @return The absolute value of the input.
 */

CM_Float64 CM_Scalar_AbsF64(CM_Float64 value);

/* Linear interpolation */

/**
 * @brief Performs linear interpolation between two Float32 values.
 *
 * @param a The starting value.
 * @param b The ending value.
 * @param t The interpolation factor.
 *
 * @return The interpolated value.
 *
 * @note The interpolation factor is not clamped and may extrapolate
 *       beyond the range between a and b.
 */

CM_Float32 CM_Scalar_LerpF32(
    CM_Float32 a, CM_Float32 b, CM_Float32 t);

/**
 * @brief Performs linear interpolation between two Float64 values.
 *
 * @param a The starting value.
 * @param b The ending value.
 * @param t The interpolation factor.
 *
 * @return The interpolated value.
 *
 * @note The interpolation factor is not clamped and may extrapolate
 *       beyond the range between a and b.
 */

CM_Float64 CM_Scalar_LerpF64(
    CM_Float64 a, CM_Float64 b, CM_Float64 t);

/* Floating-point classification */

/**
 * @brief Checks whether a Float32 value is finite.
 *
 * @param value The value to check.
 *
 * @return true if the value is finite; otherwise, false.
 *
 * @note NaN and positive or negative infinity are not finite.
 */

bool CM_Scalar_IsFiniteF32(CM_Float32 value);

/**
 * @brief Checks whether a Float64 value is finite.
 *
 * @param value The value to check.
 *
 * @return true if the value is finite; otherwise, false.
 *
 * @note NaN and positive or negative infinity are not finite.
 */

bool CM_Scalar_IsFiniteF64(CM_Float64 value);

/**
 * @brief Checks whether a Float32 value is NaN.
 *
 * @param value The value to check.
 *
 * @return true if the value is NaN; otherwise, false.
 */

bool CM_Scalar_IsNaNF32(CM_Float32 value);

/**
 * @brief Checks whether a Float64 value is NaN.
 *
 * @param value The value to check.
 *
 * @return true if the value is NaN; otherwise, false.
 */

bool CM_Scalar_IsNaNF64(CM_Float64 value);

#ifdef __cplusplus
}
#endif

#endif
