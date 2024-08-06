//!
//! \file   km/hashed_string.inl
//! \author KanjiMachine
//! \brief  Non-mutable string that stores its hash for efficient comparison.
//!

#pragma once

#include "hashed_string.h"

// C++
#include <cstring>
#include <utility>

#include "hashing/functions.h"

namespace km
{

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>::basic_hashed_string() noexcept :
	m_data{ _empty_string() },
	m_size{},
	m_hash{}
{
	_update_hash();
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>::basic_hashed_string(string_view_type t_string) :
	m_data{},
	m_size{},
	m_hash{}
{
	_resize(t_string.get_size());
	if (m_size > 0)
	{
		_fill(t_string.get_data());
	}
	_update_hash();
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>::basic_hashed_string(hashed_string_view_type const& t_string) :
	m_data{},
	m_size{},
	m_hash{ t_string.get_hash() }
{
	_resize(t_string.get_length());
	if (m_size > 0)
	{
		_fill(t_string.get_data());
	}
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>::basic_hashed_string(basic_hashed_string const& t_other) :
	m_data{},
	m_size{},
	m_hash{ t_other.get_hash() }
{
	_resize(t_other.m_size);
	_fill(t_other.m_data);
	m_hash = t_other.m_hash;
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>::basic_hashed_string(basic_hashed_string&& t_other) noexcept :
	m_data{ std::exchange(t_other.m_data, _empty_string()) },
	m_size{ std::exchange(t_other.m_size, 0) },
	m_hash{ std::exchange(t_other.m_hash, digest_type{}) }
{
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>::~basic_hashed_string() noexcept
{
	_free();
}

template<typename CharType, typename HashAlgorithm>
bool basic_hashed_string<CharType, HashAlgorithm>::is_empty() const noexcept
{
	return m_size == 0;
}

template<typename CharType, typename HashAlgorithm>
bool basic_hashed_string<CharType, HashAlgorithm>::empty() const noexcept
{
	return is_empty();
}

template<typename CharType, typename HashAlgorithm>
std::size_t basic_hashed_string<CharType, HashAlgorithm>::get_size() const noexcept
{
	return m_size;
}

template<typename CharType, typename HashAlgorithm>
std::size_t basic_hashed_string<CharType, HashAlgorithm>::size() const noexcept
{
	return get_size();
}


template<typename CharType, typename HashAlgorithm>
std::size_t basic_hashed_string<CharType, HashAlgorithm>::get_length() const noexcept
{
	return m_size;
}

template<typename CharType, typename HashAlgorithm>
std::size_t basic_hashed_string<CharType, HashAlgorithm>::length() const noexcept
{
	return get_length();
}

template<typename CharType, typename HashAlgorithm>
typename basic_hashed_string<CharType, HashAlgorithm>::char_type const* basic_hashed_string<CharType, HashAlgorithm>::get_data() const noexcept
{
	return m_data;
}

template<typename CharType, typename HashAlgorithm>
typename basic_hashed_string<CharType, HashAlgorithm>::char_type const* basic_hashed_string<CharType, HashAlgorithm>::data() const noexcept
{
	return get_data();
}

template<typename CharType, typename HashAlgorithm>
typename basic_hashed_string<CharType, HashAlgorithm>::digest_type const& basic_hashed_string<CharType, HashAlgorithm>::get_hash() const noexcept
{
	return m_hash;
}

template<typename CharType, typename HashAlgorithm>
auto basic_hashed_string<CharType, HashAlgorithm>::begin() const noexcept -> iterator
{
	return cbegin();
}

template<typename CharType, typename HashAlgorithm>
auto basic_hashed_string<CharType, HashAlgorithm>::end() const noexcept -> iterator
{
	return cend();
}

template<typename CharType, typename HashAlgorithm>
auto basic_hashed_string<CharType, HashAlgorithm>::cbegin() const noexcept -> const_iterator
{
	return static_cast<char_type const*>(m_data);
}

template<typename CharType, typename HashAlgorithm>
auto basic_hashed_string<CharType, HashAlgorithm>::cend() const noexcept -> const_iterator
{
	return static_cast<char_type const*>(m_data + m_size);
}

template<typename CharType, typename HashAlgorithm>
auto basic_hashed_string<CharType, HashAlgorithm>::rbegin() const noexcept -> reverse_iterator
{
	return std::make_reverse_iterator(end());
}

template<typename CharType, typename HashAlgorithm>
auto basic_hashed_string<CharType, HashAlgorithm>::rend() const noexcept -> reverse_iterator
{
	return std::make_reverse_iterator(begin());
}

template<typename CharType, typename HashAlgorithm>
auto basic_hashed_string<CharType, HashAlgorithm>::crbegin() const noexcept -> const_reverse_iterator
{
	return std::make_reverse_iterator(cend());
}

template<typename CharType, typename HashAlgorithm>
auto basic_hashed_string<CharType, HashAlgorithm>::crend() const noexcept -> const_reverse_iterator
{
	return std::make_reverse_iterator(cbegin());
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>::operator hashed_string_view_type() const noexcept
{
	return hashed_string_view_type::from_hashed_string(*this);
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>::operator string_view_type() const noexcept
{
	return { m_data, m_size };
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>& basic_hashed_string<CharType, HashAlgorithm>::operator=(basic_hashed_string const& t_other)
{
	if (this != &t_other)
	{
		_resize(t_other.m_size);
		_fill(t_other.m_data);
		m_hash = t_other.m_hash;
	}
	return *this;
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>& basic_hashed_string<CharType, HashAlgorithm>::operator=(basic_hashed_string&& t_other) noexcept
{
	if (this != &t_other)
	{
		m_data = std::exchange(t_other.m_data, _empty_string());
		m_size = std::exchange(t_other.m_size, 0);
		m_hash = std::exchange(t_other.m_hash, digest_type{});
	}
	return *this;
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string<CharType, HashAlgorithm>& basic_hashed_string<CharType, HashAlgorithm>::operator=(string_view_type t_string)
{
	_resize(t_string.get_length());
	if (m_size > 0)
	{
		_fill(t_string.get_data());
	}
	_update_hash();
	return *this;
}

template<typename CharType, typename HashAlgorithm>
constexpr bool basic_hashed_string<CharType, HashAlgorithm>::operator==(basic_hashed_string const& t_other) const noexcept
{
	return
		(m_hash == t_other.m_hash) &&
		(m_size == t_other.m_size) &&
		(std::memcmp(m_data, t_other.m_data, m_size) == 0);
}

template<typename CharType, typename HashAlgorithm>
constexpr bool basic_hashed_string<CharType, HashAlgorithm>::operator==(string_view_type t_string) const noexcept
{
	return hashed_string_view{ *this } == t_string;
}

template<typename CharType, typename HashAlgorithm>
constexpr bool basic_hashed_string<CharType, HashAlgorithm>::operator!=(basic_hashed_string const& t_other) const noexcept
{
	return !operator==(t_other);
}

template<typename CharType, typename HashAlgorithm>
constexpr bool basic_hashed_string<CharType, HashAlgorithm>::operator!=(string_view_type t_string) const noexcept
{
	return hashed_string_view{ *this } != t_string;
}

template<typename CharType, typename HashAlgorithm>
typename basic_hashed_string<CharType, HashAlgorithm>::char_type basic_hashed_string<CharType, HashAlgorithm>::operator[](std::size_t t_index) const noexcept
{
	return m_data[t_index];
}

template<typename CharType, typename HashAlgorithm>
typename basic_hashed_string<CharType, HashAlgorithm>::char_type* basic_hashed_string<CharType, HashAlgorithm>::_empty_string()
{
	static char_type empty_string{};
	return &empty_string;
}

template<typename CharType, typename HashAlgorithm>
void basic_hashed_string<CharType, HashAlgorithm>::_free()
{
	// If m_size == 0, then m_data points to the fixed empty string which is a static object.
	if (m_size > 0)
	{
		delete m_data;
	}
}

template<typename CharType, typename HashAlgorithm>
void basic_hashed_string<CharType, HashAlgorithm>::_resize(std::size_t t_size)
{
	if (m_size != t_size)
	{
		_free();
		m_size = t_size;
		if (m_size > 0)
		{
			// 1 more character for the null terminator.
			m_data = new char_type[t_size + 1];
		}
		else
		{
			// Empty strings share the same (static) buffer.
			m_data = _empty_string();
		}
	}
}

template<typename CharType, typename HashAlgorithm>
void basic_hashed_string<CharType, HashAlgorithm>::_fill(char_type const* t_data)
{
	std::memcpy(m_data, t_data, m_size * sizeof(char_type));
}

template<typename CharType, typename HashAlgorithm>
void basic_hashed_string<CharType, HashAlgorithm>::_update_hash()
{
	m_hash = hashing::compute<HashAlgorithm>({ reinterpret_cast<std::byte const*>(m_data), m_size * sizeof(char_type) });
}

template<typename CharType, typename HashAlgorithm>
constexpr bool operator==(basic_string_view<CharType const> t_left, basic_hashed_string<CharType, HashAlgorithm> const& t_right) noexcept
{
	return (t_right == t_left);
}

template<typename CharType, typename HashAlgorithm>
constexpr bool operator!=(basic_string_view<CharType const> t_left, basic_hashed_string<CharType, HashAlgorithm> const& t_right) noexcept
{
	return (t_right != t_left);
}

template<typename CharType, typename HashAlgorithm>
constexpr basic_hashed_string_view<CharType, HashAlgorithm>::basic_hashed_string_view() :
	m_data{},
	m_hash{}
{
	_update_hash();
}

template<typename CharType, typename HashAlgorithm>
constexpr basic_hashed_string_view<CharType, HashAlgorithm>::basic_hashed_string_view(string_view_type t_string) :
	m_data{ t_string },
	m_hash{}
{
	_update_hash();
}

template<typename CharType, typename HashAlgorithm>
constexpr basic_hashed_string_view<CharType, HashAlgorithm>::basic_hashed_string_view(string_view_type t_string, digest_type const& t_hash) noexcept :
	m_data{ t_string },
	m_hash{ t_hash }
{
}

template<typename CharType, typename HashAlgorithm>
constexpr basic_hashed_string_view<CharType, HashAlgorithm>::basic_hashed_string_view(basic_hashed_string_view const&) noexcept = default;

template<typename CharType, typename HashAlgorithm>
constexpr basic_hashed_string_view<CharType, HashAlgorithm>::basic_hashed_string_view(basic_hashed_string_view&& t_other) noexcept :
	m_data{ std::move(t_other.m_data) },
	m_hash{ exchange(t_other.m_hash, digest_type{}) }
{
}

template<typename CharType, typename HashAlgorithm>
constexpr basic_hashed_string_view<CharType, HashAlgorithm> basic_hashed_string_view<CharType, HashAlgorithm>::from_hashed_string(hashed_string_type const& t_string) noexcept
{
	return { const_string_view{ t_string.get_data(), t_string.get_size() }, t_string.get_hash() };
}

template<typename CharType, typename HashAlgorithm>
constexpr bool basic_hashed_string_view<CharType, HashAlgorithm>::is_empty() const noexcept
{
	return m_data.is_empty();
}

template<typename CharType, typename HashAlgorithm>
constexpr bool basic_hashed_string_view<CharType, HashAlgorithm>::empty() const noexcept
{
	return is_empty();
}

template<typename CharType, typename HashAlgorithm>
constexpr std::size_t basic_hashed_string_view<CharType, HashAlgorithm>::get_size() const noexcept
{
	return m_data.get_size();
}

template<typename CharType, typename HashAlgorithm>
constexpr std::size_t basic_hashed_string_view<CharType, HashAlgorithm>::size() const noexcept
{
	return get_size();
}

template<typename CharType, typename HashAlgorithm>
constexpr std::size_t basic_hashed_string_view<CharType, HashAlgorithm>::get_length() const noexcept
{
	return m_data.get_length();
}

template<typename CharType, typename HashAlgorithm>
constexpr std::size_t basic_hashed_string_view<CharType, HashAlgorithm>::length() const noexcept
{
	return get_length();
}

template<typename CharType, typename HashAlgorithm>
constexpr typename basic_hashed_string_view<CharType, HashAlgorithm>::char_type const* basic_hashed_string_view<CharType, HashAlgorithm>::get_data() const noexcept
{
	return m_data.get_data();
}

template<typename CharType, typename HashAlgorithm>
constexpr typename basic_hashed_string_view<CharType, HashAlgorithm>::char_type const* basic_hashed_string_view<CharType, HashAlgorithm>::data() const noexcept
{
	return get_data();
}

template<typename CharType, typename HashAlgorithm>
constexpr typename basic_hashed_string_view<CharType, HashAlgorithm>::digest_type const& basic_hashed_string_view<CharType, HashAlgorithm>::get_hash() const noexcept
{
	return m_hash;
}


template<typename CharType, typename HashAlgorithm>
constexpr auto basic_hashed_string_view<CharType, HashAlgorithm>::begin() const noexcept -> iterator
{
	return m_data.begin();
}

template<typename CharType, typename HashAlgorithm>
constexpr auto basic_hashed_string_view<CharType, HashAlgorithm>::end() const noexcept -> iterator
{
	return m_data.end();
}

template<typename CharType, typename HashAlgorithm>
constexpr auto basic_hashed_string_view<CharType, HashAlgorithm>::cbegin() const noexcept -> const_iterator
{
	return m_data.cbegin();
}

template<typename CharType, typename HashAlgorithm>
constexpr auto basic_hashed_string_view<CharType, HashAlgorithm>::cend() const noexcept -> const_iterator
{
	return m_data.cend();
}

template<typename CharType, typename HashAlgorithm>
constexpr auto basic_hashed_string_view<CharType, HashAlgorithm>::rbegin() const noexcept -> reverse_iterator
{
	return m_data.rbegin();
}

template<typename CharType, typename HashAlgorithm>
constexpr auto basic_hashed_string_view<CharType, HashAlgorithm>::rend() const noexcept -> reverse_iterator
{
	return m_data.rend();
}

template<typename CharType, typename HashAlgorithm>
constexpr auto basic_hashed_string_view<CharType, HashAlgorithm>::crbegin() const noexcept -> const_reverse_iterator
{
	return m_data.crbegin();
}

template<typename CharType, typename HashAlgorithm>
constexpr auto basic_hashed_string_view<CharType, HashAlgorithm>::crend() const noexcept -> const_reverse_iterator
{
	return m_data.crend();
}

template<typename CharType, typename HashAlgorithm>
constexpr basic_hashed_string_view<CharType, HashAlgorithm>::operator string_view_type() const noexcept
{
	return m_data;
}

template<typename CharType, typename HashAlgorithm>
constexpr basic_hashed_string_view<CharType, HashAlgorithm>& basic_hashed_string_view<CharType, HashAlgorithm>::operator=(basic_hashed_string_view const&) noexcept = default;

template<typename CharType, typename HashAlgorithm>
constexpr basic_hashed_string_view<CharType, HashAlgorithm>& basic_hashed_string_view<CharType, HashAlgorithm>::operator=(basic_hashed_string_view&& t_other) noexcept
{
	if (this != &t_other)
	{
		m_data = std::move(t_other.m_data);
		m_hash = exchange(t_other.m_hash, digest_type{});
	}
	return *this;
}

template<typename CharType, typename HashAlgorithm>
constexpr bool basic_hashed_string_view<CharType, HashAlgorithm>::operator==(basic_hashed_string_view const& t_other) const noexcept
{
	return (m_hash == t_other.m_hash) && (m_data == t_other.m_data);
}

template<typename CharType, typename HashAlgorithm>
constexpr bool basic_hashed_string_view<CharType, HashAlgorithm>::operator!=(basic_hashed_string_view const& t_other) const noexcept
{
	return !operator==(t_other);
}

template<typename CharType, typename HashAlgorithm>
constexpr typename basic_hashed_string_view<CharType, HashAlgorithm>::char_type basic_hashed_string_view<CharType, HashAlgorithm>::operator[](std::size_t t_index) const noexcept
{
	return m_data[t_index];
}

template<typename CharType, typename HashAlgorithm>
constexpr void basic_hashed_string_view<CharType, HashAlgorithm>::_update_hash()
{
	m_hash = hashing::compute<HashAlgorithm>(hashing::object, m_data);
}

inline namespace literals
{

inline hashed_string operator""_hs(char const* t_string, std::size_t t_length) noexcept
{
	return hashed_string(const_string_view(t_string, t_length));
}

inline hashed_string operator""_ths(char const* t_string, std::size_t t_length) noexcept
{
	return hashed_string(const_string_view(t_string, t_length).trim());
}

inline hashed_wstring operator""_hs(wchar_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_wstring(const_wstring_view(t_string, t_length));
}

inline hashed_wstring operator""_ths(wchar_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_wstring(const_wstring_view(t_string, t_length).trim());
}

#if KM_HAS_CHAR8
inline hashed_u8string operator""_hs(char8_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u8string(const_u8string_view(t_string, t_length));
}

inline hashed_u8string operator""_ths(char8_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u8string(const_u8string_view(t_string, t_length).trim());
}
#endif

inline hashed_u16string operator""_hs(char16_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u16string(const_u16string_view(t_string, t_length));
}

inline hashed_u16string operator""_ths(char16_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u16string(const_u16string_view(t_string, t_length).trim());
}

inline hashed_u32string operator""_hs(char32_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u32string(const_u32string_view(t_string, t_length));
}

inline hashed_u32string operator""_ths(char32_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u32string(const_u32string_view(t_string, t_length).trim());
}

constexpr hashed_string_view operator""_hsv(char const* t_string, std::size_t t_length) noexcept
{
	return hashed_string_view(const_string_view(t_string, t_length));
}

constexpr hashed_string_view operator""_thsv(char const* t_string, std::size_t t_length) noexcept
{
	return hashed_string_view(const_string_view(t_string, t_length).trim());
}

constexpr hashed_wstring_view operator""_hsv(wchar_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_wstring_view(const_wstring_view(t_string, t_length));
}

constexpr hashed_wstring_view operator""_thsv(wchar_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_wstring_view(const_wstring_view(t_string, t_length).trim());
}

#if KM_HAS_CHAR8
constexpr hashed_u8string_view operator""_hsv(char8_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u8string_view(const_u8string_view(t_string, t_length));
}

constexpr hashed_u8string_view operator""_thsv(char8_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u8string_view(const_u8string_view(t_string, t_length).trim());
}
#endif

constexpr hashed_u16string_view operator""_hsv(char16_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u16string_view(const_u16string_view(t_string, t_length));
}

constexpr hashed_u16string_view operator""_thsv(char16_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u16string_view(const_u16string_view(t_string, t_length).trim());
}

constexpr hashed_u32string_view operator""_hsv(char32_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u32string_view(const_u32string_view(t_string, t_length));
}

constexpr hashed_u32string_view operator""_thsv(char32_t const* t_string, std::size_t t_length) noexcept
{
	return hashed_u32string_view(const_u32string_view(t_string, t_length).trim());
}

}

}

template<typename CharType>
std::size_t std::hash<km::basic_hashed_string<CharType, km::hashing::fnv1a<std::size_t>>>::operator()(km::basic_hashed_string<CharType, km::hashing::fnv1a<std::size_t>> const& t_value) const noexcept
{
	return t_value.get_hash();
}

template<typename CharType>
std::size_t std::hash<km::basic_hashed_string_view<CharType, km::hashing::fnv1a<std::size_t>>>::operator()(km::basic_hashed_string_view<CharType, km::hashing::fnv1a<std::size_t>> const& t_value) const noexcept
{
	return t_value.get_hash();
}
