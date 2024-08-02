//!
//! \file   km/unicode/utf16.inl
//! \author KanjiMachine
//! \brief  Implementation details for Unicode utilities - UTF-16.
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

//! \brief Namespace class providing functions for UTF-16 encoded strings.
template<bool IsLittleEndian>
class utf16_functions
{
	//! \brief Integral type for manipulation of UTF-16 code units.
	using code_unit_type = std::uint_fast16_t;

	//! \brief Maximum code point value that can be encoded without a surrogate pair.
	static constexpr code_point::value_type non_surrogate_max_value = code_point::value_type{ 0xFFFF };

	//! \brief Bit mask for a code unit to detect if it's part of a surrogate pair or not.
	static constexpr code_unit_type surrogate_mask = ~code_unit_type{ 0b0000011111111111 };

	//! \brief Masked value for a code unit that is part of a surrogate pair.
	static constexpr code_unit_type surrogate_value = code_unit_type{ 0b1101100000000000 };

	//! \brief Bit mask for a code unit to detect if it's either an high or low surrogate.
	static constexpr code_unit_type surrogate_high_low_mask = ~code_unit_type{ 0b0000001111111111 };

	//! \brief Masked value for a code unit that is an high surrogate.
	static constexpr code_unit_type surrogate_high_value = code_unit_type{ 0b1101100000000000 };

	//! \brief Masked value for a code unit that is a low surrogate.
	static constexpr code_unit_type surrogate_low_value = code_unit_type{ 0b1101110000000000 };

	//! \brief Value subtracted to a code point value before being encoded as surrogate pair.
	static constexpr code_point::value_type code_point_surrogate_diff = code_point::value_type{ 0x10000 };

	//! \brief Bit mask used to extract the bits that will be part of the surrogate code unit.
	static constexpr code_point::value_type code_point_surrogate_mask = code_point::value_type{ 0b1111111111 };

	//! \brief Bit mask used to shift the adjusted code point value in order to obtain the bits for the high surrogate code unit.
	static constexpr int code_point_surrogate_shift = 10;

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
				(static_cast<code_unit_type>(*(t_data + 1)) << 8);
		}
		else
		{
			return
				(static_cast<code_unit_type>(*t_data) << 8) |
				(static_cast<code_unit_type>(*(t_data + 1)));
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
		}
		else
		{
			*t_data = static_cast<std::byte>(t_code_unit >> 8);
			*(t_data + 1) = static_cast<std::byte>(t_code_unit);
		}
	}

public:
	//! \brief Size of a code unit, in bytes.
	static constexpr std::size_t code_unit_size{ div_ceil(16, CHAR_BIT) };
	static_assert(code_unit_size == 2u, "utf16_functions assumes that an UTF-16 code unit fits 2 bytes.");

	//! \brief Maximum number of code points required to encode any supported code point.
	static constexpr std::size_t max_code_units_per_code_point{ 2 };

	//! \brief Compute the amount of code units needed to encode a code point.
	//! \param t_value The code point value to encode.
	//! \return The amount of code units needed; 0 if the code point cannot be encoded.
	static std::size_t code_units(code_point::value_type t_value) noexcept
	{
		if (t_value <= non_surrogate_max_value)
		{
			if ((static_cast<code_unit_type>(t_value) & surrogate_mask) != surrogate_value)
			{
				return 1;
			}
			else
			{
				// Such values cannot be encoded correctly in UTF-16, and they're not allowed by the Unicode standard anyway.
				return 0;
			}
		}
		else if (t_value <= code_point::max_value)
		{
			return 2;
		}
		else
		{
			// Invalid code point.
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
		std::size_t const available_length = static_cast<std::size_t>(t_end - t_begin);
		if (available_length >= code_unit_size)
		{
			code_unit_type const code_unit = read_code_unit(t_begin);
			if ((code_unit & surrogate_high_low_mask) == surrogate_high_value)
			{
				// Beginning of a surrogate pair.
				if (available_length >= (2 * code_unit_size))
				{
					code_unit_type const surrogate_low_code_unit = read_code_unit(t_begin + code_unit_size);
					if ((surrogate_low_code_unit & surrogate_high_low_mask) == surrogate_low_value)
					{
						// Valid surrogate pair.
						t_code_point =
							code_point_surrogate_diff +
							(static_cast<code_point::value_type>(code_unit & ~surrogate_high_low_mask) << code_point_surrogate_shift) |
							(static_cast<code_point::value_type>(surrogate_low_code_unit & ~surrogate_high_low_mask));
					}
					t_begin += (2 * code_unit_size);
				}
			}
			else if ((code_unit & surrogate_high_low_mask) != surrogate_low_value) // Refuse unpaired low surrogates.
			{
				t_code_point = static_cast<code_point::value_type>(code_unit);
				t_begin += code_unit_size;
			}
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
		if (t_code_point <= non_surrogate_max_value)
		{
			code_unit_type const code_unit = static_cast<code_unit_type>(t_code_point);
			if ((code_unit & surrogate_mask) != surrogate_value)
			{
				if ((t_begin + code_unit_size) <= t_end)
				{
					write_code_unit(t_begin, code_unit);
					t_begin += code_unit_size;
				}
			}
			else
			{
				// Values corresponding to UTF-16 surrogate pair elements are not allowed by the Unicode standard.
				t_error = true;
			}
		}
		else if (t_code_point <= code_point::max_value)
		{
			if ((t_begin + (2 * code_unit_size)) <= t_end)
			{
				t_code_point -= code_point_surrogate_diff;
				code_unit_type const surrogate_high_code_unit =
					static_cast<code_unit_type>((t_code_point >> code_point_surrogate_shift) & code_point_surrogate_mask) |
					surrogate_high_value;
				code_unit_type const surrogate_low_code_unit =
					static_cast<code_unit_type>(t_code_point & code_point_surrogate_mask) |
					surrogate_low_value;
				write_code_unit(t_begin, surrogate_high_code_unit);
				write_code_unit(t_begin + 2, surrogate_low_code_unit);
				t_begin += (2 * code_unit_size);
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
struct encoding_traits<encoding::utf16> : utf16_functions<endian::native == endian::little> {};

template<>
struct encoding_traits<encoding::utf16le> : utf16_functions<true> {};

template<>
struct encoding_traits<encoding::utf16be> : utf16_functions<false> {};

}
