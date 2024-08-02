//!
//! \file   km/number_utils.inl
//! \author KanjiMachine
//! \brief  Utilities for converting numbers to strings or bytes and viceversa.
//!

#pragma once

#include "number_utils.h"

// C++
#include <algorithm>
#include <charconv>
#include <climits>
#include <cmath>
#include <cstring>

#include "math_utils.h"

namespace km
{

template<typename T, number_to_string_format Format, std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>*>
constexpr std::size_t get_number_to_string_minimum_string_length()
{
	if constexpr (std::is_floating_point_v<T>)
	{
		// We support only decimal notation for floating points.
		static_assert(Format == number_to_string_format::decimal, "km::number_to_string() supports only decimal format for floating point numbers.");
		// max_digits10 is the amount of digits required to represent the mantissa.
		auto const max_digits10 = static_cast<std::size_t>(std::numeric_limits<T>::max_digits10);
		// max_exponent10 is the maximum exponent value when 10 is used as power base.
		auto const max_exponent10 = static_cast<std::size_t>(std::numeric_limits<T>::max_exponent10);
		return
			1u + // Minus sign (-) for negative numbers.
			1u + // The decimal point (.) sign.
			std::max(
				// Characters required for scientific notation.
				2u + // Exponent prefix (e+/e-)
				max_digits10 + // Mantissa digits.
				std::max(std::size_t(2u), log_floor(std::size_t(10u), max_exponent10) + 1u), // Exponent digits (minimum 2).
				// Characters required for fixed notation.
				max_digits10 + // Mantissa digits.
				max_exponent10 // Exponent adds 0 to the representation.
			);
	}
	else
	{
		if constexpr (Format == number_to_string_format::decimal)
		{
			// digits10 is the amount of digits that can be always represented by type T; this means every value of type T can be represented with digits10 + 1 digits.
			auto const digits10 = static_cast<std::size_t>(std::numeric_limits<T>::digits10);
			return
				1u + // Minus sign (-) for negative numbers.
				(digits10 + 1u);
		}
		else if constexpr (Format == number_to_string_format::hex)
		{
			// Each digit represents 4 bits.
			return
				2u + // '0x' prefix.
				1u + // Minus sign (-) for negative numbers.
				div_ceil(sizeof(T) * CHAR_BIT, std::size_t(4u));
		}
		else if constexpr (Format == number_to_string_format::binary)
		{
			// Each digit represents 1 bit.
			return
				2u + // '0b' prefix.
				1u + // Minus sign (-) for negative numbers.
				(sizeof(T) * CHAR_BIT);
		}
		else if constexpr (Format == number_to_string_format::octal)
		{
			// Each digit represents 3 bits.
			return
				1u + // '0' prefix.
				1u + // Minus sign (-) for negative numbers.
				div_ceil(sizeof(T) * CHAR_BIT, std::size_t(3u));
		}
		else
		{
			static_assert(traits::static_error_v<T>, "Unsupported Format value.");
		}
	}
}

template<typename T, std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>*>
constexpr std::size_t get_string_to_number_minimum_string_length()
{
	if constexpr (std::is_floating_point_v<T>)
	{
		// We support only decimal notation for floating points.
		return get_number_to_string_minimum_string_length<T, number_to_string_format::decimal>();
	}
	else
	{
		// Return the biggest among all the minimum requirement for each representation.
		return std::max({
			get_number_to_string_minimum_string_length<T, number_to_string_format::decimal>(),
			get_number_to_string_minimum_string_length<T, number_to_string_format::hex>(),
			get_number_to_string_minimum_string_length<T, number_to_string_format::octal>(),
			get_number_to_string_minimum_string_length<T, number_to_string_format::binary>()
		});
	}
}

template<number_to_string_format Format, typename T, std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>*>
char* number_to_string(T t_value, char* t_out, char* t_end)
{
	if constexpr (std::is_floating_point_v<T>)
	{
		// We support only decimal notation for floating points.
		static_assert(Format == number_to_string_format::decimal, "km::number_to_string() supports only decimal format for floating point numbers.");

		if (t_end == t_out)
		{
			return nullptr;
		}

		auto const [ last, ec ] = std::to_chars(t_out, t_end, t_value);
		if (ec != std::errc{})
		{
			return nullptr;
		}

		return last;
	}
	else
	{
		char* out = t_out;
		int base;
		if constexpr (Format == number_to_string_format::decimal)
		{
			// Check that the buffer is valid.
			if (t_end == out)
			{
				return nullptr;
			}
			base = 10;
		}
		else if constexpr (Format == number_to_string_format::hex)
		{
			// Check that there is enough space for the prefix '0x'.
			if ((t_end - out) < 2)
			{
				return nullptr;
			}

			out += 2;
			base = 16;
		}
		else if constexpr (Format == number_to_string_format::binary)
		{
			// Check that there is enough space for the prefix '0b'.
			if ((t_end - out) < 2)
			{
				return nullptr;
			}
			out += 2;
			base = 2;
		}
		else if constexpr (Format == number_to_string_format::octal)
		{
			// Check that there is enough space for the prefix '0'.
			if ((t_end - out) < 1)
			{
				return nullptr;
			}
			++out;
			base = 8;
		}

		auto const [ last, ec ] = std::to_chars(out, t_end, t_value, base);
		if (ec != std::errc{})
		{
			return nullptr;
		}

		if constexpr (Format == number_to_string_format::hex)
		{
			// Write the hex prefix.
			if constexpr (std::is_signed_v<T>)
			{
				if (t_value < 0)
				{
					// Move the minus sign at the beginning.
					t_out[0] = '-';
					t_out[1] = '0';
					t_out[2] = 'x';
				}
				else
				{
					t_out[0] = '0';
					t_out[1] = 'x';
				}
			}
			else
			{
				t_out[0] = '0';
				t_out[1] = 'x';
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
					t_out[0] = '-';
					t_out[1] = '0';
					t_out[2] = 'b';
				}
				else
				{
					t_out[0] = '0';
					t_out[1] = 'b';
				}
			}
			else
			{
				t_out[0] = '0';
				t_out[1] = 'x';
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
					t_out[0] = '-';
					t_out[1] = '0';
				}
				else
				{
					t_out[0] = '0';
				}
			}
			else
			{
				t_out[0] = '0';
			}
		}

