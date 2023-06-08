//!
//! @file   KM/StringViewUtils.inl
//! @author KanjiMachine
//! @brief  Utility functions for inter-operation with STL strings and string literals.
//!

#pragma once

#include "StringViewUtils.h"

#include "ConstexprUtils.h"

namespace km
{
template<typename TChar, typename TCharTraits>
std::basic_ostream<TChar, TCharTraits>& operator<<(std::basic_ostream<TChar, TCharTraits>& t_stream, BasicStringView<TChar, TCharTraits> t_string)
{
	return operator<<(t_stream, static_cast<BasicStringView<TChar const, TCharTraits>>(t_string));
}

template<typename TChar, typename TCharTraits>
std::basic_ostream<TChar, TCharTraits>& operator<<(std::basic_ostream<TChar, TCharTraits>& t_stream, BasicStringView<TChar const, TCharTraits> t_string)
{
	std::size_t const streamWidth = t_stream.width();
	std::size_t const stringLength = t_string.GetLength();
	std::size_t paddingCount = (streamWidth > stringLength) ? (streamWidth - stringLength) : 0;
	bool const fillAfter = (t_stream.flags() & std::ios_base::adjustfield) == std::ios_base::left;
	if ((paddingCount > 0) && !fillAfter)
	{
		// Insert padding chars.
		typename TCharTraits::int_type const eof = TCharTraits::eof();
		TChar const fill = t_stream.fill();
		while (paddingCount > 0)
		{
			--paddingCount;
			if (t_stream.rdbuf()->sputc(fill) == eof)
			{
				// Stop.
				return t_stream;
			}
		}
	}

	// Insert string chars.
	if (t_stream.rdbuf()->sputn(t_string.GetData(), stringLength) < stringLength)
	{
		// Stop.
		return t_stream;
	}

	if ((paddingCount > 0) && fillAfter)
	{
		// Insert padding chars.
		typename TCharTraits::int_type const eof = TCharTraits::eof();
		TChar const fill = t_stream.fill();
		while (paddingCount > 0)
		{
			--paddingCount;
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

template<typename TChar>
constexpr BasicStringView<TChar, std::char_traits<std::remove_const_t<TChar>>> toStringView(TChar* t_szString) noexcept
{
	using CharTraits = std::char_traits<std::remove_const_t<TChar>>;
	if constexpr (std::is_same_v<typename CharTraits::char_type, char>)
	{
		return { t_szString, t_szString ? strlen(t_szString) : 0 };
	}
	else if constexpr (std::is_same_v<typename CharTraits::char_type, wchar_t>)
	{
		return { t_szString, t_szString ? wcslen(t_szString) : 0 };
	}
	else
	{
		static_assert(!std::is_same_v<TChar, TChar>, "km::toStringView(): Unsupported char type.");
	}
}

template<typename TChar>
constexpr BasicStringView<TChar const, std::char_traits<std::remove_const_t<TChar>>> toConstStringView(TChar const* t_szString) noexcept
{
	return toStringView(t_szString);
}

template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar, TCharTraits> toStringView(std::basic_string<TChar, TCharTraits, TAllocator>& t_string) noexcept
{
	if (t_string.empty())
	{
		return {};
	}

	return { t_string.data(), t_string.length() };
}

template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> toStringView(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string) noexcept
{
	if (t_string.empty())
	{
		return {};
	}

	return { t_string.data(), t_string.length() };
}

template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> toConstStringView(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string) noexcept
{
	return toStringView(t_string);
}

template<typename TChar, typename TCharTraits>
std::basic_string<std::remove_const_t<TChar>, TCharTraits> toStdString(BasicStringView<TChar, TCharTraits> t_string)
{
	return { t_string.GetConstBeginIterator(), t_string.GetConstEndIterator() };
}

template<typename TChar, typename TCharTraits>
constexpr BasicStringView<TChar, TCharTraits> trim(BasicStringView<TChar, TCharTraits> t_string) noexcept
{
	std::size_t left = 0;
	while ((left < t_string.GetLength()) && isspace((unsigned char)(t_string[left])))
	{
		++left;
	}

	std::size_t right = t_string.GetLength() - 1;
	while ((right >= left) && isspace((unsigned char)(t_string[right])))
	{
		--right;
	}

	return { t_string.GetData() + left, (right - left + 1) };
}

template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator>& t_string) noexcept
{
	return trim(toStringView(t_string));
}

template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string) noexcept
{
	return trim(toStringView(t_string));
}
}
