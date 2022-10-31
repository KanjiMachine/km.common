//!
//! @file   KM/Span.h
//! @author KanjiMachine
//! @brief  Replacement for C++20 std::span.
//!

#pragma once

#include "Traits.h"

// C++
#include <cstddef>
#include <iterator>
#include <type_traits>

namespace km
{
//! @brief Span iterator.
template<typename TElement>
class SpanIterator
{
public:
	using value_type        = TElement;
	using difference_type   = std::make_signed_t<std::size_t>;
	using pointer           = value_type*;
	using reference         = value_type&;
	using iterator_category = std::bidirectional_iterator_tag;

public:
	SpanIterator();
	SpanIterator(TElement* t_pCurrent, TElement* t_pEnd);

	void swap(SpanIterator& t_other);

	bool          operator==(SpanIterator t_other) const;
	bool          operator!=(SpanIterator t_other) const;
	bool          operator<(SpanIterator t_other) const;
	bool          operator<=(SpanIterator t_other) const;
	bool          operator>(SpanIterator t_other) const;
	bool          operator>=(SpanIterator t_other) const;
	reference     operator*() const;
	pointer       operator->() const;
	SpanIterator& operator++();
	SpanIterator  operator++(int);
	SpanIterator& operator--();
	SpanIterator  operator--(int);

	// @brief Conversion operator from non-const iterator to const iterator.
	template<typename UElement, typename = std::enable_if_t<!std::is_same_v<TElement, UElement> && std::is_same_v<TElement const, UElement>>>
	operator SpanIterator<UElement>() const;

private:
	TElement* m_pCurrent;
	TElement* m_pEnd;
};

//! @brief Replacement of C++20 std::span. It supports only spans with dynamic extents.
template<typename TElement>
class Span
{
	static_assert(!std::is_reference_v<TElement>, "Span elements cannot be of reference type.");

public:
	using iterator               = SpanIterator<TElement>;
	using const_iterator         = SpanIterator<TElement const>;
	using reverse_iterator       = std::reverse_iterator<iterator>;
	using const_reverse_iterator = std::reverse_iterator<const_iterator>;
	using value_type             = typename std::iterator_traits<iterator>::value_type;
	using reference              = typename std::iterator_traits<iterator>::reference;
	using const_reference        = typename std::iterator_traits<const_iterator>::reference;
	using difference_type        = typename std::iterator_traits<iterator>::difference_type;
	using size_type              = std::make_unsigned_t<difference_type>;

public:
	Span();
	Span(TElement* t_pBegin, std::size_t t_size);
	template<std::size_t KSize>
	Span(TElement (&t_array)[KSize]);

	iterator               begin() const;
	iterator               end() const;
	const_iterator         cbegin() const;
	const_iterator         cend() const;
	reverse_iterator       rbegin() const;
	reverse_iterator       rend() const;
	const_reverse_iterator crbegin() const;
	const_reverse_iterator crend() const;
	void                   swap(Span& t_other);
	size_type              size() const;
	size_type              max_size() const;
	bool                   empty() const;

	bool            operator==(Span const& t_other) const;
	bool            operator!=(Span const& t_other) const;
	reference       operator[](std::size_t t_index);
	const_reference operator[](std::size_t t_index) const;

	// @brief Conversion operator from span of non-const elements to span of const elements.
	template<typename UElement, typename = std::enable_if_t<!std::is_same_v<TElement, UElement>&& std::is_same_v<TElement const, UElement>>>
	operator Span<UElement>() const;

private:
	TElement*   m_pBegin;
	std::size_t m_size;
};

template<typename TElement>
void swap(SpanIterator<TElement>& t_left, SpanIterator<TElement>& t_right);

template<typename TElement>
void swap(Span<TElement>& t_left, Span<TElement>& t_right);
}

#include "Span.inl"
