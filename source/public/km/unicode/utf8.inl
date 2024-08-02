//!
//! \file   km/unicode/utf8.inl
//! \author KanjiMachine
//! \brief  Implementation details for Unicode utilities - UTF-8.
//!

#pragma once

// C++
#include <climits>
#include <cstddef>

#include "../math_utils.h"
#include "../unicode.h"

namespace km::unicode::detail_unicode
{

//! \brief Namespace class providing functions for UTF-8 encoded strings.
class utf8_functions
{
	//! \brief Bit mask for the first code unit to detect if the code unit count is 1.
	static constexpr std::byte length_1_mask = ~std::byte{ 0b01111111 };

	//! \brief Masked value for the first code unit to detect if the code unit count is 1.
	static constexpr std::byte length_1_value = std::byte{ 0b00000000 };

	//! \brief Bit mask for the first code unit to detect if the code unit count is 2.
	static constexpr std::byte length_2_mask = ~std::byte{ 0b00011111 };

	//! \brief Masked value for the first code unit to detect if the code unit count is 2.
	static constexpr std::byte length_2_value = std::byte{ 0b11000000 };

	//! \brief Bit mask for the first code unit to detect if the code unit count is 3.
	static constexpr std::byte length_3_mask = ~std::byte{ 0b00001111 };

	//! \brief Masked value for the first code unit to detect if the code unit count is 3.
	static constexpr std::byte length_3_value = std::byte{ 0b11100000 };

	//! \brief Bit mask for the first code unit to detect if the code unit count is 4.
	static constexpr std::byte length_4_mask = ~std::byte{ 0b00000111 };

	//! \brief Masked value for the first code unit to detect if the code unit count is 4.
	static constexpr std::byte length_4_value = std::byte{ 0b11110000 };

	//! \brief Bit mask for the next code units to detect if they're valid or not.
	static constexpr std::byte continuation_mask = ~std::byte{ 0b00111111 };

	//! \brief Masked value for the next code unit to detect if they're valid or not.
	static constexpr std::byte continuation_value = std::byte{ 0b10000000 };

	//! \brief Maximum code point value that will be encoded using 1 code unit.
	static constexpr code_point::value_type length_1_max_value = code_point::value_type{ 0x7F };

	//! \brief Maximum code point value that will be encoded using 2 code unit.
	static constexpr code_point::value_type length_2_max_value = code_point::value_type{ 0x7FF };

	//! \brief Maximum code point value that will be encoded using 3 code unit.
	static constexpr code_point::value_type length_3_max_value = code_point::value_type{ 0xFFFF };

public:
	//! \brief Size of a code unit, in bytes.
	static constexpr std::size_t code_unit_size{ div_ceil(8, CHAR_BIT) };
	static_assert(code_unit_size == 1u, "utf8_functions assumes that an UTF-8 code unit fits 1 byte.");

	//! \brief Maximum number of code points required to encode any supported code point.
	static constexpr std::size_t max_code_units_per_code_point{ 4 };

