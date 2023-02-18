//!
//! @file   KM/MacAddress.h
//! @author KanjiMachine
//! @brief  Media Access Control (MAC) address.
//!

#pragma once

#include "Platform.h"

// C++
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>

#if !KM_HAS_UINT8
#error km::MacAddress requires 8-bit integer type std::uint8_t, but the target platform doesn't define it.
#endif

namespace km
{
class MacAddress;

inline namespace literals
{
//! Converts the string representation of a MAC address (IEEE 802) into a km::MacAddress object.
//! @param t_szString The MAC address as string.
//! @param t_length The length of t_szString.
//! @return A MacAddress object that corresponds to t_szString. If t_szString is not a valid representation of a MAC address then it throws an exception.
constexpr MacAddress operator""_mac(char const* t_szString, std::size_t t_length);
}

//! Media Access Control (MAC) address object.
//! MAC addresses have a few properties:
//! - They are 48 bits long, usually organized into 6 octects;
//! - They can be either locally administered addresses (LAA) or universally administered addresses (UAA);
//! - They can be either unicast, multicast or broadcast (a special type of multicast).
class MacAddress
{
public:
  //! The amount of 8-bit octets in a MAC address.
  static constexpr std::size_t kOctetsCount = 6;

public:
  //! Construct a zero MAC address (an address with all the octets set to 0).
  constexpr MacAddress() noexcept;

  //! Construct a MAC address from the value of its octets.
  //! @param t_octet0 The value of the first octet.
  //! @param t_octet1 The value of the second octet.
  //! @param t_octet2 The value of the third octet.
  //! @param t_octet3 The value of the fourth octet.
  //! @param t_octet4 The value of the fifth octet.
  //! @param t_octet5 The value of the sixth and last octet.
  explicit constexpr MacAddress(std::uint8_t t_octet0, std::uint8_t t_octet1, std::uint8_t t_octet2, std::uint8_t t_octet3, std::uint8_t t_octet4, std::uint8_t t_octet5) noexcept;

  //! Copy constructor.
  constexpr MacAddress(MacAddress const&) noexcept = default;

  //! Move constructor.
  MacAddress(MacAddress&&) noexcept;

  //! @return The length of a string representation of a MAC address (IEEE 802).
  static constexpr std::size_t StringLength() noexcept;

  //! Construct the broadcast address.
  //! @return An object representing the broadcast address.
  static constexpr MacAddress Broadcast() noexcept;

  //! Construct a MAC address from its string representation (IEEE 802).
  //! This is similar to operator""_mac, but if t_szString is not a valid MAC address then it returns the zero address, no exception is thrown.
  //! @param t_szString The string representation of a MAC address to be converted.
  //! @return The MAC address in the string as a MacAddress object, or a zero MAC address if the string doesn't represent a valid MAC address.
  static constexpr MacAddress FromString(std::string_view t_string) noexcept;

  //! Construct a MAC address from its string representation (IEEE 802).
  //! This is similar to FromString(const char*), with the addition that it reports whether the parsing was successful or not via the additional parameter.
  //! @param t_szString The string representation of a MAC address to be converted.
  //! @param t_isSuccessful Output parameter that will be set to true upon successful conversion, or false otherwise.
  //! @return The MAC address in the string as a MacAddress object, or a zero MAC address if the string doesn't represent a valid MAC address.
  static constexpr MacAddress FromString(std::string_view t_string, bool& t_isSuccessful) noexcept;

  //! @return true if this address represents a locally administered address (LLA), false otherwise.
  constexpr bool IsLla() const noexcept;

  //! @return true if this address represents a multicast address, false otherwise.
  constexpr bool IsMulticast() const noexcept;

  //! @return true if this address represents a broadcast address, false otherwise.
  constexpr bool IsBroadcast() const noexcept;

  //! Get the value of the octet at the given index.
  //! @param t_index Index of the octet to get, in range [0,5].
  //! @return The value of the octet at t_index, or 0 if t_index is out of range.
  constexpr std::uint8_t GetOctet(std::size_t t_index) const noexcept;

  //! Convert this MAC address to its string representation (IEEE 802).
  //! @param t_szOutString Where to write the string representation of this MAC address; the buffer must be big enough to contain the representation.
  //! @return true if the string representation was written successfully; false otherwise (e.g. string buffer too small).
  constexpr void ToString(char* t_szOutString) const noexcept;

  //! Convert this MAC address to its string representation (IEEE 802).
  //! @return An std::string containing the string representation of this MAC address.
  std::string ToString() const;

  //! @brief Swap this object with another object.
  //! @param t_other The object to swap with.
  constexpr void Swap(MacAddress& t_other) noexcept;

  //! @brief Compute an hash for this object.
  //! @return The hash for this object.
  std::size_t GetHash() const noexcept;

  //! @brief Copy assignment operator.
  constexpr MacAddress& operator=(MacAddress) noexcept;

  //! @brief Equality operator.
  constexpr bool operator==(MacAddress) const noexcept;

  //! @brief Inequality operator.
  constexpr bool operator!=(MacAddress) const noexcept;

  //! @brief Less-than operator.
  constexpr bool operator<(MacAddress) const noexcept;

private:
  constexpr std::uint_fast64_t ToUint64() const noexcept;

private:
  std::array<std::uint8_t, kOctetsCount> m_octets;
};

//! @brief Swap two MAC address objects.
//! @param t_left The first MAC address object.
//! @param t_right The second MAC address object.
constexpr void swap(MacAddress& t_left, MacAddress& t_right) noexcept;
}

//! Specialization of std::hash for km::MacAddress.
template<>
struct std::hash<km::MacAddress>
{
  std::size_t operator()(km::MacAddress t_value) const noexcept { return t_value.GetHash(); }
};

#include "MacAddress.inl"
