//!
//! @file   BitMask.h
//! @author KanjiMachine
//! @brief  Bit mask template class.
//!

#pragma once

// C++
#include <cstdint>
#include <type_traits>

//! Macro that evaluates to an int with the bit at position set.
#define KM_BIT(position) (1 << (position))

//! Define a bit mask type called bitMaskType based on enumType.
//! This macro defines inline operators that automatically convert enumType to bitMaskType when bitwise operations are performed.
//! Use this macro inside the namespace where enumType is defined.
//! For enums defined inside classes use KM_DEFINE_INNER_FLAGS_TYPE().
#define KM_DEFINE_BITMASK_TYPE(bitMaskType, enumType) \
  using bitMaskType = ::km::BitMask<enumType>; \
  inline constexpr bitMaskType operator&(enumType t_left, enumType t_right) { return bitMaskType(t_left) & t_right; } \
  inline constexpr bitMaskType operator|(enumType t_left, enumType t_right) { return bitMaskType(t_left) | t_right; } \
  inline constexpr bitMaskType operator^(enumType t_left, enumType t_right) { return bitMaskType(t_left) ^ t_right; } \
  inline constexpr bitMaskType operator~(enumType t_value) { return ~bitMaskType(t_value); }

//! Same as KM_DEFINE_BITMASK_TYPE(), but for enums defined in a class scope.
#define KM_DEFINE_INNER_BITMASK_TYPE(bitMaskType, enumType) \
  using bitMaskType = ::km::BitMask<enumType>; \
  friend inline constexpr bitMaskType operator&(enumType t_left, enumType t_right) { return bitMaskType(t_left) & t_right; } \
  friend inline constexpr bitMaskType operator|(enumType t_left, enumType t_right) { return bitMaskType(t_left) | t_right; } \
  friend inline constexpr bitMaskType operator^(enumType t_left, enumType t_right) { return bitMaskType(t_left) ^ t_right; } \
  friend inline constexpr bitMaskType operator~(enumType t_value) { return ~bitMaskType(t_value); }

namespace km
{
inline constexpr uint8_t bit8(int t_position) { return uint8_t(1) << t_position;}
inline constexpr uint16_t bit16(int t_position) { return uint16_t(1) << t_position;}
inline constexpr uint32_t bit32(int t_position) { return uint32_t(1) << t_position; }
inline constexpr uint64_t bit64(int t_position) { return uint64_t(1) << t_position;}

template<typename EnumType>
class BitMask
{
public:
  using ValueType = std::underlying_type_t<EnumType>;

public:
  constexpr BitMask(EnumType t_value);
  explicit constexpr BitMask(ValueType t_value);

  explicit constexpr operator ValueType() const { return m_value; }
  constexpr operator bool() const { return (m_value != 0); }

  constexpr bool operator==(BitMask t_other) const { return (m_value == t_other.m_value); }
  constexpr BitMask operator&(BitMask t_other) const { return BitMask(m_value & ValueType(t_other.m_value)); }
  constexpr BitMask operator|(BitMask t_other) const { return BitMask(m_value | ValueType(t_other.m_value)); }
  constexpr BitMask operator^(BitMask t_other) const { return BitMask(m_value ^ ValueType(t_other.m_value)); }
  constexpr BitMask operator~() const { return BitMask(~m_value); }

  constexpr bool Any(BitMask t_value) const { return ValueType(t_value) & m_value; }
  constexpr bool All(BitMask t_value) const { return (ValueType(t_value) & m_value) == ValueType(t_value); }
  BitMask& Add(BitMask t_value);
  BitMask& Remove(BitMask t_value);

private:
  ValueType m_value;
};

template<typename EnumType>
inline constexpr BitMask<EnumType>::BitMask(EnumType t_value) :
  m_value(ValueType(t_value))
{
}

template<typename EnumType>
constexpr BitMask<EnumType>::BitMask(ValueType t_value) :
  m_value(t_value)
{
}

template<typename EnumType>
inline BitMask<EnumType>& BitMask<EnumType>::Add(BitMask t_value)
{
  m_value |= t_value.m_value;
  return *this;
}

template<typename EnumType>
inline BitMask<EnumType>& BitMask<EnumType>::Remove(BitMask t_value)
{
  m_value &= ~t_value.m_value;
  return *this;
}
}