	//! \brief Compute the amount of code units needed to encode a code point.
	//! \param t_value The code point value to encode.
	//! \return The amount of code units needed; 0 if the code point cannot be encoded.
	static std::size_t code_units(code_point::value_type t_value) noexcept
	{
		if (t_value <= length_1_max_value)
		{
			return 1;
		}
		else if (t_value <= length_2_max_value)
		{
			return 2;
		}
		else if (t_value <= length_3_max_value)
		{
			return 3;
		}
		else if (t_value <= code_point::max_value)
		{
			return 4;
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
		if (t_begin < t_end)
		{
			std::byte const first_byte = *t_begin;
			if ((first_byte & length_1_mask) == length_1_value)
			{
				t_code_point = static_cast<code_point::value_type>(first_byte & ~length_1_mask);
				++t_begin;
			}
			else if ((first_byte & length_2_mask) == length_2_value)
			{
				if ((t_begin + 2) <= t_end)
				{
					std::byte const second_byte = *(t_begin + 1);
					bool const is_valid_code_point =
						((second_byte & continuation_mask) == continuation_value);
					if (is_valid_code_point)
					{
						t_code_point =
							(static_cast<code_point::value_type>(first_byte & ~length_2_mask) << 6) |
							(static_cast<code_point::value_type>(second_byte & ~continuation_mask));
					}
					t_begin += 2;
				}
			}
			else if ((first_byte & length_3_mask) == length_3_value)
			{
				if ((t_begin + 3) <= t_end)
				{
					std::byte const second_byte = *(t_begin + 1);
					std::byte const third_byte = *(t_begin + 2);
					bool const is_valid_code_point =
						((second_byte & continuation_mask) == continuation_value) &&
						((third_byte & continuation_mask) == continuation_value);
					if (is_valid_code_point)
					{
						t_code_point =
							(static_cast<code_point::value_type>(first_byte & ~length_3_mask) << 12) |
							(static_cast<code_point::value_type>(second_byte & ~continuation_mask) << 6) |
							(static_cast<code_point::value_type>(third_byte & ~continuation_mask));
					}
					t_begin += 3;
				}
			}
			else if ((first_byte & length_4_mask) == length_4_value)
			{
				if ((t_begin + 4) <= t_end)
				{
					std::byte const second_byte = *(t_begin + 1);
					std::byte const third_byte = *(t_begin + 2);
					std::byte const fourth_byte = *(t_begin + 3);
					bool const is_valid_code_point =
						((second_byte & continuation_mask) == continuation_value) &&
						((third_byte & continuation_mask) == continuation_value) &&
						((fourth_byte & continuation_mask) == continuation_value);
					if (is_valid_code_point)
					{
						t_code_point =
							(static_cast<code_point::value_type>(first_byte & ~length_3_mask) << 18) |
							(static_cast<code_point::value_type>(second_byte & ~continuation_mask) << 12) |
							(static_cast<code_point::value_type>(third_byte & ~continuation_mask) << 6) |
							(static_cast<code_point::value_type>(fourth_byte & ~continuation_mask));
					}
					t_begin += 4;
				}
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
		if (t_code_point <= length_1_max_value)
		{
			if (t_begin < t_end)
			{
				*t_begin = static_cast<std::byte>(t_code_point) & ~length_1_mask;
				++t_begin;
			}
		}
		else if (t_code_point <= length_2_max_value)
		{
			if ((t_begin + 2) <= t_end)
			{
				*t_begin = (static_cast<std::byte>(t_code_point >> 6) & ~length_2_mask) | length_2_value;
				*(t_begin + 1) = (static_cast<std::byte>(t_code_point) & ~continuation_mask) | continuation_value;
				t_begin += 2;
			}
		}
		else if (t_code_point <= length_3_max_value)
		{
			if ((t_begin + 3) <= t_end)
			{
				*t_begin = (static_cast<std::byte>(t_code_point >> 12) & ~length_3_mask) | length_3_value;
				*(t_begin + 1) = (static_cast<std::byte>(t_code_point >> 6) & ~continuation_mask) | continuation_value;
				*(t_begin + 2) = (static_cast<std::byte>(t_code_point) & ~continuation_mask) | continuation_value;
				t_begin += 3;
			}
		}
		else if (t_code_point <= code_point::max_value)
		{
			if ((t_begin + 4) <= t_end)
			{
				*t_begin = (static_cast<std::byte>(t_code_point >> 18) & ~length_4_mask) | length_4_value;
				*(t_begin + 1) = (static_cast<std::byte>(t_code_point >> 12) & ~continuation_mask) | continuation_value;
				*(t_begin + 2) = (static_cast<std::byte>(t_code_point >> 6) & ~continuation_mask) | continuation_value;
				*(t_begin + 3) = (static_cast<std::byte>(t_code_point) & ~continuation_mask) | continuation_value;
				t_begin += 4;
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
struct encoding_traits<encoding::utf8> : utf8_functions {};

}
