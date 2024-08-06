//!
//! \file   km/hashing/fnv1a.h
//! \author KanjiMachine
//! \brief  Fowler-Noll-Vo hashing algorithm FNV-1a.
//!

#pragma once

// C++
#include <cstddef>
#include <type_traits>

#include "../span.h"

namespace km::hashing
{

//! \brief Incremental Hash class that implements the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! \tparam T The hash result type; it must be an integral type.
template<typename T>
class fnv1a
{
	static_assert(std::is_integral_v<T>, "km::hashing::fnv1a: T must be an integral type.");

public:
	//! \brief The internal state's value type.
	using value_type = T;

	//! \brief The digest type of this hash class.
	using digest_type = value_type;

public:
	//! \brief Construct an hasher initialized to the basis value.
	constexpr fnv1a() noexcept;

	//! \brief Get the prime number used by this hasher.
	//! \return The prime number used by this hasher.
	static constexpr value_type prime() noexcept;

	//! \brief Get the basis used by this hasher.
	//! \return The basis used by this hasher.
	static constexpr value_type basis() noexcept;

	//! \brief Feed a span of bytes to this hasher.
	//! \param t_bytes The span of bytes to process.
	constexpr void process(span<std::byte const> t_bytes) noexcept;

	//! \brief Feed a span of integral values to this hasher.
	//! \param t_values The span of values to process.
	template<typename IntegralType, std::enable_if_t<std::is_integral_v<IntegralType>>* = nullptr>
	constexpr void process(span<IntegralType const> t_values) noexcept;

	//! \brief Get the hash value computed so far.
	//! \return The computed hash value.
	constexpr digest_type finalize() const noexcept;

private:
	value_type m_result;
};

}

#include "fnv1a.inl"
