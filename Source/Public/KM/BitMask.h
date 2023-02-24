//!
//! @file   KM/BitMask.h
//! @author KanjiMachine
//! @brief  Bit mask template class.
//!

#pragma once

#include "Platform.h"

// C++
#include <cstddef>
#include <cstdint>
#include <functional>
#include <type_traits>

//! Define a bit mask type called T_BITMASKTYPE based on T_ENUMTYPE.
//! This macro defines inline operators that automatically convert T_ENUMTYPE to T_BITMASKTYPE when bitwise operations are performed.
//! Use this macro inside the namespace where T_ENUMTYPE is defined.
//! @note For enums defined inside classes use KM_DEFINE_CLASS_BITMASK_TYPE().
//! @param T_BITMASKTYPE The name of the bit mask type to declare.
//! @param T_ENUMTYPE The name of the enum type that the bit mask type is based on.
#define KM_DEFINE_BITMASK_TYPE(T_BITMASKTYPE, T_ENUMTYPE) \
  KM_DEFINE_BITMASK_TYPE_(T_BITMASKTYPE, T_ENUMTYPE, )

//! Same as KM_DEFINE_BITMASK_TYPE(), but for enums defined in a class scope.
//! @param T_BITMASKTYPE The name of the bit mask type to declare.
//! @param T_ENUMTYPE The name of the enum type that the bit mask type is based on.
#define KM_DEFINE_CLASS_BITMASK_TYPE(T_BITMASKTYPE, T_ENUMTYPE) \
  KM_DEFINE_BITMASK_TYPE_(T_BITMASKTYPE, T_ENUMTYPE, friend)

namespace km
{
//! @brief Bit mask type.
//! @tparam TEnum The enum type that the bit mask type is based on.
template<typename TEnum>
class BitMask
{
public:
  using ValueType = std::underlying_type_t<TEnum>;

public:
  //! @brief Construct a bitmask object holding no flags (zero).
  constexpr BitMask() noexcept;

  //! @brief Construct a bitmask object holding an initial value.
  //! @param t_value The initial value.
  constexpr BitMask(TEnum t_value) noexcept;

  //! @brief Construct a bitmask object holding an initial value.
  //! @param t_value The initial value.
  explicit constexpr BitMask(ValueType t_value) noexcept;

  constexpr BitMask(BitMask const& t_other) noexcept = default;
  constexpr BitMask(BitMask&& t_other) noexcept;

  //! @brief Check if this bit mask value contains at least one of the given flags.
  //! @param t_value The flags to check.
  //! @return true if at least one of the given flags are set; false otherwise.
  constexpr bool HasAny(BitMask t_value) const noexcept;

  //! @brief Check if this bit mask value contains all the given flags.
  //! @param t_value The flags to check.
  //! @return true if all the given flags are set; false otherwise.
  constexpr bool HasAll(BitMask t_value) const noexcept;

  //! @brief Add flags to this bit mask.
  //! @param t_value The flags to set.
  //! @return this.
  constexpr BitMask& Add(BitMask t_value) noexcept;

  //! @brief Remove flags from this bit mask.
  //! @param t_value The flags to unset.
  //! @return this.
  constexpr BitMask& Remove(BitMask t_value) noexcept;

  //! @brief Swap this object with another object.
  //! @param t_other The object to swap with.
  constexpr void Swap(BitMask& t_other) noexcept;

  //! @brief Compute an hash for this object.
  //! @return The hash for this object.
  std::size_t GetHash() const noexcept;

  //! @brief Copy assignment operator.
  constexpr BitMask& operator=(BitMask t_other) noexcept;

  //! @brief Check if this bit mask has the same flags set as another bit mask.
  //! @param t_other The value to compare against.
  //! @return true if the same flags are set; false otherwise.
  constexpr bool operator==(BitMask t_other) const noexcept;

  //! @brief Check if this bit mask has different flags set than another bit mask.
  //! @param t_other The value to compare against.
  //! @return true if different flags are set; false otherwise.
  constexpr bool operator!=(BitMask t_other) const noexcept;

  //! @brief Construct a bit mask corresponding to this bit mask but with all the flags flipped (bitwise NOT).
  //! @return A bit mask value containing the bitwise NOT of this.
  constexpr BitMask operator~() const noexcept;

