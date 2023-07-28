//!
//! @file   km/number_utils.inl
//! @author KanjiMachine
//! @brief  Utilities for converting numbers to strings or byte arrays and viceversa.
//!

#pragma once

#include "number_utils.h"

// C++
#include <charconv>
#include <climits>
#include <cmath>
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

namespace detail_number_utils
{

template<bool SwapBytes, typename T>
bool _number_to_byte_array(span<std::byte> t_bytes, T t_value) noexcept
{
#if !KM_NUMBER_UTILS_NO_BUFFER_CHECK
	if (t_bytes.get_size() < sizeof(T))
	{
		// Wrong buffer size.
		return false;
	}
#endif

	if constexpr (std::is_integral_v<T>)
	{
		// Before C++20, signed integers are not guaranteed to use 2's complement. However, C++ doesn't provide a way to test it at compile-time, so we just assume it here.
		// We're also assuming no trap representations nor padding bits for integer types (guaranteed as of C++20).

		// Integral types can be byte-swapped safely before memcpy-ing them.
		if constexpr (SwapBytes)
		{
			// Swap bytes before copying to byte array.
			t_value = byteswap(t_value);
		}
		std::memcpy(t_bytes.get_data(), &t_value, sizeof(T));
	}
	else if constexpr (std::is_floating_point_v<T>)
	{
		static_assert(std::numeric_limits<T>::is_iec559, "Conversion from floating point types other than IEEE 754 is not implemented yet.");

		// Do now allow conversion of NaN values.
		if (std::isnan(t_value))
		{
			return false;
		}

		// Floating point types cannot be byte-swapped with byteswap(), so we do it in the output byte buffer.
		std::memcpy(t_bytes.get_data(), &t_value, sizeof(T));

		if constexpr (SwapBytes)
		{
			// Swap bytes.
			constexpr std::size_t half_size = sizeof(T) / 2;
			for (std::size_t i = 0; i < half_size; ++i)
			{
				using std::swap;
				swap(t_bytes[i], t_bytes[sizeof(T) - i]);
			}
		}
	}
	else
	{
		static_assert(traits::static_error_v<T>, "Type T is not a valid arithmetic type.");
	}

	return true;
}

template<bool SwapBytes, typename T>
bool _byte_array_to_number(span<std::byte const> t_bytes, T& t_value) noexcept
{
#if !KM_NUMBER_UTILS_NO_BUFFER_CHECK
	if (t_bytes.get_size() < sizeof(T))
	{
		// Wrong buffer size.
		return false;
	}
#endif

	if constexpr (std::is_integral_v<T>)
	{
		// Before C++20, signed integers are not guaranteed to use 2's complement. However, C++ doesn't provide a way to test it at compile-time, so we just assume it here.

		// Integral types can be byte-swapped safely before memcpy-ing them.
		std::memcpy(&t_value, t_bytes.get_data(), sizeof(T));

		if constexpr (SwapBytes)
		{
			// Swap bytes to match native endianness.
			t_value = byteswap(t_value);
		}

		// We're also assuming no trap representations nor padding bits for integer types (guaranteed as of C++20).
		return true;
	}
	else if constexpr (std::is_floating_point_v<T>)
	{
		static_assert(std::numeric_limits<T>::is_iec559, "Conversion to floating point types other than IEEE 754 is not implemented yet.");

		if constexpr (SwapBytes)
		{
			// Floating point types cannot be byte-swapped with byteswap(), so we do it in a temporary byte buffer.
			std::byte buffer[sizeof(T)];
			std::memcpy(buffer, t_bytes.get_data(), sizeof(buffer));

			// Swap bytes.
			constexpr std::size_t half_size = sizeof(T) / 2;
			for (std::size_t i = 0; i < half_size; ++i)
			{
				using std::swap;
				swap(buffer[i], buffer[sizeof(T) - i]);
			}

			std::memcpy(&t_value, buffer, sizeof(T));
		}
		else
		{
			std::memcpy(&t_value, t_bytes.get_data(), sizeof(T));
		}

		// Do now allow conversion of NaN values.
		return !std::isnan(t_value);
	}
	else
	{
		static_assert(traits::static_error_v<T>, "Type T is not a valid arithmetic type.");
	}
}

}

template<endian Endian, typename T, typename>
bool number_to_byte_array(span<std::byte> t_bytes, T t_value) noexcept
{
	static_assert((endian::native == endian::little) || (endian::native == endian::big) || traits::static_error_v<T>, "Native endian-ness must be either 'little' or 'big'. Other values are not supported.");
	return detail_number_utils::_number_to_byte_array<Endian != endian::native>(t_bytes, t_value);
}

template<typename T, typename>
bool number_to_byte_array(span<std::byte> t_bytes, T t_value, endian t_endian) noexcept
{
	static_assert((endian::native == endian::little) || (endian::native == endian::big) || traits::static_error_v<T>, "Native endian-ness must be either 'little' or 'big'. Other values are not supported.");
	if (t_endian == endian::native)
	{
		return detail_number_utils::_number_to_byte_array<false>(t_bytes, t_value);
	}
	else
	{
		return detail_number_utils::_number_to_byte_array<true>(t_bytes, t_value);
	}
}

template<endian Endian, typename T, typename>
bool byte_array_to_number(span<std::byte const> t_bytes, T& t_value) noexcept
{
	static_assert((endian::native == endian::little) || (endian::native == endian::big) || traits::static_error_v<T>, "Native endian-ness must be either 'little' or 'big'. Other values are not supported.");
	return detail_number_utils::_byte_array_to_number<Endian != endian::native>(t_bytes, t_value);
}

template<typename T, typename>
bool byte_array_to_number(span<std::byte const> t_bytes, T& t_value, endian t_endian) noexcept
{
	static_assert((endian::native == endian::little) || (endian::native == endian::big) || traits::static_error_v<T>, "Native endian-ness must be either 'little' or 'big'. Other values are not supported.");
	if (t_endian == endian::native)
	{
		return detail_number_utils::_byte_array_to_number<false>(t_bytes, t_value);
	}
	else
	{
		return detail_number_utils::_byte_array_to_number<true>(t_bytes, t_value);
	}
}

}
