//!
//! @file   km/string_view.h
//! @author KanjiMachine
//! @brief  Custom string view class.
//!

#pragma once

#include "platform.h"
#include "span.h"

// C++
#include <string>

namespace km
{
template<typename TChar, typename TCharTraits = std::char_traits<std::remove_const_t<TChar>>>
class BasicStringView;

//! @brief Mutable view over a sequence of characters.
using StringView = BasicStringView<char>;

//! @brief Non-mutable view over a sequence of characters.
using ConstStringView = BasicStringView<char const>;

//! @brief Mutable view over a sequence of wide characters.
using WStringView = BasicStringView<wchar_t>;

//! @brief Non-mutable view over a sequence of wide characters.
using ConstWStringView = BasicStringView<wchar_t const>;

#if KM_HAS_CHAR8
//! @brief Mutable view over a sequence of UTF-8 characters.
using U8StringView = BasicStringView<char8_t>;

//! @brief Non-mutable view over a sequence of UTF-8 characters.
using ConstU8StringView = BasicStringView<char8_t const>;
#endif

//! @brief Mutable view over a sequence of UTF-16 characters.
using U16StringView = BasicStringView<char16_t>;

//! @brief Non-mutable view over a sequence of UTF-16 characters.
using ConstU16StringView = BasicStringView<char16_t const>;

//! @brief Mutable view over a sequence of UTF-32 characters.
using U32StringView = BasicStringView<char32_t>;

//! @brief Non-mutable view over a sequence of UTF-32 characters.
using ConstU32StringView = BasicStringView<char32_t const>;

inline namespace literals
{
//! @brief String view literal operator for string literals.
constexpr ConstStringView operator""_sv(char const* t_szString, std::size_t t_length) noexcept;

//! @brief String view literal operator for string literals that builds a trimmed string.
constexpr ConstStringView operator""_tsv(char const* t_szString, std::size_t t_length) noexcept;

//! @brief String view literal operator for wide char string literals.
constexpr ConstWStringView operator""_sv(wchar_t const* t_szString, std::size_t t_length) noexcept;

//! @brief String view literal operator for wide char string literals that builds a trimmed string.
constexpr ConstWStringView operator""_tsv(wchar_t const* t_szString, std::size_t t_length) noexcept;

#if KM_HAS_CHAR8
//! @brief String view literal operator for UTF-8 string literals.
constexpr ConstU8StringView operator""_sv(char8_t const* t_szString, std::size_t t_length) noexcept;

//! @brief String view literal operator for UTF-8 string literals that builds a trimmed string.
constexpr ConstU8StringView operator""_tsv(char8_t const* t_szString, std::size_t t_length) noexcept;
#endif

//! @brief String view literal operator for UTF-16 string literals.
constexpr ConstU16StringView operator""_sv(char16_t const* t_szString, std::size_t t_length) noexcept;

//! @brief String view literal operator for UTF-16 string literals that builds a trimmed string.
constexpr ConstU16StringView operator""_tsv(char16_t const* t_szString, std::size_t t_length) noexcept;

//! @brief String view literal operator for UTF-32 string literals.
constexpr ConstU32StringView operator""_sv(char32_t const* t_szString, std::size_t t_length) noexcept;

//! @brief String view literal operator for UTF-32 string literals that builds a trimmed string.
constexpr ConstU32StringView operator""_tsv(char32_t const* t_szString, std::size_t t_length) noexcept;
}

template<typename TChar, typename TCharTraits>
class BasicStringView : private Span<TChar>
{
	using Base = Span<TChar>;

public:
	using Traits = TCharTraits;
	using Iterator = typename Base::Iterator;
	using ConstIterator = typename Base::ConstIterator;
	using ReverseIterator = typename Base::ReverseIterator;
	using ConstReverseIterator = typename Base::ConstReverseIterator;
	using ValueType = typename Base::ValueType;
	using ReferenceType = typename Base::ReferenceType;
	using ConstReferenceType = typename Base::ConstReferenceType;
	using DifferenceType = typename Base::DifferenceType;
	using SizeType = typename Base::SizeType;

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
	static constexpr SizeType kNoPosition = SizeType(-1);
	// STL-like name.
	static constexpr SizeType npos = kNoPosition;

public:
	//! @brief Construct an empty string view.
	constexpr BasicStringView() noexcept;

