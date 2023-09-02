//!
//! @file   km/math_utils.h
//! @author KanjiMachine
//! @brief  Generic math-related utility functions.
//!

#pragma once

// C++
#include <type_traits>

namespace km
{

//! @brief Compute the sum of two integral numbers, clamping the result in case of overflow/underflow.
//! If the result overflows, then it becomes std::numeric_limits<T>::max().
//! If the result underflows, then it becomes std::numeric_limits<T>::min().
//! @param t_a The first operand.
//! @param t_b The second operand.
//! @return The sum of the two numbers, clamped to prevent overflow/underflow.
template<typename T, typename = std::enable_if_t<std::conjunction_v<std::is_integral<T>, std::negation<std::is_same<T, bool>>>>>
constexpr T sum_no_overflow(T t_a, T t_b);

//! @brief Compute the difference between two integral numbers, clamping the result in case of overflow/underflow.
//! If the result overflows, then it becomes std::numeric_limits<T>::max().
//! If the result underflows, then it becomes std::numeric_limits<T>::min().
//! @param t_a The first operand.
//! @param t_b The second operand.
//! @return The difference between the two numbers, clamped to prevent overflow/underflow.
template<typename T, typename = std::enable_if_t<std::conjunction_v<std::is_integral<T>, std::negation<std::is_same<T, bool>>>>>
constexpr T diff_no_overflow(T t_a, T t_b);

//! @brief Compute the division between two integral numbers, rounding the result down.
//! @param t_a The first operand.
//! @param t_b The second operand; it must be > 0.
//! @return t_a / t_b, rounded down.
template<typename T, typename = std::enable_if_t<std::conjunction_v<std::is_integral<T>, std::negation<std::is_same<T, bool>>>>>
constexpr T div_floor(T t_a, T t_b);

//! @brief Compute the division between two integral numbers, rounding the result up.
//! @param t_a The first operand.
//! @param t_b The second operand; it must be > 0.
//! @return t_a / t_b, rounded up.
template<typename T, typename = std::enable_if_t<std::conjunction_v<std::is_integral<T>, std::negation<std::is_same<T, bool>>>>>
constexpr T div_ceil(T t_a, T t_b);

//! @brief Perform a bitwise left rotation of an unsigned integer value.
//! @param t_value The value whose bits will be rotated.
//! @param t_count The rotation length.
//! @return t_value with its bits rotated to the left by t_count positions.
template<typename T, typename = std::enable_if_t<std::conjunction_v<std::is_unsigned<T>, std::negation<std::is_same<T, bool>>>>>
constexpr T rotl(T t_value, unsigned int t_count) noexcept;

}

#include "math_utils.inl"
