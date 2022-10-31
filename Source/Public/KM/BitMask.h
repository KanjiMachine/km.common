//!
//! @file   KM/BitMask.h
//! @author KanjiMachine
//! @brief  Bit mask template class.
//!

#pragma once

// C++
#include <cstddef>
#include <cstdint>
#include <functional>
#include <type_traits>

//! Define a bit mask type called bitMaskType based on enumType.
//! This macro defines inline operators that automatically convert enumType to bitMaskType when bitwise operations are performed.
//! Use this macro inside the namespace where enumType is defined.
//! For enums defined inside classes use KM_DEFINE_CLASS_BITMASK_TYPE().
#define KM_DEFINE_BITMASK_TYPE(bitMaskType, enumType) \
  using bitMaskType = ::km::BitMask<enumType>; \
  inline constexpr bitMaskType operator&(enumType t_left, enumType t_right) { return bitMaskType(t_left) & t_right; } \
  inline constexpr bitMaskType operator|(enumType t_left, enumType t_right) { return bitMaskType(t_left) | t_right; } \
  inline constexpr bitMaskType operator^(enumType t_left, enumType t_right) { return bitMaskType(t_left) ^ t_right; } \
  inline constexpr bitMaskType operator*(enumType t_left, bool t_enable) { return t_enable ? bitMaskType(t_left) : bitMaskType(); } \
  inline constexpr bitMaskType operator*(bool t_enable, enumType t_right) { return t_right * t_enable; } \
  inline constexpr bitMaskType operator~(enumType t_value) { return ~bitMaskType(t_value); }

//! Same as KM_DEFINE_BITMASK_TYPE(), but for enums defined in a class scope.
#define KM_DEFINE_CLASS_BITMASK_TYPE(bitMaskType, enumType) \
  using bitMaskType = ::km::BitMask<enumType>; \
  friend inline constexpr bitMaskType operator&(enumType t_left, enumType t_right) { return bitMaskType(t_left) & t_right; } \
  friend inline constexpr bitMaskType operator|(enumType t_left, enumType t_right) { return bitMaskType(t_left) | t_right; } \
  friend inline constexpr bitMaskType operator^(enumType t_left, enumType t_right) { return bitMaskType(t_left) ^ t_right; } \
  friend inline constexpr bitMaskType operator*(enumType t_left, bool t_enable) { return t_enable ? bitMaskType(t_left) : bitMaskType(); } \
  friend inline constexpr bitMaskType operator*(bool t_enable, enumType t_right) { return t_right * t_enable; } \
  friend inline constexpr bitMaskType operator~(enumType t_value) { return ~bitMaskType(t_value); }

namespace km
{
inline constexpr int bit(int t_position) { return 1 << t_position; }
inline constexpr uint8_t bit8(int t_position) { return UINT8_C(1) << t_position; }
inline constexpr uint16_t bit16(int t_position) { return UINT16_C(1) << t_position; }
inline constexpr uint32_t bit32(int t_position) { return UINT32_C(1) << t_position; }
inline constexpr uint64_t bit64(int t_position) { return UINT64_C(1) << t_position; }
inline constexpr size_t bitsz(size_t t_position) { return size_t(1) << t_position; }

template<typename EnumType>
class BitMask
{
public:
  using ValueType = std::underlying_type_t<EnumType>;

public:
  constexpr BitMask();
  constexpr BitMask(EnumType t_value);
  explicit constexpr BitMask(ValueType t_value);

  explicit constexpr operator ValueType() const { return m_value; }
  constexpr operator bool() const { return (m_value != 0); }

  constexpr bool operator==(BitMask t_other) const { return (m_value == t_other.m_value); }
  constexpr BitMask operator&(BitMask t_other) const { return BitMask(m_value & ValueType(t_other.m_value)); }
  constexpr BitMask operator|(BitMask t_other) const { return BitMask(m_value | ValueType(t_other.m_value)); }
  constexpr BitMask operator^(BitMask t_other) const { return BitMask(m_value ^ ValueType(t_other.m_value)); }
  constexpr BitMask operator*(bool t_enable) const { return t_enable ? *this : BitMask(); }
  constexpr BitMask operator~() const { return BitMask(~m_value); }

  constexpr bool HasAny(BitMask t_value) const { return (ValueType(t_value) & m_value) != 0; }
  constexpr bool HasAll(BitMask t_value) const { return (ValueType(t_value) & m_value) == ValueType(t_value); }
  BitMask& Add(BitMask t_value);
  BitMask& Remove(BitMask t_value);

  std::size_t GetHash() const noexcept { return std::hash<ValueType>{}(m_value); }

private:
  ValueType m_value;
};

template<typename EnumType>
constexpr BitMask<EnumType>::BitMask() :
  BitMask(ValueType{})
{
}

template<typename EnumType>
constexpr BitMask<EnumType>::BitMask(EnumType t_value) :
  BitMask(ValueType(t_value))
{
}

template<typename EnumType>
constexpr BitMask<EnumType>::BitMask(ValueType t_value) :
  m_value(t_value)
{
}

template<typename EnumType>
BitMask<EnumType>& BitMask<EnumType>::Add(BitMask t_value)
{
  m_value |= t_value.m_value;
  return *this;
}

template<typename EnumType>
BitMask<EnumType>& BitMask<EnumType>::Remove(BitMask t_value)
{
  m_value &= ~t_value.m_value;
  return *this;
}

template<typename EnumType>
constexpr BitMask<EnumType> operator*(bool t_enable, BitMask<EnumType> t_right)
{
  return t_right * t_enable;
}
}

//! Specialization of std::hash for km::BitMask.
template<typename TEnum>
struct std::hash<km::BitMask<TEnum>>
{
  std::size_t operator()(km::BitMask<TEnum> const& t_value) const noexcept { return t_value.GetHash(); }
};
