//!
//! \file   km/endian.h
//! \author KanjiMachine
//! \brief  Types and functions related to byte order (endianness).
//!

#pragma once

// C++
#include <cstddef>
#include <type_traits>

namespace km
{

//! \brief Machine endian-ness.
//! \details It determines the order of bytes (least significant to most significant) for multi-byte values.
//! \note It's a replacement for std::endian, which is available starting from C++20.
enum class endian
{
	//! \brief Little-endian.
	little,
	//! \brief Big-endian.
	big,
	//! \brief Native endianness. It's either big, little or an entirely different value.
	native
#if KM_ENDIAN == 1
	= little
#elif KM_ENDIAN == 2
	= big
#endif
};

//! \brief Swaps the bytes in an object.
//! \details This function participates in overload resolution only if T is an integral type.
//! \note It's a replacement for std::byteswap(), which is available starting from C++23.
//! \param t_value The value.
//! \return t_value with bytes swapped.
template<typename T, std::enable_if_t<std::is_integral_v<T>>* = nullptr>
constexpr T byteswap(T t_value) noexcept;

}

#include "endian.inl"
