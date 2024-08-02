//!
//! \file   km/hashing/functions.inl
//! \author KanjiMachine
//! \brief  General data hashing functions.
//!

#pragma once

#include "functions.h"

namespace km::hashing
{

template<typename Hash, typename ...Args, std::enable_if_t<traits::is_hash_v<Hash>>*>
typename Hash::digest_type compute(span<std::byte const> t_bytes, Args&& ...t_hash_args) noexcept
{
	Hash hash_object{ std::forward<Args>(t_hash_args)... };
	process(hash_object, t_bytes);
	return hash_object.finalize();
}

template<typename Hash, typename T, typename ...Args, std::enable_if_t<traits::is_hashable_v<T, Hash>>*>
typename Hash::digest_type compute(object_tag, T const& t_object, Args&& ...t_hash_args) noexcept
{
	Hash hash_object{ std::forward<Args>(t_hash_args)... };
	process(hash_object, object, t_object);
	return hash_object.finalize();
}

template<typename Hash, std::enable_if_t<traits::is_hash_v<Hash>>*>
void process(Hash& t_hash, span<std::byte const> t_bytes) noexcept
{
	t_hash.process(t_bytes);
}

template<typename Hash, typename T, std::enable_if_t<traits::is_hashable_v<T, Hash>>*>
void process(Hash& t_hash, object_tag, T const& t_object) noexcept
{
	if constexpr (traits::has_member_hash_v<T, Hash>)
	{
		// Invoke the member hash function.
		t_object.hash(t_hash);
	}
	else if constexpr (traits::has_non_member_hash_v<T, Hash>)
	{
		// Invoke the non-member hash function.
		hash(t_object, t_hash);
	}
	else if constexpr (std::is_trivially_copyable_v<T>)
	{
		// Process the object's byte representation.
		process(t_hash, { reinterpret_cast<std::byte const*>(&t_object), sizeof(T) });
	}
	else
	{
		static_assert(traits::static_error_v<T>, "T is not an hashable type.");
	}
}

}

namespace km
{

template<typename T, typename Hash>
auto hasher<T, Hash>::operator()(T const& t_value) const noexcept
{
	return hashing::compute<Hash>(hashing::object, t_value);
}

}
