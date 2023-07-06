//!
//! @file   km/string_view_utils.h
//! @author KanjiMachine
//! @brief  Utility functions for inter-operation with STL strings and string literals.
//!

#pragma once

#include "string_view.h"

// C++
#include <ostream>
#include <string>

namespace km
{
//! @brief Stream insertion operator for km::BasicStringView that behaves like a FormattedOutputFunction.
template<typename TChar, typename TCharTraits>
std::basic_ostream<TChar, TCharTraits>& operator<<(std::basic_ostream<TChar, TCharTraits>&, BasicStringView<TChar, TCharTraits>);

//! @brief Stream insertion operator for km::BasicStringView that behaves like a FormattedOutputFunction.
template<typename TChar, typename TCharTraits>
std::basic_ostream<TChar, TCharTraits>& operator<<(std::basic_ostream<TChar, TCharTraits>&, BasicStringView<TChar const, TCharTraits>);

//! @brief Create a string view for a C-style string.
//! @param t_szString The string to create the view for.
//! @return A string view over t_szString.
template<typename TChar>
constexpr BasicStringView<TChar, std::char_traits<std::remove_const_t<TChar>>> toStringView(TChar* t_szString) noexcept;

//! @brief Create a const string view for a C-style string.
//! @param t_szString The string to create the view for.
//! @return A const string view over t_szString.
template<typename TChar>
constexpr BasicStringView<TChar const, std::char_traits<std::remove_const_t<TChar>>> toConstStringView(TChar const* t_szString) noexcept;

//! @brief Create a string view for an STL string.
//! @param t_string The string to create the view for.
//! @return A string view over t_string.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar, TCharTraits> toStringView(std::basic_string<TChar, TCharTraits, TAllocator>& t_string) noexcept;

//! @brief Create a const string view for a const STL string.
//! @param t_string The const string to create the view for.
//! @return A const string view over t_string.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> toStringView(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string) noexcept;

//! @brief Create a const string view for an STL string.
//! @param t_string The string to create the view for.
//! @return A const string view over t_string.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> toConstStringView(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string) noexcept;

//! @brief Create an STL string from a string view.
//! @param t_string The string view to convert to an STL string.
//! @return An STL string with the same content as t_string.
template<typename TChar, typename TCharTraits>
std::basic_string<std::remove_const_t<TChar>, TCharTraits> toStdString(BasicStringView<TChar, TCharTraits> t_string);

//! Trim leading and trailing whitespace chars from a string view.
//! Whitespace is detected in a locale-independent manner.
//! @param t_string The string to trim.
//! @return A string view over t_string, with leading and trailing whitespaces removed.
template<typename TChar, typename TCharTraits>
constexpr BasicStringView<TChar, TCharTraits> trim(BasicStringView<TChar, TCharTraits> t_string) noexcept;

//! Trim leading and trailing whitespace chars from a string.
//! Whitespace is detected in a locale-independent manner.
//! @param t_string The string to trim.
//! @return A string view over t_string, with leading and trailing whitespaces removed.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator>& t_string) noexcept;

//! Trim leading and trailing whitespace chars from a string.
//! Whitespace is detected in a locale-independent manner.
//! @param t_string The string to trim.
//! @return A string view over t_string, with leading and trailing whitespaces removed.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string) noexcept;

//! Disable trim with temporary strings, since string views don't own the referenced memory.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator>&&) noexcept = delete;

//! Disable trim with temporary strings, since string views don't own the referenced memory.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator> const&&) noexcept = delete;
}

#include "string_view_utils.inl"
