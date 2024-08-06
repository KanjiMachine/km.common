//!
//! \file   km/hashed_string.h
//! \author KanjiMachine
//! \brief  Non-mutable string that stores its hash for efficient comparison.
//!

#pragma once

// C++
#include <cstddef>
#include <functional>

#include "hashing/fnv1a.h"
#include "hashing/traits.h"
#include "platform.h"
#include "string_view.h"
#include "traits.h"

//! \brief Format sequence used to print km::hashed_string.
#define KM_FMT_HASHED_STRING "%s (%zu)"

//! \brief Format sequence used to print km::hashed_string_view.
#define KM_FMT_HASHED_STRING_VIEW "%.*s (%zu)"

//! \brief Macro that should be used whenever a km::hashed_string is passed as argument for format strings.
//! \param T_OBJECT The string view object of type km::hashed_string.
#define KM_FMTARG_HASHED_STRING(T_OBJECT) (T_OBJECT).get_data(), static_cast<std::size_t>((T_OBJECT).get_hash())

//! \brief Macro that should be used whenever a km::hashed_string_view is passed as argument for format strings.
//! \param T_OBJECT The string view object of type km::hashed_string_view.
#define KM_FMTARG_HASHED_STRING_VIEW(T_OBJECT) static_cast<int>((T_OBJECT).get_length()), (T_OBJECT).get_data(), static_cast<std::size_t>((T_OBJECT).get_hash())