		return last;
	}
}

template<typename T, std::enable_if_t<traits::is_number_type_convertible_to_string_v<T>>*>
char const* string_to_number(T& t_value, char const* t_in, char const* t_end)
{
	if constexpr (std::is_floating_point_v<T>)
	{
		// We support only decimal notation for floating points, so no need to check the prefix and determine the format.
		if (t_end == t_in)
		{
			return nullptr;
		}

		auto const [ last, ec ] = std::from_chars(t_in, t_end, t_value);
		if (ec != std::errc{})
		{
			// Parsing failed.
			return nullptr;
		}

		return last;
	}
	else
	{
		// This is the max length for a string representation of a number, excluding its prefix.
		constexpr std::size_t max_length = (CHAR_BIT * sizeof(T));

		if (t_end == t_in)
		{
			// Not a valid number.
			return nullptr;
		}

		// Use a temporary buffer that is as big as the biggest representation we can get.
		// We need to strip the prefix before parsing the string with std::from_chars.
		char buffer[max_length];

		char* current = buffer;
		if (*t_in == '-')
		{
			// Copy the minus sign as-is.
			*current++ = *t_in++;
			if (t_end == t_in)
			{
				// Nothing else beside the negative sign.
				return nullptr;
			}
		}

		// Detect the format by looking for a prefix.
		int base;
		if (*t_in == '0')
		{
			++t_in;
			if (t_end == t_in)
			{
				// This is just the number 0. Early out.
				t_value = 0;
				return t_in;
			}

			switch (*t_in)
			{
			case 'x':
			case 'X':
				// Assume hex.
				++t_in;
				base = 16;
				break;

			case 'b':
			case 'B':
				// Assume binary.
				++t_in;
				base = 2;
				break;

			case '0':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
				// Assume octal.
				base = 8;
				break;

			default:
				// Unrecognized char. Parse it as 0 and stop here.
				t_value = 0;
				return t_in;
			}
		}
		else
		{
			// Assume decimal.
			base = 10;
		}

		// Copy the rest of the number to the local buffer.
		std::size_t effective_buffer_length = static_cast<std::size_t>(std::min(buffer + max_length - current, t_end - t_in));
		std::memcpy(current, t_in, effective_buffer_length);
		auto const [ last, ec ] = std::from_chars(buffer, current + effective_buffer_length, t_value, base);
		if (ec != std::errc{})
		{
			// Parsing failed.
			return nullptr;
		}

		// last points to the internal buffer; translate it to the parameter input buffer.
		return t_end - (current + effective_buffer_length - last);
	}
}

