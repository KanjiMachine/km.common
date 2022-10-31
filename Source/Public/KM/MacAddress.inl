//!
//! @file   KM/MacAddress.inl
//! @author KanjiMachine
//! @brief  Media Access Control (MAC) address.
//!

#pragma once

#include "ConstexprUtils.h"

namespace km
{
namespace detail_MacAddress
{
//! The string representation of the zero MAC address, according to IEEE 802.
//! The format of this string is very important, as it determines the length of the string representation
//! supported by the MacAddress class API, as well as the parsing logic in MacAddress::FromString() and MacAddress::ToString().
static constexpr char kZeroMacAddressString[] = "00-00-00-00-00-00";
//! Mask that defines which bit in the first octet defines whether the address is a multicast address or not.
static constexpr uint8_t kOctet0MulticastBitMask = 0x01;
//! Mask that defines which bit in the first octet defines whether the address is a locally administered address (LLA) or not.
static constexpr uint8_t kOctet0LlaBitMask= 0x02;
}

inline constexpr MacAddress::MacAddress() noexcept :
  m_octets{ 0, 0, 0, 0, 0, 0 }
{
}

inline constexpr MacAddress::MacAddress(uint8_t t_octet0, uint8_t t_octet1, uint8_t t_octet2, uint8_t t_octet3, uint8_t t_octet4, uint8_t t_octet5) noexcept :
  m_octets{ t_octet0, t_octet1, t_octet2, t_octet3, t_octet4, t_octet5 }
{
}

inline constexpr MacAddress::MacAddress(MacAddress&& t_other) noexcept :
  m_octets{ t_other.m_octets[0], t_other.m_octets[1], t_other.m_octets[2], t_other.m_octets[3], t_other.m_octets[4], t_other.m_octets[5] }
{
  t_other.m_octets[0] = 0;
  t_other.m_octets[1] = 0;
  t_other.m_octets[2] = 0;
  t_other.m_octets[3] = 0;
  t_other.m_octets[4] = 0;
  t_other.m_octets[5] = 0;
}

inline constexpr size_t MacAddress::StringLength() noexcept
{
  return strlen(detail_MacAddress::kZeroMacAddressString);
}

inline constexpr MacAddress MacAddress::Broadcast() noexcept
{
  return MacAddress(0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
}

inline constexpr MacAddress MacAddress::FromString(const char* t_szString) noexcept
{
  constexpr int byteCount = int(kOctetsCount);
  constexpr int length = int(StringLength());
  if (strlen(t_szString) != length)
  {
    // Invalid format.
    return MacAddress();
  }

  // The content of kZeroMacAddressString drives the parsing logic.
  uint8_t octets[kOctetsCount] = { 0, 0, 0, 0, 0, 0 };
  int j = 0;
  for (int i = 0; i < length; ++i)
  {
    const char c = t_szString[i];
    const char ref = detail_MacAddress::kZeroMacAddressString[i];
    if (ref == '0')
    {
      // Parse an hex digit.
      const int value = hexDigitToByte(c);
      if (value < 0)
      {
        // Invalid hex digit.
        return MacAddress();
      }
      const int k = j / 2;
      if (j & 1)
      {
        // Low part digit.
        octets[k] |= uint8_t(value);
      }
      else
      {
        // High part digit.
        octets[k] |= uint8_t(value << 4);
      }
      ++j;
    }
    else
    {
      // Parse the same char.
      if (c != ref)
      {
        return MacAddress();
      }
    }
  }

  if (j != (2 * byteCount))
  {
    // This should never happen; it means that the reference string has an incorrect format (it must contain exactly 2*byteCount '0's).
    return MacAddress();
  }

  return MacAddress(octets[0], octets[1], octets[2], octets[3], octets[4], octets[5]);
}

inline MacAddress MacAddress::FromString(const char* t_szString, bool& t_isSuccessful) noexcept
{
  const MacAddress macAddress = MacAddress::FromString(t_szString);
  // If macAddress is zero then t_szString must be the zero MAC address string.
  t_isSuccessful = (macAddress != MacAddress()) || (strcmp(t_szString, detail_MacAddress::kZeroMacAddressString) == 0);
  return macAddress;
}

inline constexpr bool MacAddress::IsLla() const noexcept
{
  return (m_octets[0] & detail_MacAddress::kOctet0LlaBitMask) != 0;
}

inline constexpr bool MacAddress::IsMulticast() const noexcept
{
  return (m_octets[0] & detail_MacAddress::kOctet0MulticastBitMask) != 0;
}

inline constexpr bool MacAddress::IsBroadcast() const noexcept
{
  return (m_octets[0] & m_octets[1] & m_octets[2] & m_octets[3] & m_octets[4] & m_octets[5]) == 0xFF;
}

inline constexpr uint8_t MacAddress::GetOctet(size_t t_index) const noexcept
{
  if (t_index < kOctetsCount)
  {
    return m_octets[t_index];
  }

  return 0;
}

inline void MacAddress::ToString(char* t_szOutString) const noexcept
{
  // The steps here are the opposite of what FromString() does (iterate in reverse order).
  constexpr int length = int(StringLength());
  int j = 2 * int(kOctetsCount) - 1;
  for (int i = length - 1; i >= 0; --i)
  {
    char& c = t_szOutString[i];
    const char ref = detail_MacAddress::kZeroMacAddressString[i];
    if (ref == '0')
    {
      // Put an hex digit.
      const int k = j / 2;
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
      --j;
    }
    else
    {
      // Put the same char.
      c = ref;
    }
  }
}

inline std::string MacAddress::ToString() const
{
  constexpr size_t kStringLength = StringLength();
  std::string result(kStringLength, '\0');
  ToString(result.data());
  return result;
}

inline MacAddress& MacAddress::operator=(MacAddress&& t_other) noexcept
{
  if (this != &t_other)
  {
    m_octets[0] = t_other.m_octets[0];
    m_octets[1] = t_other.m_octets[1];
    m_octets[2] = t_other.m_octets[2];
    m_octets[3] = t_other.m_octets[3];
    m_octets[4] = t_other.m_octets[4];
    m_octets[5] = t_other.m_octets[5];
    t_other.m_octets[0] = 0;
    t_other.m_octets[1] = 0;
    t_other.m_octets[2] = 0;
    t_other.m_octets[3] = 0;
    t_other.m_octets[4] = 0;
    t_other.m_octets[5] = 0;
  }

  return *this;
}

inline constexpr bool MacAddress::operator==(const MacAddress& t_other) const noexcept
{
  return
    (m_octets[0] == t_other.m_octets[0]) &&
    (m_octets[1] == t_other.m_octets[1]) &&
    (m_octets[2] == t_other.m_octets[2]) &&
    (m_octets[3] == t_other.m_octets[3]) &&
    (m_octets[4] == t_other.m_octets[4]) &&
    (m_octets[5] == t_other.m_octets[5]);
}

inline constexpr bool MacAddress::operator!=(const MacAddress& t_other) const noexcept
{
  return !operator==(t_other);
}

inline constexpr bool MacAddress::operator<(const MacAddress& t_other) const noexcept
{
  if (m_octets[0] < t_other.m_octets[0])
  {
    return true;
  }
  if (m_octets[1] < t_other.m_octets[1])
  {
    return true;
  }
  if (m_octets[2] < t_other.m_octets[2])
  {
    return true;
  }
  if (m_octets[3] < t_other.m_octets[3])
  {
    return true;
  }
  if (m_octets[4] < t_other.m_octets[4])
  {
    return true;
  }
  return (m_octets[5] < t_other.m_octets[5]);
}

inline namespace literals
{
inline constexpr MacAddress operator""_mac(const char* t_szString, size_t t_length)
{
  const MacAddress macAddress = MacAddress::FromString(t_szString);
  if ((macAddress == MacAddress()) && (strcmp(t_szString, detail_MacAddress::kZeroMacAddressString) != 0))
  {
    // Unrecognized format.
    throw "The MAC address uses an unrecognized format. Please use the IEEE 802 representation.";
  }

  return macAddress;
}
}
}
