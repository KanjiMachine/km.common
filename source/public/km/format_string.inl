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
inline std::string formatString(char const* t_szFormatString, ...)
{
	std::va_list args;
	va_start(args, t_szFormatString);
	std::string const result = formatStringV(t_szFormatString, args);
	va_end(args);
	return result;
}

inline std::string formatStringV(char const* t_szFormatString, std::va_list t_args)
{
	std::va_list args;
	va_copy(args, t_args);
	int const expectedSize = std::vsnprintf(nullptr, 0, t_szFormatString, args);
	va_end(args);
	std::string result(expectedSize, '\0');
	std::vsnprintf(result.data(), result.length() + 1, t_szFormatString, t_args);
	return result;
}
}
