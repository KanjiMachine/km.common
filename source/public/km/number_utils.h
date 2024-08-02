//!
//! \file   km/number_utils.h
//! \author KanjiMachine
//! \brief  Utilities for converting numbers to strings or bytes and viceversa.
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

//! \brief Trait class that determines if the type is convertible with the number <-> string functions.
//! \details All the arithmetic types except 'bool' and the char types are supported.
//! \sa is_number_type_convertible_to_string_v
//! \tparam T The type to check.
template<typename T>
struct is_number_type_convertible_to_string : std::conjunction<
	std::is_arithmetic<T>,
	std::negation<std::is_same<T, bool>>,
	std::negation<is_char_type<T>>
> {};

//! \brief Compile-time constant equal to true iff the type is convertible with the number <-> string functions.
//! \sa is_number_type_convertible_to_string
//! \tparam T The type to check.
template<typename T>
constexpr bool is_number_type_convertible_to_string_v = is_number_type_convertible_to_string<T>::value;

//! \brief Trait class that determines if the type is convertible with the number <-> bytes functions.
//! \details All the integral types except 'bool' and the char types are supported.
//! 'float' is supported only if it's IEEE 754 single precision (binary32).
//! 'double' is supported only if it's IEEE 754 double precision (binary64).
//! 'long double' is supported only if it's IEEE 754 double extended precision (Intel 80-bit format).
//! Fixed-size floating point types are not supported (yet).
//! Other types are not supported.
//! \sa is_number_type_convertible_to_bytes_v
//! \tparam T The type to check.
template<typename T>
struct is_number_type_convertible_to_bytes : std::conjunction<
	std::is_arithmetic<T>,
	std::conditional_t<
		std::is_integral_v<T>,
		std::conjunction<
			std::negation<std::is_same<T, bool>>,
			std::negation<is_char_type<T>>
		>,
		switch_type_t<T,
			switch_case<float, is_ieee_754_single_precision_type<T>>,
			switch_case<double, is_ieee_754_double_precision_type<T>>,
			switch_case<long double, is_ieee_754_double_extended_precision_type<T>>,
			switch_default<std::false_type>
		>
	>
> {};

//! \brief Compile-time constant equal to true iff the type is convertible with the number <-> bytes functions.
//! \sa is_number_type_convertible_to_bytes
//! \tparam T The type to check.
template<typename T>
constexpr bool is_number_type_convertible_to_bytes_v = is_number_type_convertible_to_bytes<T>::value;

}

//! \brief Enum that specifies how to generate the string representation of the number.
//! \details Floating point types only support Decimal.
enum class number_to_string_format
{
	decimal,
	hex,
	binary,
	octal
};

//! \brief Compute the minimum string length required to store any possible representation (using a specific format) of a number of a specific type.
//! \note This information is usually used for determining the buffer size when using number_to_string().
//! \tparam T The numeric type.
//! \tparam Format The number's string format.
//! \return The minimum string length.
template<typename T, number_to_string_format Format, std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>* = nullptr>
constexpr std::size_t get_number_to_string_minimum_string_length();

//! \brief Compute the minimum string length required to store any possible representation (using any format) of a number of a specific type.
//! \note This information is usually used for determining the buffer size when using string_to_number().
//! \tparam T The numeric type.
//! \return The minimum string length.
template<typename T, std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>* = nullptr>
constexpr std::size_t get_string_to_number_minimum_string_length();

//! \brief Get the amount of bytes required to store the binary representation of a specific numeric type.
//! \details This function can be used to determine the minimum buffer size for 'number_to_bytes()' and 'bytes_to_number()'.
//! \tparam T The numeric type to check.
//! \return The minimum buffer size required to store the binary representation of a number of type T, expressed in bytes.
template<typename T, std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>* = nullptr>
constexpr std::size_t get_number_bytes_length() noexcept;

