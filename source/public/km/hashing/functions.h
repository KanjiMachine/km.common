//!
//! @file   km/hashing/functions.h
//! @author KanjiMachine
//! @brief  General data hashing functions.
//!

#pragma once

// C++
#include <cstddef>
#include <type_traits>

#include "traits.h"
#include "../span.h"

//! @brief Namespace hosting hashing functionalities.
namespace km::hashing
{

//! @brief Tag type that selects object hashing with compute() and process().
struct object_tag {};

//! @brief Tag constant for selecting object hashing with compute() and process().
inline constexpr object_tag object;

//! @brief Compute the hash digest of a sequence of bytes using a specific Hash implementation.
//! @tparam Hash The Hash implementation to use.
//! @param t_bytes The data to hash.
//! @param ...t_hash_args Arguments forwarded to the Hash class's constructor.
//! @return The digest of the input data.
template<typename Hash, typename ...Args, typename = std::enable_if_t<traits::is_hash_v<Hash>>>
typename Hash::digest_type compute(span<std::byte const> t_bytes, Args&& ...t_hash_args) noexcept;

//! @brief Compute the hash digest of an object using a specific Hash implementation.
//! @tparam Hash The Hash implementation to use.
//! @param t_object The object to hash.
//! @param ...t_hash_args Arguments forwarded to the Hash class's constructor.
//! @return The digest of the input object.
template<typename Hash, typename T, typename ...Args, typename = std::enable_if_t<traits::is_hashable_v<T, Hash>>>
typename Hash::digest_type compute(object_tag, T const& t_object, Args&& ...t_hash_args) noexcept;

//! @brief Feed a sequence of bytes to an Hash object.
//! @param t_hash The Hash object.
//! @param t_bytes The data to hash.
template<typename Hash, typename = std::enable_if_t<traits::is_hash_v<Hash>>>
typename void process(Hash& t_hash, span<std::byte const> t_bytes) noexcept;

//! @brief Feed an object to an Hash object.
//! @param t_hash The Hash object.
//! @param t_object The object to hash.
template<typename Hash, typename T, typename = std::enable_if_t<traits::is_hashable_v<T, Hash>>>
typename void process(Hash& t_hash, object_tag, T const& t_object) noexcept;

}

namespace km
{

//! @brief Generic hash operator class that employs km::hashing::compute() to compute the digest of an object using a specific Hash implementation.
//! It can be used as replacement of std::hash for hash-based containers.
//! @tparam T The object type to hash.
//! @tparam Hash The Hash implementation to use.
template<typename T, typename Hash>
class hasher
{
public:
	auto operator()(T const& t_value) const noexcept;
};

}

#include "functions.inl"