namespace detail_number_utils
{

// Before C++20, signed integers are not guaranteed to use 2's complement; however, C++ doesn't provide a way to test it at compile-time, so we just assume it here.
// We're also assuming no trap representations nor padding bits for integer types (guaranteed as of C++20).
// Floating points are converted only if they use the corresponding IEEE 754 binary format.

template<typename T>
constexpr std::size_t _floating_point_bytes_length() noexcept
{
	if constexpr (std::is_same_v<T, float>)
	{
		return 32 / CHAR_BIT;
	}
	else if constexpr (std::is_same_v<T, double>)
	{
		return 64 / CHAR_BIT;
	}
	else if constexpr (std::is_same_v<T, long double>)
	{
		return 80 / CHAR_BIT;
	}
	else
	{
		static_assert(traits::static_error_v<T>, "Type T is not a floating-point type.");
	}
}

template<typename T>
constexpr std::size_t _floating_point_bytes_offset() noexcept
{
	if constexpr (endian::native == endian::big)
	{
		return sizeof(T) - _floating_point_bytes_length<T>();
	}
	else
	{
		return 0;
	}
}

template<bool SwapBytes, typename T>
std::byte* _number_to_bytes(T t_value, std::byte* t_out, std::byte* t_end) noexcept
{
	static_assert(traits::is_number_type_convertible_to_bytes_v<T>, "Type T doesn't support number <-> bytes conversion.");

#if !KM_NUMBER_TO_BYTES_NO_BUFFER_CHECK
	if ((t_end - t_out) < get_number_bytes_length<T>())
	{
		// Wrong buffer size.
		return nullptr;
	}
#endif

	if constexpr (std::is_integral_v<T>)
	{
		// Integral types can be byte-swapped safely before memcpy-ing them.
		if constexpr (SwapBytes)
		{
			// Swap bytes before copying to byte array.
			t_value = byteswap(t_value);
		}
		std::memcpy(t_out, &t_value, sizeof(T));
		return t_out + sizeof(T);
	}
	else
	{
		// Do now allow conversion of NaN values.
		if (std::isnan(t_value))
		{
			return nullptr;
		}
		// Floating point types cannot be byte-swapped with byteswap(), so we do it in the output byte buffer.
		std::memcpy(t_out, reinterpret_cast<std::byte const*>(&t_value) + _floating_point_bytes_offset<T>(), _floating_point_bytes_length<T>());
		if constexpr (SwapBytes)
		{
			// Swap bytes.
			std::size_t constexpr half_size = _floating_point_bytes_length<T>() / 2;
			for (std::size_t i = 0; i < half_size; ++i)
			{
				using std::swap;
				swap(t_out[i], t_out[_floating_point_bytes_length<T>() - i]);
			}
		}
		return t_out + _floating_point_bytes_length<T>();
	}
}

template<bool SwapBytes, typename T>
std::byte const* _bytes_to_number(T& t_value, std::byte const* t_in, std::byte const* t_end) noexcept
{
	static_assert(traits::is_number_type_convertible_to_bytes_v<T>, "Type T doesn't support number <-> bytes conversion.");

#if !KM_NUMBER_TO_BYTES_NO_BUFFER_CHECK
	if ((t_end - t_in) < get_number_bytes_length<T>())
	{
		// Wrong buffer size.
		return nullptr;
	}
#endif

	if constexpr (std::is_integral_v<T>)
	{
		// Integral types can be byte-swapped safely after memcpy-ing them.
		std::memcpy(&t_value, t_in, sizeof(T));
		if constexpr (SwapBytes)
		{
			// Swap bytes to match native endianness.
			t_value = byteswap(t_value);
		}
		return t_in + sizeof(T);
	}
	else
	{
		if constexpr (SwapBytes)
		{
			// Floating point types cannot be byte-swapped with byteswap(), so we do it in a temporary byte buffer.
			std::byte buffer[_floating_point_bytes_length<T>()];
			std::memcpy(buffer, t_in, _floating_point_bytes_length<T>());

			// Swap bytes.
			std::size_t constexpr half_size = _floating_point_bytes_length<T>() / 2;
			for (std::size_t i = 0; i < half_size; ++i)
			{
				using std::swap;
				swap(buffer[i], buffer[_floating_point_bytes_length<T>() - i]);
			}

			std::memcpy(reinterpret_cast<std::byte*>(&t_value) + _floating_point_bytes_offset<T>(), buffer, _floating_point_bytes_length<T>());
		}
		else
		{
			std::memcpy(reinterpret_cast<std::byte*>(&t_value) + _floating_point_bytes_offset<T>(), t_in, _floating_point_bytes_length<T>());
		}

		// Do now allow conversion of NaN values.
		if (std::isnan(t_value))
		{
			return nullptr;
		}
		return t_in + _floating_point_bytes_length<T>();
	}
}

}