//! \brief Convert a number to string.
//! \note This function participates in overload resolution only if T supports number <-> string conversion.
//! \tparam KFormat The format to use for the conversion.
//! \param t_value The value to convert.
//! \param t_out Pointer to the output string buffer.
//! \param t_end Pointer to the end of the output string buffer.
//! \return A valid pointer to one past the last character written if the value was converted successfully; nullptr otherwise.
template<number_to_string_format Format, typename T, std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>* = nullptr>
char* number_to_string(T t_value, char* t_out, char* t_end);

//! \brief Parse a string into a number.
//! \details The string's format is detected automatically.
//! \note This function participates in overload resolution only if T supports number <-> string conversion.
//! \param t_value The parsed value.
//! \param t_in Pointer to the input string buffer.
//! \param t_end Pointer to the end of the input string buffer.
//! \return A valid pointer to one past the last character read if the value was parsed successfully; nullptr otherwise.
template<typename T, std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>* = nullptr>
char const* string_to_number(T& t_value, char const* t_in, char const* t_end);

//! \brief Convert a number into a sequence of bytes.
//! \details The output binary format is 2's complement for signed integer types, and IEEE 754 for floating point types (binary32 for 'float', binary64 for 'double' and binary128 for 'long double').
//! \note This function participates in overload resolution only if T supports number <-> bytes conversion.
//! \tparam Endian The endian-ness of the output binary data.
//! \param t_value The value to convert.
//! \param t_out Pointer to the output byte buffer.
//! \param t_end Pointer to the end of the output byte buffer.
//! \return A valid pointer to one past the last byte written if the value was converted successfully; nullptr otherwise.
template<endian Endian, typename T, std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>* = nullptr>
std::byte* number_to_bytes(T t_value, std::byte* t_out, std::byte* t_end) noexcept;

//! \brief Convert a number into a sequence of bytes.
//! \details The output binary format is 2's complement for signed integer types, and IEEE 754 for floating point types (binary32 for 'float', binary64 for 'double' and binary128 for 'long double').
//! \note This function participates in overload resolution only if T supports number <-> bytes conversion.
//! \param t_value The value to convert.
//! \param t_out Pointer to the output byte buffer.
//! \param t_end Pointer to the end of the output byte buffer.
//! \param t_endian The endian-ness of the output binary data.
//! \return A valid pointer to one past the last byte written if the value was converted successfully; nullptr otherwise.
template<typename T, std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>* = nullptr>
std::byte* number_to_bytes(T t_value, std::byte* t_out, std::byte* t_end, endian t_endian) noexcept;

//! \brief Parse a sequence of bytes into a number.
//! \details The input binary format must be 2's complement for signed integer types, and IEEE 754 for floating point types (binary32 for 'float', binary64 for 'double' and binary128 for 'long double').
//! \note This function participates in overload resolution only if T supports number <-> bytes conversion.
//! \tparam Endian The endian-ness of the input binary data.
//! \param t_value The parsed value.
//! \param t_in Pointer to the input byte buffer.
//! \param t_end Pointer to the end of the input byte buffer.
//! \return A valid pointer to one past the last byte read if the value was parsed successfully; nullptr otherwise.
template<endian Endian, typename T, std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>* = nullptr>
std::byte const* bytes_to_number(T& t_value, std::byte const* t_in, std::byte const* t_end) noexcept;

//! \brief Parse a sequence of bytes into a number.
//! \details The input binary format must be 2's complement for signed integer types, and IEEE 754 for floating point types (binary32 for 'float', binary64 for 'double' and binary128 for 'long double').
//! \note This function participates in overload resolution only if T supports number <-> bytes conversion.
//! \param t_value The parsed value.
//! \param t_in Pointer to the input byte buffer.
//! \param t_end Pointer to the end of the input byte buffer.
//! \param t_endian The endian-ness of the input binary data.
//! \return A valid pointer to one past the last byte read if the value was parsed successfully; nullptr otherwise.
template<typename T, std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>* = nullptr>
std::byte const* bytes_to_number(T& t_value, std::byte const* t_in, std::byte const* t_end, endian t_endian) noexcept;

}

#include "number_utils.inl"
