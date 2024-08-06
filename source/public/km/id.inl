//!
//! \file   km/id.inl
//! \author KanjiMachine
//! \brief  identifier template class.
//!

#pragma once

#include "id.h"

// C++
#include <utility>

#include "constexpr_utils.h"

namespace km
{

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr id<TagType, TagValue, ValueType, InvalidValue>::id() noexcept :
	id{ InvalidValue }
{
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr id<TagType, TagValue, ValueType, InvalidValue>::id(value_type t_value) noexcept :
	m_value{ t_value }
{
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr id<TagType, TagValue, ValueType, InvalidValue>::id(id&& t_other) noexcept :
	m_value{ km::exchange(t_other.m_value, InvalidValue) }
{
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr id<TagType, TagValue, ValueType, InvalidValue> id<TagType, TagValue, ValueType, InvalidValue>::invalid() noexcept
{
	return {};
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr bool id<TagType, TagValue, ValueType, InvalidValue>::is_valid() const noexcept
{
	return m_value != InvalidValue;
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr typename id<TagType, TagValue, ValueType, InvalidValue>::value_type id<TagType, TagValue, ValueType, InvalidValue>::get_value() const noexcept
{
	return m_value;
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
void id<TagType, TagValue, ValueType, InvalidValue>::swap(id& t_other) noexcept
{
	using std::swap;
	swap(m_value, t_other.m_value);
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>*>
constexpr void id<TagType, TagValue, ValueType, InvalidValue>::hash(Hash& t_hash) const noexcept
{
	hashing::process(t_hash, hashing::object, m_value);
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr id<TagType, TagValue, ValueType, InvalidValue>& id<TagType, TagValue, ValueType, InvalidValue>::operator=(id t_other) noexcept
{
	m_value = t_other.m_value;
	return *this;
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr bool id<TagType, TagValue, ValueType, InvalidValue>::operator==(id t_other) const noexcept
{
	return m_value == t_other.m_value;
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr bool id<TagType, TagValue, ValueType, InvalidValue>::operator!=(id t_other) const noexcept
{
	return !operator==(t_other);
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr bool id<TagType, TagValue, ValueType, InvalidValue>::operator<(id t_other) const noexcept
{
	return m_value < t_other.m_value;
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr bool id<TagType, TagValue, ValueType, InvalidValue>::operator<=(id t_other) const noexcept
{
	return m_value <= t_other.m_value;
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr bool id<TagType, TagValue, ValueType, InvalidValue>::operator>(id t_other) const noexcept
{
	return !operator<=(t_other);
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
constexpr bool id<TagType, TagValue, ValueType, InvalidValue>::operator>=(id t_other) const noexcept
{
	return !operator<(t_other);
}

template<typename TagType, TagType TagValue, typename ValueType, ValueType InvalidValue>
void swap(id<TagType, TagValue, ValueType, InvalidValue>& t_left, id<TagType, TagValue, ValueType, InvalidValue>& t_right) noexcept
{
	t_left.swap(t_right);
}

}
