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
			m_data = new char_type[t_size];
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
basic_hashed_string_view<CharType, HashAlgorithm>::basic_hashed_string_view() :
	m_data{},
	m_hash{}
{
	_update_hash();
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string_view<CharType, HashAlgorithm>::basic_hashed_string_view(string_view_type t_string) :
	m_data{ t_string },
	m_hash{}
{
	_update_hash();
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string_view<CharType, HashAlgorithm>::basic_hashed_string_view(string_view_type t_string, digest_type const& t_hash) noexcept :
	m_data{ t_string },
	m_hash{ t_hash }
{
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string_view<CharType, HashAlgorithm>::basic_hashed_string_view(basic_hashed_string_view const&) noexcept = default;

template<typename CharType, typename HashAlgorithm>
basic_hashed_string_view<CharType, HashAlgorithm>::basic_hashed_string_view(basic_hashed_string_view&& t_other) noexcept :
	m_data{ std::move(t_other.m_data) },
	m_hash{ std::exchange(t_other.m_hash, digest_type{}) }
{
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string_view<CharType, HashAlgorithm>::~basic_hashed_string_view() noexcept
{
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string_view<CharType, HashAlgorithm> basic_hashed_string_view<CharType, HashAlgorithm>::from_hashed_string(hashed_string_type const& t_string) noexcept
{
	return { const_string_view{ t_string.get_data(), t_string.get_size() }, t_string.get_hash() };
}

template<typename CharType, typename HashAlgorithm>
bool basic_hashed_string_view<CharType, HashAlgorithm>::is_empty() const noexcept
{
	return m_data.is_empty();
}

template<typename CharType, typename HashAlgorithm>
bool basic_hashed_string_view<CharType, HashAlgorithm>::empty() const noexcept
{
	return is_empty();
}

template<typename CharType, typename HashAlgorithm>
std::size_t basic_hashed_string_view<CharType, HashAlgorithm>::get_size() const noexcept
{
	return m_data.get_size();
}

template<typename CharType, typename HashAlgorithm>
std::size_t basic_hashed_string_view<CharType, HashAlgorithm>::size() const noexcept
{
	return get_size();
}

template<typename CharType, typename HashAlgorithm>
std::size_t basic_hashed_string_view<CharType, HashAlgorithm>::get_length() const noexcept
{
	return m_data.get_length();
}

template<typename CharType, typename HashAlgorithm>
std::size_t basic_hashed_string_view<CharType, HashAlgorithm>::length() const noexcept
{
	return get_length();
}

template<typename CharType, typename HashAlgorithm>
typename basic_hashed_string_view<CharType, HashAlgorithm>::char_type const* basic_hashed_string_view<CharType, HashAlgorithm>::get_data() const noexcept
{
	return m_data.get_data();
}

template<typename CharType, typename HashAlgorithm>
typename basic_hashed_string_view<CharType, HashAlgorithm>::char_type const* basic_hashed_string_view<CharType, HashAlgorithm>::data() const noexcept
{
	return get_data();
}

template<typename CharType, typename HashAlgorithm>
typename basic_hashed_string_view<CharType, HashAlgorithm>::digest_type const& basic_hashed_string_view<CharType, HashAlgorithm>::get_hash() const noexcept
{
	return m_hash;
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string_view<CharType, HashAlgorithm>::operator string_view_type() const noexcept
{
	return m_data;
}

template<typename CharType, typename HashAlgorithm>
basic_hashed_string_view<CharType, HashAlgorithm>& basic_hashed_string_view<CharType, HashAlgorithm>::operator=(basic_hashed_string_view const&) noexcept = default;

template<typename CharType, typename HashAlgorithm>
basic_hashed_string_view<CharType, HashAlgorithm>& basic_hashed_string_view<CharType, HashAlgorithm>::operator=(basic_hashed_string_view&& t_other) noexcept
{
	if (this != &t_other)
	{
		m_data = std::move(t_other.m_data);
		m_hash = std::exchange(t_other.m_hash, digest_type{});
	}
	return *this;
}

template<typename CharType, typename HashAlgorithm>
bool basic_hashed_string_view<CharType, HashAlgorithm>::operator==(basic_hashed_string_view const& t_other) const noexcept
{
	return (m_hash == t_other.m_hash) && (m_data == t_other.m_data);
}

template<typename CharType, typename HashAlgorithm>
bool basic_hashed_string_view<CharType, HashAlgorithm>::operator!=(basic_hashed_string_view const& t_other) const noexcept
{
	return !operator==(t_other);
}

template<typename CharType, typename HashAlgorithm>
typename basic_hashed_string_view<CharType, HashAlgorithm>::char_type basic_hashed_string_view<CharType, HashAlgorithm>::operator[](std::size_t t_index) const noexcept
{
	return m_data[t_index];
}

template<typename CharType, typename HashAlgorithm>
void basic_hashed_string_view<CharType, HashAlgorithm>::_update_hash()
{
	m_hash = hashing::compute<HashAlgorithm>({ reinterpret_cast<std::byte const*>(m_data.get_data()), m_data.get_length() * sizeof(char_type) });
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
