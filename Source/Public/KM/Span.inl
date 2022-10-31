//!
//! @file   KM/Span.h
//! @author KanjiMachine
//! @brief  Replacement for C++20 std::span.
//!

#pragma once

#include "Span.h"

namespace km
{
template<typename TElement>
SpanIterator<TElement>::SpanIterator() :
	SpanIterator(nullptr, nullptr)
{
}

template<typename TElement>
SpanIterator<TElement>::SpanIterator(TElement* t_pCurrent, TElement* t_pEnd) :
	m_pCurrent(t_pCurrent),
	m_pEnd(t_pEnd)
{
}

template<typename TElement>
void SpanIterator<TElement>::swap(SpanIterator& t_other)
{
	using std::swap;
	swap(m_pCurrent, t_other.m_pCurrent);
	swap(m_pEnd, t_other.m_pEnd);
}

template<typename TElement>
bool SpanIterator<TElement>::operator==(SpanIterator t_other) const
{
	return (m_pEnd - m_pCurrent) == (t_other.m_pEnd - t_other.m_pCurrent);
}

template<typename TElement>
bool SpanIterator<TElement>::operator!=(SpanIterator t_other) const
{
	return !operator==(t_other);
}

template<typename TElement>
bool SpanIterator<TElement>::operator<(SpanIterator t_other) const
{
	return (m_pEnd == t_other.m_pEnd) && (m_pCurrent < t_other.m_pCurrent);
}

template<typename TElement>
bool SpanIterator<TElement>::operator<=(SpanIterator t_other) const
{
	return (m_pEnd == t_other.m_pEnd) && (m_pCurrent <= t_other.m_pCurrent);
}

template<typename TElement>
bool SpanIterator<TElement>::operator>(SpanIterator t_other) const
{
	return (m_pEnd == t_other.m_pEnd) && (m_pCurrent > t_other.m_pCurrent);
}

template<typename TElement>
bool SpanIterator<TElement>::operator>=(SpanIterator t_other) const
{
	return (m_pEnd == t_other.m_pEnd) && (m_pCurrent >= t_other.m_pCurrent);
}

template<typename TElement>
typename SpanIterator<TElement>::reference SpanIterator<TElement>::operator*() const
{
	return *m_pCurrent;
}

template<typename TElement>
typename SpanIterator<TElement>::pointer SpanIterator<TElement>::operator->() const
{
	return m_pCurrent;
}

template<typename TElement>
SpanIterator<TElement>& SpanIterator<TElement>::operator++()
{
	++m_pCurrent;
	return *this;
}

template<typename TElement>
SpanIterator<TElement> SpanIterator<TElement>::operator++(int)
{
	return { m_pCurrent++, m_pEnd };
}

template<typename TElement>
SpanIterator<TElement>& SpanIterator<TElement>::operator--()
{
	--m_pCurrent;
	return *this;
}

template<typename TElement>
SpanIterator<TElement> SpanIterator<TElement>::operator--(int)
{
	return { m_pCurrent--, m_pEnd };
}

template<typename TElement>
template<typename UElement, typename>
SpanIterator<TElement>::operator SpanIterator<UElement>() const
{
	return { m_pCurrent, m_pEnd };
}

template<typename TElement>
Span<TElement>::Span() :
	Span(nullptr, 0)
{
}

template<typename TElement>
Span<TElement>::Span(TElement* t_pBegin, std::size_t t_size) :
	m_pBegin(t_pBegin),
	m_size(t_size)
{
}

template<typename TElement>
template<std::size_t KSize>
Span<TElement>::Span(TElement (&t_array)[KSize]) :
	m_pBegin(t_array),
	m_size(KSize)
{
}

template<typename TElement>
typename Span<TElement>::iterator Span<TElement>::begin() const
{
	return { m_pBegin, m_pBegin + m_size };
}

template<typename TElement>
typename Span<TElement>::iterator Span<TElement>::end() const
{
	// The iterator must be reversible, so we need to provide (potentially) valid pointers.
	TElement const* const pEnd = m_pBegin + m_size;
	return { pEnd, pEnd };
}

template<typename TElement>
typename Span<TElement>::const_iterator Span<TElement>::cbegin() const
{
	return begin();
}

template<typename TElement>
typename Span<TElement>::const_iterator Span<TElement>::cend() const
{
	return end();
}

template<typename TElement>
typename Span<TElement>::reverse_iterator Span<TElement>::rbegin() const
{
	return std::make_reverse_iterator(end());
}

template<typename TElement>
typename Span<TElement>::reverse_iterator Span<TElement>::rend() const
{
	return std::make_reverse_iterator(begin());
}

template<typename TElement>
typename Span<TElement>::const_reverse_iterator Span<TElement>::crbegin() const
{
	return rbegin();
}

template<typename TElement>
typename Span<TElement>::const_reverse_iterator Span<TElement>::crend() const
{
	return rend();
}

template<typename TElement>
void Span<TElement>::swap(Span& t_other)
{
	using std::swap;
	swap(m_pBegin, t_other.m_pBegin);
	swap(m_size, t_other.m_size);
}

template<typename TElement>
typename Span<TElement>::size_type Span<TElement>::size() const
{
	return m_size;
}

template<typename TElement>
typename Span<TElement>::size_type Span<TElement>::max_size() const
{
	// Spans are not resizable anyway.
	return size();
}

template<typename TElement>
bool Span<TElement>::empty() const
{
	return (m_size == 0);
}

template<typename TElement>
bool Span<TElement>::operator==(Span const& t_other) const
{
	return (m_pBegin == t_other.m_pBegin) && (m_size == t_other.m_size);
}

template<typename TElement>
bool Span<TElement>::operator!=(Span const& t_other) const
{
	return !operator==(t_other);
}

template<typename TElement>
typename Span<TElement>::reference Span<TElement>::operator[](std::size_t t_index)
{
	return *(m_pBegin + t_index);
}

template<typename TElement>
typename Span<TElement>::const_reference Span<TElement>::operator[](std::size_t t_index) const
{
	return *(m_pBegin + t_index);
}

template<typename TElement>
template<typename UElement, typename>
Span<TElement>::operator Span<UElement>() const
{
	return { m_pBegin, m_size };
}

template<typename TElement>
void swap(SpanIterator<TElement>& t_left, SpanIterator<TElement>& t_right)
{
	t_left.swap(t_right);
}

template<typename TElement>
void swap(Span<TElement>& t_left, Span<TElement>& t_right)
{
	t_left.swap(t_right);
}
}
