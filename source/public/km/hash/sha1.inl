//!
//! @file   km/hash/sha1.inl
//! @author KanjiMachine
//! @brief  Secure Hashing Algorithm, version 1.
//!

#pragma once

#include "sha1.h"

#include "../constexpr_utils.h"
#include "../endian.h"
#include "../math_utils.h"

namespace km::hash
{

constexpr sha1::sha1() noexcept :
	m_length{},
	m_h{
		UINT32_C(0x67452301),
		UINT32_C(0xEFCDAB89),
		UINT32_C(0x98BADCFE),
		UINT32_C(0x10325476),
		UINT32_C(0xC3D2E1F0)
	},
	m_block{}
{
}

inline void sha1::process(span<std::byte const> t_bytes) noexcept
{
	std::size_t const size = t_bytes.get_size();
	std::size_t bytes_left = size;
	std::size_t current_block_offset = static_cast<std::size_t>(m_length) & (sizeof(m_block) - 1);
	while (bytes_left > 0)
	{
		std::uint64_t const bytes_to_copy = std::min(sizeof(m_block) - current_block_offset, bytes_left);
		::memcpy(m_block + current_block_offset, t_bytes.get_data() + size - bytes_left, bytes_to_copy);
		bytes_left -= bytes_to_copy;
		current_block_offset += bytes_to_copy;
		m_length += bytes_to_copy;
		if (current_block_offset == sizeof(m_block))
		{
			process_current_block();
			current_block_offset = 0;
		}
	}
}

template<typename U, typename>
void sha1::process(object_tag, U const& t_object) noexcept
{
	return process({ reinterpret_cast<std::byte const*>(&t_object), sizeof(U) });
}

inline void sha1::process_current_block() noexcept
{
	std::size_t i;
	std::uint32_t w[80];
	std::uint32_t a = m_h[0];
	std::uint32_t b = m_h[1];
	std::uint32_t c = m_h[2];
	std::uint32_t d = m_h[3];
	std::uint32_t e = m_h[4];

	// Expand the current block to 80 32-bit integers.
	// The first 16 integers are obtained by reinterpreting the block as an array of big-endian integers.
	for (i = 0; i < 16; ++i)
	{
		byte_array_to_number(m_block + (4 * i), w[i], endian::big);
	}
	for (; i < 80; ++i)
	{
		w[i] = rotl(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
	}

	// Perform 80 cycles.
	for (i = 0; i < 80; ++i)
	{
		std::uint32_t f, k;
		if (i < 20)
		{
			f = (b & c) | ((~b) & d);
			k = UINT32_C(0x5A827999);
		}
		else if (i < 40)
		{
			f = b ^ c ^ d;
			k = UINT32_C(0x6ED9EBA1);
		}
		else if (i < 60)
		{
			f = (b & c) | (b & d) | (c & d);
			k = UINT32_C(0x8F1BBCDC);
		}
		else
		{
			f = b ^ c ^ d;
			k = UINT32_C(0xCA62C1D6);
		}

		std::uint32_t const temp = rotl(a, 5) + f + e + k + w[i];
		e = d;
		d = c;
		c = rotl(b, 30);
		b = a;
		a = temp;
	}

	m_h[0] += a;
	m_h[1] += b;
	m_h[2] += c;
	m_h[3] += d;
	m_h[4] += e;
}

inline sha1::result sha1::finalize() noexcept
{
	// Push a single 1 bit, then fill the current block with 0 bits until there's 64 bits left in the block.
	std::size_t current_block_offset = static_cast<std::size_t>(m_length) & (sizeof(m_block) - 1);
	m_block[current_block_offset++] = std::byte(0x80);

	constexpr std::size_t threshold = (sizeof(m_block) - sizeof(std::uint64_t));
	if (current_block_offset > threshold)
	{
		// We need one more block.
		std::uint64_t const bytes_to_zero = sizeof(m_block) - current_block_offset;
		::memset(m_block + current_block_offset, 0, bytes_to_zero);
		process_current_block();
		current_block_offset = 0;
	}

	if (current_block_offset < threshold)
	{
		std::uint64_t const bytes_to_zero = threshold - current_block_offset;
		::memset(m_block + current_block_offset, 0, bytes_to_zero);
	}

	// Put the total length (in bits) at the end of the last block.
	number_to_byte_array(m_length * CHAR_BIT, m_block + threshold, endian::big);

	// process the last block.
	process_current_block();

	// Output the result.
	result result_;
	std::size_t offset = 0;
	for (std::size_t i = 0; i < array_size(m_h); ++i)
	{
		number_to_byte_array(m_h[i], reinterpret_cast<std::byte*>(result_.data) + offset, endian::big);
		offset += sizeof(std::uint32_t);
	}
	return result_;
}

inline sha1::result compute_sha1(span<std::byte const> t_bytes) noexcept
{
	sha1 hasher{};
	hasher.process(t_bytes);
	return hasher.finalize();
}

template<typename U, typename>
sha1::result compute_sha1(object_tag, U const& t_object) noexcept
{
	sha1 hasher;
	hasher.process(object, t_object);
	return hasher.finalize();
}

}
