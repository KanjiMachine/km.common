//!
//! \file   km/unicode/ascii.inl
//! \author KanjiMachine
//! \brief  Implementation details for Unicode utilities - ASCII.
//!

#pragma once

// C++
#include <climits>
#include <cstddef>

#include "../math_utils.h"
#include "../unicode.h"

namespace km::unicode::detail_unicode
{

//! \brief Namespace class providing functions for ASCII encoded strings.
class ascii_functions
{
	//! \brief Bit mask for unused bits that should be 0 in valid ASCII code units.
	static constexpr std::byte unused_bits_mask = ~std::byte{ 0b01111111 };

	//! \brief Maximum code point value supported by the ASCII encoding.
	static constexpr code_point::value_type max_value = code_point::value_type{ 0x7F };
	static_assert(max_value <= code_point::max_value, "ascii_functions::max_value must be a valid code point.");

public:
	//! \brief Size of a code unit, in bytes.
	static constexpr std::size_t code_unit_size{ div_ceil(7, CHAR_BIT) };
	static_assert(code_unit_size == 1u, "ascii_functions assumes that an ASCII code unit fits 1 byte.");

	//! \brief Maximum number of code points required to encode any supported code point.
	static constexpr std::size_t max_code_units_per_code_point{ 1 };

	//! \brief Compute the amount of code units needed to encode a code point.
	//! \param t_value The code point value to encode.
	//! \return The amount of code units needed; 0 if the code point cannot be encoded.
	static std::size_t code_units(code_point::value_type t_value) noexcept
	{
		if (t_value <= max_value)
		{
			return 1;
		}
		else
		{
			return 0;
		}
	}

	//! \brief Read a code point from a byte buffer.
	//! \param t_begin The beginning of the byte buffer.
	//! \param t_end The end of the byte buffer.
	//! \param t_code_point Output parameter to be filled with the code point read (it can be invalid).
	//! \return A pointer to the next unparsed byte if a code point was read (either valid or invalid); t_begin otherwise.
	static std::byte const* read(std::byte const* t_begin, std::byte const* t_end, code_point::value_type& t_code_point) noexcept
	{
		if (t_begin < t_end)
		{
			std::byte const value = *t_begin;
			if ((value & unused_bits_mask) == std::byte{})
			{
				t_code_point = static_cast<code_point::value_type>(value);
			}
			++t_begin;
		}
		return t_begin;
	}

	//! \brief Write a code point to a byte buffer.
	//! \param t_begin The beginning of the byte buffer.
	//! \param t_end The end of the byte buffer.
	//! \param t_code_point The code point value to write.
	//! \param t_error Output parameter set to true if the code point cannot be encoded.
	//! \return A pointer past the last byte written if the code point was written successfully; t_begin otherwise (either buffer too small or code point cannot be encoded).
	static std::byte* write(std::byte* t_begin, std::byte* t_end, code_point::value_type t_code_point, bool& t_error) noexcept
	{
		if (t_code_point <= max_value)
		{
			if (t_begin < t_end)
			{
				*t_begin = static_cast<std::byte>(t_code_point);
				++t_begin;
			}
		}
		else
		{
			t_error = true;
		}
		return t_begin;
	}
};

template<>
struct encoding_traits<encoding::ascii> : ascii_functions {};

}
