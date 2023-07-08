//!
//! @file   km/hash/fnv1a.h
//! @author KanjiMachine
//! @brief  Fowler-Noll-Vo hashing algorithm FNV-1a.
//!

#pragma once

// C++
#include <cstddef>
#include <type_traits>

#include "common.h"
#include "../span.h"

namespace km::hash
{

//! @brief Incremental hasher class that implements the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! @tparam T The hash result type; it must be an integral type.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
class fnv1a
{
public:
	using value_type = T;

public:
	//! @brief Construct an hasher initialized to the basis value.
	constexpr fnv1a() noexcept;

	//! @brief Get the prime number used by this hasher.
	//! @return The prime number used by this hasher.
	static constexpr value_type prime() noexcept;

	//! @brief Get the basis used by this hasher.
	//! @return The basis used by this hasher.
	static constexpr value_type basis() noexcept;

	//! @brief Feed a span of bytes to this hasher.
	//! @param t_bytes The span of bytes to process.
	//! @return this.
	constexpr fnv1a& process(span<std::byte const> t_bytes) & noexcept;

	//! @brief Feed a span of bytes to this hasher.
	//! @param t_bytes The span of bytes to process.
	//! @return this.
	constexpr fnv1a process(span<std::byte const> t_bytes) && noexcept;

	//! @brief Feed a trivially copyable object to this hasher.
	//! @param t_object The object whose object representation will be processed.
	//! @return this.
	template<typename U, typename = std::enable_if_t<std::is_trivially_copyable_v<U>>>
	fnv1a& process(object_tag, U const& t_object) & noexcept;

	//! @brief Feed a trivially copyable object to this hasher.
	//! @param t_object The object whose object representation will be processed.
	//! @return this.
	template<typename U, typename = std::enable_if_t<std::is_trivially_copyable_v<U>>>
	fnv1a process(object_tag, U const& t_object) && noexcept;

	//! @brief Get the hash value computed so far.
	//! @return The computed hash value.
	constexpr value_type finalize() const noexcept { return m_result; }

private:
	value_type m_result;
};

//! @brief Computes the hash of a span of bytes using the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! @tparam T The hash result type.
	//! @param t_bytes The span of bytes to process.
//! @return The FNV-1a hash of the given span of bytes.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr T compute_fnv1a(span<std::byte const> t_bytes) noexcept;

//! @brief Computes the hash of the object representation of a trivially copyable object using the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! @tparam T The hash result type.
//! @param t_object The object whose object representation will be processed.
//! @return The FNV-1a hash of the given object's object representation.
template<typename T, typename U, typename = std::enable_if_t<std::is_integral_v<T> && std::is_trivially_copyable_v<U>>>
T compute_fnv1a(object_tag, U const& t_object) noexcept;

}

#include "fnv1a.inl"
