//!
//! @file   km/constexpr_utils.h
//! @author KanjiMachine
//! @brief  Collection of constexpr utility functions.
//!

#pragma once

// C++
#include <cstddef>
#include <cstdint>
#include <string>
#include <type_traits>

#include "traits.h"

namespace km
{

//! @brief Constexpr variant of std::strcmp that works with every char type.
//! @param t_left The first string.
//! @param t_right The second string.
//! @return 0 if the two strings are equal, or the difference (as unsigned char) between the first char that differs in the first and second string.
template<typename T, typename = std::enable_if_t<traits::is_char_type_v<T>>>
constexpr int strcmp(T const* t_left, T const* t_right) noexcept;

//! @brief Constexpr variant of std::strncmp that works with every char type.
//! @param t_left The first string.
//! @param t_right The second string.
//! @param t_max_length The maximum amount of characters to compare.
//! @return 0 if the two strings are equal, or the difference (as unsigned char) between the first char that differs in the first and second string.
template<typename T, typename = std::enable_if_t<traits::is_char_type_v<T>>>
constexpr int strncmp(T const* t_left, T const* t_right, std::size_t t_max_length) noexcept;

//! @brief Constexpr variant of strcasecmp (case-insensitive strcmp, POSIX standard).
//! @param t_left The first string.
//! @param t_right The second string.
//! @return 0 if the two strings are equal (case-insensitive), or the difference (as unsigned char) between the first char that differs in the first and second string.
constexpr int strcasecmp(char const* t_left, char const* t_right) noexcept;

//! @brief Constexpr variant of strncasecmp (case-insensitive strncmp, POSIX standard).
//! @param t_left The first string.
//! @param t_right The second string.
//! @param t_max_length The maximum amount of characters to compare.
//! @return 0 if the two strings are equal (case-insensitive), or the difference (as unsigned char) between the first char that differs in the first and second string.
constexpr int strncasecmp(char const* t_left, char const* t_right, std::size_t t_max_length) noexcept;

//! @brief Constexpr variant of std::strlen that works with every char type.
//! @param t_string The string.
//! @return The length of t_string.
template<typename T, typename = std::enable_if_t<traits::is_char_type_v<T>>>
constexpr std::size_t strlen(T const* t_string) noexcept;

//! @brief Constexpr variant of std::strnlen that works with every char type.
//! @param t_string The string.
//! @param t_max_length The string's maximum length.
//! @return The length of t_string or t_max_length if the string is not null-terminated.
template<typename T, typename = std::enable_if_t<traits::is_char_type_v<T>>>
constexpr std::size_t strnlen(T const* t_string, std::size_t t_max_length) noexcept;

//! @brief Locale-independent constexpr variant of std::isspace.
//! @param t_ch The char to check (char only).
//! @return A non-zero value if t_ch is a whitespace character, 0 otherwise.
constexpr int isspace(int t_ch) noexcept;

//! @brief Locale-independent constexpr variant of std::toupper.
//! @param t_ch The char to convert (char only).
//! @return The uppercase variant of t_ch.
constexpr int toupper(int t_ch) noexcept;

//! @brief Locale-independent constexpr variant of std::tolower.
//! @param t_ch The char to convert (char only).
//! @return The lowercase variant of t_ch.
constexpr int tolower(int t_ch) noexcept;

//! @brief Constexpr variant of std::exchange.
//! std::exchange becomes constexpr in C++20.
//! @param t_object The object to assign.
//! @param t_new_value The new value to assign to t_object.
//! @return The old value of t_object.
template<typename T, typename U = T>
constexpr T exchange(T& t_object, U&& t_new_value) noexcept(std::conjunction_v<std::is_nothrow_move_constructible<T>, std::is_nothrow_assignable<T&, U>>);

//! @brief Compute the size of a C-style array.
//! @param t_array The array.
//! @return The array's size.
template<typename T, std::size_t Size>
constexpr std::size_t array_size(T const (&t_array)[Size]) noexcept;

//! @brief Compute the sum of all the elements in a C-style array.
//! @param t_array The array.
//! @return The sum of the array's elements.
template<typename T, std::size_t Size>
constexpr T array_sum(T const (&t_array)[Size]) noexcept;

//! @brief Performs an euclidean division. It behaves differently than the builtin operator / with a negative dividend.
//! @param t_a The dividend.
//! @param t_b The divisor.
//! @return The result of the euclidean division between t_a and t_b.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr T euclidean_div(T t_a, T t_b) noexcept;

//! @brief Computes the rest of an euclidean division. It behaves differently than the builtin operator % with a negative dividend, as the result is always positive.
//! @param t_a The dividend.
//! @param t_b The divisor.
//! @return The rest of the euclidean division between t_a and t_b.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr T euclidean_mod(T t_a, T t_b) noexcept;

//! @brief Check if a number is a power of 2 or not.
//! @param t_value The numeric value to check.
//! @return true if it's a power of 2; false otherwise.
template<typename T, typename = std::enable_if_t<std::is_unsigned_v<T>>>
constexpr bool is_power_of_2(T t_value) noexcept;

//! @brief Convert an unsigned number to a signed one by re-interpreting its bit representation.
//! This function acts as a replacement for std::bit_cast<> (C++20) with integer numbers from unsigned to signed.
//! @param t_value The unsigned value to convert.
//! @return t_value reinterpreted as signed value.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T> && std::is_unsigned_v<T>>>
constexpr std::make_signed_t<T> as_signed(T t_value) noexcept;

//! @brief Convert a signed number to an unsigned one by re-interpreting its bit representation.
//! This function acts as a replacement for std::bit_cast<> (C++20) with integer numbers from signed to unsigned.
//! @param t_value The signed value to convert.
//! @return t_value reinterpreted as unsigned value.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T> && std::is_unsigned_v<T>>>
constexpr std::make_unsigned_t<T> as_unsigned(T t_value) noexcept;

//! @brief Convert a signed value with Bits bits to a signed value of type T by extending its sign bit.
//! It's required that (sizeof(T) * CHAR_BIT) > Bits, and also that all the unused bits of t_value are set to 0.
//! @tparam Bits The amount of bits of the input value.
//! @param t_value The Bits-bits signed value to convert.
//! @return t_value as a signed value of type T.
template<std::size_t Bits, typename T, typename = std::enable_if_t<std::is_integral_v<T> && std::is_signed_v<T>>>
constexpr T from_signed_with_bits(T t_value) noexcept;

//! @brief Converts a char containing an hexadecimal digit (case insensitive) to its corresponding value (e.g. 'A' -> 0xA).
//! @param t_digit The char.
//! @return The corresponding value, or -1 if t_digit isn't a valid hex digit.
constexpr int hex_digit_to_int(char t_digit) noexcept;

//! @brief Converts an hex digit to its string representation, using lower-case characters (e.g. 0xA -> 'a').
//! @param t_digit The digit.
//! @return The corresponding char, or \0 if t_digit isn't a valid hex digit.
constexpr char hex_digit_to_char(int t_digit) noexcept;

}

#include "constexpr_utils.inl"
