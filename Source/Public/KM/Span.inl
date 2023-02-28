//!
//! @file   KM/Span.h
//! @author KanjiMachine
//! @brief  Replacement for C++20 std::span.
//!

#pragma once

#include "Span.h"

#include "ConstexprUtils.h"

// C++
#include <utility>

namespace km
{
template<typename TElement>
constexpr SpanIterator<TElement>::SpanIterator() noexcept :
	SpanIterator{ nullptr, nullptr }
{
}

template<typename TElement>
constexpr SpanIterator<TElement>::SpanIterator(TElement* t_pCurrent, TElement* t_pEnd) noexcept :
	m_pCurrent{ t_pCurrent },
	m_pEnd{ t_pEnd }
{
}

template<typename TElement>
constexpr SpanIterator<TElement>::SpanIterator(SpanIterator&& t_other) noexcept :
	m_pCurrent{ km::exchange(t_other.m_pCurrent, nullptr) },
	m_pEnd{ km::exchange(t_other.m_pEnd, nullptr) }
{
}

template<typename TElement>
constexpr TElement* SpanIterator<TElement>::GetData() const noexcept
{
	return m_pCurrent;
}

template<typename TElement>
constexpr void SpanIterator<TElement>::Swap(SpanIterator& t_other) noexcept
{
	using std::swap;
	swap(m_pCurrent, t_other.m_pCurrent);
	swap(m_pEnd, t_other.m_pEnd);
}

template<typename TElement>
constexpr SpanIterator<TElement>& SpanIterator<TElement>::operator=(SpanIterator t_other) noexcept
{
	m_pCurrent = t_other.m_pCurrent;
	m_pEnd = t_other.m_pEnd;
	return *this;
}

template<typename TElement>
constexpr bool SpanIterator<TElement>::operator==(SpanIterator t_other) const noexcept
{
	return (m_pEnd - m_pCurrent) == (t_other.m_pEnd - t_other.m_pCurrent);
}

template<typename TElement>
constexpr bool SpanIterator<TElement>::operator!=(SpanIterator t_other) const noexcept
{
	return !operator==(t_other);
}

template<typename TElement>
constexpr bool SpanIterator<TElement>::operator<(SpanIterator t_other) const noexcept
{
	return (m_pEnd == t_other.m_pEnd) && (m_pCurrent < t_other.m_pCurrent);
}

template<typename TElement>
constexpr bool SpanIterator<TElement>::operator<=(SpanIterator t_other) const noexcept
{
	return (m_pEnd == t_other.m_pEnd) && (m_pCurrent <= t_other.m_pCurrent);
}

template<typename TElement>
constexpr bool SpanIterator<TElement>::operator>(SpanIterator t_other) const noexcept
{
	return (m_pEnd == t_other.m_pEnd) && (m_pCurrent > t_other.m_pCurrent);
}

template<typename TElement>
constexpr bool SpanIterator<TElement>::operator>=(SpanIterator t_other) const noexcept
{
	return (m_pEnd == t_other.m_pEnd) && (m_pCurrent >= t_other.m_pCurrent);
}

template<typename TElement>
constexpr typename SpanIterator<TElement>::Reference SpanIterator<TElement>::operator*() const noexcept
{
	return *m_pCurrent;
}

template<typename TElement>
constexpr typename SpanIterator<TElement>::Pointer SpanIterator<TElement>::operator->() const noexcept
{
	return m_pCurrent;
}

template<typename TElement>
constexpr SpanIterator<TElement>& SpanIterator<TElement>::operator++() noexcept
{
	++m_pCurrent;
	return *this;
}

template<typename TElement>
constexpr SpanIterator<TElement> SpanIterator<TElement>::operator++(int) noexcept
{
	return { m_pCurrent++, m_pEnd };
}

template<typename TElement>
constexpr SpanIterator<TElement>& SpanIterator<TElement>::operator--() noexcept
{
	--m_pCurrent;
	return *this;
}

template<typename TElement>
constexpr SpanIterator<TElement> SpanIterator<TElement>::operator--(int) noexcept
{
	return { m_pCurrent--, m_pEnd };
}

template<typename TElement>
template<typename UElement, typename>
constexpr SpanIterator<TElement>::operator SpanIterator<UElement>() const noexcept
{
	return { m_pCurrent, m_pEnd };
}

template<typename TElement>
constexpr Span<TElement>::Span() noexcept :
	Span{ nullptr, 0 }
{
}

template<typename TElement>
constexpr Span<TElement>::Span(TElement* t_pBegin, std::size_t t_size) noexcept :
	m_pBegin{ t_pBegin },
	m_size{ t_size }
{
}

template<typename TElement>
template<std::size_t KSize>
constexpr Span<TElement>::Span(TElement (&t_array)[KSize]) noexcept :
	m_pBegin{ t_array },
	m_size{ KSize }
{
}

template<typename TElement>
constexpr Span<TElement>::Span(Span&& t_other) noexcept :
	m_pBegin{ km::exchange(t_other.m_pBegin, nullptr) },
	m_size{ exchange(t_other.m_size, 0) }
{
}

template<typename TElement>
constexpr typename Span<TElement>::Iterator Span<TElement>::GetBeginIterator() const noexcept
{
	return { m_pBegin, m_pBegin + m_size };
}

template<typename TElement>
constexpr typename Span<TElement>::Iterator Span<TElement>::GetEndIterator() const noexcept
{
	// The iterator must be reversible, so we need to provide (potentially) valid pointers.
	TElement* const pEnd = m_pBegin + m_size;
	return { pEnd, pEnd };
}

template<typename TElement>
constexpr typename Span<TElement>::ConstIterator Span<TElement>::GetConstBeginIterator() const noexcept
{
	return GetBeginIterator();
}

template<typename TElement>
constexpr typename Span<TElement>::ConstIterator Span<TElement>::GetConstEndIterator() const noexcept
{
	return GetEndIterator();
}

template<typename TElement>
constexpr typename Span<TElement>::ReverseIterator Span<TElement>::GetReverseBeginIterator() const noexcept
{
	return std::make_reverse_iterator(GetEndIterator());
}

template<typename TElement>
constexpr typename Span<TElement>::ReverseIterator Span<TElement>::GetReverseEndIterator() const noexcept
{
	return std::make_reverse_iterator(GetBeginIterator());
}

template<typename TElement>
constexpr typename Span<TElement>::ConstReverseIterator Span<TElement>::GetConstReverseBeginIterator() const noexcept
{
	return GetReverseBeginIterator();
}

template<typename TElement>
constexpr typename Span<TElement>::ConstReverseIterator Span<TElement>::GetConstReverseEndIterator() const noexcept
{
	return GetReverseEndIterator();
}

template<typename TElement>
constexpr void Span<TElement>::Swap(Span& t_other) noexcept
{
	using std::swap;
	swap(m_pBegin, t_other.m_pBegin);
	swap(m_size, t_other.m_size);
}

template<typename TElement>
constexpr TElement* Span<TElement>::GetData() const noexcept
{
	return m_pBegin;
}

template<typename TElement>
constexpr typename Span<TElement>::SizeType Span<TElement>::GetSize() const noexcept
{
	return m_size;
}

template<typename TElement>
constexpr bool Span<TElement>::IsEmpty() const noexcept
{
	return (m_size == 0);
}

template<typename TElement>
constexpr Span<TElement>& Span<TElement>::operator=(Span t_other) noexcept
{
	m_pBegin = t_other.m_pBegin;
	m_size = t_other.m_size;
	return *this;
}

template<typename TElement>
constexpr bool Span<TElement>::operator==(Span t_other) const noexcept
{
	return (m_pBegin == t_other.m_pBegin) && (m_size == t_other.m_size);
}

template<typename TElement>
constexpr bool Span<TElement>::operator!=(Span t_other) const noexcept
{
	return !operator==(t_other);
}

template<typename TElement>
constexpr typename Span<TElement>::ReferenceType Span<TElement>::operator[](std::size_t t_index) const noexcept
{
	return *(m_pBegin + t_index);
}

template<typename TElement>
template<typename UElement, typename>
constexpr Span<TElement>::operator Span<UElement>() const noexcept
{
	return { m_pBegin, m_size };
}

template<typename TElement>
constexpr void swap(SpanIterator<TElement>& t_left, SpanIterator<TElement>& t_right) noexcept
{
	t_left.Swap(t_right);
}

template<typename TElement>
constexpr void swap(Span<TElement>& t_left, Span<TElement>& t_right) noexcept
{
	t_left.Swap(t_right);
}

template<typename TElement>
constexpr typename Span<TElement>::Iterator begin(Span<TElement> const& t_container) noexcept
{
	return t_container.GetBeginIterator();
}

template<typename TElement>
constexpr typename Span<TElement>::Iterator end(Span<TElement> const& t_container) noexcept
{
	return t_container.GetEndIterator();
}

template<typename TElement>
constexpr typename Span<TElement>::ConstIterator cbegin(Span<TElement> const& t_container) noexcept
{
	return t_container.GetConstBeginIterator();
}

template<typename TElement>
constexpr typename Span<TElement>::ConstIterator cend(Span<TElement> const& t_container) noexcept
{
	return t_container.GetConstEndIterator();
}

template<typename TElement>
constexpr typename Span<TElement>::ReverseIterator rbegin(Span<TElement> const& t_container) noexcept
{
	return t_container.GetReverseBeginIterator();
}

template<typename TElement>
constexpr typename Span<TElement>::ReverseIterator rend(Span<TElement> const& t_container) noexcept
{
	return t_container.GetReverseEndIterator();
}

template<typename TElement>
constexpr typename Span<TElement>::ConstReverseIterator crbegin(Span<TElement> const& t_container) noexcept
{
	return t_container.GetConstReverseBeginIterator();
}

template<typename TElement>
constexpr typename Span<TElement>::ConstReverseIterator crend(Span<TElement> const& t_container) noexcept
{
	return t_container.GetConstReverseEndIterator();
}

template<typename TElement>
constexpr std::size_t size(Span<TElement> const& t_container) noexcept
{
	return t_container.GetSize();
}

template<typename TElement>
constexpr bool empty(Span<TElement> const& t_container) noexcept
{
	return t_container.IsEmpty();
}

template<typename TElement>
constexpr TElement* data(Span<TElement> const& t_container) noexcept
{
	return t_container.GetData();
}
}
