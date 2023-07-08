//!
//! @file   km/hash/fnv1a.inl
//! @author KanjiMachine
//! @brief  Fowler-Noll-Vo hashing algorithm FNV-1a.
//!

#pragma once

#include "fnv1a.h"

// C++
#include <limits>

namespace km::hash
{

template<typename T, typename E>
constexpr fnv1a<T, E>::fnv1a() noexcept :
	m_result{ basis() }
{
}

template<typename T, typename E>
constexpr typename fnv1a<T, E>::value_type fnv1a<T, E>::prime() noexcept
{
	constexpr std::size_t size_digits = std::numeric_limits<T>::digits;
	if constexpr (size_digits == 64)
	{
		return 0x100000001B3;
	}
	else if constexpr (size_digits == 32)
	{
		return 0x1000193;
	}
	else
	{
		static_assert(!std::is_same_v<T, T>, "km::hash::fnv1a::prime() not implemented for this type.");
	}
}

template<typename T, typename E>
constexpr typename fnv1a<T, E>::value_type fnv1a<T, E>::basis() noexcept
{
	constexpr std::size_t size_digits = std::numeric_limits<T>::digits;
	if constexpr (size_digits == 64)
	{
		return 0xCBF29CE484222325;
	}
	else if constexpr (size_digits == 32)
	{
		return 0x811C9DC5;
	}
	else
	{
		static_assert(!std::is_same_v<T, T>, "km::hash::fnv1a::basis() not implemented for this type.");
	}
}

template<typename T, typename E>
constexpr fnv1a<T, E>& fnv1a<T, E>::process(span<std::byte const> t_bytes) & noexcept
{
	constexpr value_type fnv_prime = prime();
	for (std::byte b : t_bytes)
	{
		m_result ^= value_type(b);
		m_result *= fnv_prime;
	}

	return *this;
}

template<typename T, typename E>
constexpr fnv1a<T, E> fnv1a<T, E>::process(span<std::byte const> t_bytes) && noexcept
{
	return process(t_bytes);
}

template<typename T, typename E>
template<typename U, typename>
fnv1a<T, E>& fnv1a<T, E>::process(object_tag, U const& t_object) & noexcept
{
	return process({ reinterpret_cast<std::byte const*>(&t_object), sizeof(U) });
}

template<typename T, typename E>
template<typename U, typename>
fnv1a<T, E> fnv1a<T, E>::process(object_tag, U const& t_object) && noexcept
{
	return process(object, t_object);
}

template<typename T, typename>
constexpr T compute_fnv1a(span<std::byte const> t_bytes) noexcept
{
	return fnv1a<T>{}.process(t_bytes).finalize();
}

template<typename T, typename U, typename>
T compute_fnv1a(object_tag, U const& t_object) noexcept
{
	return fnv1a<T>{}.process(object, t_object).finalize();
}

}