template<typename T, std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>*>
constexpr std::size_t get_number_bytes_length() noexcept
{
	if constexpr (std::is_integral_v<T>)
	{
		return sizeof(T);
	}
	else
	{
		return detail_number_utils::_floating_point_bytes_length<T>();
	}
}

template<endian Endian, typename T, std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>*>
std::byte* number_to_bytes(T t_value, std::byte* t_out, std::byte* t_end) noexcept
{
	static_assert((endian::native == endian::little) || (endian::native == endian::big) || traits::static_error_v<T>, "Native endian-ness must be either 'little' or 'big'. Other values are not supported.");
	return detail_number_utils::_number_to_bytes<Endian != endian::native>(t_value, t_out, t_end);
}

template<typename T, std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>*>
std::byte* number_to_bytes(T t_value, std::byte* t_out, std::byte* t_end, endian t_endian) noexcept
{
	static_assert((endian::native == endian::little) || (endian::native == endian::big) || traits::static_error_v<T>, "Native endian-ness must be either 'little' or 'big'. Other values are not supported.");
	if (t_endian == endian::native)
	{
		return detail_number_utils::_number_to_bytes<false>(t_value, t_out, t_end);
	}
	else
	{
		return detail_number_utils::_number_to_bytes<true>(t_value, t_out, t_end);
	}
}

template<endian Endian, typename T, std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>*>
std::byte const* bytes_to_number(T& t_value, std::byte const* t_in, std::byte const* t_end) noexcept
{
	static_assert((endian::native == endian::little) || (endian::native == endian::big) || traits::static_error_v<T>, "Native endian-ness must be either 'little' or 'big'. Other values are not supported.");
	return detail_number_utils::_bytes_to_number<Endian != endian::native>(t_value, t_in, t_end);
}

template<typename T, std::enable_if_t<traits::is_number_type_convertible_to_bytes_v<T>>*>
std::byte const* bytes_to_number(T& t_value, std::byte const* t_in, std::byte const* t_end, endian t_endian) noexcept
{
	static_assert((endian::native == endian::little) || (endian::native == endian::big) || traits::static_error_v<T>, "Native endian-ness must be either 'little' or 'big'. Other values are not supported.");
	if (t_endian == endian::native)
	{
		return detail_number_utils::_bytes_to_number<false>(t_value, t_in, t_end);
	}
	else
	{
		return detail_number_utils::_bytes_to_number<true>(t_value, t_in, t_end);
	}
}

}
