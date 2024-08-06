//!
//! \file   km/hashed_string_utils.h
//! \author KanjiMachine
//! \brief  Utility functions for inter-operation between hashed_string/hashed_string_view and STL (strings, streams etc.).
//!

#pragma once

// C++
#include <ostream>
#include <string>

#include "hashed_string.h"
#include "hashing/traits.h"

namespace km
{

//! \brief Stream insertion operator for km::basic_hashed_string that behaves like a FormattedOutputFunction.
template<typename T, typename Traits, typename HashAlgorithm>
std::basic_ostream<T, Traits>& operator<<(std::basic_ostream<T, Traits>&, basic_hashed_string<T, HashAlgorithm> const&);

//! \brief Stream insertion operator for km::basic_hashed_string_view that behaves like a FormattedOutputFunction.
template<typename T, typename Traits, typename HashAlgorithm>
std::basic_ostream<T, Traits>& operator<<(std::basic_ostream<T, Traits>&, basic_hashed_string_view<T, HashAlgorithm> const&);

//! \brief Create an hashed string from a C-style string using the given hash algorithm.
//! \tparam HashAlgorithm The hash algorithm to use.
//! \param t_string The source C-string string.
//! \return An hashed string equivalent to t_string.
template<typename HashAlgorithm, typename T, std::enable_if_t<hashing::traits::is_hash_v<HashAlgorithm>>* = nullptr>
basic_hashed_string<T, HashAlgorithm> to_hashed_string(T* t_string);

//! \brief Create an hashed string view for a C-style string using the given hash algorithm.
//! \tparam HashAlgorithm The hash algorithm to use.
//! \param t_string The C-style string to create the view for.
//! \return An hashed string view over t_string.
template<typename HashAlgorithm, typename T, std::enable_if_t<hashing::traits::is_hash_v<HashAlgorithm>>* = nullptr>
constexpr basic_hashed_string_view<T, HashAlgorithm> to_hashed_string_view(T* t_string) noexcept;

//! \brief Create an hashed string from an STL string.
//! \tparam HashAlgorithm The hash algorithm to use.
//! \param t_string The source string.
//! \return An hashed string equivalent to t_string.
template<typename HashAlgorithm, typename T, typename Traits, typename Allocator, std::enable_if_t<hashing::traits::is_hash_v<HashAlgorithm>>* = nullptr>
basic_hashed_string<T, HashAlgorithm> to_hashed_string(std::basic_string<T, Traits, Allocator> const& t_string);

//! \brief Create an hashed string view for an STL string.
//! \tparam HashAlgorithm The hash algorithm to use.
//! \param t_string The string to create the view for.
//! \return An hashed string view over t_string.
template<typename HashAlgorithm, typename T, typename Traits, typename Allocator, std::enable_if_t<hashing::traits::is_hash_v<HashAlgorithm>>* = nullptr>
constexpr basic_hashed_string_view<T, HashAlgorithm> to_hashed_string_view(std::basic_string<T, Traits, Allocator> const& t_string) noexcept;

//! \brief Create an STL string from an hashed string.
//! \param t_string The hashed string to convert to an STL string.
//! \return An STL string with the same content as t_string.
template<typename T, typename Traits, typename HashAlgorithm>
std::basic_string<T, Traits> to_std_string(basic_hashed_string<T, HashAlgorithm> const& t_string);

//! \brief Create an STL string from an hashed string view.
//! \param t_string The hashed string view to convert to an STL string.
//! \return An STL string with the same content as t_string.
template<typename T, typename Traits, typename HashAlgorithm>
std::basic_string<T, Traits> to_std_string(basic_hashed_string_view<T, HashAlgorithm> const& t_string);

}

#include "hashed_string_utils.inl"
