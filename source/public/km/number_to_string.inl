//!
//! @file   km/number_to_string.inl
//! @author KanjiMachine
//! @brief  Utilities for number-to-string conversion and viceversa.
//!

#pragma once

#include "number_to_string.h"

#include "traits.h"

// C++
#include <charconv>
#include <climits>
#include <cstring>

namespace km
{
template<ENumberToStringFormat KFormat, typename T, typename>
bool numberToString(StringView& t_string, T t_value)
{
	if constexpr (std::is_floating_point_v<T>)
	{
		// We support only decimal notation for floating points.
		static_assert(KFormat == ENumberToStringFormat::Decimal, "numberToString() only supports decimal format for floating point numbers.");

		if (t_string.IsEmpty())
		{
			return false;
		}

		char* const pBegin = t_string.GetData();
		char* const pEnd = pBegin + t_string.GetLength();
		auto const [ pLast, ec ] = std::to_chars(pBegin, pEnd, t_value);
		if (ec != std::errc{})
		{
			return false;
		}

		// Trim out the part that hasn't been used.
		t_string = t_string.SubString(0, pLast - pBegin);
	}
	else
	{
		char* pBegin;
		int base;
		if constexpr (KFormat == ENumberToStringFormat::Decimal)
		{
			// Check that the buffer is valid.
			if (t_string.IsEmpty())
			{
				return false;
			}
			pBegin = t_string.GetData();
			base = 10;
		}
		else if constexpr (KFormat == ENumberToStringFormat::Hex)
		{
			// Check that there is enough space for the prefix '0x'.
			if (t_string.GetSize() < 2)
			{
				return false;
			}
			pBegin = t_string.GetData() + 2;
			base = 16;
		}
		else if constexpr (KFormat == ENumberToStringFormat::Binary)
		{
			// Check that there is enough space for the prefix '0b'.
			if (t_string.GetSize() < 2)
			{
				return false;
			}
			pBegin = t_string.GetData() + 2;
			base = 2;
		}
		else if constexpr (KFormat == ENumberToStringFormat::Octal)
		{
			// Check that there is enough space for the prefix '0'.
			if (t_string.GetSize() < 1)
			{
				return false;
			}
			pBegin = t_string.GetData() + 2;
			base = 8;
		}
		char* const pEnd = t_string.GetData() + t_string.GetSize();

		auto const [ pLast, ec ] = std::to_chars(pBegin, pEnd, t_value, base);
		if (ec != std::errc{})
		{
			return false;
		}

		// Trim out the part that hasn't been used.
		t_string = t_string.SubString(0, pLast - t_string.GetData());

		if constexpr (KFormat == ENumberToStringFormat::Hex)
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
		else if constexpr (KFormat == ENumberToStringFormat::Binary)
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
		else if constexpr (KFormat == ENumberToStringFormat::Octal)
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
bool stringToNumber(ConstStringView t_string, T& t_value)
{
	if constexpr (std::is_floating_point_v<T>)
	{
		// We support only decimal notation for floating points, so no need to check the prefix and determine the format.
		if (t_string.IsEmpty())
		{
			return false;
		}

		char const* const pBegin = t_string.GetData();
		char const* const pEnd = pBegin + t_string.GetLength();
		auto const [ pLast, ec ] = std::from_chars(pBegin, pEnd, t_value);
		if ((ec != std::errc{}) || (pLast != pEnd))
		{
			// Either parsing failed or we didn't use all the chars in the string.
			return false;
		}
	}
	else
	{
		// This is the max length for a string representation of a number, which is a binary number with its prefix.
		constexpr std::size_t kMaxLength = (CHAR_BIT * sizeof(T)) + 2;

		std::size_t size = t_string.GetLength();
		if ((size == 0) || (size > kMaxLength))
		{
			// Not a valid number.
			return false;
		}

		// Use a temporary buffer that is as big as the biggest representation we can get.
		// We need to strip the prefix before parsing the string with std::from_chars.
		char buffer[kMaxLength];

		char const* pBegin = t_string.GetData();
		char* pLocal = buffer;
		if (*pBegin == '-')
		{
			// Copy the minus sign as-is.
			*pLocal++ = *pBegin++;
			if (--size == 0)
			{
				// Nothing else beside the negative sign.
				return false;
			}
		}

		// Detect the format by looking for a prefix.
		int base;
		if (*pBegin == '0')
		{
			++pBegin;
			if (--size == 0)
			{
				// This is just the number 0. Early out.
				t_value = 0;
				return true;
			}

			switch (*pBegin)
			{
			case 'x':
			case 'X':
				// Assume hex.
				++pBegin;
				--size;
				base = 16;
				break;

			case 'b':
			case 'B':
				// Assume binary.
				++pBegin;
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
		std::strncpy(pLocal, pBegin, size);
		pLocal += size;
		auto const [pLast, ec] = std::from_chars(buffer, pLocal, t_value, base);
		if ((ec != std::errc{}) || (pLast != pLocal))
		{
			// Either parsing failed or we didn't use all the chars in the string.
			return false;
		}
	}

	return true;
}
}
