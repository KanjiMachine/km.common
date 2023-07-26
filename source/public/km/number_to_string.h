//!
//! @file   km/number_to_string.h
//! @author KanjiMachine
//! @brief  Utilities for number-to-string conversion and viceversa.
//!

#pragma once

// C++
#include <cstddef>
#include <type_traits>

#include "string_view.h"
#include "traits.h"

namespace km
{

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
//! @tparam KFormat The format to use for conversion.
//! @param t_string The string that will store the number's representation; the string view will be resized to contain only the characters actually written.
//! @param t_value The value to convert to string.
//! @return true if the value was converted successfully; false otherwise.
template<number_to_string_format Format, typename T, typename = std::enable_if_t<std::is_arithmetic_v<T> && !std::is_same_v<bool, T> && !traits::is_char_type_v<T>>>
bool number_to_string(string_view& t_string, T t_value);

//! @brief Parse a string into the corresponding number.
//! The format used is detected automatically.
//! @param t_string The string to parse.
//! @param t_value Output parameter that will be set to the parsed value on success.
//! @return true if the string was parsed successfully; false otherwise.
template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T> && !std::is_same_v<bool, T> && !traits::is_char_type_v<T>>>
bool string_to_number(const_string_view t_string, T& t_value);

}

#include "number_to_string.inl"
