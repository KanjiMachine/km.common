//!
//! @file   KM/MathUtils.h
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
//! @param t_a The first number.
//! @param t_b The second number.
//! @return The sum of the two numbers, clamped to prevent overflow/underflow.
template<typename T, typename = std::enable_if_t<std::conjunction_v<std::is_integral<T>, std::negation<std::is_same<T, bool>>>>>
constexpr T sumNoOverflow(T t_a, T t_b);

//! @brief Compute the difference between two integral numbers, clamping the result in case of overflow/underflow.
//! If the result overflows, then it becomes std::numeric_limits<T>::max().
//! If the result underflows, then it becomes std::numeric_limits<T>::min().
//! @param t_a The first number.
//! @param t_b The second number.
//! @return The difference between the two numbers, clamped to prevent overflow/underflow.
template<typename T, typename = std::enable_if_t<std::conjunction_v<std::is_integral<T>, std::negation<std::is_same<T, bool>>>>>
constexpr T diffNoOverflow(T t_a, T t_b);
}

#include "MathUtils.inl"
