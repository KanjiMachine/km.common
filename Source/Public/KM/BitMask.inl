//!
//! @file   KM/BitMask.inl
//! @author KanjiMachine
//! @brief  Bit mask template class.
//!

#pragma once

#include "BitMask.h"

// C++
#include <cstddef>
#include <cstdint>
#include <functional>
#include <type_traits>

#define KM_DEFINE_BITMASK_TYPE_(T_BITMASKTYPE, T_ENUMTYPE, T_FRIENDDECL) \
  using T_BITMASKTYPE = ::km::BitMask<T_ENUMTYPE>; \
  T_FRIENDDECL constexpr T_BITMASKTYPE operator&(T_ENUMTYPE t_left, T_ENUMTYPE t_right) { return T_BITMASKTYPE{ t_left } & t_right; } \
  T_FRIENDDECL constexpr T_BITMASKTYPE operator|(T_ENUMTYPE t_left, T_ENUMTYPE t_right) { return T_BITMASKTYPE{ t_left } | t_right; } \
  T_FRIENDDECL constexpr T_BITMASKTYPE operator^(T_ENUMTYPE t_left, T_ENUMTYPE t_right) { return T_BITMASKTYPE{ t_left } ^ t_right; } \
  T_FRIENDDECL constexpr T_BITMASKTYPE operator*(T_ENUMTYPE t_value, bool t_enable) { return t_enable ? T_BITMASKTYPE{ t_value } : T_BITMASKTYPE{}; } \
  T_FRIENDDECL constexpr T_BITMASKTYPE operator*(bool t_enable, T_ENUMTYPE t_value) { return t_value * t_enable; } \
  T_FRIENDDECL constexpr T_BITMASKTYPE operator~(T_ENUMTYPE t_value) { return ~T_BITMASKTYPE{ t_value }; }

namespace km
{
template<typename TEnum>
constexpr BitMask<TEnum>::BitMask() :
  BitMask(ValueType{})
{
}

template<typename TEnum>
constexpr BitMask<TEnum>::BitMask(TEnum t_value) :
  BitMask(ValueType{ t_value })
{
}

template<typename TEnum>
constexpr BitMask<TEnum>::BitMask(ValueType t_value) :
  m_value(t_value)
{
}

template<typename TEnum>
constexpr bool BitMask<TEnum>::HasAny(BitMask t_value) const
{
  return (ValueType{ t_value } & m_value) != 0;
}

template<typename TEnum>
constexpr bool BitMask<TEnum>::HasAll(BitMask t_value) const
{
  return (ValueType{ t_value } & m_value) == ValueType{ t_value };
}

template<typename TEnum>
BitMask<TEnum>& BitMask<TEnum>::Add(BitMask t_value)
{
  m_value |= t_value.m_value;
  return *this;
}

template<typename TEnum>
BitMask<TEnum>& BitMask<TEnum>::Remove(BitMask t_value)
{
  m_value &= ~t_value.m_value;
  return *this;
}

template<typename TEnum>
std::size_t BitMask<TEnum>::GetHash() const noexcept
{
  return std::hash<ValueType>{}(m_value);
}

template<typename TEnum>
constexpr bool BitMask<TEnum>::operator==(BitMask t_other) const
{
  return (m_value == t_other.m_value);
}

template<typename TEnum>
constexpr bool BitMask<TEnum>::operator!=(BitMask t_other) const
{
  return !operator==(t_other);
}

template<typename TEnum>
constexpr BitMask<TEnum> BitMask<TEnum>::operator~() const
{
  return BitMask{ ~m_value };
}

template<typename TEnum>
constexpr BitMask<TEnum> BitMask<TEnum>::operator&(BitMask t_other) const
{
  return BitMask{ m_value & t_other.m_value };
}

template<typename TEnum>
constexpr BitMask<TEnum> BitMask<TEnum>::operator|(BitMask t_other) const
{
  return BitMask{ m_value | t_other.m_value };
}

template<typename TEnum>
constexpr BitMask<TEnum> BitMask<TEnum>::operator^(BitMask t_other) const
{
  return BitMask{ m_value ^ t_other.m_value };
}

template<typename TEnum>
constexpr BitMask<TEnum> BitMask<TEnum>::operator*(bool t_enable) const
{
  return t_enable ? *this : BitMask{};
}

template<typename TEnum>
constexpr BitMask<TEnum> operator*(bool t_enable, BitMask<TEnum> t_value)
{
  return t_value * t_enable;
}

constexpr int bit(int t_position)
{
  return 1 << t_position;
}

constexpr std::size_t bitsz(int t_position)
{
  return std::size_t{ 1 } << t_position;
}

#if KM_HAS_UINT8
constexpr std::uint8_t bit8(int t_position)
{
  return UINT8_C(1) << t_position;
}
#endif

#if KM_HAS_UINT16
constexpr std::uint16_t bit16(int t_position)
{
  return UINT16_C(1) << t_position;
}
#endif

#if KM_HAS_UINT32
constexpr std::uint32_t bit32(int t_position)
{
  return UINT32_C(1) << t_position;
}
#endif

#if KM_HAS_UINT64
constexpr std::uint64_t bit64(int t_position)
{
  return UINT64_C(1) << t_position;
}
#endif
}
