//!
//! @file   km/number_utils.h
//! @author KanjiMachine
//! @brief  Utilities for converting numbers to strings or byte arrays and viceversa.
//!

#pragma once

// C++
#include <cstddef>
#include <type_traits>

#include "endian.h"
#include "span.h"
#include "string_view.h"
#include "traits.h"

namespace km
{

namespace traits
{

//! @brief Trait class that determines if the type is convertible with the number utils functions.
//! These functions accept only arithmetic types except bool and the char types.
//! @tparam T The type to check.
template<typename T>
struct is_convertible_number_type : std::conjunction<
	std::is_arithmetic<T>,
	std::negation<
		std::is_same<T, bool>
	>,
	std::negation<
		is_char_type<T>
	>
> {};

//! @brief Compile-time constant equal to true iff the type is convertible with the number utils functions.
//! @tparam T The type to check.
template<typename T>
constexpr bool is_convertible_number_type_v = is_convertible_number_type<T>::value;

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

//! @brief Convert a number to its string representation.
//! This function participates in overload resolution only if T is a non-bool non-char arithmetic type.
//! @tparam KFormat The format to use for conversion.
//! @param t_string The string that will store the number's representation; the string view will be resized to contain only the characters actually written.
//! @param t_value The value to convert to string.
//! @return true if the value was converted successfully; false otherwise.
template<number_to_string_format Format, typename T, typename = std::enable_if_t<traits::is_convertible_number_type_v<T>>>
bool number_to_string(string_view& t_string, T t_value);

//! @brief Parse a string into the corresponding number.
//! The format used is detected automatically.
//! This function participates in overload resolution only if T is a non-bool non-char arithmetic type.
//! @param t_string The string to parse.
//! @param t_value Output parameter that will be set to the parsed value on success.
//! @return true if the string was parsed successfully; false otherwise.
template<typename T, typename = std::enable_if_t<traits::is_convertible_number_type_v<T>>>
bool string_to_number(const_string_view t_string, T& t_value);

//! Converts a value of type T to a span of bytes.
//! The binary format is guaranteed to be 2's complement for signed integer types, and IEEE 754 binary floating point for floating point types.
//! This function participates in overload resolution only if T is a non-bool non-char arithmetic type.
//! @tparam Endian The endian-ness of the output data.
//! @param t_bytes Span of bytes where the conversion's result will be stored (if it's big enough), according to Endian.
//! @param t_value The value to convert.
//! @return true if the value was converted successfully; false otherwise.
template<endian Endian, typename T, typename = std::enable_if_t<traits::is_convertible_number_type_v<T>>>
bool number_to_byte_array(span<std::byte> t_bytes, T t_value) noexcept;

//! Converts a value of type T to a span of bytes.
//! The binary format is guaranteed to be 2's complement for signed integer types, and IEEE 754 binary floating point for floating point types.
//! This function participates in overload resolution only if T is a non-bool non-char arithmetic type.
//! @param t_bytes Span of bytes where the conversion's result will be stored (if it's big enough), according to t_endian.
//! @param t_value The value to convert.
//! @param t_endian The endian-ness of the output data.
//! @return true if the value was converted successfully; false otherwise.
template<typename T, typename = std::enable_if_t<traits::is_convertible_number_type_v<T>>>
bool number_to_byte_array(span<std::byte> t_bytes, T t_value, endian t_endian) noexcept;

//! Converts a span of bytes to a value of type T.
//! The binary format is assumed to be 2's complement for signed integer types, and IEEE 754 binary floating point for floating point types.
//! This function participates in overload resolution only if T is a non-bool non-char arithmetic type.
//! @tparam Endian The endian-ness of the input data.
//! @param t_bytes Span of bytes to convert from; it must be big enough.
//! @param t_value Output parameter that will store the converted value.
//! @return true if the byte span was parsed successfully; false otherwise.
template<endian Endian, typename T, typename = std::enable_if_t<traits::is_convertible_number_type_v<T>>>
bool byte_array_to_number(span<std::byte const> t_bytes, T& t_value) noexcept;

//! Converts a span of bytes to a value of type T.
//! The binary format is assumed to be 2's complement for signed integer types, and IEEE 754 binary floating point for floating point types.
//! This function participates in overload resolution only if T is a non-bool non-char arithmetic type.
//! @param t_bytes Span of bytes to convert from; it must be big enough.
//! @param t_value Output parameter that will store the converted value.
//! @param t_endian The endian-ness of the input data.
//! @return true if the byte span was parsed successfully; false otherwise.
template<typename T, typename = std::enable_if_t<traits::is_convertible_number_type_v<T>>>
bool byte_array_to_number(span<std::byte const> t_bytes, T& t_value, endian t_endian) noexcept;

}

#include "number_utils.inl"
