//!
//! @file   km/number_to_string.inl
//! @author KanjiMachine
//! @brief  Utilities for number-to-string conversion and viceversa.
//!

#pragma once

#include "number_to_string.h"

// C++
#include <charconv>
#include <climits>
#include <cstring>

namespace km
{

template<number_to_string_format Format, typename T, typename>
bool number_to_string(string_view& t_string, T t_value)
{
	if constexpr (std::is_floating_point_v<T>)
	{
		// We support only decimal notation for floating points.
		static_assert(Format == number_to_string_format::decimal, "km::number_to_string() supports only decimal format for floating point numbers.");

		if (t_string.is_empty())
		{
			return false;
		}

		char* const begin = t_string.get_data();
		char* const end = begin + t_string.get_length();
		auto const [ last, ec ] = std::to_chars(begin, end, t_value);
		if (ec != std::errc{})
		{
			return false;
		}

		// Trim out the part that hasn't been used.
		t_string = t_string.substring(0, last - begin);
	}
	else
	{
		char* begin;
		int base;
		if constexpr (Format == number_to_string_format::decimal)
		{
			// Check that the buffer is valid.
			if (t_string.is_empty())
			{
				return false;
			}
			begin = t_string.get_data();
			base = 10;
		}
		else if constexpr (Format == number_to_string_format::hex)
		{
			// Check that there is enough space for the prefix '0x'.
			if (t_string.get_length() < 2)
			{
				return false;
			}
			begin = t_string.get_data() + 2;
			base = 16;
		}
		else if constexpr (Format == number_to_string_format::binary)
		{
			// Check that there is enough space for the prefix '0b'.
			if (t_string.get_length() < 2)
			{
				return false;
			}
			begin = t_string.get_data() + 2;
			base = 2;
		}
		else if constexpr (Format == number_to_string_format::octal)
		{
			// Check that there is enough space for the prefix '0'.
			if (t_string.get_length() < 1)
			{
				return false;
			}
			begin = t_string.get_data() + 2;
			base = 8;
		}
		char* const end = t_string.get_data() + t_string.get_length();

		auto const [ last, ec ] = std::to_chars(begin, end, t_value, base);
		if (ec != std::errc{})
		{
			return false;
		}

		// Trim out the part that hasn't been used.
		t_string = t_string.substring(0, last - t_string.get_data());

		if constexpr (Format == number_to_string_format::hex)
		{
			// Write the hex prefix.
			if constexpr (std::is_signed_v<T>)
			{
				if (t_value < 0)
				{
					// Move the minus sign at the beginning.
					t_string[0] = '-';
					t_string[1] = '0';
					t_string[2] = 'x';
				}
				else
				{
					t_string[0] = '0';
					t_string[1] = 'x';
				}
			}
			else
			{
				t_string[0] = '0';
				t_string[1] = 'x';
			}
		}
		else if constexpr (Format == number_to_string_format::binary)
		{
			// Write the binary prefix.
			if constexpr (std::is_signed_v<T>)
			{
				if (t_value < 0)
				{
					// Move the minus sign at the beginning.
					t_string[0] = '-';
					t_string[1] = '0';
					t_string[2] = 'b';
				}
				else
				{
					t_string[0] = '0';
					t_string[1] = 'b';
				}
			}
			else
			{
				t_string[0] = '0';
				t_string[1] = 'x';
			}
		}
		else if constexpr (Format == number_to_string_format::octal)
		{
			// Write the octal prefix.
			if constexpr (std::is_signed_v<T>)
			{
				if (t_value < 0)
				{
					// Move the minus sign at the beginning.
					t_string[0] = '-';
					t_string[1] = '0';
				}
				else
				{
					t_string[0] = '0';
				}
			}
			else
			{
				t_string[0] = '0';
			}
		}
	}

	return true;
}

template<typename T, typename>
bool string_to_number(const_string_view t_string, T& t_value)
{
	if constexpr (std::is_floating_point_v<T>)
	{
		// We support only decimal notation for floating points, so no need to check the prefix and determine the format.
		if (t_string.is_empty())
		{
			return false;
		}

		char const* const begin = t_string.get_data();
		char const* const end = begin + t_string.get_length();
		auto const [ last, ec ] = std::from_chars(begin, end, t_value);
		if ((ec != std::errc{}) || (last != end))
		{
			// Either parsing failed or we didn't use all the chars in the string.
			return false;
		}
	}
	else
	{
		// This is the max length for a string representation of a number, which is a binary number with its prefix.
		constexpr std::size_t max_length = (CHAR_BIT * sizeof(T)) + 2;

		std::size_t size = t_string.get_length();
		if ((size == 0) || (size > max_length))
		{
			// Not a valid number.
			return false;
		}

		// Use a temporary buffer that is as big as the biggest representation we can get.
		// We need to strip the prefix before parsing the string with std::from_chars.
		char buffer[max_length];

		char const* begin = t_string.get_data();
		char* current = buffer;
		if (*begin == '-')
		{
			// Copy the minus sign as-is.
			*current++ = *begin++;
			if (--size == 0)
			{
				// Nothing else beside the negative sign.
				return false;
			}
		}

		// Detect the format by looking for a prefix.
		int base;
		if (*begin == '0')
		{
			++begin;
			if (--size == 0)
			{
				// This is just the number 0. Early out.
				t_value = 0;
				return true;
			}

			switch (*begin)
			{
			case 'x':
			case 'X':
				// Assume hex.
				++begin;
				--size;
				base = 16;
				break;

			case 'b':
			case 'B':
				// Assume binary.
				++begin;
				--size;
				base = 2;
				break;

			default:
				// Assume octal.
				base = 8;
				break;
			}
		}
		else
		{
			// Assume decimal.
			base = 10;
		}

		// Copy the rest of the number to the local buffer.
		std::strncpy(current, begin, size);
		current += size;
		auto const [last, ec] = std::from_chars(buffer, current, t_value, base);
		if ((ec != std::errc{}) || (last != current))
		{
			// Either parsing failed or we didn't use all the chars in the string.
			return false;
		}
	}

	return true;
}

}
