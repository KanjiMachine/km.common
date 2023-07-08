//!
//! @file   km/string_view_utils.inl
//! @author KanjiMachine
//! @brief  Utility functions for inter-operation with STL strings and string literals.
//!

#pragma once

#include "string_view_utils.h"

#include "constexpr_utils.h"

namespace km
{

template<typename T, typename Traits>
std::basic_ostream<T, Traits>& operator<<(std::basic_ostream<T, Traits>& t_stream, basic_string_view<T, Traits> t_string)
{
	return operator<<(t_stream, static_cast<basic_string_view<T const, Traits>>(t_string));
}

template<typename T, typename Traits>
std::basic_ostream<T, Traits>& operator<<(std::basic_ostream<T, Traits>& t_stream, basic_string_view<T const, Traits> t_string)
{
	std::size_t const stream_width = t_stream.width();
	std::size_t const string_length = t_string.get_length();
	std::size_t padding_count = (stream_width > string_length) ? (stream_width - string_length) : 0;
	bool const fill_after = (t_stream.flags() & std::ios_base::adjustfield) == std::ios_base::left;
	if ((padding_count > 0) && !fill_after)
	{
		// Insert padding chars.
		typename Traits::int_type const eof = Traits::eof();
		T const fill = t_stream.fill();
		while (padding_count > 0)
		{
			--padding_count;
			if (t_stream.rdbuf()->sputc(fill) == eof)
			{
				// Stop.
				return t_stream;
			}
		}
	}

	// Insert string chars.
	if (t_stream.rdbuf()->sputn(t_string.get_data(), string_length) < string_length)
	{
		// Stop.
		return t_stream;
	}

	if ((padding_count > 0) && fill_after)
	{
		// Insert padding chars.
		typename Traits::int_type const eof = Traits::eof();
		T const fill = t_stream.fill();
		while (padding_count > 0)
		{
			--padding_count;
			if (t_stream.rdbuf()->sputc(fill) == eof)
			{
				// Stop.
				return t_stream;
			}
		}
	}

	// Reset width.
	t_stream.width(0);
	return t_stream;
}

template<typename T>
constexpr basic_string_view<T, std::char_traits<std::remove_const_t<T>>> to_string_view(T* t_string) noexcept
{
	using char_traits_t = std::char_traits<std::remove_const_t<T>>;
	if constexpr (std::is_same_v<typename char_traits_t::char_type, char>)
	{
		return { t_string, t_string ? strlen(t_string) : 0 };
	}
	else if constexpr (std::is_same_v<typename char_traits_t::char_type, wchar_t>)
	{
		return { t_string, t_string ? wcslen(t_string) : 0 };
	}
	else
	{
		static_assert(!std::is_same_v<T, T>, "km::to_string_view(): Unsupported char type.");
	}
}

template<typename T>
constexpr basic_string_view<T const, std::char_traits<std::remove_const_t<T>>> to_const_string_view(T const* t_string) noexcept
{
	return to_string_view(t_string);
}

template<typename T, typename Traits, typename Allocator>
basic_string_view<T, Traits> to_string_view(std::basic_string<T, Traits, Allocator>& t_string) noexcept
{
	if (t_string.empty())
	{
		return {};
	}

	return { t_string.data(), t_string.length() };
}

template<typename T, typename Traits, typename Allocator>
basic_string_view<T const, Traits> to_string_view(std::basic_string<T, Traits, Allocator> const& t_string) noexcept
{
	if (t_string.empty())
	{
		return {};
	}

	return { t_string.data(), t_string.length() };
}

template<typename T, typename Traits, typename Allocator>
basic_string_view<T const, Traits> to_const_string_view(std::basic_string<T, Traits, Allocator> const& t_string) noexcept
{
	return to_string_view(t_string);
}

template<typename T, typename Traits>
std::basic_string<std::remove_const_t<T>, Traits> to_std_string(basic_string_view<T, Traits> t_string)
{
	return { t_string.cbegin(), t_string.cend() };
}

template<typename T, typename Traits>
constexpr basic_string_view<T, Traits> trim(basic_string_view<T, Traits> t_string) noexcept
{
	return t_string.trim();
}

template<typename T, typename Traits, typename Allocator>
basic_string_view<T, Traits> trim(std::basic_string<T, Traits, Allocator>& t_string) noexcept
{
	return trim(to_string_view(t_string));
}

template<typename T, typename Traits, typename Allocator>
basic_string_view<T const, Traits> trim(std::basic_string<T, Traits, Allocator> const& t_string) noexcept
{
	return trim(to_string_view(t_string));
}

}
