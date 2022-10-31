//!
//! @file   KM/Endian.inl
//! @author KanjiMachine
//! @brief  Collection of constexpr utility functions.
//!

#pragma once

// C++
#include <climits>
#include <cstring>
#include <type_traits>
#include <utility>

namespace km
{
namespace detail
{
template<typename T, int ...Indices>
inline constexpr T byteSwap(T t_value, std::integer_sequence<int, Indices...>) noexcept
{
  // Get the i-th byte of t_value and shift it left by (sizeof(T) - 1 - i) bytes, with i in range [0..sizeof(T)-1].
  // With optimizations enabled, this is usually reduced to a single CPU instruction where supported (e.g. bswap/rol on x86).
  return ((((t_value >> (Indices * CHAR_BIT)) & (unsigned char)(-1)) << ((sizeof(T) - 1 - Indices) * CHAR_BIT)) | ...);
}
}

template<typename T, typename U>
inline constexpr T byteSwap(T t_value) noexcept
{
  return detail::byteSwap(t_value, std::make_integer_sequence<int, sizeof(T)>{});
}

static_assert(byteSwap<uint8_t>(UINT8_C(0x01)) == UINT8_C(0x01), "Wrong implementation for km::ByteSwap<uint8_t>().");
static_assert(byteSwap<uint16_t>(UINT16_C(0x0102)) == UINT16_C(0x0201), "Wrong implementation for km::ByteSwap<uint16_t>().");
static_assert(byteSwap<uint32_t>(UINT32_C(0x01020304)) == UINT32_C(0x04030201), "Wrong implementation for km::ByteSwap<uint32_t>().");
static_assert(byteSwap<uint64_t>(UINT64_C(0x0102030405060708)) == UINT64_C(0x0807060504030201), "Wrong implementation for km::ByteSwap<uint64_t>().");

template<typename T, typename Enable>
inline T byteArrayToNumber(const uint8_t* t_pArray, Endian t_endian) noexcept
{
  // Make the static_assert() dependent on the template parameter; it will be evaluated only when the function template is actually used.
  static_assert(std::is_same_v<T, T> && ((Endian::Native == Endian::Little) || (Endian::Native == Endian::Big)), "Native endianness must be either Little or Big. Other values are not supported.");

  T value;
  std::memcpy(reinterpret_cast<char*>(&value), t_pArray, sizeof(T));
  if (t_endian != Endian::Native)
  {
    // Swap endianness.
    value = byteSwap(value);
  }

  return value;
}

template<typename T, typename Enable>
inline void numberToByteArray(T t_value, uint8_t* t_pOutArray, Endian t_endian) noexcept
{
  // Make the static_assert() dependent on the template parameter; it will be evaluated only when the function template is actually used.
  static_assert(std::is_same_v<T, T> && ((Endian::Native == Endian::Little) || (Endian::Native == Endian::Big)), "Native endianness must be either Little or Big. Other values are not supported.");

  if (t_endian != Endian::Native)
  {
    // Swap endianness.
    t_value = byteSwap(t_value);
  }
  std::memcpy(t_pOutArray, reinterpret_cast<const char*>(&t_value), sizeof(T));
}
}
