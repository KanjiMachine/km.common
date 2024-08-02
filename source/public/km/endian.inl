//!
//! \file   km/endian.inl
//! \author KanjiMachine
//! \brief  Collection of constexpr utility functions.
//!

#pragma once

#include "endian.h"

// C++
#include <climits>
#include <cstdint>
#include <cstring>

#include "platform.h"

namespace km
{

namespace detail_endian
{

template<typename T, int ...Indices>
constexpr T _byteswap(T t_value, std::integer_sequence<int, Indices...>) noexcept
{
	// Get the i-th byte of t_value and shift it left by (sizeof(T) - 1 - i) bytes, with i in range [0..sizeof(T)-1].
	// With optimizations enabled, this is usually reduced to a single CPU instruction where supported (e.g. bswap/rol on x86).
	return ((((t_value >> (Indices * CHAR_BIT)) & (unsigned char)(-1)) << ((sizeof(T) - 1 - Indices) * CHAR_BIT)) | ...);
}

}

template<typename T, std::enable_if_t<std::is_integral_v<T>>*>
constexpr T byteswap(T t_value) noexcept
{
	return detail_endian::_byteswap(t_value, std::make_integer_sequence<int, sizeof(T)>{});
}

#if !KM_COMMON_DISABLE_COMPILE_TIME_TESTS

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

#endif

}
