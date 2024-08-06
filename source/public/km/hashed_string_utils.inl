//!
//! \file   km/hashed_string_view.inl
//! \author KanjiMachine
//! \brief  Utility functions for inter-operation between hashed_string/hashed_string_view and STL (strings, streams etc.).
//!

#pragma once

#include "hashed_string_utils.h"

#include "constexpr_utils.h"
#include "string_view.h"
#include "string_view_utils.h"

namespace km
{

template<typename T, typename Traits, typename HashAlgorithm>
std::basic_ostream<T, Traits>& operator<<(std::basic_ostream<T, Traits>& t_stream, basic_hashed_string<T, HashAlgorithm> const& t_string)
{
	return t_stream << static_cast<basic_hashed_string_view<T, HashAlgorithm>>(t_string);
}

template<typename T, typename Traits, typename HashAlgorithm>
std::basic_ostream<T, Traits>& operator<<(std::basic_ostream<T, Traits>& t_stream, basic_hashed_string_view<T, HashAlgorithm> const& t_string)
{
	return t_stream << "\"" << static_cast<basic_string_view<T const, Traits>>(t_string) << "\" (" << t_string.get_hash() << ")";
}

template<typename HashAlgorithm, typename T, std::enable_if_t<hashing::traits::is_hash_v<HashAlgorithm>>*>
basic_hashed_string<T, HashAlgorithm> to_hashed_string(T* t_string)
{
	if (t_string)
	{
		return basic_hashed_string<T, HashAlgorithm>(to_const_string_view(t_string));
	}
	return basic_hashed_string<T, HashAlgorithm>();
}

template<typename HashAlgorithm, typename T, std::enable_if_t<hashing::traits::is_hash_v<HashAlgorithm>>*>
constexpr basic_hashed_string_view<T, HashAlgorithm> to_hashed_string_view(T* t_string) noexcept
{
	if (t_string)
	{
		return basic_hashed_string_view<T, HashAlgorithm>(to_const_string_view(t_string));
	}
	return basic_hashed_string_view<T, HashAlgorithm>();
}

template<typename HashAlgorithm, typename T, typename Traits, typename Allocator, std::enable_if_t<hashing::traits::is_hash_v<HashAlgorithm>>*>
basic_hashed_string<T, HashAlgorithm> to_hashed_string(std::basic_string<T, Traits, Allocator> const& t_string)
{
	return basic_hashed_string<T, HashAlgorithm>(to_const_string_view(t_string));
}

template<typename HashAlgorithm, typename T, typename Traits, typename Allocator, std::enable_if_t<hashing::traits::is_hash_v<HashAlgorithm>>*>
constexpr basic_hashed_string_view<T, HashAlgorithm> to_hashed_string_view(std::basic_string<T, Traits, Allocator> const& t_string) noexcept
{
	return basic_hashed_string_view<T, HashAlgorithm>(to_const_string_view(t_string));
}

template<typename T, typename Traits, typename HashAlgorithm>
std::basic_string<T, Traits> to_std_string(basic_hashed_string<T, HashAlgorithm> const& t_string)
{
	return { t_string.cbegin(), t_string.cend() };
}

template<typename T, typename Traits, typename HashAlgorithm>
std::basic_string<T, Traits> to_std_string(basic_hashed_string_view<T, HashAlgorithm> const& t_string)
{
	return { t_string.cbegin(), t_string.cend() };
}

}
