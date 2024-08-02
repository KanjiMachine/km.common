//!
//! \file   km/span.h
//! \author KanjiMachine
//! \brief  Replacement for C++20 std::span.
//!

#pragma once

// C++
#include <cstddef>
#include <iterator>
#include <type_traits>

#include "traits.h"

namespace km
{

//! \brief Iterator class for km::span.
//! \details This class fulfills the LegacyIterator named requirement.
//! \tparam T The span element type.
template<typename T>
class span_iterator
{
	static_assert(!std::is_reference_v<T>, "km::span_iterator: T must be a non-reference type.");

public:
	using value_type = std::remove_cv_t<T>;
	using difference_type = std::make_signed_t<std::size_t>;
	using pointer = T*;
	using reference = T&;
	using iterator_category = std::bidirectional_iterator_tag;

public:
	//! \brief Construct an invalid iterator.
	constexpr span_iterator() noexcept;
	constexpr span_iterator(pointer t_current, pointer t_end) noexcept;

	constexpr span_iterator(span_iterator const&) noexcept = default;
	constexpr span_iterator(span_iterator&&) noexcept;

	//! \brief Get the data referenced by this iterator.
	//! \return A pointer to the data referenced by this iterator.
	constexpr pointer get_data() const noexcept;

	//! \brief Swap this iterator object with another one of the same type.
	//! \param t_other The iterator object to swap with.
	void swap(span_iterator& t_other) noexcept;

	constexpr span_iterator& operator=(span_iterator) noexcept;
	constexpr bool operator==(span_iterator) const noexcept;
	constexpr bool operator!=(span_iterator) const noexcept;
	constexpr bool operator<(span_iterator) const noexcept;
	constexpr bool operator<=(span_iterator) const noexcept;
	constexpr bool operator>(span_iterator) const noexcept;
	constexpr bool operator>=(span_iterator) const noexcept;
	constexpr reference operator*() const noexcept;
	constexpr pointer operator->() const noexcept;
	constexpr span_iterator& operator++() noexcept;
	constexpr span_iterator operator++(int) noexcept;
	constexpr span_iterator& operator--() noexcept;
	constexpr span_iterator operator--(int) noexcept;

	// \brief Conversion operator from non-const iterator to const iterator.
	template<typename U, std::enable_if_t<!std::is_same_v<T, U> && std::is_same_v<T const, U>>* = nullptr>
	constexpr operator span_iterator<U>() const noexcept;

private:
	pointer m_current;
	pointer m_end;
};

//! \brief View over a contiguous range of elements, similar to C++20 std::span with dynamic extents.
//! \details This class is not meant as a drop-in replacement for std::span, as the provided interface is different;
//! however, it provides compatibility with STL containers and certain language features like range-based for loops.
//! This class fulfills the Container named requirement.
//! \tparam T The span element type.
template<typename T>
class span
{
	static_assert(!std::is_reference_v<T>, "km::span: T must be a non-reference type.");

public:
	using iterator = span_iterator<T>;
	using const_iterator = span_iterator<T const>;
	using reverse_iterator = std::reverse_iterator<iterator>;
	using const_reverse_iterator = std::reverse_iterator<const_iterator>;
	using value_type = T;
	using pointer = T*;
	using reference = T&;
	using const_reference = T const&;
	using difference_type = std::make_signed_t<std::size_t>;
	using size_type = std::size_t;

public:
	//! \brief Construct an empty span.
	constexpr span() noexcept;

	//! \brief Construct a span for a range of elements.
	//! \param t_begin Pointer to the first element in the range.
	//! \param t_size Length of the range.
	constexpr span(pointer t_begin, size_type t_size) noexcept;

	//! \brief Converting constructor that creates a span from a C-style array.
	//! \param t_array The array to create a span for.
	template<std::size_t Size>
	constexpr span(T (&t_array)[Size]) noexcept;

	constexpr span(span const&) noexcept = default;
	constexpr span(span&&) noexcept;

	//! \brief Get an iterator to the begin of the range represented by this span.
	//! \return An iterator to the begin of the range.
	constexpr iterator begin() const noexcept;

	//! \brief Get an iterator to the end of the range represented by this span.
	//! \return An iterator to the end of the range.
	constexpr iterator end() const noexcept;

	//! \brief Get a const iterator to the begin of the range represented by this span.
	//! \return A const iterator to the begin of the range.
	constexpr const_iterator cbegin() const noexcept;

	//! \brief Get a const iterator to the end of the range represented by this span.
	//! \return A const iterator to the end of the range.
	constexpr const_iterator cend() const noexcept;

	//! \brief Get a reversed iterator to the end of the range represented by this span.
	//! \return A reversed iterator to the end of the range.
	constexpr reverse_iterator rbegin() const noexcept;

	//! \brief Get a reversed iterator to the begin of the range represented by this span.
	//! \return A reversed iterator to the begin of the range.
	constexpr reverse_iterator rend() const noexcept;

	//! \brief Get a const reversed iterator to the end of the range represented by this span.
	//! \return A const reversed iterator to the end of the range.
	constexpr const_reverse_iterator crbegin() const noexcept;

	//! \brief Get a const reversed iterator to the begin of the range represented by this span.
	//! \return A const reversed iterator to the begin of the range.
	constexpr const_reverse_iterator crend() const noexcept;

	//! \brief Get a pointer to the first element of the range represented by this span.
	//! \return A pointer to the first element of the range.
	constexpr pointer get_data() const noexcept;

	//! \brief Get a pointer to the first element of the range represented by this span.
	//! \note This method exists in order to provide compatibility with std::span (C++20) and other STL containers.
	//! \return A pointer to the first element of the range.
	constexpr pointer data() const noexcept;

	//! \brief Get the size of the range represented by this span.
	//! \return The size of the range.
	constexpr size_type get_size() const noexcept;

	//! \brief Get the size of the range represented by this span.
	//! \note This method exists in order to provide compatibility with std::span (C++20) and other STL containers.
	//! \return The size of the range.
	constexpr size_type size() const noexcept;

	//! \brief Check if the range represented by this span is empty or not.
	//! \return true if the span is empty; false otherwise.
	constexpr bool is_empty() const noexcept;

	//! \brief Check if the range represented by this span is empty or not.
	//! \note This method exists in order to provide compatibility with std::span (C++20) and other STL containers.
	//! \return true if the span is empty; false otherwise.
	constexpr bool empty() const noexcept;

	//! \brief Swap this span object with another one of the same type.
	//! \param t_other The span object to swap with.
	void swap(span& t_other) noexcept;

	constexpr span& operator=(span) noexcept;
	constexpr reference operator[](std::size_t t_index) const noexcept;

	// \brief Conversion operator from span of non-const elements to span of const elements.
	template<typename U, std::enable_if_t<!std::is_same_v<T, U>&& std::is_same_v<T const, U>>* = nullptr>
	constexpr operator span<U>() const noexcept;

private:
	pointer m_begin;
	size_type m_size;
};

//! \brief Swap two span iterator objects of the same type.
//! \param t_left The first span iterator object.
//! \param t_right The second span iterator object.
template<typename T>
void swap(span_iterator<T>& t_left, span_iterator<T>& t_right) noexcept;

//! \brief Swap two span objects of the same type.
//! \param t_left The first span object.
//! \param t_right The second span object.
template<typename T>
void swap(span<T>& t_left, span<T>& t_right) noexcept;

}

#include "span.inl"
