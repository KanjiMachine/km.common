//!
//! \file   km/id.h
//! \author KanjiMachine
//! \brief  Identifier template class.
//!

#pragma once

#include "hashing/fnv1a.h"
#include "hashing/functions.h"

// C++
#include <cstddef>
#include <cstdint>
#include <functional>

namespace km
{

//! \brief Template for identifier types.
//! \details This template is useful when you need unique types to act as identifiers in order to
//! better express intent and avoid misuse and mixing.
//! A tag type/value pair is used to define unique identifier types.
//! The value stored in the identifier should be a simple arithmethic type, as identifiers are
//! usually meant to act as indices in some data structure.
//! \tparam TagType The tag type to use for this identifier; it's usually a custom enum type.
//! \tparam TagValue The tag value to use for this identifier; together with 'TagType', it defines
//! the identifier type uniquely.
//! \tparam ValueType The type of the value stored inside the identifier.
//! \tparam InvalidValue The special value that corresponds to an invalid identifier; no valid
//! identifier can hold this value.
template<
	typename TagType,
	TagType TagValue,
	typename ValueType = std::uintptr_t,
	ValueType InvalidValue = ValueType{}
>
class id
{
public:
	using value_type = ValueType;

public:
	//! \brief Construct an invalid identifier.
	constexpr id() noexcept;

	//! \brief Construct an identifier.
	//! \param t_value The value of the identifier.
	explicit constexpr id(value_type t_value) noexcept;

	constexpr id(id const&) noexcept = default;
	constexpr id(id&& t_other) noexcept;

	//! \brief Construct an invalid identifier.
	//! \return An invalid identifier.
	static constexpr id invalid() noexcept;

	//! \brief Check whether this identifier is valid or not.
	//! \return true if this identifier is valid (it doesn't hold the invalid value); false otherwise.
	constexpr bool is_valid() const noexcept;

	//! \brief Access the underlying value inside this identifier.
	//! \return This identifier's underlying value.
	constexpr value_type get_value() const noexcept;

	//! \brief Swap this identifier object with another one of the same type.
	//! \param t_other The identifier object to swap with.
	void swap(id& t_other) noexcept;

	//! \brief Compute the hash for this identifier object.
	//! \note This function is constexpr iff processing value_type with Hash is constexpr.
	//! \param t_hash The hash object to use.
	template<typename Hash, std::enable_if_t<hashing::is_hash_v<Hash>>* = nullptr>
	constexpr void hash(Hash& t_hash) const noexcept;

	constexpr id& operator=(id t_other) noexcept;
	constexpr bool operator==(id t_other) const noexcept;
	constexpr bool operator!=(id t_other) const noexcept;
	constexpr bool operator<(id t_other) const noexcept;
	constexpr bool operator<=(id t_other) const noexcept;
	constexpr bool operator>(id t_other) const noexcept;
	constexpr bool operator>=(id t_other) const noexcept;

	explicit operator bool() const noexcept { return is_valid(); }

private:
	value_type m_value;
};

//! \brief Swap two identifier objects of the same type.
//! \param t_left The first identifier object.
//! \param t_right The second identifier object.
template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
void swap(
	id<TagType, TagValue, ValueType, InvalidValue>& t_left,
	id<TagType, TagValue, ValueType, InvalidValue>& t_right) noexcept;

}

// The specialization of std::hash for km::id is based on FNV-1a.
template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
struct std::hash<km::id<TagType, TagValue, ValueType, InvalidValue>> : km::hasher<
	km::id<TagType, TagValue, ValueType, InvalidValue>,
	km::hashing::fnv1a<std::size_t>
> {};

#include "id.inl"
