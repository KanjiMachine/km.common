//!
//! \file   km/mac_address.inl
//! \author KanjiMachine
//! \brief  Media Access Control (MAC) address.
//!

#pragma once

#include "mac_address.h"

// C++
#include <utility>
#include <version>

#include "constexpr_utils.h"
#include "span.h"
#include "string_view_utils.h"

namespace km
{

namespace detail_mac_address
{

//! \brief The string representation of the zero MAC address, according to IEEE 802.
//! \warning The format of this string is very important, as it determines the length of the string representation
//! supported by the mac_address class API, as well as the parsing logic in mac_address::from_string() and mac_address::to_string().
static constexpr char zero_mac_address_string[] = "00-00-00-00-00-00";

//! \brief Mask that defines which bit in the first octet defines whether the address is a multicast address or not.
static constexpr std::uint8_t octet0_bulticast_bit_mask = 0x01;

//! \brief Mask that defines which bit in the first octet defines whether the address is a locally administered address (LLA) or not.
static constexpr std::uint8_t octet0_lla_bit_mask = 0x02;

}

constexpr mac_address::mac_address() noexcept :
	m_octets{}
{
}

constexpr mac_address::mac_address(std::uint8_t t_octet0, std::uint8_t t_octet1, std::uint8_t t_octet2, std::uint8_t t_octet3, std::uint8_t t_octet4, std::uint8_t t_octet5) noexcept :
	m_octets{ t_octet0, t_octet1, t_octet2, t_octet3, t_octet4, t_octet5 }
{
	static_assert(octets_count == 6, "km::mac_address() constructor with std::uint8_t assumes octets_count == 6. Please update the constructor.");
}

constexpr mac_address::mac_address(mac_address&& t_other) noexcept :
	m_octets{}
{
	for (std::size_t i = 0; i < octets_count; ++i)
	{
		m_octets[i] = exchange(t_other.m_octets[i], 0);
	}
}

constexpr std::size_t mac_address::string_length() noexcept
{
	return strlen(detail_mac_address::zero_mac_address_string);
}

constexpr mac_address mac_address::broadcast() noexcept
{
	static_assert(octets_count == 6, "km::mac_address::broadcast() return statement assumes octets_count == 6. Please update the statement.");
	return mac_address{ 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
}

constexpr std::optional<mac_address> mac_address::from_string(const_string_view t_string) noexcept
{
	// Check that the string view has the correct size.
	constexpr std::size_t length = string_length();
	if (t_string.get_length() != length)
	{
		return {};
	}

	// The content of zero_mac_address_string drives the parsing logic.
	std::uint8_t octets[octets_count] = {};
	std::size_t j = 0;
	for (std::size_t i = 0; i < length; ++i)
	{
		char const c = t_string[i];
		char const ref = detail_mac_address::zero_mac_address_string[i];
		if (ref == '0')
		{
			// Parse an hex digit.
			int const value = hex_digit_to_int(c);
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

	if (j != (2 * octets_count))
	{
		// This should never happen; it means that the reference string has an incorrect format (it must contain exactly 2*octets_count '0's).
		return {};
	}

	static_assert(octets_count == 6, "km::mac_address::from_string() return statement assumes octets_count == 6. Please update the statement.");
	return std::make_optional<mac_address>(octets[0], octets[1], octets[2], octets[3], octets[4], octets[5]);
}

constexpr bool mac_address::is_lla() const noexcept
{
	return (m_octets[0] & detail_mac_address::octet0_lla_bit_mask) != 0;
}

constexpr bool mac_address::is_multicast() const noexcept
{
	return (m_octets[0] & detail_mac_address::octet0_bulticast_bit_mask) != 0;
}

constexpr bool mac_address::is_broadcast() const noexcept
{
	static_assert(octets_count == 6, "km::mac_address::is_broadcast() algorithm assumes octets_count == 6. Please update this function.");
	return (m_octets[0] & m_octets[1] & m_octets[2] & m_octets[3] & m_octets[4] & m_octets[5]) == 0xFF;
}

constexpr std::uint8_t mac_address::get_octet(std::size_t t_index) const noexcept
{
	if (t_index < octets_count)
	{
		return m_octets[t_index];
	}

	return 0;
}

constexpr bool mac_address::to_string(string_view t_string) const noexcept
{
	// Check that the string buffer is big enough.
	constexpr std::size_t length = string_length();
	if (t_string.get_length() < length)
	{
		return false;
	}

	// The steps here are the opposite of what from_string() does (iterate in reverse order).
	std::size_t j = 2 * octets_count;
	for (std::size_t i = length; i-- > 0;)
	{
		char& c = t_string[i];
		char const ref = detail_mac_address::zero_mac_address_string[i];
		if (ref == '0')
		{
			// Put an hex digit.
			--j;
			std::size_t const k = j / 2;
			int d{};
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
			c = hex_digit_to_char(d);
		}
		else
		{
			// Put the same char.
			c = ref;
		}
	}

	if (j != 0)
	{
		// This should never happen; it means that the reference string has an incorrect format (it must contain exactly 2*octets_count '0's).
		return false;
	}

	return true;
}

inline std::string mac_address::to_string() const
{
	constexpr std::size_t length = string_length();
	// Using brace initialization would pick the std::initializer_list constructor, which has different semantics.
	std::string result(length, '\0');
	if (!to_string(to_string_view(result)))
	{
		return {};
	}

	return result;
}

inline void mac_address::swap(mac_address& t_other) noexcept
{
	using std::swap;
	swap(m_octets, t_other.m_octets);
}

template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>*>
constexpr void mac_address::hash(Hash& t_hash) const noexcept
{
	hashing::process(t_hash, hashing::objects, span(m_octets));
}

constexpr mac_address& mac_address::operator=(mac_address t_other) noexcept
{
	for (std::size_t i = 0; i < octets_count; ++i)
	{
		m_octets[i] = t_other.m_octets[i];
	}
	return *this;
}

constexpr bool mac_address::operator==(mac_address t_other) const noexcept
{
	for (std::size_t i = 0; i < octets_count; ++i)
	{
		if (m_octets[i] != t_other.m_octets[i])
		{
			return false;
		}
	}

	return true;
}

constexpr bool mac_address::operator!=(mac_address t_other) const noexcept
{
	return !operator==(t_other);
}

constexpr bool mac_address::operator<(mac_address t_other) const noexcept
{
	static_assert(octets_count <= 8, "mac_address::operator<() algorithm was designed assuming octets_count <= 8. Please re-write this function.");
	// Combine the values into a single std::uint_fast64_t, starting by placing the first octet in the most significant byte.
	std::uint_fast64_t this_as_uint64{};
	std::uint_fast64_t other_as_uint64{};
	std::size_t shift = 64;
	for (std::size_t i = 0; i < octets_count; ++i)
	{
		shift -= 8;
		this_as_uint64 |= std::uint64_t(m_octets[i]) << shift;
		other_as_uint64 |= std::uint64_t(t_other.m_octets[i]) << shift;
	}

	return this_as_uint64 < other_as_uint64;
}

constexpr bool mac_address::operator<=(mac_address t_other) const noexcept
{
	return operator==(t_other) || operator<(t_other);
}

constexpr bool mac_address::operator>(mac_address t_other) const noexcept
{
	return !operator<=(t_other);
}

constexpr bool mac_address::operator>=(mac_address t_other) const noexcept
{
	return !operator<(t_other);
}

inline void swap(mac_address& t_left, mac_address& t_right) noexcept
{
	t_left.swap(t_right);
}

inline namespace literals
{

constexpr mac_address operator""_mac(char const* t_szString, std::size_t t_length)
{
	std::optional<mac_address> const value = mac_address::from_string({ t_szString, t_length });
	if (!value.has_value())
	{
		// Unrecognized format.
		throw "The MAC address uses an unrecognized format. Please use the IEEE 802 representation.";
	}

	return *value;
}

}

#if !KM_COMMON_DISABLE_COMPILE_TIME_TESTS

static_assert("22-3A-4B-7C-FF-FC"_mac == mac_address{ 0x22, 0x3A, 0x4B, 0x7C, 0xFF, 0xFC }, "Wrong implementation of km::literals::operator\"\"_mac.");

#endif

}
