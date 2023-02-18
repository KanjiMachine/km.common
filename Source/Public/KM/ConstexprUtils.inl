//!
//! @file   KM/ConstexprUtils.inl
//! @author KanjiMachine
//! @brief  Collection of constexpr utility functions.
//!

#pragma once

#include "ConstexprUtils.h"

// C++
#include <cctype>
#include <climits>

namespace km
{
constexpr int strcmp(char const* t_szLeft, char const* t_szRight) noexcept
{
  while (*t_szLeft || *t_szRight)
  {
    int const diff = static_cast<unsigned char>(*t_szLeft) - static_cast<unsigned char>(*t_szRight);
    if (diff != 0)
    {
      return diff;
    }
    ++t_szLeft;
    ++t_szRight;
  }

  // The two strings are equal.
  return 0;
}

constexpr int strncmp(char const* t_szLeft, char const* t_szRight, std::size_t t_maxLength) noexcept
{
  while ((t_maxLength > 0) && (*t_szLeft || *t_szRight))
  {
    int const diff = static_cast<unsigned char>(*t_szLeft) - static_cast<unsigned char>(*t_szRight);
    if (diff != 0)
    {
      return diff;
    }
    ++t_szLeft;
    ++t_szRight;
    --t_maxLength;
  }

  // The two strings are equal.
  return 0;
}

constexpr int strcasecmp(char const* t_szLeft, char const* t_szRight) noexcept
{
  while (*t_szLeft || *t_szRight)
  {
    int const diff = std::toupper(static_cast<unsigned char>(*t_szLeft)) - std::toupper(static_cast<unsigned char>(*t_szRight));
    if (diff != 0)
    {
      return diff;
    }
    ++t_szLeft;
    ++t_szRight;
  }

  // The two strings are equal.
  return 0;
}

constexpr int strncasecmp(char const* t_szLeft, char const* t_szRight, std::size_t t_maxLength) noexcept
{
  while ((t_maxLength > 0) && (*t_szLeft || *t_szRight))
  {
    int const diff = std::toupper(static_cast<unsigned char>(*t_szLeft)) - std::toupper(static_cast<unsigned char>(*t_szRight));
    if (diff != 0)
    {
      return diff;
    }
    ++t_szLeft;
    ++t_szRight;
    --t_maxLength;
  }

  // The two strings are equal.
  return 0;
}

constexpr std::size_t strlen(char const* t_szString) noexcept
{
  std::size_t length = 0;
  while (*t_szString)
  {
    ++length;
    ++t_szString;
  }
  return length;
}

constexpr int isspace(int t_ch) noexcept
{
  unsigned char const c = (unsigned char)t_ch;
  return (c == ' ') // Space (0x20)
    || (c == '\f')  // Form feed (0x0c)
    || (c == '\n')  // Line feed (0x0a)
    || (c == '\r')  // Carriage return (0x0d)
    || (c == '\t')  // Horizontal tab (0x09)
    || (c == '\v'); // Vertical tab (0x0b)
}

template<typename TChar>
constexpr std::basic_string_view<TChar> trim(std::basic_string_view<TChar> t_view) noexcept
{
  std::size_t left = 0;
  while ((left < t_view.size()) && isspace((unsigned char)(t_view[left])))
  {
    ++left;
  }

  std::size_t right = t_view.size() - 1;
  while ((right >= left) && isspace((unsigned char)(t_view[right])))
  {
    --right;
  }

  return { t_view.data() + left, (right - left + 1) };
}

template<typename TChar, typename TTraits, typename TAllocator>
constexpr std::basic_string_view<TChar> trim(std::basic_string<TChar, TTraits, TAllocator> const& t_string) noexcept
{
  return trim(std::basic_string_view<TChar>{ t_string.data(), t_string.size() });
}

template<typename T, std::size_t KSize>
constexpr std::size_t arraySize(T const (&t_array)[KSize]) noexcept
{
  return KSize;
}

template<typename T, size_t KSize>
constexpr T arraySum(T const (&t_array)[KSize]) noexcept
{
  T total = 0;
  for (std::size_t i = 0; i < KSize; ++i)
  {
    total += t_array[i];
  }
  return total;
}

template<typename T, typename>
constexpr T euclideanDiv(T t_a, T t_b) noexcept
{
  return ((t_a >= 0) ? t_a : (t_a - t_b + 1)) / t_b;
}

template<typename T, typename>
constexpr T euclideanMod(T t_a, T t_b) noexcept
{
  return t_a - (euclideanDiv(t_a, t_b) * t_b);
}

template<typename T, typename>
constexpr std::make_signed_t<T> asSigned(T t_value) noexcept
{
  using SignedT = std::make_signed_t<T>;
  if (t_value >= 0)
  {
    // t_value fits the value range for SignedT.
    return SignedT(t_value);
  }
  else
  {
    // t_value represents a negative number. We invert its bit representation so that it can be safely converted to its signed counterpart, then flip the bits again.
    return ~SignedT(~t_value);
  }
}

template<typename T, typename Enable>
constexpr std::make_unsigned_t<T> asUnsigned(T t_value) noexcept
{
  using UnsignedT = std::make_unsigned_t<T>;
  if (t_value >= 0)
  {
    // t_value fits the value range for UnsignedT.
    return UnsignedT(t_value);
  }
  else
  {
    // t_value is a negative number. We invert its bit representation so that it can be safely converted to its unsigned counterpart, then flip the bits again.
    return ~UnsignedT(~t_value);
  }
}

template<std::size_t KBits, typename T, typename>
constexpr T fromSignedWithBits(T t_value) noexcept
{
  static_assert(KBits < (sizeof(T) * CHAR_BIT), "The value being converted has too many bits; please use a bigger destination type.");
  constexpr T kSignBit = T{ 1 } << (KBits - 1);
  return (t_value ^ kSignBit) - kSignBit;
}

constexpr int hexDigitToByte(char t_digit) noexcept
{
  if ((t_digit >= '0') && (t_digit <= '9'))
  {
    return t_digit - '0';
  }
  else if ((t_digit >= 'a') && (t_digit <= 'f'))
  {
    return (t_digit - 'a') + 10;
  }
  else if ((t_digit >= 'A') && (t_digit <= 'F'))
  {
    return (t_digit - 'A') + 10;
  }
  else
  {
    return -1;
  }
}

constexpr char hexDigitToChar(int t_digit) noexcept
{
  if ((t_digit >= 0) && (t_digit <= 9))
  {
    return char(t_digit) + '0';
  }
  else if ((t_digit >= 10) && (t_digit <= 15))
  {
    return char(t_digit - 10) + 'a';
  }
  else
  {
    return '\0';
  }
}
}
