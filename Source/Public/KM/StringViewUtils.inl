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
		static_assert(!std::is_same<TChar, TChar>, "km::toStringView(): Unsupported char type.");
	}
}

template<typename TChar>
constexpr BasicStringView<TChar const, std::char_traits<std::remove_const_t<TChar>>> toConstStringView(TChar const* t_szString) noexcept
{
	return toStringView(t_szString);
}

template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar, TCharTraits> toStringView(std::basic_string<TChar, TCharTraits, TAllocator>& t_string)
{
	if (t_string.empty())
	{
		return {};
	}

	return { t_string.data(), t_string.length() };
}

template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> toStringView(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string)
{
	if (t_string.empty())
	{
		return {};
	}

	return { t_string.data(), t_string.length() };
}

template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> toConstStringView(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string)
{
	return toStringView(t_string);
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
BasicStringView<TChar, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator>& t_string)
{
	return trim(toStringView(t_string));
}

template<typename TChar, typename TCharTraits, typename TAllocator>
BasicStringView<TChar const, TCharTraits> trim(std::basic_string<TChar, TCharTraits, TAllocator> const& t_string)
{
	return trim(toStringView(t_string));
}
}
