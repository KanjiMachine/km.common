//!
//! @file   km/span.h
//! @author KanjiMachine
//! @brief  Replacement for C++20 std::span.
//!

#pragma once

#include "span.h"

// C++
#include <utility>

#include "constexpr_utils.h"

namespace km
{

template<typename T>
constexpr span_iterator<T>::span_iterator() noexcept :
	span_iterator{ nullptr, nullptr }
{
}

template<typename T>
constexpr span_iterator<T>::span_iterator(pointer t_current, pointer t_end) noexcept :
	m_current{ t_current },
	m_end{ t_end }
{
}

template<typename T>
constexpr span_iterator<T>::span_iterator(span_iterator&& t_other) noexcept :
	m_current{ km::exchange(t_other.m_current, nullptr) },
	m_end{ km::exchange(t_other.m_end, nullptr) }
{
}

template<typename T>
constexpr typename span_iterator<T>::pointer span_iterator<T>::get_data() const noexcept
{
	return m_current;
}

template<typename T>
void span_iterator<T>::swap(span_iterator& t_other) noexcept
{
	using std::swap;
	swap(m_current, t_other.m_current);
	swap(m_end, t_other.m_end);
}

template<typename T>
constexpr span_iterator<T>& span_iterator<T>::operator=(span_iterator t_other) noexcept
{
	m_current = t_other.m_current;
	m_end = t_other.m_end;
	return *this;
}

template<typename T>
constexpr bool span_iterator<T>::operator==(span_iterator t_other) const noexcept
{
	return (m_end - m_current) == (t_other.m_end - t_other.m_current);
}

template<typename T>
constexpr bool span_iterator<T>::operator!=(span_iterator t_other) const noexcept
{
	return !operator==(t_other);
}

template<typename T>
constexpr bool span_iterator<T>::operator<(span_iterator t_other) const noexcept
{
	return (m_end == t_other.m_end) && (m_current < t_other.m_current);
}

template<typename T>
constexpr bool span_iterator<T>::operator<=(span_iterator t_other) const noexcept
{
	return (m_end == t_other.m_end) && (m_current <= t_other.m_current);
}

template<typename T>
constexpr bool span_iterator<T>::operator>(span_iterator t_other) const noexcept
{
	return (m_end == t_other.m_end) && (m_current > t_other.m_current);
}

template<typename T>
constexpr bool span_iterator<T>::operator>=(span_iterator t_other) const noexcept
{
	return (m_end == t_other.m_end) && (m_current >= t_other.m_current);
}

template<typename T>
constexpr typename span_iterator<T>::reference span_iterator<T>::operator*() const noexcept
{
	return *m_current;
}

template<typename T>
constexpr typename span_iterator<T>::pointer span_iterator<T>::operator->() const noexcept
{
	return m_current;
}

template<typename T>
constexpr span_iterator<T>& span_iterator<T>::operator++() noexcept
{
	++m_current;
	return *this;
}

template<typename T>
constexpr span_iterator<T> span_iterator<T>::operator++(int) noexcept
{
	return { m_current++, m_end };
}

template<typename T>
constexpr span_iterator<T>& span_iterator<T>::operator--() noexcept
{
	--m_current;
	return *this;
}

template<typename T>
constexpr span_iterator<T> span_iterator<T>::operator--(int) noexcept
{
	return { m_current--, m_end };
}

template<typename T>
template<typename U, typename>
constexpr span_iterator<T>::operator span_iterator<U>() const noexcept
{
	return { m_current, m_end };
}

template<typename T>
constexpr span<T>::span() noexcept :
	span{ nullptr, 0 }
{
}

template<typename T>
constexpr span<T>::span(pointer t_begin, size_type t_size) noexcept :
	m_begin{ (t_size > 0) ? t_begin : nullptr },
	m_size{ t_size }
{
}

template<typename T>
template<std::size_t Size>
constexpr span<T>::span(T (&t_array)[Size]) noexcept :
	m_begin{ t_array },
	m_size{ Size }
{
}

template<typename T>
constexpr span<T>::span(span&& t_other) noexcept :
	m_begin{ km::exchange(t_other.m_begin, nullptr) },
	m_size{ km::exchange(t_other.m_size, std::size_t{ 0 }) }
{
}

template<typename T>
constexpr typename span<T>::iterator span<T>::begin() const noexcept
{
	return { m_begin, m_begin + m_size };
}

template<typename T>
constexpr typename span<T>::iterator span<T>::end() const noexcept
{
	// The iterator must be reversible, so we need to provide (potentially) valid pointers.
	pointer const end = m_begin + m_size;
	return { end, end };
}

template<typename T>
constexpr typename span<T>::const_iterator span<T>::cbegin() const noexcept
{
	return begin();
}

template<typename T>
constexpr typename span<T>::const_iterator span<T>::cend() const noexcept
{
	return end();
}

template<typename T>
constexpr typename span<T>::reverse_iterator span<T>::rbegin() const noexcept
{
	return std::make_reverse_iterator(end());
}

template<typename T>
constexpr typename span<T>::reverse_iterator span<T>::rend() const noexcept
{
	return std::make_reverse_iterator(begin());
}

template<typename T>
constexpr typename span<T>::const_reverse_iterator span<T>::crbegin() const noexcept
{
	return rbegin();
}

template<typename T>
constexpr typename span<T>::const_reverse_iterator span<T>::crend() const noexcept
{
	return rend();
}

template<typename T>
void span<T>::swap(span& t_other) noexcept
{
	using std::swap;
	swap(m_begin, t_other.m_begin);
	swap(m_size, t_other.m_size);
}

template<typename T>
constexpr typename span<T>::pointer span<T>::get_data() const noexcept
{
	return m_begin;
}

template<typename T>
constexpr typename span<T>::size_type span<T>::get_size() const noexcept
{
	return m_size;
}

template<typename T>
constexpr bool span<T>::is_empty() const noexcept
{
	return (m_size == 0);
}

template<typename T>
constexpr span<T>& span<T>::operator=(span t_other) noexcept
{
	m_begin = t_other.m_begin;
	m_size = t_other.m_size;
	return *this;
}

template<typename T>
constexpr typename span<T>::reference span<T>::operator[](std::size_t t_index) const noexcept
{
	return *(m_begin + t_index);
}

template<typename T>
template<typename U, typename>
constexpr span<T>::operator span<U>() const noexcept
{
	return { m_begin, m_size };
}

template<typename T>
void swap(span_iterator<T>& t_left, span_iterator<T>& t_right) noexcept
{
	t_left.swap(t_right);
}

template<typename T>
void swap(span<T>& t_left, span<T>& t_right) noexcept
{
	t_left.swap(t_right);
}

template<typename T>
constexpr typename span<T>::iterator begin(span<T> const& t_container) noexcept
{
	return t_container.begin();
}

template<typename T>
constexpr typename span<T>::iterator end(span<T> const& t_container) noexcept
{
	return t_container.end();
}

template<typename T>
constexpr typename span<T>::const_iterator cbegin(span<T> const& t_container) noexcept
{
	return t_container.cbegin();
}

template<typename T>
constexpr typename span<T>::const_iterator cend(span<T> const& t_container) noexcept
{
	return t_container.cend();
}

template<typename T>
constexpr typename span<T>::reverse_iterator rbegin(span<T> const& t_container) noexcept
{
	return t_container.rbegin();
}

template<typename T>
constexpr typename span<T>::reverse_iterator rend(span<T> const& t_container) noexcept
{
	return t_container.rend();
}

template<typename T>
constexpr typename span<T>::const_reverse_iterator crbegin(span<T> const& t_container) noexcept
{
	return t_container.crbegin();
}

template<typename T>
constexpr typename span<T>::const_reverse_iterator crend(span<T> const& t_container) noexcept
{
	return t_container.crend();
}

template<typename T>
constexpr std::size_t size(span<T> const& t_container) noexcept
{
	return t_container.get_size();
}

template<typename T>
constexpr bool empty(span<T> const& t_container) noexcept
{
	return t_container.is_empty();
}

template<typename T>
constexpr typename span<T>::pointer data(span<T> const& t_container) noexcept
{
	return t_container.get_data();
}

}
