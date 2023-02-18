//!
//! @file   KM/Endian.inl
//! @author KanjiMachine
//! @brief  Collection of constexpr utility functions.
//!

#pragma once

#include "Endian.h"

#include "Platform.h"

// C++
#include <climits>
#include <cstdint>
#include <cstring>

namespace km
{
namespace detail_Endian
{
template<typename T, int ...KIndices>
constexpr T byteSwap(T t_value, std::integer_sequence<int, KIndices...>) noexcept
{
  // Get the i-th byte of t_value and shift it left by (sizeof(T) - 1 - i) bytes, with i in range [0..sizeof(T)-1].
  // With optimizations enabled, this is usually reduced to a single CPU instruction where supported (e.g. bswap/rol on x86).
  return ((((t_value >> (KIndices * CHAR_BIT)) & (unsigned char)(-1)) << ((sizeof(T) - 1 - KIndices) * CHAR_BIT)) | ...);
}
}

template<typename T, typename>
constexpr T byteswap(T t_value) noexcept
{
  return detail_Endian::byteSwap(t_value, std::make_integer_sequence<int, sizeof(T)>{});
}

#if KM_HAS_UINT8
static_assert(byteswap<std::uint8_t>(UINT8_C(0x01)) == UINT8_C(0x01), "Wrong implementation for km::byteswap<std::uint8_t>().");
#endif

#if KM_HAS_UINT16
static_assert(byteswap<std::uint16_t>(UINT16_C(0x0102)) == UINT16_C(0x0201), "Wrong implementation for km::byteswap<std::uint16_t>().");
#endif

#if KM_HAS_UINT32
static_assert(byteswap<std::uint32_t>(UINT32_C(0x01020304)) == UINT32_C(0x04030201), "Wrong implementation for km::byteswap<std::uint32_t>().");
#endif

#if KM_HAS_UINT64
static_assert(byteswap<std::uint64_t>(UINT64_C(0x0102030405060708)) == UINT64_C(0x0807060504030201), "Wrong implementation for km::byteswap<std::uint64_t>().");
#endif

template<typename T, typename>
inline void byteArrayToNumber(std::byte const* t_pBytes, T& t_value, Endian t_endian) noexcept
{
  // Make the static_assert() dependent on the template parameter; it will be evaluated only when the function template is actually used.
  static_assert(std::is_same_v<T, T> && ((Endian::Native == Endian::Little) || (Endian::Native == Endian::Big)), "Native endianness must be either Little or Big. Other values are not supported.");

  std::memcpy(&t_value, t_pBytes, sizeof(T));
  if (t_endian != Endian::Native)
  {
    // Swap bytes to match native endianness.
    t_value = byteswap(t_value);
  }
}

template<typename T, typename Enable>
inline void numberToByteArray(T t_value, std::byte* t_pBytes, Endian t_endian) noexcept
{
  // Make the static_assert() dependent on the template parameter; it will be evaluated only when the function template is actually used.
  static_assert(std::is_same_v<T, T> && ((Endian::Native == Endian::Little) || (Endian::Native == Endian::Big)), "Native endianness must be either Little or Big. Other values are not supported.");

  if (t_endian != Endian::Native)
  {
    // Swap bytes before copying to byte array.
    t_value = byteswap(t_value);
  }
  std::memcpy(t_pBytes, &t_value, sizeof(T));
}
}
