//!
//! @file   km/endian.inl
//! @author KanjiMachine
//! @brief  Collection of constexpr utility functions.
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
constexpr T byteswap(T t_value, std::integer_sequence<int, Indices...>) noexcept
{
	// Get the i-th byte of t_value and shift it left by (sizeof(T) - 1 - i) bytes, with i in range [0..sizeof(T)-1].
	// With optimizations enabled, this is usually reduced to a single CPU instruction where supported (e.g. bswap/rol on x86).
	return ((((t_value >> (Indices * CHAR_BIT)) & (unsigned char)(-1)) << ((sizeof(T) - 1 - Indices) * CHAR_BIT)) | ...);
}

}

template<typename T, typename>
constexpr T byteswap(T t_value) noexcept
{
	return detail_endian::byteswap(t_value, std::make_integer_sequence<int, sizeof(T)>{});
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
void byte_array_to_number(std::byte const* t_bytes, T& t_value, endian t_endian) noexcept
{
	// Make the static_assert() dependent on the template parameter; it will be evaluated only when the function template is actually used.
	static_assert(std::is_same_v<T, T> && ((endian::native == endian::little) || (endian::native == endian::big)), "Native endianness must be either little or big. Other values are not supported.");

	std::memcpy(&t_value, t_bytes, sizeof(T));
	if (t_endian != endian::native)
	{
		// Swap bytes to match native endianness.
		t_value = byteswap(t_value);
	}
}

template<typename T, typename>
void number_to_byte_array(T t_value, std::byte* t_bytes, endian t_endian) noexcept
{
	// Make the static_assert() dependent on the template parameter; it will be evaluated only when the function template is actually used.
	static_assert(std::is_same_v<T, T> && ((endian::native == endian::little) || (endian::native == endian::big)), "Native endianness must be either little or big. Other values are not supported.");

	if (t_endian != endian::native)
	{
		// Swap bytes before copying to byte array.
		t_value = byteswap(t_value);
	}
	std::memcpy(t_bytes, &t_value, sizeof(T));
}

}
