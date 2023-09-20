//!
//! @file   km/unicode.inl
//! @author KanjiMachine
//! @brief  Unicode utilities.
//!

#pragma once

#include "unicode.h"

namespace km::unicode
{

namespace detail_unicode
{

//! @brief Trait class that provides functions for handling data in a specific encoding.
//! For each encoding, there's a specialization that provides the following public constants and methods:
//!
//!   static constexpr std::size_t code_unit_size;
//!     The size of a single code unit, in bytes.
//!
//!   static std::size_t code_units(code_point::value_type t_value) noexcept;
//!     Get the amount of code units needed to represent the given code point.
//!
//!   static std::byte const* read(std::byte const* t_begin, std::byte const* t_end, code_point::value_type& t_code_point, bool& t_continue) noexcept;
//!     Parse the first code point from the code units in range [t_begin; t_end).
//!     If a valid code point is found, then the code point value is placed in t_code_point and a pointer past the last byte parsed is returned.
//!     If an invalid code point is found, then t_continue is set to false and nullptr is returned.
//!     If the buffer doesn't contain a complete code point, then t_continue is set to false and t_begin is returned.
//!
//!   static std::byte* write(std::byte* t_begin, std::byte* t_end, code_point::value_type t_code_point, bool& t_continue) noexcept;
//!     Convert the given code point into a sequence of code units, and store that sequence in the range [t_begin, t_end).
//!     If the code point is encoded and written successfully, then a pointer past the last byte written is returned.
//!     If the code point cannot be encoded, then t_continue is set to false and nullptr is returned.
//!     If the code point is encoded but the buffer is not big enough, then t_continue is set to false and t_begin is returned.
//!
//! Specialization for each supported encoding is provided in separate .inl files, under the "unicode" sub-directory.
template<encoding Encoding>
struct encoding_traits {};

}

constexpr code_point::code_point(value_type t_value) noexcept :
	m_value{ (t_value <= max_value) ? t_value : invalid_value }
{
}

constexpr code_point::code_point(code_point const&) noexcept = default;

constexpr code_point::code_point(code_point&& t_other) noexcept :
	m_value{ exchange(t_other.m_value, invalid_value) }
{
}

constexpr bool code_point::is_valid() const noexcept
{
	return (m_value != invalid_value);
}

constexpr code_point::value_type code_point::get_value() const noexcept
{
	return m_value;
}

template<encoding Encoding>
constexpr bool code_point::can_be_encoded() const noexcept
{
	return get_length_in_code_units<Encoding>() > 0;
}

template<encoding Encoding>
constexpr std::size_t code_point::get_length_in_code_units() const noexcept
{
	return detail_unicode::encoding_traits<Encoding>::code_units(m_value);
}

template<encoding Encoding>
constexpr std::size_t code_point::get_length_in_bytes() const noexcept
{
	return detail_unicode::encoding_traits<Encoding>::code_units(m_value) * detail_unicode::encoding_traits<Encoding>::code_unit_size;
}

constexpr code_point& code_point::operator=(code_point t_other) noexcept
{
	m_value = t_other.m_value;
	return *this;
}

constexpr bool code_point::operator==(code_point t_other) const noexcept
{
	return m_value == t_other.m_value;
}

constexpr bool code_point::operator!=(code_point t_other) const noexcept
{
	return m_value != t_other.m_value;
}

constexpr bool code_point::operator<(code_point t_other) const noexcept
{
	return m_value < t_other.m_value;
}

constexpr bool code_point::operator<=(code_point t_other) const noexcept
{
	return m_value <= t_other.m_value;
}

constexpr bool code_point::operator>(code_point t_other) const noexcept
{
	return m_value > t_other.m_value;
}

constexpr bool code_point::operator>=(code_point t_other) const noexcept
{
	return m_value >= t_other.m_value;
}

constexpr code_point::operator value_type() const noexcept
{
	return get_value();
}

constexpr code_point::operator bool() const noexcept
{
	return is_valid();
}

template<encoding Encoding>
constexpr code_point_iterator<Encoding>::code_point_iterator() noexcept :
	m_current{},
	m_next{},
	m_end{},
	m_value{}
{
}

template<encoding Encoding>
constexpr code_point_iterator<Encoding>::code_point_iterator(std::byte const*& t_begin, std::byte const* t_end) noexcept :
	m_current{ &t_begin },
	m_next{ t_begin },
	m_end{ t_end },
	m_value{}
{
	if (m_next != m_end)
	{
		next();
	}
}

template<encoding Encoding>
constexpr code_point_iterator<Encoding>::code_point_iterator(code_point_iterator const&) noexcept = default;

template<encoding Encoding>
constexpr code_point_iterator<Encoding>::code_point_iterator(code_point_iterator&& t_other) noexcept :
	m_current{ std::exchange(t_other.m_current, nullptr) },
	m_next{ std::exchange(t_other.m_next, nullptr) },
	m_end{ std::exchange(t_other.m_end, nullptr) },
	m_value{ std::move(t_other.m_value) }
{
}

template<encoding Encoding>
constexpr bool code_point_iterator<Encoding>::can_advance() const noexcept
{
	return m_value.is_valid();
}

template<encoding Encoding>
constexpr code_point code_point_iterator<Encoding>::get_code_point() const noexcept
{
	return m_value;
}

template<encoding Encoding>
constexpr span<std::byte const> code_point_iterator<Encoding>::get_bytes() const noexcept
{
	if (m_current)
	{
		return { *m_current, m_next - *m_current };
	}

	return {};
}

template<encoding Encoding>
constexpr void code_point_iterator<Encoding>::next() noexcept
{
	bool can_continue = true;
	*m_current = m_next;
	code_point::value_type code_point_value = invalid_code_point.get_value();
	m_next = detail_unicode::encoding_traits<Encoding>::read(m_next, m_end, code_point_value, can_continue);
	if (can_continue)
	{
		m_value = code_point{ code_point_value };
		return;
	}

	// Couldn't read a valid code point.
	m_value = {};
	if (m_next == nullptr)
	{
		// The code point was invalid. Make this an end iterator.
		*m_current = m_next = m_end;
	}
}

template<encoding Encoding>
constexpr code_point_iterator<Encoding>& code_point_iterator<Encoding>::operator=(code_point_iterator const& t_other) noexcept = default;

template<encoding Encoding>
constexpr code_point_iterator<Encoding>& code_point_iterator<Encoding>::operator=(code_point_iterator&& t_other) noexcept
{
	if (this != &t_other)
	{
		m_current = std::exchange(t_other.m_current, nullptr);
		m_next = std::exchange(t_other.m_next, nullptr);
		m_end = std::exchange(t_other.m_end, nullptr);
		m_value = std::move(t_other.m_value);
	}

	return *this;
}

template<encoding Encoding>
constexpr bool code_point_iterator<Encoding>::operator==(code_point_iterator const& t_other) const noexcept
{
	std::ptrdiff_t const dist = m_end - *m_current;
	std::ptrdiff_t const other_dist = t_other.m_end - *t_other.m_current;
	return (dist == other_dist) && ((dist == 0) || (m_end == t_other.m_end));
}

template<encoding Encoding>
constexpr bool code_point_iterator<Encoding>::operator!=(code_point_iterator const& t_other) const noexcept
{
	return !(*this == t_other);
}

template<encoding Encoding>
constexpr code_point code_point_iterator<Encoding>::operator*() const noexcept
{
	return get_code_point();
}

template<encoding Encoding>
constexpr code_point_iterator<Encoding>& code_point_iterator<Encoding>::operator++() noexcept
{
	next();
	return *this;
}

template<encoding Encoding>
constexpr code_point_iterator<Encoding> code_point_iterator<Encoding>::operator++(int) noexcept
{
	code_point_iterator old_this{ *this };
	next();
	return old_this;
}

template<encoding Encoding>
constexpr code_point_inserter<Encoding>::code_point_inserter() noexcept :
	m_current{},
	m_end{}
{
}

template<encoding Encoding>
constexpr code_point_inserter<Encoding>::code_point_inserter(std::byte*& t_begin, std::byte* t_end) noexcept :
	m_current{ &t_begin },
	m_end{ t_end }
{
}

template<encoding Encoding>
constexpr code_point_inserter<Encoding>::code_point_inserter(code_point_inserter const&) noexcept = default;

template<encoding Encoding>
constexpr code_point_inserter<Encoding>::code_point_inserter(code_point_inserter&& t_other) noexcept :
	m_current{ std::exchange(t_other.m_current, nullptr) },
	m_end{ std::exchange(t_other.m_end, nullptr) }
{
}

template<encoding Encoding>
code_point_insert_result code_point_inserter<Encoding>::insert(code_point t_code_point) noexcept
{
	bool can_continue = true;
	*m_current = detail_unicode::encoding_traits<Encoding>::write(*m_current, m_end, t_code_point.get_value(), can_continue);
	if (can_continue)
	{
		return code_point_insert_result::ok;
	}

	if (*m_current != nullptr)
	{
		// Not enough space in the buffer to insert the code point.
		return code_point_insert_result::end_of_buffer;
	}

	// The code point could not be encoded.
	// Make this an end inserter.
	*m_current = m_end;
	return code_point_insert_result::out_of_range;
}

template<encoding Encoding>
constexpr std::size_t code_unit_size() noexcept
{
	return detail_unicode::encoding_traits<Encoding>::code_unit_size;
}

template<encoding Encoding>
std::byte const* read_code_point(std::byte const* t_begin, std::byte const* t_end, code_point& t_code_point) noexcept
{
	static constexpr code_point::value_type invalid_code_point_value = invalid_code_point.get_value();
	code_point::value_type code_point_value = invalid_code_point_value;
	std::byte const* const result = detail_unicode::encoding_traits<Encoding>::read(t_begin, t_end, code_point_value);
	t_code_point = code_point{ code_point_value };
	return result;
}

template<encoding Encoding>
std::byte* write_code_point(std::byte* t_begin, std::byte* t_end, code_point t_code_point, bool& t_error) noexcept
{
	return detail_unicode::encoding_traits<Encoding>::write(t_begin, t_end, t_code_point.get_value(), t_error);
}

template<encoding Encoding>
std::size_t count_code_points(std::byte const* t_begin, std::byte const* t_end) noexcept
{
	std::size_t count = 0;
	for (code_point_iterator<Encoding> it{ t_begin, t_end }; it.can_advance(); ++it)
	{
		++count;
	}
	return count;
}

template<encoding SourceEncoding, encoding DestinationEncoding>
std::size_t count_code_units(std::byte const* t_begin, std::byte const* t_end) noexcept
{
	std::size_t count = 0;
	for (code_point_iterator<SourceEncoding> it{ t_begin, t_end }; it.can_advance(); ++it)
	{
		std::size_t const code_units = it.get_code_point().template get_length_in_code_units<DestinationEncoding>();
		if (code_units == 0)
		{
			// The character cannot be encoded. Stop here.
			break;
		}
		count += code_units;
	}
	return count;
}

template<encoding SourceEncoding, encoding DestinationEncoding>
bool convert(std::byte const*& t_source_begin, std::byte const* t_source_end, std::byte*& t_destination_begin, std::byte* t_destination_end) noexcept
{
	code_point_inserter<DestinationEncoding> inserter{ t_destination_begin, t_destination_end };
	code_point_iterator<SourceEncoding> it{ t_source_begin, t_source_end };
	while (it.can_advance())
	{
		switch (inserter.insert(it.get_code_point()))
		{
		case code_point_insert_result::ok:
			break;

		case code_point_insert_result::end_of_buffer:
			// No more space. The conversion is successful, but we didn't convert the entire source string.
			return true;

		default:
			// The code point cannot be encoded in the destination format.
			return false;
		}
		++it;
	}

	// The conversion is successful if the entire source string was converted.
	return it == code_point_iterator<SourceEncoding>{};
}

inline namespace literals
{

constexpr code_point operator""_uc(unsigned long long int t_value)
{
	if (t_value <= static_cast<unsigned long long int>(code_point::max_value))
	{
		return code_point{ static_cast<code_point::value_type>(t_value) };
	}

	throw "The code point value falls outside the valid range.";
}

}

}

// Encoding traits specializations.
#include "unicode/ascii.inl"
#include "unicode/ucs2.inl"
#include "unicode/utf8.inl"
#include "unicode/utf16.inl"
#include "unicode/utf32.inl"
