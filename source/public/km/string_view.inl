//!
//! @file   km/string_view.inl
//! @author KanjiMachine
//! @brief  Custom string view class.
//!

#pragma once

#include "string_view.h"

#include "constexpr_utils.h"
#include "hash/fnv1a.h"

// C++
#include <algorithm>
#include <utility>

namespace km
{
template<typename TChar, typename TCharTraits>
constexpr BasicStringView<TChar, TCharTraits>::BasicStringView() noexcept :
	Base{}
{
}

template<typename TChar, typename TCharTraits>
constexpr BasicStringView<TChar, TCharTraits>::BasicStringView(TChar* t_szString, std::size_t t_length) noexcept :
	Base{ t_szString, t_length }
{
}

template<typename TChar, typename TCharTraits>
template<std::size_t KLength>
constexpr BasicStringView<TChar, TCharTraits>::BasicStringView(TChar(&t_string)[KLength]) noexcept :
	Base{ t_string, KLength - 1 }
{
}

template<typename TChar, typename TCharTraits>
constexpr BasicStringView<TChar, TCharTraits>::BasicStringView(BasicStringView&& t_other) noexcept :
	Base{ std::move(t_other) }
{
}

template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::SizeType BasicStringView<TChar, TCharTraits>::GetLength() const noexcept
{
	return GetSize();
}

template<typename TChar, typename TCharTraits>
constexpr BasicStringView<TChar, TCharTraits> BasicStringView<TChar, TCharTraits>::SubString(SizeType t_fromPos, SizeType t_length) const noexcept
{
	std::size_t const length = GetLength();
	if ((t_length == 0) || (t_fromPos >= length))
	{
		return {};
	}

	return { GetData() + t_fromPos, std::min(t_length, length - t_fromPos) };
}

template<typename TChar, typename TCharTraits>
constexpr bool BasicStringView<TChar, TCharTraits>::StartsWith(BasicStringView t_prefix) const noexcept
{
	std::size_t const length = GetLength();
	std::size_t const prefixLength = t_prefix.GetLength();
	if (length < prefixLength)
	{
		return false;
	}

	return SubString(0, prefixLength) == t_prefix;
}

template<typename TChar, typename TCharTraits>
constexpr bool BasicStringView<TChar, TCharTraits>::EndsWith(BasicStringView t_suffix) const noexcept
{
	std::size_t const length = GetLength();
	std::size_t const suffixLength = t_suffix.GetLength();
	if (length < suffixLength)
	{
		return false;
	}

	return SubString(length - suffixLength, suffixLength) == t_suffix;
}

template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::SizeType BasicStringView<TChar, TCharTraits>::FindFirstOf(TChar t_char, SizeType t_fromPos) const noexcept
{
	TChar const* const pBegin = GetData();
	TChar const* const pEnd = pBegin + GetLength();
	for (TChar const* pCurrent = pBegin + t_fromPos; pCurrent < pEnd; ++pCurrent)
	{
		if (*pCurrent == t_char)
		{
			return pCurrent - pBegin;
		}
	}

	return kNoPosition;
}

template<typename TChar, typename TCharTraits>
constexpr BasicStringView<TChar, TCharTraits> BasicStringView<TChar, TCharTraits>::Trim() const noexcept
{
	std::size_t const length = GetLength();
	TChar* const pBegin = GetData();
	std::size_t left = 0;
	while ((left < length) && isspace(static_cast<char>(pBegin[left])))
	{
		++left;
	}

	std::size_t right = length;
	while ((right > left) && isspace(static_cast<char>(pBegin[right - 1])))
	{
		--right;
	}

	return { pBegin + left, (right - left) };
}

template<typename TChar, typename TCharTraits>
void BasicStringView<TChar, TCharTraits>::Swap(BasicStringView& t_other) noexcept
{
	Base::Swap(t_other);
}

template<typename TChar, typename TCharTraits>
std::size_t BasicStringView<TChar, TCharTraits>::GetHash() const noexcept
{
	return hash::fnv1a<std::size_t>({ reinterpret_cast<std::byte const*>(GetData()), GetLength() });
}

template<typename TChar, typename TCharTraits>
constexpr BasicStringView<TChar, TCharTraits>& BasicStringView<TChar, TCharTraits>::operator=(BasicStringView t_other) noexcept
{
	Base::operator=(t_other);
	return *this;
}

template<typename TChar, typename TCharTraits>
constexpr bool BasicStringView<TChar, TCharTraits>::operator==(BasicStringView t_other) const noexcept
{
	std::size_t const length = GetLength();
	if (length != t_other.GetLength())
	{
		return false;
	}

	return (strncmp(GetData(), t_other.GetData(), length) == 0);
}

template<typename TChar, typename TCharTraits>
constexpr bool BasicStringView<TChar, TCharTraits>::operator!=(BasicStringView t_other) const noexcept
{
	return !operator==(t_other);
}

template<typename TChar, typename TCharTraits>
template<typename UChar, typename UCharTraits, typename>
constexpr BasicStringView<TChar, TCharTraits>::operator BasicStringView<UChar, UCharTraits>() const noexcept
{
	return { GetData(), GetLength() };
}

template<typename TChar, typename TCharTraits>
void swap(BasicStringView<TChar, TCharTraits>& t_left, BasicStringView<TChar, TCharTraits>& t_right) noexcept
{
	t_left.Swap(t_right);
}

template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::Iterator begin(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.GetBeginIterator();
}

template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::Iterator end(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.GetEndIterator();
}

template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ConstIterator cbegin(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.GetConstBeginIterator();
}

template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ConstIterator cend(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.GetConstEndIterator();
}

template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ReverseIterator rbegin(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.GetReverseBeginIterator();
}

template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ReverseIterator rend(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.GetReverseEndIterator();
}

template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ConstReverseIterator crbegin(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.GetConstReverseBeginIterator();
}

template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ConstReverseIterator crend(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.GetConstReverseEndIterator();
}

template<typename TChar, typename TCharTraits>
constexpr std::size_t size(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.GetSize();
}

template<typename TChar, typename TCharTraits>
constexpr bool empty(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.IsEmpty();
}

template<typename TChar, typename TCharTraits>
constexpr TChar* data(BasicStringView<TChar, TCharTraits> const& t_container) noexcept
{
	return t_container.GetData();
}

inline namespace literals
{
constexpr ConstStringView operator""_sv(char const* t_szString, std::size_t t_length) noexcept
{
	return { t_szString, t_length };
}

constexpr ConstStringView operator""_tsv(char const* t_szString, std::size_t t_length) noexcept
{
	return ConstStringView{ t_szString, t_length }.Trim();
}

constexpr ConstWStringView operator""_sv(wchar_t const* t_szString, std::size_t t_length) noexcept
{
	return { t_szString, t_length };
}

constexpr ConstWStringView operator""_tsv(wchar_t const* t_szString, std::size_t t_length) noexcept
{
	return ConstWStringView{ t_szString, t_length }.Trim();
}

#if KM_HAS_CHAR8
constexpr ConstU8StringView operator""_sv(char8_t const* t_szString, std::size_t t_length) noexcept
{
  return { t_szString, t_length };
}

constexpr ConstU8StringView operator""_tsv(char8_t const* t_szString, std::size_t t_length) noexcept
{
	return ConstU8StringView{ t_szString, t_length }.Trim();
}
#endif

constexpr ConstU16StringView operator""_sv(char16_t const* t_szString, std::size_t t_length) noexcept
{
	return { t_szString, t_length };
}

constexpr ConstU16StringView operator""_tsv(char16_t const* t_szString, std::size_t t_length) noexcept
{
	return ConstU16StringView{ t_szString, t_length }.Trim();
}

constexpr ConstU32StringView operator""_sv(char32_t const* t_szString, std::size_t t_length) noexcept
{
	return { t_szString, t_length };
}

constexpr ConstU32StringView operator""_tsv(char32_t const* t_szString, std::size_t t_length) noexcept
{
	return ConstU32StringView{ t_szString, t_length }.Trim();
}
}
}
