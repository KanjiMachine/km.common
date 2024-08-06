//!
//! \file   km/string_view.h
//! \author KanjiMachine
//! \brief  Custom string view class.
//!

#pragma once

// C++
#include <functional>
#include <string>
#include <type_traits>

#include "hashing/fnv1a.h"
#include "hashing/functions.h"
#include "platform.h"
#include "span.h"
#include "traits.h"

//! \brief Format sequence used to print km::string_view and km::const_string_view objects.
#define KM_FMT_STRING_VIEW "%.*s"

//! \brief Macro that should be used whenever a km::string_view or km::const_string_view object is passed as argument for format strings.
//! \param T_OBJECT The string view object of type km::string_view or km::const_string_view.
#define KM_FMTARG_STRING_VIEW(T_OBJECT) static_cast<int>((T_OBJECT).get_length()), (T_OBJECT).get_data()

namespace km
{

template<typename T, typename Traits = std::char_traits<std::remove_const_t<T>>>
class basic_string_view;

//! \brief Mutable view over a sequence of characters.
using string_view = basic_string_view<char>;

//! \brief Non-mutable view over a sequence of characters.
using const_string_view = basic_string_view<char const>;

//! \brief Mutable view over a sequence of wide characters.
using wstring_view = basic_string_view<wchar_t>;

//! \brief Non-mutable view over a sequence of wide characters.
using const_wstring_view = basic_string_view<wchar_t const>;

//! \brief Mutable view over a sequence of UTF-8 characters.
//! \note Before C++20, it's the same as string_view.
using u8string_view = basic_string_view<char8>;

//! \brief Non-mutable view over a sequence of UTF-8 characters.
//! \note Before C++20, it's the same as const_string_view.
using const_u8string_view = basic_string_view<char8 const>;

//! \brief Mutable view over a sequence of UTF-16 characters.
using u16string_view = basic_string_view<char16_t>;

//! \brief Non-mutable view over a sequence of UTF-16 characters.
using const_u16string_view = basic_string_view<char16_t const>;

//! \brief Mutable view over a sequence of UTF-32 characters.
using u32string_view = basic_string_view<char32_t>;

//! \brief Non-mutable view over a sequence of UTF-32 characters.
using const_u32string_view = basic_string_view<char32_t const>;

inline namespace literals
{

//! \brief Literal operator for string view literals.
constexpr const_string_view operator""_sv(char const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for string view literals that builds a trimmed string.
constexpr const_string_view operator""_tsv(char const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for wide char string view literals.
constexpr const_wstring_view operator""_sv(wchar_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for wide char string view literals that builds a trimmed string.
constexpr const_wstring_view operator""_tsv(wchar_t const* t_string, std::size_t t_length) noexcept;

#if KM_HAS_CHAR8
//! \brief Literal operator for UTF-8 string view literals.
constexpr const_u8string_view operator""_sv(char8_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for UTF-8 string view literals that builds a trimmed string.
constexpr const_u8string_view operator""_tsv(char8_t const* t_string, std::size_t t_length) noexcept;
#endif

//! \brief Literal operator for UTF-16 string view literals.
constexpr const_u16string_view operator""_sv(char16_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for UTF-16 string view literals that builds a trimmed string.
constexpr const_u16string_view operator""_tsv(char16_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for UTF-32 string view literals.
constexpr const_u32string_view operator""_sv(char32_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for UTF-32 string view literals that builds a trimmed string.
constexpr const_u32string_view operator""_tsv(char32_t const* t_string, std::size_t t_length) noexcept;

}

template<typename T, typename Traits>
class basic_string_view : private span<T>
{
	static_assert(traits::is_char_type_v<T>, "km::basic_string_view: T must be a char type.");
	using _base = span<T>;

public:
	using traits_type = Traits;
	using iterator = typename _base::iterator;
	using const_iterator = typename _base::const_iterator;
	using reverse_iterator = typename _base::reverse_iterator;
	using const_reverse_iterator = typename _base::const_reverse_iterator;
	using value_type = typename _base::value_type;
	using pointer = typename _base::pointer;
	using reference = typename _base::reference;
	using const_reference = typename _base::const_reference;
	using difference_type = typename _base::difference_type;
	using size_type = typename _base::size_type;

public:
	static constexpr size_type npos = size_type(-1);

public:
	//! \brief Construct an empty string view.
	constexpr basic_string_view() noexcept;

	//! \brief Construct a string view.
	//! \param t_string Pointer to the first character in the string.
	//! \param t_length Length of the string.
	constexpr basic_string_view(pointer t_string, size_type t_length) noexcept;

	//! \brief Converting constructor that creates a string view from a string literal.
	//! \param t_string The string literal.
	template<std::size_t Length>
	constexpr basic_string_view(T (&t_string)[Length]) noexcept;

	constexpr basic_string_view(basic_string_view const&) noexcept = default;
	constexpr basic_string_view(basic_string_view&&) noexcept;

	using _base::begin;
	using _base::end;
	using _base::cbegin;
	using _base::cend;
	using _base::rbegin;
	using _base::rend;
	using _base::crbegin;
	using _base::crend;
	using _base::get_data;
	using _base::data;
	using _base::get_size;
	using _base::size;
	using _base::is_empty;
	using _base::empty;
	using _base::operator[];

	//! \brief Get the length of this string view.
	//! \note It's the same as get_size()
	//! \return The length of this string view.
	constexpr size_type get_length() const noexcept;

	//! \brief Get a sub-string of this string view.
	//! \param t_offset Where the sub-string should start.
	//! \param t_length How long the sub-string should be; if t_length == npos, then the sub-string will extend to the end of this string view.
	//! \return The corresponding sub-string on success; an empty string view otherwise.
	constexpr basic_string_view substring(size_type t_offset = 0, size_type t_length = npos) const noexcept;

	//! \brief Check if this string starts with a given prefix.
	//! \param t_prefix The prefix to check.
	//! \return true if t_prefix is a prefix of this string; false otherwise.
	constexpr bool starts_with(basic_string_view t_prefix) const noexcept;

	//! \brief Check if this string ends with a given suffix.
	//! \param t_suffix The suffix to check.
	//! \return true if t_suffix is a suffix of this string; false otherwise.
	constexpr bool ends_with(basic_string_view t_suffix) const noexcept;

	//! \brief Find the first occurrence of a char in the string view.
	//! \param t_char The char to search for.
	//! \param t_start_offset From where to start the search.
	//! \return The index of the first occurrence of t_char on success; npos otherwise.
	constexpr size_type find_first_of(value_type t_char, size_type t_start_offset = 0) const noexcept;

	//! \brief Build a trimmed version of this string (with leading and trailing whitespaces removed).
	//! \return This string, trimmed.
	constexpr basic_string_view trim() const noexcept;

	//! \brief Swap this string view object with another one of the same type.
	//! \param t_other The string view object to swap with.
	void swap(basic_string_view& t_other) noexcept;

	//! \brief Compute the hash for this identifier object.
	//! \note This function is constexpr iff processing value_type with Hash is constexpr.
	//! \param t_hash The hash object to use.
	template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>* = nullptr>
	constexpr void hash(Hash& t_hash) const noexcept;

	// \brief Conversion operator from span of non-const elements to span of const elements.
	template<typename U, typename UTraits, std::enable_if_t<!std::is_same_v<T, U>&& std::is_same_v<T const, U>&& std::is_same_v<Traits, UTraits>>* = nullptr>
	constexpr operator basic_string_view<U, UTraits>() const noexcept;

	constexpr basic_string_view& operator=(basic_string_view) noexcept;

	//! \brief Equal operator that performs an encoding-independent comparison between strings.
	//! \param t_other The string view to compare this with.
	//! \return true if *this == t_other; false otherwise.
	constexpr bool operator==(basic_string_view t_other) const noexcept;

	//! \brief Not-equal operator that performs an encoding-independent comparison between strings.
	//! \param t_other The string view to compare this with.
	//! \return true if *this != t_other; false otherwise.
	constexpr bool operator!=(basic_string_view t_other) const noexcept;

	//! \brief Less-than operator that performs an encoding-independent comparison between strings.
	//! \details This operator imposes an encoding-independent lexicographic order over strings.
	//! \param t_other The string view to compare this with.
	//! \return true if *this < t_other; false otherwise.
	constexpr bool operator<(basic_string_view t_other) const noexcept;

	//! \brief Less-than-or-equal operator that performs an encoding-independent comparison between strings.
	//! \details This operator imposes an encoding-independent lexicographic order over strings.
	//! \param t_other The string view to compare this with.
	//! \return true if *this <= t_other; false otherwise.
	constexpr bool operator<=(basic_string_view t_other) const noexcept;

	//! \brief Greater-than operator that performs an encoding-independent comparison between strings.
	//! \details This operator imposes an encoding-independent lexicographic order over strings.
	//! \param t_other The string view to compare this with.
	//! \return true if *this > t_other; false otherwise.
	constexpr bool operator>(basic_string_view t_other) const noexcept;

	//! \brief Greater-than-or-equal operator that performs an encoding-independent comparison between strings.
	//! \details This operator imposes an encoding-independent lexicographic order over strings.
	//! \param t_other The string view to compare this with.
	//! \return true if *this >= t_other; false otherwise.
	constexpr bool operator>=(basic_string_view t_other) const noexcept;
};

//! \brief Swap two string view objects of the same type.
//! \param t_left The first string view object.
//! \param t_right The second string view object.
template<typename T, typename Traits>
void swap(basic_string_view<T, Traits>& t_left, basic_string_view<T, Traits>& t_right) noexcept;

//! \brief ADL overload for std::begin() that provides compatibility with STL containers/strings and range-based for loop.
template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::iterator begin(basic_string_view<T, Traits> const& t_container) noexcept;

//! \brief ADL overload for std::end() that provides compatibility with STL containers/strings and range-based for loop.
template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::iterator end(basic_string_view<T, Traits> const& t_container) noexcept;

//! \brief ADL overload for std::cbegin() that provides compatibility with STL containers/strings.
template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::const_iterator cbegin(basic_string_view<T, Traits> const& t_container) noexcept;

//! \brief ADL overload for std::cend() that provides compatibility with STL containers/strings.
template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::const_iterator cend(basic_string_view<T, Traits> const& t_container) noexcept;

//! \brief ADL overload for std::rbegin() that provides compatibility with STL containers/strings.
template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::reverse_iterator rbegin(basic_string_view<T, Traits> const& t_container) noexcept;

//! \brief ADL overload for std::rend() that provides compatibility with STL containers/strings.
template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::reverse_iterator rend(basic_string_view<T, Traits> const& t_container) noexcept;

//! \brief ADL overload for std::crbegin() that provides compatibility with STL containers/strings.
template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::const_reverse_iterator crbegin(basic_string_view<T, Traits> const& t_container) noexcept;

//! \brief ADL overload for std::crend() that provides compatibility with STL containers/strings.
template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::const_reverse_iterator crend(basic_string_view<T, Traits> const& t_container) noexcept;

//! \brief ADL overload for std::size() that provides compatibility with STL containers/strings.
template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::size_type size(basic_string_view<T, Traits> const& t_container) noexcept;

//! \brief ADL overload for std::empty() that provides compatibility with STL containers/strings.
template<typename T, typename Traits>
constexpr bool empty(basic_string_view<T, Traits> const& t_container) noexcept;

//! \brief ADL overload for std::data() that provides compatibility with STL containers/strings.
template<typename T, typename Traits>
constexpr typename basic_string_view<T, Traits>::pointer data(basic_string_view<T, Traits> const& t_container) noexcept;

}

// The specialization of std::hash for km::basic_string_view is based on FNV-1a.
template<typename T, typename Traits>
struct std::hash<km::basic_string_view<T, Traits>> : km::hasher<km::basic_string_view<T, Traits>, km::hashing::fnv1a<std::size_t>> {};

#include "string_view.inl"
