//!
//! @file   KM/StringView.h
//! @author KanjiMachine
//! @brief  Custom string view class.
//!

#pragma once

#include "Span.h"

// C++
#include <string>

namespace km
{
template<typename TChar, typename TCharTraits = std::char_traits<std::remove_const_t<TChar>>>
class BasicStringView : private Span<TChar>
{
	using Span = Span<TChar>;

public:
	using Traits = TCharTraits;
	using Iterator = typename Span::Iterator;
	using ConstIterator = typename Span::ConstIterator;
	using ReverseIterator = typename Span::ReverseIterator;
	using ConstReverseIterator = typename Span::ConstReverseIterator;
	using ValueType = typename Span::ValueType;
	using ReferenceType = typename Span::ReferenceType;
	using ConstReferenceType = typename Span::ConstReferenceType;
	using DifferenceType = typename Span::DifferenceType;
	using SizeType = typename Span::SizeType;

	// STL-like names for the above, in order to fulfill the Container named requirement.
	using traits_type = Traits;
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
	using Span::Span;

	using Span::GetBeginIterator;
	using Span::GetEndIterator;
	using Span::GetConstBeginIterator;
	using Span::GetConstEndIterator;
	using Span::GetReverseBeginIterator;
	using Span::GetReverseEndIterator;
	using Span::GetConstReverseBeginIterator;
	using Span::GetConstReverseEndIterator;
	using Span::GetData;
	using Span::GetSize;
	using Span::IsEmpty;
	using Span::operator[];

	//! @brief Get the length of this string view.
	//! It's the same as GetSize()
	//! @return The length of this string view.
	constexpr SizeType GetLength() const noexcept;

	//! @brief Swap this string view with another string view.
	//! @param t_other The string view to swap with.
	constexpr void Swap(BasicStringView& t_other) noexcept;

	//! @brief Compute an hash for this string view.
	//! @return The hash for this string view.
	constexpr std::size_t GetHash() const noexcept;

	//! @brief Equality operator for string views of the same type.
	constexpr bool operator==(BasicStringView) const noexcept;

	//! @brief Inequality operator for string views of the same type.
	constexpr bool operator!=(BasicStringView) const noexcept;

	// @brief Conversion operator from span of non-const elements to span of const elements.
	template<typename UChar, typename UCharTraits, typename = std::enable_if_t<!std::is_same_v<TChar, UChar> && std::is_same_v<TChar const, UChar> && std::is_same_v<TCharTraits, UCharTraits>>>
	constexpr operator BasicStringView<UChar, UCharTraits>() const noexcept;
};

//! @brief Swap two string view objects.
//! @param t_left The first string view object.
//! @param t_right The second string view object.
template<typename TChar, typename TCharTraits>
constexpr void swap(BasicStringView<TChar, TCharTraits>& t_left, BasicStringView<TChar, TCharTraits>& t_right) noexcept;

//! @brief ADL overload for std::begin() that provides compatibility with STL containers/strings and range-based for loop.
template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::Iterator begin(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

//! @brief ADL overload for std::end() that provides compatibility with STL containers/strings and range-based for loop.
template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::Iterator end(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

//! @brief ADL overload for std::cbegin() that provides compatibility with STL containers/strings.
template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ConstIterator cbegin(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

//! @brief ADL overload for std::cend() that provides compatibility with STL containers/strings.
template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ConstIterator cend(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

//! @brief ADL overload for std::rbegin() that provides compatibility with STL containers/strings.
template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ReverseIterator rbegin(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

//! @brief ADL overload for std::rend() that provides compatibility with STL containers/strings.
template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ReverseIterator rend(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

//! @brief ADL overload for std::crbegin() that provides compatibility with STL containers/strings.
template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ConstReverseIterator crbegin(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

//! @brief ADL overload for std::crend() that provides compatibility with STL containers/strings.
template<typename TChar, typename TCharTraits>
constexpr typename BasicStringView<TChar, TCharTraits>::ConstReverseIterator crend(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

//! @brief ADL overload for std::size() that provides compatibility with STL containers/strings.
template<typename TChar, typename TCharTraits>
constexpr std::size_t size(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

//! @brief ADL overload for std::empty() that provides compatibility with STL containers/strings.
template<typename TChar, typename TCharTraits>
constexpr bool empty(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

//! @brief ADL overload for std::data() that provides compatibility with STL containers/strings.
template<typename TChar, typename TCharTraits>
constexpr TChar* data(BasicStringView<TChar, TCharTraits> const& t_container) noexcept;

using StringView = BasicStringView<char>;
using WStringView = BasicStringView<wchar_t>;
//using U8StringView = BasicStringView<char8_t>;
using U16StringView = BasicStringView<char16_t>;
using U32StringView = BasicStringView<char32_t>;
using ConstStringView = BasicStringView<char const>;
using ConstWStringView = BasicStringView<wchar_t const>;
//using ConstU8StringView = BasicStringView<char8_t const>;
using ConstU16StringView = BasicStringView<char16_t const>;
using ConstU32StringView = BasicStringView<char32_t const>;
}

//! Specialization of std::hash for km::BasicStringView.
template<typename TChar, typename TCharTraits>
struct std::hash<km::BasicStringView<TChar, TCharTraits>>
{
  constexpr std::size_t operator()(km::BasicStringView<TChar, TCharTraits> t_value) const noexcept { return t_value.GetHash(); }
};

#include "StringView.inl"
