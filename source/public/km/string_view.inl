//!
//! \file   km/string_view.inl
//! \author KanjiMachine
//! \brief  Custom string view class.
//!

#pragma once

#include "string_view.h"

// C++
#include <algorithm>
#include <utility>

#include "constexpr_utils.h"

namespace km
{

template<typename T, typename Traits>
constexpr basic_string_view<T, Traits>::basic_string_view() noexcept :
	_base{}
{
}

template<typename T, typename Traits>
constexpr basic_string_view<T, Traits>::basic_string_view(pointer t_string, size_type t_length) noexcept :
	_base{ t_string, t_length }
{
}

template<typename T, typename Traits>
template<std::size_t Length>
constexpr basic_string_view<T, Traits>::basic_string_view(T(&t_string)[Length]) noexcept :
	_base{ t_string, strnlen(t_string, Length) }
{
}

template<typename T, typename Traits>
constexpr basic_string_view<T, Traits>::basic_string_view(basic_string_view&& t_other) noexcept :
	_base{ std::move(t_other) }
{
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::size_type basic_string_view<T, Traits>::get_length() const noexcept
{
	return get_size();
}

template<typename T, typename Traits>
constexpr basic_string_view<T, Traits> basic_string_view<T, Traits>::substring(size_type t_offset, size_type t_length) const noexcept
{
	size_type const length = get_length();
	if ((t_length == 0) || (t_offset >= length))
	{
		return {};
	}

	return { get_data() + t_offset, std::min(t_length, length - t_offset) };
}

template<typename T, typename Traits>
constexpr bool basic_string_view<T, Traits>::starts_with(basic_string_view t_prefix) const noexcept
{
	size_type const length = get_length();
	size_type const prefix_length = t_prefix.get_length();
	if (length < prefix_length)
	{
		return false;
	}

	return substring(0, prefix_length) == t_prefix;
}

template<typename T, typename Traits>
constexpr bool basic_string_view<T, Traits>::ends_with(basic_string_view t_suffix) const noexcept
{
	size_type const length = get_length();
	size_type const suffix_length = t_suffix.get_length();
	if (length < suffix_length)
	{
		return false;
	}

	return substring(length - suffix_length, suffix_length) == t_suffix;
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::size_type basic_string_view<T, Traits>::find_first_of(value_type t_char, size_type t_start_offset) const noexcept
{
	value_type const* const data_begin = get_data();
	value_type const* const data_end = data_begin + get_length();
	for (T const* current = data_begin + t_start_offset; current < data_end; ++current)
	{
		if (*current == t_char)
		{
			return current - data_begin;
		}
	}

	return npos;
}

template<typename T, typename Traits>
constexpr basic_string_view<T, Traits> basic_string_view<T, Traits>::trim() const noexcept
{
	size_type const length = get_length();
	value_type* const data_begin = get_data();
	size_type left = 0;
	while ((left < length) && isspace(static_cast<char>(data_begin[left])))
	{
		++left;
	}

	size_type right = length;
	while ((right > left) && isspace(static_cast<char>(data_begin[right - 1])))
	{
		--right;
	}

	return { data_begin + left, (right - left) };
}

template<typename T, typename Traits>
void basic_string_view<T, Traits>::swap(basic_string_view& t_other) noexcept
{
	_base::swap(t_other);
}

template<typename T, typename Traits>
template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>*>
void basic_string_view<T, Traits>::hash(Hash& t_hash) const noexcept
{
	hashing::process(t_hash, { reinterpret_cast<std::byte const*>(get_data()), get_length() * sizeof(T) });
}

template<typename T, typename Traits>
template<typename U, typename UTraits, std::enable_if_t<!std::is_same_v<T, U>&& std::is_same_v<T const, U>&& std::is_same_v<Traits, UTraits>>*>
constexpr basic_string_view<T, Traits>::operator basic_string_view<U, UTraits>() const noexcept
{
	return { get_data(), get_length() };
}

template<typename T, typename Traits>
constexpr basic_string_view<T, Traits>& basic_string_view<T, Traits>::operator=(basic_string_view t_other) noexcept
{
	_base::operator=(t_other);
	return *this;
}

template<typename T, typename Traits>
constexpr bool basic_string_view<T, Traits>::operator==(basic_string_view t_other) const noexcept
{
	std::size_t const length = get_length();
	if (length != t_other.get_length())
	{
		return false;
	}

	return (strncmp(get_data(), t_other.get_data(), length) == 0);
}

template<typename T, typename Traits>
constexpr bool basic_string_view<T, Traits>::operator!=(basic_string_view t_other) const noexcept
{
	return !operator==(t_other);
}

template<typename T, typename Traits>
constexpr bool basic_string_view<T, Traits>::operator<(basic_string_view t_other) const noexcept
{
	std::size_t const this_length = get_length();
	std::size_t const other_length = t_other.get_length();
	std::size_t const common_length = std::min(this_length, other_length);
	int const result = strncmp(get_data(), t_other.get_data(), common_length);
	return (result < 0) || ((result == 0) && (this_length < other_length));
}

template<typename T, typename Traits>
constexpr bool basic_string_view<T, Traits>::operator<=(basic_string_view t_other) const noexcept
{
	return !operator>(t_other);
}

template<typename T, typename Traits>
constexpr bool basic_string_view<T, Traits>::operator>(basic_string_view t_other) const noexcept
{
	std::size_t const this_length = get_length();
	std::size_t const other_length = t_other.get_length();
	std::size_t const common_length = std::min(this_length, other_length);
	int const result = strncmp(get_data(), t_other.get_data(), common_length);
	return (result > 0) || ((result == 0) && (this_length > other_length));
}

template<typename T, typename Traits>
constexpr bool basic_string_view<T, Traits>::operator>=(basic_string_view t_other) const noexcept
{
	return !operator<(t_other);
}

template<typename T, typename Traits>
void swap(basic_string_view<T, Traits>& t_left, basic_string_view<T, Traits>& t_right) noexcept
{
	t_left.swap(t_right);
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::iterator begin(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.begin();
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::iterator end(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.end();
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::const_iterator cbegin(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.cbegin();
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::const_iterator cend(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.cend();
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::reverse_iterator rbegin(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.rbegin();
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::reverse_iterator rend(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.rend();
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::const_reverse_iterator crbegin(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.crbegin();
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::const_reverse_iterator crend(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.crend();
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::size_type size(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.get_size();
}

template<typename T, typename Traits>
constexpr bool empty(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.is_empty();
}

template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::pointer data(basic_string_view<T, Traits> const& t_container) noexcept
{
	return t_container.get_data();
}

inline namespace literals
{

constexpr const_string_view operator""_sv(char const* t_string, std::size_t t_length) noexcept
{
	return { t_string, t_length };
}

constexpr const_string_view operator""_tsv(char const* t_string, std::size_t t_length) noexcept
{
	return const_string_view{ t_string, t_length }.trim();
}

constexpr const_wstring_view operator""_sv(wchar_t const* t_string, std::size_t t_length) noexcept
{
	return { t_string, t_length };
}

constexpr const_wstring_view operator""_tsv(wchar_t const* t_string, std::size_t t_length) noexcept
{
	return const_wstring_view{ t_string, t_length }.trim();
}

#if KM_HAS_CHAR8
constexpr const_u8string_view operator""_sv(char8_t const* t_string, std::size_t t_length) noexcept
{
	return { t_string, t_length };
}

constexpr const_u8string_view operator""_tsv(char8_t const* t_string, std::size_t t_length) noexcept
{
	return const_u8string_view{ t_string, t_length }.trim();
}
#endif

constexpr const_u16string_view operator""_sv(char16_t const* t_string, std::size_t t_length) noexcept
{
	return { t_string, t_length };
}

constexpr const_u16string_view operator""_tsv(char16_t const* t_string, std::size_t t_length) noexcept
{
	return const_u16string_view{ t_string, t_length }.trim();
}

constexpr const_u32string_view operator""_sv(char32_t const* t_string, std::size_t t_length) noexcept
{
	return { t_string, t_length };
}

constexpr const_u32string_view operator""_tsv(char32_t const* t_string, std::size_t t_length) noexcept
{
	return const_u32string_view{ t_string, t_length }.trim();
}

}

}
