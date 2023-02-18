//!
//! @file   KM/ConstexprUtils.h
//! @author KanjiMachine
//! @brief  Collection of constexpr utility functions.
//!

#pragma once

// C++
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>

namespace km
{
//! Constexpr variant of std::strcmp.
//! @param t_szLeft The first string.
//! @param t_szRight The second string.
//! @return 0 if the two strings are equal, or the difference (as unsigned char) between the first char that differs in the first and second string.
constexpr int strcmp(char const* t_szLeft, char const* t_szRight) noexcept;

//! Constexpr variant of std::strncmp.
//! @param t_szLeft The first string.
//! @param t_szRight The second string.
//! @param t_maxLength The maximum amount of characters to compare.
//! @return 0 if the two strings are equal, or the difference (as unsigned char) between the first char that differs in the first and second string.
constexpr int strncmp(char const* t_szLeft, char const* t_szRight, std::size_t t_maxLength) noexcept;

//! Constexpr variant of strcasecmp (case-insensitive strcmp, POSIX standard).
//! @param t_szLeft The first string.
//! @param t_szRight The second string.
//! @return 0 if the two strings are equal (case-insensitive), or the difference (as unsigned char) between the first char that differs in the first and second string.
constexpr int strcasecmp(char const* t_szLeft, char const* t_szRight) noexcept;

//! Constexpr variant of strncasecmp (case-insensitive strncmp, POSIX standard).
//! @param t_szLeft The first string.
//! @param t_szRight The second string.
//! @param t_maxLength The maximum amount of characters to compare.
//! @return 0 if the two strings are equal (case-insensitive), or the difference (as unsigned char) between the first char that differs in the first and second string.
constexpr int strncasecmp(char const* t_szLeft, char const* t_szRight, std::size_t t_maxLength) noexcept;

//! Constexpr variant of std::strlen.
//! @param t_szString The string.
//! @return The length of t_szString.
constexpr std::size_t strlen(char const* t_szString) noexcept;

//! Constexpr variant of std::isspace that is locale-independent.
//! @param t_ch The char to check.
//! @return A non-zero value if t_ch is a whitespace character, 0 otherwise.
constexpr int isspace(int t_ch) noexcept;

//! Trim leading and trailing whitespace chars from a string view.
//! Whitespace is detected in a locale-independent manner.
//! @param t_view The string to trim.
//! @return A string view over t_view, with leading and trailing whitespaces removed.
template<typename TChar>
constexpr std::basic_string_view<TChar> trim(std::basic_string_view<TChar> t_view) noexcept;

//! Trim leading and trailing whitespace chars from a string.
//! Whitespace is detected in a locale-independent manner.
//! @param t_string The string to trim.
//! @return An string view over t_string, with leading and trailing whitespaces removed.
//! @note This function can be actually constexpr-evaluated starting from C++20, as it requires
//!       std::basic_string::data() and std::basic_string::size() to be constexpr (as well as the constructor).
template<typename TChar, typename TTraits, typename TAllocator>
constexpr std::basic_string_view<TChar> trim(std::basic_string<TChar, TTraits, TAllocator> const& t_string) noexcept;

//! Disable trim with temporary strings, since std::string_view doesn't own the referenced memory.
template<typename TChar, typename TTraits, typename TAllocator>
std::basic_string_view<TChar> trim(std::basic_string<TChar, TTraits, TAllocator> const&&) = delete;

//! Compute the size of a C-style array.
//! @param t_array The array.
//! @return The array's size.
template<typename T, std::size_t KSize>
constexpr std::size_t arraySize(T const (&t_array)[KSize]) noexcept;

//! Compute the sum of all the elements in a C-style array.
//! @param t_array The array.
//! @return The sum of the array's elements.
template<typename T, std::size_t KSize>
constexpr T arraySum(T const (&t_array)[KSize]) noexcept;

//! Performs an euclidean division. It behaves differently than the builtin operator / with a negative dividend.
//! @param t_a The dividend.
//! @param t_b The divisor.
//! @return The result of the euclidean division between t_a and t_b.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr T euclideanDiv(T t_a, T t_b) noexcept;

//! Computes the rest of an euclidean division. It behaves differently than the builtin operator % with a negative dividend, as the result is always positive.
//! @param t_a The dividend.
//! @param t_b The divisor.
//! @return The rest of the euclidean division between t_a and t_b.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr T euclideanMod(T t_a, T t_b) noexcept;

//! Convert an unsigned number to a signed one by re-interpreting its bit representation.
//! This function acts as a replacement for std::bit_cast<> (C++20) with integer numbers from unsigned to signed.
//! @param t_value The unsigned value to convert.
//! @return t_value reinterpreted as signed value.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T> && std::is_unsigned_v<T>>>
constexpr std::make_signed_t<T> asSigned(T t_value) noexcept;

//! Convert a signed number to an unsigned one by re-interpreting its bit representation.
//! This function acts as a replacement for std::bit_cast<> (C++20) with integer numbers from signed to unsigned.
//! @param t_value The signed value to convert.
//! @return t_value reinterpreted as unsigned value.
template<typename T, typename = std::enable_if_t<std::is_integral_v<T> && std::is_unsigned_v<T>>>
constexpr std::make_unsigned_t<T> asUnsigned(T t_value) noexcept;

//! Convert a signed value with Bits bits to a signed value of type T by extending its sign bit.
//! It's required that (sizeof(T) * CHAR_BIT) > Bits, and also that all the unused bits of t_value are set to 0.
//! @param t_value The Bits-bits signed value to convert.
//! @return t_value as a signed value of type T.
template<std::size_t KBits, typename T, typename = std::enable_if_t<std::is_integral_v<T> && std::is_signed_v<T>>>
constexpr T fromSignedWithBits(T t_value) noexcept;

//! Converts a char containing an hexadecimal digit (case insensitive) to its corresponding value (e.g. 'A' -> 0xA).
//! @param t_digit The char.
//! @return The corresponding value, or -1 if t_digit isn't a valid hex digit.
constexpr int hexDigitToByte(char t_digit) noexcept;

//! Converts an hex digit to its string representation, using lower-case characters (e.g. 0xA -> 'a').
//! @param t_digit The digit.
//! @return The corresponding char, or \0 if t_digit isn't a valid hex digit.
constexpr char hexDigitToChar(int t_digit) noexcept;
}

#include "ConstexprUtils.inl"
