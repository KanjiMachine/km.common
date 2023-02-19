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
//! @brief Iterator class for km::Span.
template<typename TElement>
class SpanIterator
{
public:
	using ValueType = TElement;
	using DifferenceType = std::make_signed_t<std::size_t>;
	using Pointer = ValueType*;
	using Reference = ValueType&;
	using IteratorCategory = std::bidirectional_iterator_tag;

	// STL-like names for the above, in order to fullfill the LegacyIterator named requirement.
	using value_type = ValueType;
	using difference_type = DifferenceType;
	using pointer = Pointer;
	using reference = Reference;
	using iterator_category = IteratorCategory;

public:
	//! @brief Construct an invalid iterator.
	constexpr SpanIterator() noexcept;
	constexpr SpanIterator(TElement* t_pCurrent, TElement* t_pEnd) noexcept;

	//! @brief Get the data referenced by this iterator.
	//! @return A pointer to the data referenced by this iterator.
	constexpr TElement* GetData() const noexcept;

	//! @brief Swap this iterator with another iterator.
	//! @param t_other The iterator to swap with.
	constexpr void Swap(SpanIterator& t_other) noexcept;

	//! @brief Equality operator for iterators.
	constexpr bool operator==(SpanIterator) const noexcept;

	//! @brief Inequality operator for iterators.
	constexpr bool operator!=(SpanIterator) const noexcept;

	//! @brief Less-than operator for iterators.
	constexpr bool operator<(SpanIterator) const noexcept;

	//! @brief Less-or-equal-than operator for iterators.
	constexpr bool operator<=(SpanIterator) const noexcept;

	//! @brief Greater-than operator for iterators.
	constexpr bool operator>(SpanIterator) const noexcept;

	//! @brief Greater-or-equal-than operator for iterators.
	constexpr bool operator>=(SpanIterator) const noexcept;

	//! @brief Dereference operator for iterators.
	constexpr Reference operator*() const noexcept;

	//! @brief Pointer access operator for iterators.
	constexpr Pointer operator->() const noexcept;

	//! @brief Prefix increment operator for iterators.
	constexpr SpanIterator& operator++() noexcept;

	//! @brief Postfix increment operator for iterators.
	constexpr SpanIterator operator++(int) noexcept;

	//! @brief Prefix decrement operator for iterators.
	constexpr SpanIterator& operator--() noexcept;

	//! @brief Postfix decrement operator for iterators.
	constexpr SpanIterator operator--(int) noexcept;

	// @brief Conversion operator from non-const iterator to const iterator.
	template<typename UElement, typename = std::enable_if_t<!std::is_same_v<TElement, UElement> && std::is_same_v<TElement const, UElement>>>
	constexpr operator SpanIterator<UElement>() const noexcept;

private:
	TElement* m_pCurrent;
	TElement* m_pEnd;
};

//! @brief View over a contiguous range of elements, similar to C++20 std::span with dynamic extents.
//! This class is not meant as a drop-in replacement for std::span, as the provided interface is different;
//! however, it provides compatibility with STL containers and certain language features like range-based for loops.
template<typename TElement>
class Span
{
	static_assert(!std::is_reference_v<TElement>, "Span elements cannot be of reference type.");

public:
	using Iterator = SpanIterator<TElement>;
	using ConstIterator = SpanIterator<TElement const>;
	using ReverseIterator = std::reverse_iterator<Iterator>;
	using ConstReverseIterator = std::reverse_iterator<ConstIterator>;
	using ValueType = typename std::iterator_traits<Iterator>::value_type;
	using ReferenceType = typename std::iterator_traits<Iterator>::reference;
	using ConstReferenceType = typename std::iterator_traits<ConstIterator>::reference;
	using DifferenceType = typename std::iterator_traits<Iterator>::difference_type;
	using SizeType = std::make_unsigned_t<DifferenceType>;

	// STL-like names for the above, in order to fulfill the Container named requirement.
	using iterator = Iterator;
	using const_iterator = ConstIterator;
	using reverse_iterator = ReverseIterator;
	using const_reverse_iterator = ConstReverseIterator;
	using value_type = ValueType;
	using reference = ReferenceType;
	using const_reference = ConstReferenceType;
	using difference_type = DifferenceType;
	using size_type = SizeType;

public:
	//! @brief Construct an empty span.
	constexpr Span() noexcept;

	//! @brief Construct a span for a range of elements.
	//! @param t_pBegin Pointer to the first element in the range.
	//! @param t_size Length of the range.
	constexpr Span(TElement* t_pBegin, std::size_t t_size) noexcept;

	//! @brief Converting constructor that creates a span from a C-style array.
	//! @param t_array The array to create a span for.
	template<std::size_t KSize>
	constexpr Span(TElement (&t_array)[KSize]) noexcept;

	//! @brief Get an iterator to the begin of the range represented by this span.
	//! @return An iterator to the begin of the range.
	constexpr Iterator GetBeginIterator() const noexcept;

	//! @brief Get an iterator to the end of the range represented by this span.
	//! @return An iterator to the end of the range.
	constexpr Iterator GetEndIterator() const noexcept;

