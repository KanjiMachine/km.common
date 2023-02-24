//!
//! @file   KM/MacAddress.inl
//! @author KanjiMachine
//! @brief  Media Access Control (MAC) address.
//!

#pragma once

#include "MacAddress.h"

#include "ConstexprUtils.h"
#include "Hash/Fnv1a.h"
#include "Span.h"
#include "StringViewUtils.h"

// C++
#include <utility>
#include <version>

namespace km
{
namespace detail_MacAddress
{
//! The string representation of the zero MAC address, according to IEEE 802.
//! The format of this string is very important, as it determines the length of the string representation
//! supported by the MacAddress class API, as well as the parsing logic in MacAddress::FromString() and MacAddress::ToString().
static constexpr char kZeroMacAddressString[] = "00-00-00-00-00-00";
//! Mask that defines which bit in the first octet defines whether the address is a multicast address or not.
static constexpr std::uint8_t kOctet0MulticastBitMask = 0x01;
//! Mask that defines which bit in the first octet defines whether the address is a locally administered address (LLA) or not.
static constexpr std::uint8_t kOctet0LlaBitMask= 0x02;
}

constexpr MacAddress::MacAddress() noexcept :
  m_octets{}
{
}

constexpr MacAddress::MacAddress(std::uint8_t t_octet0, std::uint8_t t_octet1, std::uint8_t t_octet2, std::uint8_t t_octet3, std::uint8_t t_octet4, std::uint8_t t_octet5) noexcept :
  m_octets{ t_octet0, t_octet1, t_octet2, t_octet3, t_octet4, t_octet5 }
{
  static_assert(kOctetsCount == 6, "km::MacAddress() constructor with std::uint8_t assumes kOctetsCount == 6. Please update the constructor.");
}

constexpr MacAddress::MacAddress(MacAddress&& t_other) noexcept :
  m_octets{}
{
  for (std::size_t i = 0; i < kOctetsCount; ++i)
  {
    m_octets[i] = std::exchange(t_other.m_octets[i], 0);
  }
}

constexpr std::size_t MacAddress::StringLength() noexcept
{
  return strlen(detail_MacAddress::kZeroMacAddressString);
}

constexpr MacAddress MacAddress::Broadcast() noexcept
{
  static_assert(kOctetsCount == 6, "km::MacAddress::Broadcast() return statement assumes kOctetsCount == 6. Please update the statement.");
  return MacAddress{ 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
}

constexpr std::optional<MacAddress> MacAddress::FromString(ConstStringView t_string) noexcept
{
  // Check that the string view has the correct size.
  constexpr std::size_t kLength = StringLength();
  if (t_string.GetLength() != kLength)
  {
    return {};
  }

  // The content of kZeroMacAddressString drives the parsing logic.
  std::uint8_t octets[kOctetsCount] = {};
  std::size_t j = 0;
  for (std::size_t i = 0; i < kLength; ++i)
  {
    char const c = t_string[i];
    char const ref = detail_MacAddress::kZeroMacAddressString[i];
    if (ref == '0')
    {
      // Parse an hex digit.
      int const value = hexDigitToByte(c);
      if (value < 0)
      {
        // Invalid hex digit.
        return {};
      }
      std::size_t const k = j / 2;
      if (j & 1)
      {
        // Low part digit.
        octets[k] |= std::uint8_t(value);
      }
      else
      {
        // High part digit.
        octets[k] |= std::uint8_t(value << 4);
      }
      ++j;
    }
    else
    {
      // Parse the same char.
      if (c != ref)
      {
        return {};
      }
    }
  }

  if (j != (2 * kOctetsCount))
  {
    // This should never happen; it means that the reference string has an incorrect format (it must contain exactly 2*kOctetsCount '0's).
    return {};
  }

  static_assert(kOctetsCount == 6, "km::MacAddress::FromString() return statement assumes kOctetsCount == 6. Please update the statement.");
  return std::make_optional<MacAddress>(octets[0], octets[1], octets[2], octets[3], octets[4], octets[5]);
}

constexpr bool MacAddress::IsLla() const noexcept
{
  return (m_octets[0] & detail_MacAddress::kOctet0LlaBitMask) != 0;
}

constexpr bool MacAddress::IsMulticast() const noexcept
{
  return (m_octets[0] & detail_MacAddress::kOctet0MulticastBitMask) != 0;
}

constexpr bool MacAddress::IsBroadcast() const noexcept
{
  static_assert(kOctetsCount == 6, "km::MacAddress::IsBroadcast() algorithm assumes kOctetsCount == 6. Please update this function.");
  return (m_octets[0] & m_octets[1] & m_octets[2] & m_octets[3] & m_octets[4] & m_octets[5]) == 0xFF;
}

constexpr std::uint8_t MacAddress::GetOctet(std::size_t t_index) const noexcept
{
  if (t_index < kOctetsCount)
  {
    return m_octets[t_index];
  }

  return 0;
}

constexpr bool MacAddress::ToString(StringView t_string) const noexcept
{
  // Check that the string buffer is big enough.
  constexpr std::size_t kLength = StringLength();
  if (t_string.GetLength() < kLength)
  {
    return false;
  }

  // The steps here are the opposite of what FromString() does (iterate in reverse order).
  std::size_t j = 2 * kOctetsCount;
  for (std::size_t i = kLength; i-- > 0;)
  {
    char& c = t_string[i];
    char const ref = detail_MacAddress::kZeroMacAddressString[i];
    if (ref == '0')
    {
      // Put an hex digit.
      --j;
      std::size_t const k = j / 2;
      int d;
      if (j & 1)
      {
        // Low part digit.
        d = m_octets[k] & 0x0F;
      }
      else
      {
        // High part digit.
        d = (m_octets[k] & 0xF0) >> 4;
      }
      c = hexDigitToChar(d);
    }
    else
    {
      // Put the same char.
      c = ref;
    }
  }

  if (j != 0)
  {
    // This should never happen; it means that the reference string has an incorrect format (it must contain exactly 2*kOctetsCount '0's).
    return false;
  }

  return true;
}

inline std::string MacAddress::ToString() const
{
  constexpr std::size_t kLength = StringLength();
  // Using brace initialization would pick the std::initializer_list constructor, which has different semantics.
  std::string result(kLength, '\0');
  if (!ToString(toStringView(result)))
  {
    return {};
  }

  return result;
}

constexpr void MacAddress::Swap(MacAddress& t_other) noexcept
{
  using std::swap;
  swap(m_octets, t_other.m_octets);
}

inline std::size_t MacAddress::GetHash() const noexcept
{
  return hash::fnv1a<std::size_t>(hash::kObject, m_octets);
}

constexpr MacAddress& MacAddress::operator=(MacAddress t_other) noexcept
{
  for (std::size_t i = 0; i < kOctetsCount; ++i)
  {
    m_octets[i] = t_other.m_octets[i];
  }
  return *this;
}

constexpr bool MacAddress::operator==(MacAddress t_other) const noexcept
{
  for (std::size_t i = 0; i < kOctetsCount; ++i)
  {
    if (m_octets[i] != t_other.m_octets[i])
    {
      return false;
    }
  }

  return true;
}

constexpr bool MacAddress::operator!=(MacAddress t_other) const noexcept
{
  return !operator==(t_other);
}

constexpr bool MacAddress::operator<(MacAddress t_other) const noexcept
{
  static_assert(kOctetsCount <= 8, "MacAddress::operator<() algorithm was designed assuming kOctetsCount <= 8. Please re-write this function.");
  // Combine the values into a single std::uint_fast64_t, starting by placing the first octet in the most significant byte.
  std::uint_fast64_t thisAsUint64{};
  std::uint_fast64_t otherAsUint64{};
  std::size_t shift = 64;
  for (std::size_t i = 0; i < kOctetsCount; ++i)
  {
    shift -= 8;
    thisAsUint64 |= std::uint64_t(m_octets[i]) << shift;
    otherAsUint64 |= std::uint64_t(t_other.m_octets[i]) << shift;
  }

  return thisAsUint64 < otherAsUint64;
}

constexpr bool MacAddress::operator<=(MacAddress t_other) const noexcept
{
  return operator==(t_other) || operator<(t_other);
}

constexpr bool MacAddress::operator>(MacAddress t_other) const noexcept
{
  return !operator<=(t_other);
}

constexpr bool MacAddress::operator>=(MacAddress t_other) const noexcept
{
  return !operator<(t_other);
}

constexpr void swap(MacAddress& t_left, MacAddress& t_right) noexcept
{
  t_left.Swap(t_right);
}

inline namespace literals
{
constexpr MacAddress operator""_mac(char const* t_szString, std::size_t t_length)
{
  std::optional<MacAddress> const macAddress = MacAddress::FromString({ t_szString, t_length });
  if (!macAddress)
  {
    // Unrecognized format.
    throw "The MAC address uses an unrecognized format. Please use the IEEE 802 representation.";
  }

  return *macAddress;
}
}

static_assert("22-3A-4B-7C-FF-FC"_mac == MacAddress{ 0x22, 0x3A, 0x4B, 0x7C, 0xFF, 0xFC }, "Wrong implementation of operator\"\"_mac.");
}
