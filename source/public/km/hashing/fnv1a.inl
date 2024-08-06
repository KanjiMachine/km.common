//!
//! \file   km/hashing/fnv1a.inl
//! \author KanjiMachine
//! \brief  Fowler-Noll-Vo hashing algorithm FNV-1a.
//!

#pragma once

#include "fnv1a.h"

// C++
#include <limits>

#include "../math_utils.h"

namespace km::hashing
{

template<typename T>
constexpr fnv1a<T>::fnv1a() noexcept :
	m_result{ basis() }
{
}

template<typename T>
constexpr typename fnv1a<T>::value_type fnv1a<T>::prime() noexcept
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

template<typename T>
constexpr typename fnv1a<T>::value_type fnv1a<T>::basis() noexcept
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

template<typename T>
constexpr void fnv1a<T>::process(span<std::byte const> t_bytes) noexcept
{
	constexpr value_type fnv_prime = prime();
	for (std::byte b : t_bytes)
	{
		m_result ^= value_type(b);
		m_result *= fnv_prime;
	}
}

template<typename T>
template<typename IntegralType, std::enable_if_t<std::is_integral_v<IntegralType>>*>
constexpr void fnv1a<T>::process(span<IntegralType const> t_values) noexcept
{
	constexpr value_type fnv_prime = prime();
	for (T v : t_values)
	{
		if constexpr (sizeof(T) == 1)
		{
			m_result ^= value_type(v);
			m_result *= fnv_prime;
		}
		else
		{
			// Process each byte.
			for (std::size_t i = 0; i < sizeof(T); ++i)
			{
				m_result ^= value_type(v & static_cast<unsigned char>(-1));
				m_result *= fnv_prime;
				v = rotl(v, CHAR_BIT);
			}
		}
	}
}

template<typename T>
constexpr typename fnv1a<T>::digest_type fnv1a<T>::finalize() const noexcept
{
	return m_result;
}

}