	//! @brief Get a const iterator to the begin of the range represented by this span.
	//! @return A const iterator to the begin of the range.
	constexpr ConstIterator GetConstBeginIterator() const noexcept;

	//! @brief Get a const iterator to the end of the range represented by this span.
	//! @return A const iterator to the end of the range.
	constexpr ConstIterator GetConstEndIterator() const noexcept;

	//! @brief Get a reversed iterator to the end of the range represented by this span.
	//! @return A reversed iterator to the end of the range.
	constexpr ReverseIterator GetReverseBeginIterator() const noexcept;

	//! @brief Get a reversed iterator to the begin of the range represented by this span.
	//! @return A reversed iterator to the begin of the range.
	constexpr ReverseIterator GetReverseEndIterator() const noexcept;

	//! @brief Get a const reversed iterator to the end of the range represented by this span.
	//! @return A const reversed iterator to the end of the range.
	constexpr ConstReverseIterator GetConstReverseBeginIterator() const noexcept;

	//! @brief Get a const reversed iterator to the begin of the range represented by this span.
	//! @return A const reversed iterator to the begin of the range.
	constexpr ConstReverseIterator GetConstReverseEndIterator() const noexcept;

	//! @brief Get a pointer to the first element of the range represented by this span.
	//! @return A pointer to the first element of the range.
	constexpr TElement* GetData() const noexcept;

	//! @brief Get the size of the range represented by this span.
	//! @return The size of the range.
	constexpr SizeType GetSize() const noexcept;

	//! @brief Check if the range represented by this span is empty or not.
	//! @return true if the span is empty; false otherwise.
	constexpr bool IsEmpty() const noexcept;

	//! @brief Swap this span with another span of the same type.
	//! @param t_other The span to swap with.
	constexpr void Swap(Span& t_other) noexcept;

	//! @brief Equality operator for spans of the same type.
	constexpr bool operator==(Span t_other) const noexcept;

	//! @brief Inequality operator for spans of the same type.
	constexpr bool operator!=(Span t_other) const noexcept;

	//! @brief Array element access operator for spans.
	constexpr ReferenceType operator[](std::size_t t_index) const noexcept;

	// @brief Conversion operator from span of non-const elements to span of const elements.
	template<typename UElement, typename = std::enable_if_t<!std::is_same_v<TElement, UElement>&& std::is_same_v<TElement const, UElement>>>
	constexpr operator Span<UElement>() const noexcept;

private:
	TElement* m_pBegin;
	std::size_t m_size;
};

//! @brief Swap two span iterator objects.
//! @param t_left The first span iterator object.
//! @param t_right The second span iterator object.
template<typename TElement>
constexpr void swap(SpanIterator<TElement>& t_left, SpanIterator<TElement>& t_right) noexcept;

//! @brief Swap two span objects.
//! @param t_left The first span object.
//! @param t_right The second span object.
template<typename TElement>
constexpr void swap(Span<TElement>& t_left, Span<TElement>& t_right) noexcept;

//! @brief ADL overload for std::begin() that provides compatibility with STL containers and range-based for loop.
template<typename TElement>
constexpr typename Span<TElement>::Iterator begin(Span<TElement> const& t_container) noexcept;

//! @brief ADL overload for std::end() that provides compatibility with STL containers and range-based for loop.
template<typename TElement>
constexpr typename Span<TElement>::Iterator end(Span<TElement> const& t_container) noexcept;

//! @brief ADL overload for std::cbegin() that provides compatibility with STL containers.
template<typename TElement>
constexpr typename Span<TElement>::ConstIterator cbegin(Span<TElement> const& t_container) noexcept;

//! @brief ADL overload for std::cend() that provides compatibility with STL containers.
template<typename TElement>
constexpr typename Span<TElement>::ConstIterator cend(Span<TElement> const& t_container) noexcept;

//! @brief ADL overload for std::rbegin() that provides compatibility with STL containers.
template<typename TElement>
constexpr typename Span<TElement>::ReverseIterator rbegin(Span<TElement> const& t_container) noexcept;

//! @brief ADL overload for std::rend() that provides compatibility with STL containers.
template<typename TElement>
constexpr typename Span<TElement>::ReverseIterator rend(Span<TElement> const& t_container) noexcept;

//! @brief ADL overload for std::crbegin() that provides compatibility with STL containers.
template<typename TElement>
constexpr typename Span<TElement>::ConstReverseIterator crbegin(Span<TElement> const& t_container) noexcept;

//! @brief ADL overload for std::crend() that provides compatibility with STL containers.
template<typename TElement>
constexpr typename Span<TElement>::ConstReverseIterator crend(Span<TElement> const& t_container) noexcept;

//! @brief ADL overload for std::size() that provides compatibility with STL containers.
template<typename TElement>
constexpr std::size_t size(Span<TElement> const& t_container) noexcept;

//! @brief ADL overload for std::empty() that provides compatibility with STL containers.
template<typename TElement>
constexpr bool empty(Span<TElement> const& t_container) noexcept;

//! @brief ADL overload for std::data() that provides compatibility with STL containers.
template<typename TElement>
constexpr TElement* data(Span<TElement> const& t_container) noexcept;
}

#include "Span.inl"
