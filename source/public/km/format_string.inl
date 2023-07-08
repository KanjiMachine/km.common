//!
//! @file   km/format_string.inl
//! @author KanjiMachine
//! @brief  String formatting functions.
//!

#pragma once

#include "format_string.h"

// C++
#include <cstring>

namespace km
{

inline std::string format_string(char const* t_format_string, ...)
{
	std::va_list args;
	va_start(args, t_format_string);
	std::string const result = vformat_string(t_format_string, args);
	va_end(args);
	return result;
}

inline std::string vformat_string(char const* t_format_string, std::va_list t_args)
{
	std::va_list args;
	va_copy(args, t_args);
	int const expected_size = std::vsnprintf(nullptr, 0, t_format_string, args);
	va_end(args);
	std::string result(expected_size, '\0');
	std::vsnprintf(result.data(), result.length() + 1, t_format_string, t_args);
	return result;
}

}