namespace km
{

template<typename CharType, typename HashAlgorithm>
class basic_hashed_string;

template<typename CharType, typename HashAlgorithm>
class basic_hashed_string_view;

//! \brief Non-mutable hashed string of narrow characters.
using hashed_string = basic_hashed_string<char, hashing::fnv1a<std::size_t>>;

//! \brief Non-mutable hashed string of wide characters.
using hashed_wstring = basic_hashed_string<wchar_t, hashing::fnv1a<std::size_t>>;

//! \brief Non-mutable hashed string of UTF-8 characters.
using hashed_u8string = basic_hashed_string<char8, hashing::fnv1a<std::size_t>>;

//! \brief Non-mutable hashed string of UTF-16 characters.
using hashed_u16string = basic_hashed_string<char16_t, hashing::fnv1a<std::size_t>>;

//! \brief Non-mutable hashed string of UTF-32 characters.
using hashed_u32string = basic_hashed_string<char32_t, hashing::fnv1a<std::size_t>>;

//! \brief Non-mutable hashed string view over a sequence of narrow characters.
using hashed_string_view = basic_hashed_string_view<char, hashing::fnv1a<std::size_t>>;

//! \brief Non-mutable hashed string view over a sequence of wide characters.
using hashed_wstring_view = basic_hashed_string_view<wchar_t, hashing::fnv1a<std::size_t>>;

//! \brief Non-mutable hashed string view over a sequence of UTF-8 characters.
using hashed_u8string_view = basic_hashed_string_view<char8, hashing::fnv1a<std::size_t>>;

//! \brief Non-mutable hashed string view over a sequence of UTF-16 characters.
using hashed_u16string_view = basic_hashed_string_view<char16_t, hashing::fnv1a<std::size_t>>;

//! \brief Non-mutable hashed string view over a sequence of UTF-32 characters.
using hashed_u32string_view = basic_hashed_string_view<char32_t, hashing::fnv1a<std::size_t>>;

inline namespace literals
{

//! \brief Literal operator for hashed string view literals.
hashed_string operator""_hs(char const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed string view literals that builds a trimmed string.
hashed_string operator""_ths(char const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed wide char string view literals.
hashed_wstring operator""_hs(wchar_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed wide char string view literals that builds a trimmed string.
hashed_wstring operator""_ths(wchar_t const* t_string, std::size_t t_length) noexcept;

#if KM_HAS_CHAR8
//! \brief Literal operator for hashed UTF-8 string view literals.
hashed_u8string operator""_hs(char8_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed UTF-8 string view literals that builds a trimmed string.
hashed_u8string operator""_ths(char8_t const* t_string, std::size_t t_length) noexcept;
#endif

//! \brief Literal operator for hashed hashed UTF-16 string view literals.
hashed_u16string operator""_hs(char16_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed hashed UTF-16 string view literals that builds a trimmed string.
hashed_u16string operator""_ths(char16_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed UTF-32 string view literals.
hashed_u32string operator""_hs(char32_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed UTF-32 string view literals that builds a trimmed string.
hashed_u32string operator""_ths(char32_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed string view literals.
constexpr hashed_string_view operator""_hsv(char const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed string view literals that builds a trimmed string.
constexpr hashed_string_view operator""_thsv(char const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed wide char string view literals.
constexpr hashed_wstring_view operator""_hsv(wchar_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed wide char string view literals that builds a trimmed string.
constexpr hashed_wstring_view operator""_thsv(wchar_t const* t_string, std::size_t t_length) noexcept;

#if KM_HAS_CHAR8
//! \brief Literal operator for hashed UTF-8 string view literals.
constexpr hashed_u8string_view operator""_hsv(char8_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed UTF-8 string view literals that builds a trimmed string.
constexpr hashed_u8string_view operator""_thsv(char8_t const* t_string, std::size_t t_length) noexcept;
#endif

//! \brief Literal operator for hashed hashed UTF-16 string view literals.
constexpr hashed_u16string_view operator""_hsv(char16_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed hashed UTF-16 string view literals that builds a trimmed string.
constexpr hashed_u16string_view operator""_thsv(char16_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed UTF-32 string view literals.
constexpr hashed_u32string_view operator""_hsv(char32_t const* t_string, std::size_t t_length) noexcept;

//! \brief Literal operator for hashed UTF-32 string view literals that builds a trimmed string.
constexpr hashed_u32string_view operator""_thsv(char32_t const* t_string, std::size_t t_length) noexcept;

}

//! \brief Non-mutable string that stores its hash for efficient comparison.
//! \details Similar to std::string, the string data is guaranteed to be null-terminated.
//! \tparam CharType The string's char type.
//! \tparam HashType The hash value type.
//! \tparam HashAlgorithm The hash algorithm used by the string.
template<typename CharType, typename HashAlgorithm>
class basic_hashed_string
{
	static_assert(traits::is_char_type_v<CharType>, "km::basic_hashed_string: CharType must be a valid char type.");
	static_assert(hashing::traits::is_hash_v<HashAlgorithm>, "km::basic_hashed_string: HashAlgorithm must be a valid hashing algorithm.");

	using string_view_type = basic_string_view<CharType const>;
	using hashed_string_view_type = basic_hashed_string_view<CharType, HashAlgorithm>;

public:
	//! \brief The hashed string's char type.
	using char_type = CharType;

	//! \brief The hashed string's hashing algorithm.
	using hash_algorithm = HashAlgorithm;

	//! \brief The hashed string's hashing digest value type.
	using digest_type = typename hash_algorithm::digest_type;

	using iterator = char_type const*;
	using const_iterator = iterator;
	using reverse_iterator = std::reverse_iterator<iterator>;
	using const_reverse_iterator = std::reverse_iterator<const_iterator>;
	using value_type = char_type const;
	using pointer = char_type const*;
	using reference = char_type const&;
	using const_reference = reference;
	using difference_type = std::make_signed_t<std::size_t>;
	using size_type = std::size_t;

public:
	//! \brief Construct an empty hashed string.
	basic_hashed_string() noexcept;

	//! \brief Construct an hashed string from a string view.
	//! \details The string view's content will be copied.
	//! \param t_string The source string view.
	explicit basic_hashed_string(string_view_type t_string);

	//! \brief Construct an hashed string from an hashed string view.
	//! \details The hashed string view's content and hash will be copied.
	//! \param t_string The source hashed string view.
	explicit basic_hashed_string(hashed_string_view_type const& t_string);

	basic_hashed_string(basic_hashed_string const&);
	basic_hashed_string(basic_hashed_string&&) noexcept;
	~basic_hashed_string() noexcept;

	//! \brief Check if this hashed string view is empty or not.
	//! \return true if it's empty; false otherwise.
	bool is_empty() const noexcept;

	//! \brief Check if this hashed string view is empty or not.
	//! \details This method exists for compatibility with STL containers.
	//! \return true if it's empty; false otherwise.
	bool empty() const noexcept;

	//! \brief Get the length of this hashed string view.
	//! \return The length of this.
	std::size_t get_size() const noexcept;

	//! \brief Get the length of this hashed string view.
	//! \details This method exists for compatibility with STL containers.
	//! \return The length of this.
	std::size_t size() const noexcept;

	//! \brief Get the length of this hashed string view.
	//! \return The length of this.
	std::size_t get_length() const noexcept;

	//! \brief Get the length of this hashed string view.
	//! \details This method exists for compatibility with STL containers.
	//! \return The length of this.
	std::size_t length() const noexcept;

	//! \brief Access the underlying data.
	//! \return A const pointer to the first character in the string view; nullptr if this is empty.
	char_type const* get_data() const noexcept;

	//! \brief Access the underlying data.
	//! \details This method exists for compatibility with STL containers.
	//! \return A const pointer to the first character in the string view; nullptr if this is empty.
	char_type const* data() const noexcept;

	//! \brief Get the hash of this string view.
	//! \return The hash of this.
	digest_type const& get_hash() const noexcept;

	iterator begin() const noexcept;
	iterator end() const noexcept;
	const_iterator cbegin() const noexcept;
	const_iterator cend() const noexcept;
	reverse_iterator rbegin() const noexcept;
	reverse_iterator rend() const noexcept;
	const_reverse_iterator crbegin() const noexcept;
	const_reverse_iterator crend() const noexcept;

	//! \brief Conversion operator to hashed string view.
	//! \return this, as hashed string view.
	operator hashed_string_view_type() const noexcept;

	//! \brief Conversion operator to non-hashed string view.
	//! \return this, as non-hashed string view.
	operator string_view_type() const noexcept;

	basic_hashed_string& operator=(basic_hashed_string const&);
	basic_hashed_string& operator=(basic_hashed_string&&) noexcept;
	basic_hashed_string& operator=(string_view_type t_string);
	constexpr bool operator==(basic_hashed_string const&) const noexcept;
	constexpr bool operator==(string_view_type t_string) const noexcept;
	constexpr bool operator!=(basic_hashed_string const&) const noexcept;
	constexpr bool operator!=(string_view_type t_string) const noexcept;
	char_type operator[](std::size_t t_index) const noexcept;

private:
	//! \brief Get the empty string buffer.
	//! \details All empty strings share the same buffer.
	//! \return A pointer to a static buffer representing an empty string.
	static char_type* _empty_string();

	//! \brief Free the internal string buffer.
	void _free();

	//! \brief Resize the string.
	//! \details The buffer will be re-allocated if necessary.
	//! \param t_size The new size; it must be > 0.
	void _resize(std::size_t t_size);

	//! \brief Fill the internal buffer with data.
	//! \param t_data The data to copy into the internal buffer; it must be a valid pointer and the pointed buffer must contain at least m_size characters.
	void _fill(char_type const* t_data);

	//! \brief Recompute the string's hash.
	void _update_hash();

private:
	char_type* m_data;
	std::size_t m_size;
	digest_type m_hash;
};

template<typename CharType, typename HashAlgorithm>
constexpr bool operator==(basic_string_view<CharType const> t_left, basic_hashed_string<CharType, HashAlgorithm> const& t_right) noexcept;

template<typename CharType, typename HashAlgorithm>
constexpr bool operator!=(basic_string_view<CharType const> t_left, basic_hashed_string<CharType, HashAlgorithm> const& t_right) noexcept;

//! \brief Non-mutable string view that stores its hash for efficient comparison.
//! \details If the underlying data is modified (externally) while an hashed string view refers to it, then the hashed string might behave incorrectly.
//! \note This class is constexpr iff processing CharType with HashAlgorithm is constexpr.
//! \tparam CharType The string's char type.
//! \tparam HashType The hash value type.
//! \tparam HashAlgorithm The hash algorithm used by the string.
template<typename CharType, typename HashAlgorithm>
class basic_hashed_string_view
{
	static_assert(traits::is_char_type_v<CharType>, "km::basic_hashed_string_view: CharType must be a valid char type.");
	static_assert(hashing::traits::is_hash_v<HashAlgorithm>, "km::basic_hashed_string_view: HashAlgorithm must be a valid hashing algorithm.");

	using string_view_type = basic_string_view<CharType const>;
	using hashed_string_type = basic_hashed_string<CharType, HashAlgorithm>;

public:
	//! \brief The hashed string view's char type.
	using char_type = CharType;

	//! \brief The hashed string view's hashing algorithm.
	using hash_algorithm = HashAlgorithm;

	//! \brief The hashed string view's hashing digest value type.
	using digest_type = typename hash_algorithm::digest_type;

	using iterator = typename string_view_type::iterator;
	using const_iterator = typename string_view_type::const_iterator;
	using reverse_iterator = typename string_view_type::reverse_iterator;
	using const_reverse_iterator = typename string_view_type::const_reverse_iterator;
	using value_type = typename string_view_type::value_type;
	using pointer = typename string_view_type::pointer;
	using reference = typename string_view_type::reference;
	using const_reference = typename string_view_type::const_reference;
	using difference_type = typename string_view_type::difference_type;
	using size_type = typename string_view_type::size_type;

public:
	//! \brief Construct an empty hashed string view.
	constexpr basic_hashed_string_view();

	//! \brief Construct an hashed string view from a non-hashed one.
	//! \param t_string The source string view.
	constexpr basic_hashed_string_view(string_view_type t_string);

	constexpr basic_hashed_string_view(basic_hashed_string_view const&) noexcept;
	constexpr basic_hashed_string_view(basic_hashed_string_view&&) noexcept;

	//! \brief Construct an hashed string view from an hashed string.
	//! \param t_string The hashed string.
	//! \return An hashed string view over t_string.
	static constexpr basic_hashed_string_view from_hashed_string(hashed_string_type const& t_string) noexcept;

	//! \brief Check if this hashed string view is empty or not.
	//! \return true if it's empty; false otherwise.
	constexpr bool is_empty() const noexcept;

	//! \brief Check if this hashed string view is empty or not.
	//! \note This method exists for compatibility with STL containers.
	//! \return true if it's empty; false otherwise.
	constexpr bool empty() const noexcept;

	//! \brief Get the length of this hashed string view.
	//! \return The length of this.
	constexpr std::size_t get_size() const noexcept;

	//! \brief Get the length of this hashed string view.
	//! \note This method exists for compatibility with STL containers.
	//! \return The length of this.
	constexpr std::size_t size() const noexcept;

	//! \brief Get the length of this hashed string view.
	//! \return The length of this.
	constexpr std::size_t get_length() const noexcept;

	//! \brief Get the length of this hashed string view.
	//! \note This method exists for compatibility with STL containers.
	//! \return The length of this.
	constexpr std::size_t length() const noexcept;

	//! \brief Access the underlying data.
	//! \return A const pointer to the first character in the string view; nullptr if this is empty.
	constexpr char_type const* get_data() const noexcept;

	//! \brief Access the underlying data.
	//! \note This method exists for compatibility with STL containers.
	//! \return A const pointer to the first character in the string view; nullptr if this is empty.
	constexpr char_type const* data() const noexcept;

	//! \brief Get the hash of this string view.
	//! \return The hash of this.
	constexpr digest_type const& get_hash() const noexcept;

	constexpr iterator begin() const noexcept;
	constexpr iterator end() const noexcept;
	constexpr const_iterator cbegin() const noexcept;
	constexpr const_iterator cend() const noexcept;
	constexpr reverse_iterator rbegin() const noexcept;
	constexpr reverse_iterator rend() const noexcept;
	constexpr const_reverse_iterator crbegin() const noexcept;
	constexpr const_reverse_iterator crend() const noexcept;

	//! \brief Conversion operator to non-hashed string view.
	//! \return this, as non-hashed string view.
	constexpr operator string_view_type() const noexcept;

	constexpr basic_hashed_string_view& operator=(basic_hashed_string_view const&) noexcept;
	constexpr basic_hashed_string_view& operator=(basic_hashed_string_view&&) noexcept;
	constexpr bool operator==(basic_hashed_string_view const&) const noexcept;
	constexpr bool operator!=(basic_hashed_string_view const&) const noexcept;
	constexpr char_type operator[](std::size_t t_index) const noexcept;

private:
	constexpr basic_hashed_string_view(string_view_type t_string, digest_type const& t_hash) noexcept;

	//! \brief Recompute the string's hash.
	constexpr void _update_hash();

private:
	string_view_type m_data;
	digest_type m_hash;
};

}

// The specialization of std::hash for km::basic_hashed_string uses the pre-computed hash value.
// This specialization is available only if HashValue is std::size_t and HashAlgorithm is km::hashing::fnv1a<std::size_t>.
template<typename CharType>
class std::hash<km::basic_hashed_string<CharType, km::hashing::fnv1a<std::size_t>>>
{
public:
	std::size_t operator()(km::basic_hashed_string<CharType, km::hashing::fnv1a<std::size_t>> const& t_value) const noexcept;
};

// The specialization of std::hash for km::basic_hashed_string_view uses the pre-computed hash value.
// This specialization is available only if HashValue is std::size_t and HashAlgorithm is km::hashing::fnv1a<std::size_t>.
template<typename CharType>
class std::hash<km::basic_hashed_string_view<CharType, km::hashing::fnv1a<std::size_t>>>
{
public:
	std::size_t operator()(km::basic_hashed_string_view<CharType, km::hashing::fnv1a<std::size_t>> const& t_value) const noexcept;
};

#include "hashed_string.inl"
