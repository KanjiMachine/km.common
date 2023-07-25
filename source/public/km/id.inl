//!
//! @file   km/id.inl
//! @author KanjiMachine
//! @brief  identifier template class.
//!

#pragma once

#include "id.h"

// C++
#include <utility>

#include "constexpr_utils.h"
#include "hash/fnv1a.h"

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
std::size_t id<TagType, TagValue, ValueType, InvalidValue>::get_hash() const noexcept
{
	return hash::compute_fnv1a<std::size_t>(hash::object, m_value);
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
