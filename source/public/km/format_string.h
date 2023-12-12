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
