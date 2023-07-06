//!
//! @file   km/format_string.h
//! @author KanjiMachine
//! @brief  String formatting functions.
//!

#pragma once

#include "string_view.h"

// C++
#include <cstdarg>
#include <string>

//! @brief Format sequence used to print km::StringView and km::ConstStringView objects.
#define KM_FMT_STRINGVIEW "%.*s"

//! @brief Macro that should be used whenever a km::StringView or km::ConstStringView object is passed as argument for format strings.
//! @param T_OBJECT The string view object of type km::StringView or km::ConstStringView.
#define KM_FMTARG_STRINGVIEW(T_OBJECT) (T_OBJECT).GetLength(), (T_OBJECT).GetData()

namespace km
{
//! @brief Generate a formatted string.
//! @param t_szFormatString The format string to use.
//! @param ... The format arguments.
//! @return The formatted string.
std::string formatString(char const* t_szFormatString, ...);

//! @brief Generate a formatted string.
//! @param t_szFormatString The format string to use.
//! @param t_args The format arguments list.
//! @return The formatted string.
std::string formatStringV(char const* t_szFormatString, std::va_list t_args);
}

#include "format_string.inl"
