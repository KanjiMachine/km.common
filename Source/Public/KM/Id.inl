//!
//! @file   KM/Id.inl
//! @author KanjiMachine
//! @brief  Identifier template class.
//!

#pragma once

#include "Id.h"

#include "ConstexprUtils.h"
#include "Hash/Fnv1a.h"

// C++
#include <utility>

namespace km
{
template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr Id<TTagType, KTagValue, TValueType, KInvalidValue>::Id() noexcept :
  Id{ KInvalidValue }
{
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr Id<TTagType, KTagValue, TValueType, KInvalidValue>::Id(TValueType t_value) noexcept :
  m_value{ t_value }
{
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr Id<TTagType, KTagValue, TValueType, KInvalidValue>::Id(Id&& t_other) noexcept :
  m_value{ km::exchange(t_other.m_value, KInvalidValue) }
{
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr Id<TTagType, KTagValue, TValueType, KInvalidValue> Id<TTagType, KTagValue, TValueType, KInvalidValue>::Invalid() noexcept
{
  return {};
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr bool Id<TTagType, KTagValue, TValueType, KInvalidValue>::IsValid() const noexcept
{
  return m_value != KInvalidValue;
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr void Id<TTagType, KTagValue, TValueType, KInvalidValue>::Swap(Id& t_other) noexcept
{
  using std::swap;
  swap(m_value, t_other.m_value);
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
std::size_t Id<TTagType, KTagValue, TValueType, KInvalidValue>::GetHash() const noexcept
{
  return hash::fnv1a<std::size_t>(hash::kObject, m_value);
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr Id<TTagType, KTagValue, TValueType, KInvalidValue>& Id<TTagType, KTagValue, TValueType, KInvalidValue>::operator=(Id t_other) noexcept
{
  m_value = t_other.m_value;
  return *this;
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr bool Id<TTagType, KTagValue, TValueType, KInvalidValue>::operator==(Id t_other) const noexcept
{
  return m_value == t_other.m_value;
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr bool Id<TTagType, KTagValue, TValueType, KInvalidValue>::operator!=(Id t_other) const noexcept
{
  return !operator==(t_other);
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr bool Id<TTagType, KTagValue, TValueType, KInvalidValue>::operator<(Id t_other) const noexcept
{
  return m_value < t_other.m_value;
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr bool Id<TTagType, KTagValue, TValueType, KInvalidValue>::operator<=(Id t_other) const noexcept
{
  return m_value <= t_other.m_value;
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr bool Id<TTagType, KTagValue, TValueType, KInvalidValue>::operator>(Id t_other) const noexcept
{
  return !operator<=(t_other);
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr bool Id<TTagType, KTagValue, TValueType, KInvalidValue>::operator>=(Id t_other) const noexcept
{
  return !operator<(t_other);
}

template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr void swap(Id<TTagType, KTagValue, TValueType, KInvalidValue>& t_left, Id<TTagType, KTagValue, TValueType, KInvalidValue>& t_right) noexcept
{
  t_left.Swap(t_right);
}
}