	//! @brief Construct a string view.
	//! @param t_szString Pointer to the first character in the string.
	//! @param t_length Length of the string.
	constexpr BasicStringView(TChar* t_szString, std::size_t t_length) noexcept;

	//! @brief Converting constructor that creates a string view from a string literal.
	//! @param t_string The string literal.
	template<std::size_t KLength>
	constexpr BasicStringView(TChar(&t_string)[KLength]) noexcept;

	constexpr BasicStringView(BasicStringView const&) noexcept = default;
	constexpr BasicStringView(BasicStringView&&) noexcept;

	using Base::GetBeginIterator;
	using Base::GetEndIterator;
	using Base::GetConstBeginIterator;
	using Base::GetConstEndIterator;
	using Base::GetReverseBeginIterator;
	using Base::GetReverseEndIterator;
	using Base::GetConstReverseBeginIterator;
	using Base::GetConstReverseEndIterator;
	using Base::GetData;
	using Base::GetSize;
	using Base::IsEmpty;
	using Base::operator[];

	//! @brief Get the length of this string view.
	//! It's the same as GetSize()
	//! @return The length of this string view.
	constexpr SizeType GetLength() const noexcept;

	//! @brief Get a sub-string of this string view.
	//! @param t_fromPos Where the sub-string should start.
	//! @param t_length How long the sub-string should be; if t_length == kNoPosition, then the sub-string will extend to the end of this string view.
	//! @return The corresponding sub-string on success; an empty string view otherwise.
	constexpr BasicStringView SubString(SizeType t_fromPos = 0, SizeType t_length = kNoPosition) const noexcept;

	//! @brief Check if this string starts with a given prefix.
	//! @param t_prefix The prefix to check.
	//! @return true if t_prefix is a prefix of this string; false otherwise.
	constexpr bool StartsWith(BasicStringView t_prefix) const noexcept;

	//! @brief Check if this string ends with a given suffix.
	//! @param t_suffix The suffix to check.
	//! @return true if t_suffix is a suffix of this string; false otherwise.
	constexpr bool EndsWith(BasicStringView t_suffix) const noexcept;

	//! @brief Find the first occurrence of a char in the string view.
	//! @param t_char The char to search for.
	//! @param t_fromPos From where to start the search.
	//! @return The index of the first occurrence of t_char on success; kNoPosition otherwise.
	constexpr SizeType FindFirstOf(TChar t_char, SizeType t_fromPos = 0) const noexcept;

	//! @brief Build a trimmed version of this string (with leading and trailing whitespaces removed).
	//! @return This string, trimmed.
	constexpr BasicStringView Trim() const noexcept;

	//! @brief Swap this string view object with another one of the same type.
	//! @param t_other The string view object to swap with.
	void Swap(BasicStringView& t_other) noexcept;

	//! @brief Compute the hash for this string view object.
	//! @return The hash for this string view object.
	std::size_t GetHash() const noexcept;

	constexpr BasicStringView& operator=(BasicStringView) noexcept;
	constexpr bool operator==(BasicStringView) const noexcept;
	constexpr bool operator!=(BasicStringView) const noexcept;

	// @brief Conversion operator from span of non-const elements to span of const elements.
	template<typename UChar, typename UCharTraits, typename = std::enable_if_t<!std::is_same_v<TChar, UChar> && std::is_same_v<TChar const, UChar> && std::is_same_v<TCharTraits, UCharTraits>>>
	constexpr operator BasicStringView<UChar, UCharTraits>() const noexcept;
};

//! @brief Swap two string view objects of the same type.
//! @param t_left The first string view object.
//! @param t_right The second string view object.
template<typename TChar, typename TCharTraits>
void swap(BasicStringView<TChar, TCharTraits>& t_left, BasicStringView<TChar, TCharTraits>& t_right) noexcept;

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
}

//! Specialization of std::hash for km::BasicStringView.
template<typename TChar, typename TCharTraits>
struct std::hash<km::BasicStringView<TChar, TCharTraits>>
{
  std::size_t operator()(km::BasicStringView<TChar, TCharTraits> t_value) const noexcept { return t_value.GetHash(); }
};

#include "string_view.inl"
