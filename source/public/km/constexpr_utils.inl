//!
//! @file   km/constexpr_utils.inl
//! @author KanjiMachine
//! @brief  Collection of constexpr utility functions.
//!

#pragma once

#include "constexpr_utils.h"

// C++
#include <cctype>
#include <climits>

namespace km
{

constexpr int strcmp(char const* t_left, char const* t_right) noexcept
{
	while (*t_left || *t_right)
	{
		int const diff = static_cast<unsigned char>(*t_left) - static_cast<unsigned char>(*t_right);
		if (diff != 0)
		{
			return diff;
		}
		++t_left;
		++t_right;
	}

	// The two strings are equal.
	return 0;
}

constexpr int strncmp(char const* t_left, char const* t_right, std::size_t t_max_length) noexcept
{
	while ((t_max_length > 0) && (*t_left || *t_right))
	{
		int const diff = static_cast<unsigned char>(*t_left) - static_cast<unsigned char>(*t_right);
		if (diff != 0)
		{
			return diff;
		}
		++t_left;
		++t_right;
		--t_max_length;
	}

	// The two strings are equal.
	return 0;
}

constexpr int strcasecmp(char const* t_left, char const* t_right) noexcept
{
	while (*t_left || *t_right)
	{
		int const diff = toupper(static_cast<unsigned char>(*t_left)) - toupper(static_cast<unsigned char>(*t_right));
		if (diff != 0)
		{
			return diff;
		}
		++t_left;
		++t_right;
	}

	// The two strings are equal.
	return 0;
}

constexpr int strncasecmp(char const* t_left, char const* t_right, std::size_t t_max_length) noexcept
{
	while ((t_max_length > 0) && (*t_left || *t_right))
	{
		int const diff = toupper(static_cast<unsigned char>(*t_left)) - toupper(static_cast<unsigned char>(*t_right));
		if (diff != 0)
		{
			return diff;
		}
		++t_left;
		++t_right;
		--t_max_length;
	}

	// The two strings are equal.
	return 0;
}

constexpr std::size_t strlen(char const* t_string) noexcept
{
	char const* end = t_string;
	while (*end)
	{
		++end;
	}
	return end - t_string;
}

constexpr std::size_t strnlen(const char* t_string, std::size_t t_max_length) noexcept
{
	char const* end = t_string;
	while (t_max_length && *end)
	{
		++end;
		--t_max_length;
	}
	return end - t_string;
}

constexpr std::size_t wcslen(wchar_t const* t_string) noexcept
{
	wchar_t const* end = t_string;
	while (*end)
	{
		++end;
	}
	return end - t_string;
}

constexpr int isspace(int t_ch) noexcept
{
	auto const c = (unsigned char)t_ch;
	return
		(c == ' ') || // Space (0x20)
		(c == '\f') || // Form feed (0x0c)
		(c == '\n') || // Line feed (0x0a)
		(c == '\r') || // Carriage return (0x0d)
		(c == '\t') || // Horizontal tab (0x09)
		(c == '\v'); // Vertical tab (0x0b)
}

constexpr int toupper(int t_ch) noexcept
{
	if ((t_ch >= 'a') && (t_ch <= 'z'))
	{
		t_ch += ('A' - 'a');
	}
	return t_ch;
}

constexpr int tolower(int t_ch) noexcept
{
	if ((t_ch >= 'A') && (t_ch <= 'Z'))
	{
		t_ch += ('a' - 'A');
	}
	return t_ch;
}

template<typename T, typename U>
constexpr T exchange(T& t_object, U&& t_new_value) noexcept(std::conjunction_v<std::is_nothrow_move_constructible<T>, std::is_nothrow_assignable<T&, U>>)
{
	T old_value = std::move(t_object);
	t_object = std::forward<U>(t_new_value);
	return old_value;
}

template<typename T, std::size_t Size>
constexpr std::size_t array_size(T const (&t_array)[Size]) noexcept
{
	return Size;
}

template<typename T, size_t Size>
constexpr T array_sum(T const (&t_array)[Size]) noexcept
{
	T total = 0;
	for (std::size_t i = 0; i < Size; ++i)
	{
		total += t_array[i];
	}
	return total;
}

template<typename T, typename>
constexpr T euclidean_div(T t_a, T t_b) noexcept
{
	return ((t_a >= 0) ? t_a : (t_a - t_b + 1)) / t_b;
}

template<typename T, typename>
constexpr T euclidean_mod(T t_a, T t_b) noexcept
{
	return t_a - (euclidean_div(t_a, t_b) * t_b);
}

template<typename T, typename>
constexpr bool is_power_of_2(T t_value) noexcept
{
	return (t_value != 0) && ((t_value & (t_value - 1)) == 0);
}

template<typename T, typename>
constexpr std::make_signed_t<T> as_signed(T t_value) noexcept
{
	using signed_t = std::make_signed_t<T>;
	if (t_value >= 0)
	{
		// t_value fits the value range for signed_t.
		return signed_t(t_value);
	}
	else
	{
		// t_value represents a negative number. We invert its bit representation so that it can be safely converted to its signed counterpart, then flip the bits again.
		return ~signed_t(~t_value);
	}
}

template<typename T, typename>
constexpr std::make_unsigned_t<T> as_unsigned(T t_value) noexcept
{
	using unsigned_t = std::make_unsigned_t<T>;
	if (t_value >= 0)
	{
		// t_value fits the value range for unsigned_t.
		return unsigned_t(t_value);
	}
	else
	{
		// t_value is a negative number. We invert its bit representation so that it can be safely converted to its unsigned counterpart, then flip the bits again.
		return ~unsigned_t(~t_value);
	}
}

template<std::size_t Bits, typename T, typename>
constexpr T from_signed_with_bits(T t_value) noexcept
{
	static_assert(Bits > 0, "The amount of bits must be > 0.");
	static_assert(Bits < (sizeof(T) * CHAR_BIT), "The value being converted has too many bits; please use a bigger destination type.");
	constexpr T sign_bit = T{ 1 } << (Bits - 1);
	return (t_value ^ sign_bit) - sign_bit;
}

constexpr int hex_digit_to_int(char t_digit) noexcept
{
	if ((t_digit >= '0') && (t_digit <= '9'))
	{
		return t_digit - '0';
	}
	else if ((t_digit >= 'a') && (t_digit <= 'f'))
	{
		return (t_digit - 'a') + 10;
	}
	else if ((t_digit >= 'A') && (t_digit <= 'F'))
	{
		return (t_digit - 'A') + 10;
	}
	else
	{
		return -1;
	}
}

constexpr char hex_digit_to_char(int t_digit) noexcept
{
	if ((t_digit >= 0) && (t_digit <= 9))
	{
		return char(t_digit) + '0';
	}
	else if ((t_digit >= 10) && (t_digit <= 15))
	{
		return char(t_digit - 10) + 'a';
	}
	else
	{
		return '\0';
	}
}

}
