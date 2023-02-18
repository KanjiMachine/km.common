//!
//! @file   KM/Endian.h
//! @author KanjiMachine
//! @brief  Types and functions related to byte order (endianness).
//!

#pragma once

// C++
#include <cstddef>
#include <type_traits>

namespace km
{
//! Enum class for endianness.
//! It's a replacement for std::endian, which is available starting from C++20.
enum class Endian
{
  Little, //!< Little-endian.
  Big,    //!< Big-endian.
  Native  //!< Native endianness (either big, little or an entirely different value).
#if KM_ENDIAN == 1
  = Little
#elif KM_ENDIAN == 2
  = Big
#endif
};

//! Swaps the bytes in t_value.
//! This function participates in overload resolution only if T is an integral type.
//! It's a replacement for std::byteswap(), which is available starting from C++23.
//! @param t_value The value.
//! @return t_value with bytes swapped.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr T byteswap(T t_value) noexcept;

//! Converts a byte array to a value of type T.
//! This function participates in overload resolution only if T is an unsigned integral type.
//! This function is not constexpr because it's implemented via std::memcpy().
//! @param t_pBytes The byte array to convert from.
//! @param t_value Output parameter that will store the converted value.
//! @param t_endian The order of bytes in t_pBytes.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T> && std::is_unsigned_v<T>>>
void byteArrayToNumber(std::byte const* t_pBytes, T& t_value, Endian t_endian = Endian::Native) noexcept;

//! Converts a value of type T to a byte array.
//! This function participates in overload resolution only if T is an unsigned integral type.
//! This function is not constexpr because it's implemented via std::memcpy().
//! @param t_value The value to convert.
//! @param t_pBytes The byte array where the conversion's result will be stored, according to t_endian.
//! @param t_endian The order of bytes in t_pBytes.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T> && std::is_unsigned_v<T>>>
void numberToByteArray(T t_value, std::byte* t_pBytes, Endian t_endian = Endian::Native) noexcept;
}

#include "Endian.inl"
