//!
//! @file   km/number_utils.h
//! @author KanjiMachine
//! @brief  Utilities for converting numbers to strings or bytes and viceversa.
//!

#pragma once

// C++
#include <cstddef>
#include <limits>
#include <type_traits>

#include "endian.h"
#include "traits.h"

namespace km
{

namespace traits
{

//! @brief Trait class that determines if the type is convertible with the number <-> string functions.
//! Arithmetic types except bool and char types are supported.
//! @tparam T The type to check.
template<typename T>
struct is_number_type_convertible_to_string : std::conjunction<
	std::is_arithmetic<T>,
	std::negation<std::is_same<T, bool>>,
	std::negation<is_char_type<T>>
> {};

//! @brief Compile-time constant equal to true iff the type is convertible with the number <-> string functions.
//! Arithmetic types except bool and char types are supported.
//! @tparam T The type to check.
template<typename T>
constexpr bool is_number_type_convertible_to_string_v = is_number_type_convertible_to_string<T>::value;

//! @brief Trait class that determines if the type is convertible with the number <-> bytes functions.
//! Arithmetic types except bool and char types are supported; some other types might be conditionally supported.
//! @tparam T The type to check.
template<typename T>
struct is_number_type_convertible_to_bytes : std::conjunction<
	std::is_arithmetic<T>,
	std::negation<std::is_same<T, bool>>,
	std::negation<is_char_type<T>>,
	// 'float' is supported only if the machine format is IEEE 754 binary32.
	std::disjunction<
		std::negation<std::is_same<T, float>>,
		std::bool_constant<(std::numeric_limits<float>::is_iec559 && ((sizeof(float) * CHAR_BIT) == 32))>
	>,
	// 'double' is supported only if the machine format is IEEE 754 binary64.
	std::disjunction<
		std::negation<std::is_same<T, double>>,
		std::bool_constant<(std::numeric_limits<double>::is_iec559 && ((sizeof(double) * CHAR_BIT) == 64))>
	>,
	// 'long double' is supported only if the machine format is IEEE 754 binary128.
	std::disjunction<
		std::negation<std::is_same<T, long double>>,
		std::bool_constant<(std::numeric_limits<long double>::is_iec559 && ((sizeof(long double) * CHAR_BIT) == 128))>
	>
> {};

//! @brief Compile-time constant equal to true iff the type is convertible with the number <-> bytes functions.
//! Arithmetic types except bool and char types are supported; some other types might be conditionally supported.
//! @tparam T The type to check.
template<typename T>
constexpr bool is_number_type_convertible_to_bytes_v = is_number_type_convertible_to_bytes<T>::value;

}

//! @brief Enum that specifies how to generate the string representation of the number.
//! Floating point types only support Decimal.
enum class number_to_string_format
{
	decimal,
	hex,
	binary,
	octal
};

//! @brief Compute the minimum string length required to store any possible representation (using a specific format) of a number of a specific type.
//! This information is usually used for determining the buffer size when using number_to_string().
//! @tparam T The numeric type.
//! @tparam Format The number's string format.
//! @return The minimum string length.
template<typename T, number_to_string_format Format, typename = std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>>
constexpr std::size_t get_number_to_string_minimum_string_length();

//! @brief Compute the minimum string length required to store any possible representation (using any format) of a number of a specific type.
//! This information is usually used for determining the buffer size when using string_to_number().
//! @tparam T The numeric type.
//! @return The minimum string length.
template<typename T, typename = std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>>
constexpr std::size_t get_string_to_number_minimum_string_length();

//! @brief Convert a number to string.
//! This function participates in overload resolution only if T supports number <-> string conversion.
//! @tparam KFormat The format to use for the conversion.
//! @param t_value The value to convert.
//! @param t_out Pointer to the output string buffer.
//! @param t_end Pointer to the end of the output string buffer.
//! @return A valid pointer to one past the last character written if the value was converted successfully; nullptr otherwise.
template<number_to_string_format Format, typename T, typename = std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>>
char* number_to_string(T t_value, char* t_out, char* t_end);

//! @brief Parse a string into a number.
//! The string's format is detected automatically.
//! This function participates in overload resolution only if T supports number <-> string conversion.
//! @param t_value The parsed value.
//! @param t_in Pointer to the input string buffer.
//! @param t_end Pointer to the end of the input string buffer.
//! @return A valid pointer to one past the last character read if the value was parsed successfully; nullptr otherwise.
template<typename T, typename = std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>>
char const* string_to_number(T& t_value, char const* t_in, char const* t_end);

//! @brief Convert a number into a sequence of bytes.
//! The output binary format is 2's complement for signed integer types, and IEEE 754 for floating point types (binary32 for 'float', binary64 for 'double' and binary128 for 'long double').
//! This function participates in overload resolution only if T supports number <-> bytes conversion.
//! @tparam Endian The endian-ness of the output binary data.
//! @param t_value The value to convert.
//! @param t_out Pointer to the output byte buffer.
//! @param t_end Pointer to the end of the output byte buffer.
//! @return A valid pointer to one past the last byte written if the value was converted successfully; nullptr otherwise.
template<endian Endian, typename T, typename = std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>>
std::byte* number_to_bytes(T t_value, std::byte* t_out, std::byte* t_end) noexcept;

//! @brief Convert a number into a sequence of bytes.
//! The output binary format is 2's complement for signed integer types, and IEEE 754 for floating point types (binary32 for 'float', binary64 for 'double' and binary128 for 'long double').
//! This function participates in overload resolution only if T supports number <-> bytes conversion.
//! @param t_value The value to convert.
//! @param t_out Pointer to the output byte buffer.
//! @param t_end Pointer to the end of the output byte buffer.
//! @param t_endian The endian-ness of the output binary data.
//! @return A valid pointer to one past the last byte written if the value was converted successfully; nullptr otherwise.
template<typename T, typename = std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>>
std::byte* number_to_bytes(T t_value, std::byte* t_out, std::byte* t_end, endian t_endian) noexcept;

//! @brief Parse a sequence of bytes into a number.
//! The input binary format must be 2's complement for signed integer types, and IEEE 754 for floating point types (binary32 for 'float', binary64 for 'double' and binary128 for 'long double').
//! This function participates in overload resolution only if T supports number <-> bytes conversion.
//! @tparam Endian The endian-ness of the input binary data.
//! @param t_value The parsed value.
//! @param t_in Pointer to the input byte buffer.
//! @param t_end Pointer to the end of the input byte buffer.
//! @return A valid pointer to one past the last byte read if the value was parsed successfully; nullptr otherwise.
template<endian Endian, typename T, typename = std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>>
std::byte const* bytes_to_number(T& t_value, std::byte const* t_in, std::byte const* t_end) noexcept;

//! @brief Parse a sequence of bytes into a number.
//! The input binary format must be 2's complement for signed integer types, and IEEE 754 for floating point types (binary32 for 'float', binary64 for 'double' and binary128 for 'long double').
//! This function participates in overload resolution only if T supports number <-> bytes conversion.
//! @param t_value The parsed value.
//! @param t_in Pointer to the input byte buffer.
//! @param t_end Pointer to the end of the input byte buffer.
//! @param t_endian The endian-ness of the input binary data.
//! @return A valid pointer to one past the last byte read if the value was parsed successfully; nullptr otherwise.
template<typename T, typename = std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>>
std::byte const* bytes_to_number(T& t_value, std::byte const* t_in, std::byte const* t_end, endian t_endian) noexcept;

}

#include "number_utils.inl"
