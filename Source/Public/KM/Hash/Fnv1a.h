//!
//! @file   KM/Hash/Fnv1a.h
//! @author KanjiMachine
//! @brief  Fowler-Noll-Vo hashing algorithm FNV-1a.
//!

#pragma once

// C++
#include <cstddef>
#include <type_traits>

//! @brief Namespace hosting constexpr hashing classes and functions.
namespace km::hash
{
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

	//! @brief Feed a block of bytes to this hasher.
	//! @param t_pBytes Pointer to the block of bytes to be processed by this hasher.
	//! @param t_length Length of the block of bytes.
	//! @return this.
	constexpr Fnv1a& ProcessData(std::byte const* t_pBytes, std::size_t t_length) & noexcept;

	//! @brief Feed a block of bytes to this hasher.
	//! @param t_pBytes Pointer to the block of bytes to be processed by this hasher.
	//! @param t_length Length of the block of bytes.
	//! @return this.
	constexpr Fnv1a ProcessData(std::byte const* t_pBytes, std::size_t t_length) && noexcept;

	//! @brief Feed a trivially copyable object to this hasher.
	//! @param t_object The object whose object representation will be processed.
	//! @return this.
	template<typename U, typename = std::enable_if_t<std::is_trivially_copyable_v<U>>>
	constexpr Fnv1a& ProcessObject(U const& t_object) & noexcept;

	//! @brief Feed a trivially copyable object to this hasher.
	//! @param t_object The object whose object representation will be processed.
	//! @return this.
	template<typename U, typename = std::enable_if_t<std::is_trivially_copyable_v<U>>>
	constexpr Fnv1a ProcessObject(U const& t_object) && noexcept;

	//! @brief Get the hash value computed so far.
	//! @return The computed hash value.
	constexpr ValueType Finalize() const noexcept { return m_result; }

private:
	ValueType m_result;
};

//! @brief Computes the hash of a block of bytes using the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! @tparam T The hash result type.
//! @param t_pBytes Pointer to the block of bytes to hash.
//! @param t_length Length of the block of bytes to hash.
//! @return The FNV-1a hash of the given block of bytes.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr T fnv1a(std::byte const* t_pBytes, std::size_t t_length) noexcept;

//! @brief Computes the hash of the object representation of a trivially copyable object using the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! @tparam T The hash result type.
//! @param t_object The object whose object representation will be processed.
//! @return The FNV-1a hash of the given object's object representation.
template<typename T, typename U, typename = std::enable_if_t<std::is_integral_v<T> && std::is_trivially_copyable_v<U>>>
constexpr T fnv1a(U const& t_object) noexcept;
}

#include "Fnv1a.inl"
