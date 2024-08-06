//!
//! \file   km/mac_address.h
//! \author KanjiMachine
//! \brief  Media Access Control (MAC) address.
//!

#pragma once

// C++
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>

#include "hashing/fnv1a.h"
#include "hashing/functions.h"
#include "platform.h"
#include "string_view.h"

#if !KM_HAS_UINT8
#error "km::mac_address requires 8-bit fixed-width integer type, but the target platform doesn't define it."
#endif

namespace km
{

class mac_address;

inline namespace literals
{

//! \brief Converts the string representation of a MAC address (IEEE 802) into a km::mac_address object.
//! \param t_string The MAC address as string.
//! \param t_length The length of t_string.
//! \return A mac_address object that corresponds to t_string. If t_string is not a valid representation of a MAC address then it throws an exception.
constexpr mac_address operator""_mac(char const* t_string, std::size_t t_length);

}

//! \brief Media Access Control (MAC) address object.
//! \details MAC addresses have a few properties:
//! - They are 48 bits long, usually organized into 6 octects;
//! - They can be either locally administered addresses (LAA) or universally administered addresses (UAA);
//! - They can be either unicast, multicast or broadcast (a special type of multicast).
class mac_address
{
public:
	//! \brief The amount of 8-bit octets in a MAC address.
	static constexpr std::size_t octets_count = 6;

public:
	//! \brief Construct a zero MAC address (an address with all the octets set to 0).
	constexpr mac_address() noexcept;

	//! \brief Construct a MAC address from the value of its octets.
	//! \param t_octet0 The value of the first octet.
	//! \param t_octet1 The value of the second octet.
	//! \param t_octet2 The value of the third octet.
	//! \param t_octet3 The value of the fourth octet.
	//! \param t_octet4 The value of the fifth octet.
	//! \param t_octet5 The value of the sixth and last octet.
	explicit constexpr mac_address(std::uint8_t t_octet0, std::uint8_t t_octet1, std::uint8_t t_octet2, std::uint8_t t_octet3, std::uint8_t t_octet4, std::uint8_t t_octet5) noexcept;

	constexpr mac_address(mac_address const&) noexcept = default;
	constexpr mac_address(mac_address&&) noexcept;

	//! \return The length of a string representation of a MAC address (IEEE 802).
	static constexpr std::size_t string_length() noexcept;

	//! \brief Construct the broadcast address.
	//! \return An object representing the broadcast address.
	static constexpr mac_address broadcast() noexcept;

	//! \brief Construct a MAC address from its string representation (IEEE 802).
	//! \details This is similar to operator""_mac, but if t_string is not a valid MAC address then it returns the zero address, no exception is thrown.
	//! \param t_string The string representation of a MAC address to be converted.
	//! \return A valid optional containing the MAC address object corresponding to t_string on success; an invalid optional otherwise.
	static constexpr std::optional<mac_address> from_string(const_string_view t_string) noexcept;

	//! \return true if this address represents a locally administered address (LLA), false otherwise.
	constexpr bool is_lla() const noexcept;

	//! \return true if this address represents a multicast address, false otherwise.
	constexpr bool is_multicast() const noexcept;

	//! \return true if this address represents a broadcast address, false otherwise.
	constexpr bool is_broadcast() const noexcept;

	//! \brief Get the value of the octet at the given index.
	//! \param t_index Index of the octet to get, in range [0,5].
	//! \return The value of the octet at t_index, or 0 if t_index is out of range.
	constexpr std::uint8_t get_octet(std::size_t t_index) const noexcept;

	//! \brief Convert this MAC address to its string representation (IEEE 802).
	//! \param t_string Where to write the string representation of this MAC address; the buffer must be big enough to contain the representation.
	//! \return true if the string representation was written successfully; false otherwise (e.g. string buffer too small).
	constexpr bool to_string(string_view t_string) const noexcept;

	//! \brief Convert this MAC address to its string representation (IEEE 802).
	//! \return An std::string containing the string representation of this MAC address.
	std::string to_string() const;

	//! \brief Swap this MAC address object with another one.
	//! \param t_other The MAC address object to swap with.
	void swap(mac_address& t_other) noexcept;

	//! \brief Compute the hash for this MAC address object.
	//! \note This function is constexpr iff processing std::uint8_t with Hash is constexpr.
	//! \param t_hash The hash object to use.
	template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>* = nullptr>
	constexpr void hash(Hash& t_hash) const noexcept;

	constexpr mac_address& operator=(mac_address) noexcept;
	constexpr bool operator==(mac_address) const noexcept;
	constexpr bool operator!=(mac_address) const noexcept;
	constexpr bool operator<(mac_address) const noexcept;
	constexpr bool operator<=(mac_address) const noexcept;
	constexpr bool operator>(mac_address) const noexcept;
	constexpr bool operator>=(mac_address) const noexcept;

private:
	std::uint8_t m_octets[octets_count];
};

//! \brief Swap two MAC address objects.
//! \param t_left The first MAC address object.
//! \param t_right The second MAC address object.
void swap(mac_address& t_left, mac_address& t_right) noexcept;
}

// The specialization of std::hash for km::mac_address is based on FNV-1a.
template<>
struct std::hash<km::mac_address> : km::hasher<km::mac_address, km::hashing::fnv1a<std::size_t>> {};

#include "mac_address.inl"
