//!
//! @file   KM/Hash/Fnv1a.h
//! @author KanjiMachine
//! @brief  Fowler-Noll-Vo hashing algorithm FNV-1a.
//!

#pragma once

#include "../Span.h"

// C++
#include <cstddef>
#include <type_traits>

//! @brief Namespace hosting constexpr hashing classes and functions.
namespace km::hash
{
//! @brief Tag type that selects hashing of an object's object representation.
struct ObjectTag {};

//! @brief Tag constant for hashing an object's object representation.
inline constexpr ObjectTag kObject;

//! @brief Incremental hasher class that implements the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! @tparam T The hash result type; it must be an integral type.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
class Fnv1a
{
public:
	using ValueType = T;

public:
	//! @brief Construct an hasher initialized to the basis value.
	constexpr Fnv1a() noexcept;

	//! @brief Get the prime number used by this hasher.
	//! @return The prime number used by this hasher.
	static constexpr ValueType Prime() noexcept;

	//! @brief Get the basis used by this hasher.
	//! @return The basis used by this hasher.
	static constexpr ValueType Basis() noexcept;

	//! @brief Feed a span of bytes to this hasher.
	//! @param t_bytes The span of bytes to process.
	//! @return this.
	constexpr Fnv1a& Process(Span<std::byte const> t_bytes) & noexcept;

	//! @brief Feed a span of bytes to this hasher.
	//! @param t_bytes The span of bytes to process.
	//! @return this.
	constexpr Fnv1a Process(Span<std::byte const> t_bytes) && noexcept;

	//! @brief Feed a trivially copyable object to this hasher.
	//! @param t_object The object whose object representation will be processed.
	//! @return this.
	template<typename U, typename = std::enable_if_t<std::is_trivially_copyable_v<U>>>
	constexpr Fnv1a& Process(ObjectTag, U const& t_object) & noexcept;

	//! @brief Feed a trivially copyable object to this hasher.
	//! @param t_object The object whose object representation will be processed.
	//! @return this.
	template<typename U, typename = std::enable_if_t<std::is_trivially_copyable_v<U>>>
	constexpr Fnv1a Process(ObjectTag, U const& t_object) && noexcept;

	//! @brief Get the hash value computed so far.
	//! @return The computed hash value.
	constexpr ValueType Finalize() const noexcept { return m_result; }

private:
	ValueType m_result;
};

//! @brief Computes the hash of a span of bytes using the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! @tparam T The hash result type.
	//! @param t_bytes The span of bytes to process.
//! @return The FNV-1a hash of the given span of bytes.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr T fnv1a(Span<std::byte const> t_bytes) noexcept;

//! @brief Computes the hash of the object representation of a trivially copyable object using the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! @tparam T The hash result type.
//! @param t_object The object whose object representation will be processed.
//! @return The FNV-1a hash of the given object's object representation.
template<typename T, typename U, typename = std::enable_if_t<std::is_integral_v<T> && std::is_trivially_copyable_v<U>>>
constexpr T fnv1a(ObjectTag, U const& t_object) noexcept;
}

#include "Fnv1a.inl"
