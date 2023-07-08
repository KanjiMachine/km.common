//!
//! @file   km/string_view_utils.h
//! @author KanjiMachine
//! @brief  Utility functions for inter-operation with STL strings and string literals.
//!

#pragma once

// C++
#include <ostream>
#include <string>

#include "string_view.h"

namespace km
{

//! @brief Stream insertion operator for km::basic_string_view that behaves like a FormattedOutputFunction.
template<typename T, typename Traits>
std::basic_ostream<T, Traits>& operator<<(std::basic_ostream<T, Traits>&, basic_string_view<T, Traits>);

//! @brief Stream insertion operator for km::basic_string_view that behaves like a FormattedOutputFunction.
template<typename T, typename Traits>
std::basic_ostream<T, Traits>& operator<<(std::basic_ostream<T, Traits>&, basic_string_view<T const, Traits>);

//! @brief Create a string view for a C-style string.
//! @param t_string The string to create the view for.
//! @return A string view over t_string.
template<typename T>
constexpr basic_string_view<T, std::char_traits<std::remove_const_t<T>>> to_string_view(T* t_string) noexcept;

//! @brief Create a const string view for a C-style string.
//! @param t_string The string to create the view for.
//! @return A const string view over t_string.
template<typename T>
constexpr basic_string_view<T const, std::char_traits<std::remove_const_t<T>>> to_const_string_view(T const* t_string) noexcept;

//! @brief Create a string view for an STL string.
//! @param t_string The string to create the view for.
//! @return A string view over t_string.
template<typename T, typename Traits, typename Allocator>
basic_string_view<T, Traits> to_string_view(std::basic_string<T, Traits, Allocator>& t_string) noexcept;

//! @brief Create a const string view for a const STL string.
//! @param t_string The const string to create the view for.
//! @return A const string view over t_string.
template<typename T, typename Traits, typename Allocator>
basic_string_view<T const, Traits> to_string_view(std::basic_string<T, Traits, Allocator> const& t_string) noexcept;

//! @brief Create a const string view for an STL string.
//! @param t_string The string to create the view for.
//! @return A const string view over t_string.
template<typename T, typename Traits, typename Allocator>
basic_string_view<T const, Traits> to_const_string_view(std::basic_string<T, Traits, Allocator> const& t_string) noexcept;

//! @brief Create an STL string from a string view.
//! @param t_string The string view to convert to an STL string.
//! @return An STL string with the same content as t_string.
template<typename T, typename Traits>
std::basic_string<std::remove_const_t<T>, Traits> to_std_string(basic_string_view<T, Traits> t_string);

//! Trim leading and trailing whitespace chars from a string view.
//! Whitespace is detected in a locale-independent manner.
//! @param t_string The string to trim.
//! @return A string view over t_string, with leading and trailing whitespaces removed.
template<typename T, typename Traits>
constexpr basic_string_view<T, Traits> trim(basic_string_view<T, Traits> t_string) noexcept;

//! Trim leading and trailing whitespace chars from a string.
//! Whitespace is detected in a locale-independent manner.
//! @param t_string The string to trim.
//! @return A string view over t_string, with leading and trailing whitespaces removed.
template<typename T, typename Traits, typename Allocator>
basic_string_view<T, Traits> trim(std::basic_string<T, Traits, Allocator>& t_string) noexcept;

//! Trim leading and trailing whitespace chars from a string.
//! Whitespace is detected in a locale-independent manner.
//! @param t_string The string to trim.
//! @return A string view over t_string, with leading and trailing whitespaces removed.
template<typename T, typename Traits, typename Allocator>
basic_string_view<T const, Traits> trim(std::basic_string<T, Traits, Allocator> const& t_string) noexcept;

//! Disable trim with temporary strings, since string views don't own the referenced memory.
template<typename T, typename Traits, typename Allocator>
basic_string_view<T, Traits> trim(std::basic_string<T, Traits, Allocator>&&) noexcept = delete;

//! Disable trim with temporary strings, since string views don't own the referenced memory.
template<typename T, typename Traits, typename Allocator>
basic_string_view<T const, Traits> trim(std::basic_string<T, Traits, Allocator> const&&) noexcept = delete;

}

#include "string_view_utils.inl"
