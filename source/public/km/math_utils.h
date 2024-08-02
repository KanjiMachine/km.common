//!
//! \file   km/math_utils.h
//! \author KanjiMachine
//! \brief  Generic math-related utility functions.
//!

#pragma once

// C++
#include <type_traits>

namespace km
{

namespace traits
{

//! \brief Trait class that determines if a type is an integral type that is not bool.
//! \tparam T The type to check.
template<typename T>
struct is_non_bool_integral : std::conjunction<
	std::is_integral<T>,
	std::negation<
		std::is_same<T, bool>
	>
> {};

//! \brief Compile-time constant equal to true iff the type is an integral type that is not bool.
//! \tparam T The type to check.
template<typename T>
constexpr bool is_non_bool_integral_v = is_non_bool_integral<T>::value;

//! \brief Trait class that determines if a type is an integral unsigned type that is not bool.
//! \tparam T The type to check.
template<typename T>
struct is_non_bool_unsigned : std::conjunction<
	std::is_unsigned<T>,
	std::negation<
		std::is_same<T, bool>
	>
> {};

//! \brief Compile-time constant equal to true iff the type is an integral unsigned type that is not bool.
//! \tparam T The type to check.
template<typename T>
constexpr bool is_non_bool_unsigned_v = is_non_bool_unsigned<T>::value;

}

//! \brief Compute the sum of two integral numbers, clamping the result in case of overflow/underflow.
//! \details If the result overflows, then it becomes std::numeric_limits<T>::max().
//! If the result underflows, then it becomes std::numeric_limits<T>::min().
//! \param t_a The first operand.
//! \param t_b The second operand.
//! \return The sum of the two numbers, clamped to prevent overflow/underflow.
template<typename T, std::enable_if_t<traits::is_non_bool_integral_v<T>>* = nullptr>
constexpr T sum_no_overflow(T t_a, T t_b);

//! \brief Compute the difference between two integral numbers, clamping the result in case of overflow/underflow.
//! \details If the result overflows, then it becomes std::numeric_limits<T>::max().
//! If the result underflows, then it becomes std::numeric_limits<T>::min().
//! \param t_a The first operand.
//! \param t_b The second operand.
//! \return The difference between the two numbers, clamped to prevent overflow/underflow.
template<typename T, std::enable_if_t<traits::is_non_bool_integral_v<T>>* = nullptr>
constexpr T diff_no_overflow(T t_a, T t_b);

//! \brief Compute the division between two integral numbers, rounding the result down.
//! \param t_a The first operand.
//! \param t_b The second operand; it must be > 0.
//! \return t_a / t_b, rounded down.
template<typename T, std::enable_if_t<traits::is_non_bool_integral_v<T>>* = nullptr>
constexpr T div_floor(T t_a, T t_b);

//! \brief Compute the division between two integral numbers, rounding the result up.
//! \param t_a The first operand.
//! \param t_b The second operand; it must be > 0.
//! \return t_a / t_b, rounded up.
template<typename T, std::enable_if_t<traits::is_non_bool_integral_v<T>>* = nullptr>
constexpr T div_ceil(T t_a, T t_b);

//! \brief Performs an euclidean division. It behaves differently than the builtin operator / with a negative dividend.
//! \note It's the same as div_floor().
//! \param t_a The dividend.
//! \param t_b The divisor.
//! \return The result of the euclidean division between t_a and t_b.
template<typename T, std::enable_if_t<std::is_integral_v<T>>* = nullptr>
constexpr T euclidean_div(T t_a, T t_b) noexcept;

//! \brief Computes the rest of an euclidean division. It behaves differently than the builtin operator % with a negative dividend, as the result is always positive.
//! \param t_a The dividend.
//! \param t_b The divisor.
//! \return The rest of the euclidean division between t_a and t_b.
template<typename T, std::enable_if_t<std::is_integral_v<T>>* = nullptr>
constexpr T euclidean_mod(T t_a, T t_b) noexcept;

//! \brief Perform a bitwise left rotation of an unsigned integer value.
//! \param t_value The value whose bits will be rotated.
//! \param t_count The rotation length.
//! \return t_value with its bits rotated to the left by t_count positions.
template<typename T, std::enable_if_t<traits::is_non_bool_unsigned_v<T>>* = nullptr>
constexpr T rotl(T t_value, unsigned int t_count) noexcept;

//! \brief Compute the sum of all the elements in a C-style array.
//! \note The element type must have a well-defined constexpr sum operator.
//! \param t_array The array.
//! \return The sum of the array's elements.
template<typename T, std::size_t Size>
constexpr std::remove_cv_t<T> array_sum(T (&t_array)[Size]) noexcept;

//! \brief Compute the minimum of all the elements in a C-style array.
//! \note The element type must have well-defined constexpr comparison operators.
//! \param t_array The array.
//! \return The minimum element in the array.
template<typename T, std::size_t Size>
constexpr std::remove_cv_t<T> array_min(T (&t_array)[Size]) noexcept;

//! \brief Compute the maximum of all the elements in a C-style array.
//! \note The element type must have well-defined constexpr comparison operators.
//! \param t_array The array.
//! \return The maximum element in the array.
template<typename T, std::size_t Size>
constexpr std::remove_cv_t<T> array_max(T(&t_array)[Size]) noexcept;

//! \brief Check if a number is a power of 2 or not.
//! \param t_value The numeric value to check.
//! \return true if it's a power of 2; false otherwise.
template<typename T, std::enable_if_t<std::is_unsigned_v<T>>* = nullptr>
constexpr bool is_power_of_2(T t_value) noexcept;

//! \brief Compute the logarithm of an unsigned integer number, rounding down.
//! \param t_base The logarithm's base.
//! \param t_value The value; it must be > 0.
//! \return floor(log10(t_value)) if t_value > 0; undefined otherwise.
template<typename T, std::enable_if_t<std::is_unsigned_v<T>>* = nullptr>
constexpr T log_floor(T t_base, T t_value);

//! \brief Compute the logarithm of an unsigned integer number, rounding up.
//! \param t_base The logarithm's base.
//! \param t_value The value; it must be > 0.
//! \return ceil(log10(t_value)) if t_value > 0; undefined otherwise.
template<typename T, std::enable_if_t<std::is_unsigned_v<T>>* = nullptr>
constexpr T log_ceil(T t_base, T t_value);

}

#include "math_utils.inl"