  //! @brief Construct a bit mask that contains the common flags between this and another bit mask (bitwise AND).
  //! @param t_other The value to combine this bit mask with.
  //! @return A bit mask value containing the bitwise AND between this and t_other.
  constexpr BitMask operator&(BitMask t_other) const noexcept;

  //! @brief Construct a bit mask that contains all the flags set on this or another bit mask (bitwise OR).
  //! @param t_other The value to combine this bit mask with.
  //! @return A bit mask value containing the bitwise OR between this and t_other.
  constexpr BitMask operator|(BitMask t_other) const noexcept;

  //! @brief Construct a bit mask by flipping all the flags in this bit mask that are set on another bit mask (bitwise XOR).
  //! @param t_other The value to combine this bit mask with.
  //! @return A bit mask value containing the bitwise XOR between this and t_other.
  constexpr BitMask operator^(BitMask t_other) const noexcept;

  //! @brief Construct a bit mask that is either this or a default bit mask value, depending on the enable parameter.
  //! @param t_enable Whether to return this or a default bitmask.
  //! @return this if t_enable == true; a default bit mask value otherwise.
  constexpr BitMask operator*(bool t_enable) const noexcept;

  explicit constexpr operator ValueType() const noexcept { return m_value; }
  explicit constexpr operator TEnum() const noexcept { return TEnum{ m_value }; }
  constexpr operator bool() const noexcept { return m_value != 0; }

private:
  ValueType m_value;
};

template<typename TEnum>
constexpr BitMask<TEnum> operator*(bool t_enable, BitMask<TEnum> t_right) noexcept;

//! @brief Swap two bit mask values of the same type.
//! @param t_left The first bit mask value.
//! @param t_right The second bit mask value.
template<typename TEnum>
constexpr void swap(BitMask<TEnum>& t_left, BitMask<TEnum>& t_right) noexcept;

//! @brief Construct an integer with only a specific bit set.
//! @param t_position The position of the bit to set, in range [0, sizeof(int) * CHAR_BIT)
//! @return An integer with only the bit at position t_position set.
constexpr int bit(int t_position) noexcept;

//! @brief Construct a size value with only a specific bit set.
//! @param t_position The position of the bit to set, in range [0, sizeof(std::size_t) * CHAR_BIT)
//! @return A size value with only the bit at position t_position set.
constexpr std::size_t bitsz(int t_position) noexcept;

#if KM_HAS_UINT8
//! @brief Construct an 8-bit integer with only a specific bit set.
//! @param t_position The position of the bit to set, in range [0, sizeof(std::uint8_t) * CHAR_BIT)
//! @return An 8-bit integer with only the bit at position t_position set.
constexpr std::uint8_t bit8(int t_position) noexcept;
#endif

#if KM_HAS_UINT16
//! @brief Construct a 16-bit integer with only a specific bit set.
//! @param t_position The position of the bit to set, in range [0, sizeof(std::uint16_t) * CHAR_BIT)
//! @return A 16-bit integer with only the bit at position t_position set.
constexpr std::uint16_t bit16(int t_position) noexcept;
#endif

#if KM_HAS_UINT32
//! @brief Construct a 32-bit integer with only a specific bit set.
//! @param t_position The position of the bit to set, in range [0, sizeof(std::uint32_t) * CHAR_BIT)
//! @return A 32-bit integer with only the bit at position t_position set.
constexpr std::uint32_t bit32(int t_position) noexcept;
#endif

#if KM_HAS_UINT64
//! @brief Construct a 64-bit integer with only a specific bit set.
//! @param t_position The position of the bit to set, in range [0, sizeof(std::uint64_t) * CHAR_BIT)
//! @return A 64-bit integer with only the bit at position t_position set.
constexpr std::uint64_t bit64(int t_position) noexcept;
#endif
}

//! Specialization of std::hash for km::BitMask.
template<typename TEnum>
struct std::hash<km::BitMask<TEnum>>
{
  std::size_t operator()(km::BitMask<TEnum> t_value) const noexcept { return t_value.GetHash(); }
};

#include "BitMask.inl"
