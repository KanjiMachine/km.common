//!
//! @file   KM/StringViewUtils.h
//! @author KanjiMachine
//! @brief  Utility functions for inter-operation with STL strings and string literals.
//!

#pragma once

#include "StringView.h"

// C++
#include <string>

namespace km
{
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
BasicStringView<TChar, TCharTraits> toStringView(std::basic_string<TChar, TCharTraits, TAllocator>& t_string);

//! @brief Create a const string view for a const STL string.
//! @param t_string The const string to create the view for.
//! @return A const string view over t_string.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> toStringView(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string);

//! @brief Create a const string view for an STL string.
//! @param t_string The string to create the view for.
//! @return A const string view over t_string.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> toConstStringView(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string);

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
BasicStringView<TChar, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator>& t_string);

//! Trim leading and trailing whitespace chars from a string.
//! Whitespace is detected in a locale-independent manner.
//! @param t_string The string to trim.
//! @return A string view over t_string, with leading and trailing whitespaces removed.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string);

//! Disable trim with temporary strings, since string views don't own the referenced memory.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator>&&) = delete;

//! Disable trim with temporary strings, since string views don't own the referenced memory.
template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator> const&&) = delete;
}

#include "StringViewUtils.inl"
