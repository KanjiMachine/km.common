//!
//! @file   km/format_string.h
//! @author KanjiMachine
//! @brief  String formatting functions.
//!

#pragma once

// C++
#include <cstdarg>
#include <string>

#include "string_view.h"

//! @brief Format sequence used to print km::string_view and km::const_string_view objects.
#define KM_FMT_STRING_VIEW "%.*s"

//! @brief Macro that should be used whenever a km::string_view or km::const_string_view object is passed as argument for format strings.
//! @param T_OBJECT The string view object of type km::string_view or km::const_string_view.
#define KM_FMTARG_STRING_VIEW(T_OBJECT) static_cast<int>((T_OBJECT).get_length()), (T_OBJECT).get_data()

namespace km
{

//! @brief Generate a formatted string.
//! @param t_format_string The format string to use.
//! @param ... The format arguments.
//! @return The formatted string.
std::string format_string(char const* t_format_string, ...);

//! @brief Generate a formatted string.
//! @param t_format_string The format string to use.
//! @param t_args The format arguments list.
//! @return The formatted string.
std::string vformat_string(char const* t_format_string, std::va_list t_args);

}

#include "format_string.inl"
