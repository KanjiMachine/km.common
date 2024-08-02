//!
//! \file   km/unicode/utf32.inl
//! \author KanjiMachine
//! \brief  Implementation details for Unicode utilities - UTF-32 / UCS-4.
//!

#pragma once

// C++
#include <climits>
#include <cstddef>
#include <cstdint>

#include "../endian.h"
#include "../math_utils.h"
#include "../unicode.h"

namespace km::unicode::detail_unicode
{

//! \brief Namespace class providing functions for UTF-32 / UCS-4 encoded strings.
template<bool IsLittleEndian>
class utf32_functions
{
	//! \brief Integral type for manipulation of UTF-32 / UCS-4 code units.
	using code_unit_type = std::uint_fast32_t;

	//! \brief Read a code unit from a byte buffer.
	//! \note Precondition: The input buffer is big enough to contain a code unit.
	//! \param t_data The byte buffer.
	//! \return The code unit.
	static code_unit_type read_code_unit(std::byte const* t_data) noexcept
	{
		if constexpr (IsLittleEndian)
		{
			return
				(static_cast<code_unit_type>(*t_data)) |
				(static_cast<code_unit_type>(*(t_data + 1)) << 8) |
				(static_cast<code_unit_type>(*(t_data + 2)) << 16) |
				(static_cast<code_unit_type>(*(t_data + 3)) << 24);
		}
		else
		{
			return
				(static_cast<code_unit_type>(*t_data) << 24) |
				(static_cast<code_unit_type>(*(t_data + 1)) << 16) |
				(static_cast<code_unit_type>(*(t_data + 2)) << 8) |
				(static_cast<code_unit_type>(*(t_data + 3)));
		}
	}

	//! \brief Write a code unit into a byte buffer.
	//! \note Precondition: The input buffer is big enough to contain a code unit.
	//! \param t_data The byte buffer.
	//! \param t_code_unit The code unit.
	static void write_code_unit(std::byte* t_data, code_unit_type t_code_unit) noexcept
	{
		if constexpr (IsLittleEndian)
		{
			*t_data = static_cast<std::byte>(t_code_unit);
			*(t_data + 1) = static_cast<std::byte>(t_code_unit >> 8);
			*(t_data + 2) = static_cast<std::byte>(t_code_unit >> 16);
			*(t_data + 3) = static_cast<std::byte>(t_code_unit >> 24);
		}
		else
		{
			*t_data = static_cast<std::byte>(t_code_unit >> 24);
			*(t_data + 1) = static_cast<std::byte>(t_code_unit >> 16);
			*(t_data + 2) = static_cast<std::byte>(t_code_unit >> 8);
			*(t_data + 3) = static_cast<std::byte>(t_code_unit);
		}
	}

public:
	//! \brief Size of a code unit, in bytes.
	static constexpr std::size_t code_unit_size{ div_ceil(32, CHAR_BIT) };
	static_assert(code_unit_size == 4u, "utf32_functions assumes that an UTF-32 / UCS-4 code unit fits 4 bytes.");

	//! \brief Maximum number of code points required to encode any supported code point.
	static constexpr std::size_t max_code_units_per_code_point{ 1 };

	//! \brief Compute the amount of code units needed to encode a code point.
	//! \param t_value The code point value to encode.
	//! \return The amount of code units needed; 0 if the code point cannot be encoded.
	static std::size_t code_units(code_point::value_type t_value) noexcept
	{
		if (t_value <= code_point::max_value)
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
		if ((t_begin + code_unit_size) <= t_end)
		{
			t_code_point = static_cast<code_point::value_type>(read_code_unit(t_begin));
			t_begin += code_unit_size;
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
		if (t_code_point <= code_point::max_value)
		{
			if ((t_begin + code_unit_size) <= t_end)
			{
				code_unit_type const code_unit = static_cast<code_unit_type>(t_code_point);
				write_code_unit(t_begin, code_unit);
				t_begin += code_unit_size;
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
struct encoding_traits<encoding::utf32> : utf32_functions<endian::native == endian::little> {};
static_assert(encoding::utf32 == encoding::ucs4, "UTF-32 and UCS-4 are the same encoding and must have the same km::unicode::encoding value.");

template<>
struct encoding_traits<encoding::utf32le> : utf32_functions<true> {};
static_assert(encoding::utf32le == encoding::ucs4le, "UTF-32LE and UCS-4LE are the same encoding and must have the same km::unicode::encoding value.");

template<>
struct encoding_traits<encoding::utf32be> : utf32_functions<false> {};
static_assert(encoding::utf32be == encoding::ucs4be, "UTF-32BE and UCS-4BE are the same encoding and must have the same km::unicode::encoding value.");

}
