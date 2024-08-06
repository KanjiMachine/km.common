//!
//! \file   km/unicode.h
//! \author KanjiMachine
//! \brief  Unicode and text encoding utilities.
//!

#pragma once

// C++
#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "bit_mask.h"
#include "hashing/traits.h"
#include "span.h"

//! \brief Format sequence used to print km::unicode::code_point objects.
#define KM_FMT_CODE_POINT "%s%0*.*llX"

//! \brief Macro that should be used whenever a km::unicode::code_point objects object is passed as argument for format strings.
//! \param T_OBJECT The code point object of type km::unicode::code_point.
#define KM_FMTARG_CODE_POINT(T_OBJECT) (T_OBJECT).is_valid() ? "U+" : "<invalid code point>", (T_OBJECT).is_valid() ? 4 : 0, (T_OBJECT).is_valid() ? 4 : 0, (T_OBJECT).is_valid() ? static_cast<unsigned long long int>((T_OBJECT).get_value()) : 0ULL

namespace km::unicode
{

//! \brief Text encoding.
enum class encoding : unsigned int
{
	// Encodings.

	//! \brief ASCII.
	ascii = 1u,
	//! \brief UTF-8.
	utf8 = 2u,
	//! \brief UTF-16.
	utf16 = 3u,
	//! \brief UTF-32.
	utf32 = 4u,
	//! \brief UCS-2.
	ucs2 = 5u,
	//! \brief UCS-4 (same as UTF-32).
	ucs4 = utf32,

	// Byte order flags.
	// These flags can be OR-ed with an encoding in order to impose a byte order.
	// If no byte order is imposed, then it's assumed to be native byte order.

	//! \brief Little endian.
	little_endian = bit_u(14),
	//! \brief Big endian.
	big_endian = bit_u(15),

	// Shorthands for multi-byte encodings with a specific byte order.

	//! \brief UTF-16, little endian.
	utf16le = utf16 | little_endian,
	//! \brief UTF-16, big endian.
	utf16be = utf16 | big_endian,
	//! \brief UTF-32, little endian.
	utf32le = utf32 | little_endian,
	//! \brief UTF-32, big endian.
	utf32be = utf32 | big_endian,
	//! \brief UCS-2, little endian.
	ucs2le = ucs2 | little_endian,
	//! \brief UCS-2, big endian.
	ucs2be = ucs2 | big_endian,
	//! \brief UCS-4, little endian.
	ucs4le = ucs4 | little_endian,
	//! \brief UCS-4, big endian.
	ucs4be = ucs4 | big_endian
};

//! \brief The result of encoding_traits::from_code_point() and code_point_inserter::insert().
enum class code_point_insert_result
{
	//! \brief Code point inserted successfully.
	ok,
	//! \brief Code point not inserted because there wasn't enough space in the buffer.
	end_of_buffer,
	//! \brief Code point not inserted because it's not representable in the target encoding.
	out_of_range
};

//! \brief Unicode code point.
class code_point
{
public:
	//! \brief The numeric type of the code point.
	//! \details This type is guaranteed to be able to hold any valid code point value.
	using value_type = std::uint_fast32_t;

	//! \brief The maximum code point value.
	//! \details A valid code value is always equal or less than this value.
	static constexpr value_type max_value = value_type(0x10FFFF);

private:
	static constexpr value_type invalid_value = value_type(-1);

public:
	//! \brief Create an invalid code point.
	constexpr code_point() noexcept : m_value{ invalid_value } {};

	//! \brief Create a code point from its numeric value.
	//! \param t_value The code point's numeric value.
	explicit constexpr code_point(value_type t_value) noexcept;

	constexpr code_point(code_point const&) noexcept;
	constexpr code_point(code_point&&) noexcept;

	//! \brief Check if this code point is valid or not.
	//! \return true if it's valid; false otherwise.
	constexpr bool is_valid() const noexcept;

	//! \brief Get the numeric value of the code point.
	//! \return The code point's numeric value if valid; the invalid code point value otherwise.
	constexpr value_type get_value() const noexcept;

	//! \brief Check if this code point can be encoded using a specific encoding or not.
	//! \details An invalid code point cannot be encoded in any encoding.
	//! \return true if this code point can be encoded; false otherwise.
	template<encoding Encoding>
	constexpr bool can_be_encoded() const noexcept;

	//! \brief Get the amount of code units required to store this code point using a specific encoding.
	//! \tparam Encoding The encoding to use.
	//! \return The amount of code units required if the code point can be encoded in the target encoding; 0 otherwise.
	template<encoding Encoding>
	constexpr std::size_t get_length_in_code_units() const noexcept;

	//! \brief Get the amount of bytes required to store this code point using a specific encoding.
	//! \note This is the same as multiplying code_point::get_length_in_code_units() by code_unit_size() with the same encoding.
	//! \tparam Encoding The encoding to use.
	//! \return The amount of bytes required if the code point can be encoded in the target encoding; 0 otherwise.
	template<encoding Encoding>
	constexpr std::size_t get_length_in_bytes() const noexcept;

	//! \brief Compute the hash for this UUID object.
	//! \note This function is constexpr iff processing value_type with Hash is constexpr.
	//! \param t_hash The hash object to use.
	template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>* = nullptr>
	constexpr void hash(Hash& t_hash) const noexcept;

	constexpr code_point& operator=(code_point) noexcept;
	constexpr bool operator==(code_point) const noexcept;
	constexpr bool operator!=(code_point) const noexcept;
	constexpr bool operator<(code_point) const noexcept;
	constexpr bool operator<=(code_point) const noexcept;
	constexpr bool operator>(code_point) const noexcept;
	constexpr bool operator>=(code_point) const noexcept;

	//! \brief Same as get_value().
	explicit constexpr operator value_type() const noexcept;

	//! \brief Same as is_valid().
	explicit constexpr operator bool() const noexcept;

private:
	value_type m_value;
};

//! \brief Constant that represents an invalid code point.
//! \details The invalid code point's numerical value is guaranteed to be greater than code_point::max_value (the maximum valid code point value).
constexpr code_point invalid_code_point{};

//! \brief Iterator that visits an encoded Unicode string by code point.
//! \details It's not possible to modify the string through this iterator.
//! \tparam Encoding The string's encoding.
template<encoding Encoding>
class code_point_iterator
{
public:
	//! \brief Construct an end iterator.
	constexpr code_point_iterator() noexcept;

	//! \brief Construct an iterator pointing to the beginning of a string.
	//! \param t_begin Pointer to the beginning of the string.
	//! \param t_end Pointer to the end of the string.
	constexpr code_point_iterator(std::byte const* t_begin, std::byte const* t_end) noexcept;

	constexpr code_point_iterator(code_point_iterator const&) noexcept;
	constexpr code_point_iterator(code_point_iterator&& t_other) noexcept;

	//! \brief Check whether it's possible to advance this iterator.
	//! \details The end iterator and an iterator pointing to an invalid code point cannot be advanced.
	//! \return true if this iterator can be advanced; false otherwise.
	constexpr bool can_advance() const noexcept;

	//! \brief Get the current code point.
	//! \details If the iterator cannot be advanced then it's an invalid code point.
	//! \return The current code point.
	constexpr code_point get_code_point() const noexcept;

	//! \brief Advance this iterator.
	//! \details If the iterator cannot be advanced, then the behaviour is undefined.
	constexpr void next() noexcept;

	constexpr code_point_iterator& operator=(code_point_iterator const& t_other) noexcept;
	constexpr code_point_iterator& operator=(code_point_iterator&& t_other) noexcept;
	constexpr bool operator==(code_point_iterator const& t_other) const noexcept;
	constexpr bool operator!=(code_point_iterator const& t_other) const noexcept;
	constexpr code_point operator*() const noexcept;
	constexpr code_point_iterator& operator++() noexcept;
	constexpr code_point_iterator operator++(int) noexcept;

private:
	std::byte const* m_next;
	std::byte const* m_end;
	code_point m_value;
};

//! \brief Class that allows to insert code points sequentially into an encoded Unicode string.
//! \tparam Encoding The string's encoding.
template<encoding Encoding>
class code_point_inserter
{
public:
	//! \brief Construct an end inserter.
	constexpr code_point_inserter() noexcept;

	//! \brief Construct an inserter pointing to the beginning of a string.
	//! \param t_begin Pointer to the beginning of the string; the pointer will be modified as the iterator is incremented.
	//! \param t_end Pointer to the end of the string.
	constexpr code_point_inserter(std::byte*& t_begin, std::byte* t_end) noexcept;

	constexpr code_point_inserter(code_point_inserter const&) noexcept;
	constexpr code_point_inserter(code_point_inserter&& t_other) noexcept;

	//! \brief Insert a code point into the string.
	//! \details If the code point has been inserted successfully, then the inserter is advanced past the inserted code point, ready for the next insertion.
	//! \param t_code_point The code point to insert.
	//! \return An enum value describing the result of the insert operation.
	code_point_insert_result insert(code_point t_code_point) noexcept;

private:
	std::byte** m_current;
	std::byte* m_end;
};

//! \brief Get the size of a single code unit for a specific encoding.
//! \warning This is not the size of a code point, which is made of 1 or more code units.
//! \return The size of a single code unit, in bytes.
template<encoding Encoding>
constexpr std::size_t code_unit_size() noexcept;

template<encoding Encoding>
constexpr std::size_t max_code_units_per_code_point() noexcept;

template<encoding Encoding>
constexpr std::size_t max_bytes_per_code_point() noexcept;

//! \brief Read a code point from an encoded string.
//! \param t_begin The beginning of the string.
//! \param t_end The end of the string.
//! \param t_code_point Output parameter filled with either the code point that has been read (it can be invalid).
//! \return A pointer to the next unparsed byte if a code point was read (either valid or invalid); t_begin otherwise.
template<encoding Encoding>
std::byte const* read_code_point(std::byte const* t_begin, std::byte const* t_end, code_point& t_code_point) noexcept;

using read_code_point_function_type = std::byte const* (*)(std::byte const*, std::byte const*, code_point&) noexcept;

//! \brief Write a code point into an encoded string.
//! \param t_begin The beginning of the string.
//! \param t_end The end of the string.
//! \param t_code_point The code point to write.
//! \param t_error Output parameter set to true if the code point cannot be encoded.
//! \return A pointer past the last byte written if the code point was written successfully; t_begin otherwise (either buffer too small or code point cannot be encoded).
template<encoding Encoding>
std::byte* write_code_point(std::byte* t_begin, std::byte* t_end, code_point t_code_point, bool& t_error) noexcept;

using write_code_point_function_type = std::byte* (*)(std::byte*, std::byte*, code_point, bool&) noexcept;

//! \brief Count the amount of sequentially valid code points in an encoded Unicode string.
//! \details The counting stops when the end of the string is reached or an invalid code point is found.
//! \tparam Encoding The string's encoding.
//! \param t_begin Pointer to the beginning of the string.
//! \param t_end Pointer to the end of the string.
//! \return The amount of sequentially valid code points in the string.
template<encoding Encoding>
std::size_t count_code_points(std::byte const* t_begin, std::byte const* t_end) noexcept;

using count_code_points_function_type = std::size_t (*)(std::byte const*, std::byte const*) noexcept;

//! \brief Count the amount of code units that an encoded Unicode string would contain if converted to a different encoding.
//! \tparam SourceEncoding The string's encoding.
//! \tparam DestinationEncoding The destination encoding.
//! \param t_source_begin Pointer to the beginning of the string.
//! \param t_source_end Pointer to the end of the string.
//! \return The amount of code units corresponding to the valid prefix of the input Unicode string (the sub-sequence containing only valid code points, starting from the beginning).
template<encoding SourceEncoding, encoding DestinationEncoding>
std::size_t count_code_units(std::byte const* t_source_begin, std::byte const* t_source_end) noexcept;

using count_code_units_function_type = std::size_t (*)(std::byte const*, std::byte const*) noexcept;

//! \brief Convert an encoded Unicode string to a different encoding.
//! \details This function attemps to convert as many code points as possible; it's possible that it doesn't consume all the code points in the source string, or that the destination string is not filled after the conversion.
//! \tparam SourceEncoding The source string's encoding.
//! \tparam DestinationEncoding The destination encoding.
//! \param t_source_begin Pointer to the beginning of the source string; after the function returns, it will point past the last processed code unit in the source string.
//! \param t_source_end Pointer to the end of the source string.
//! \param t_destination_begin Pointer to the beginning of the destination string; after the function returns, it will point past the last inserted code unit in the destination string.
//! \param t_destination_end Pointer to the end of the destination string.
//! \return true if the conversion completed without errors (no invalid code points read, and all the code points have been inserted successfully); false otherwise.
template<encoding SourceEncoding, encoding DestinationEncoding>
bool convert(std::byte const*& t_source_begin, std::byte const* t_source_end, std::byte*& t_destination_begin, std::byte* t_destination_end) noexcept;

using convert_function_type = bool (*)(std::byte const*&, std::byte const*, std::byte*&, std::byte*) noexcept;

inline namespace literals
{

//! \brief Create a code point value by specifying its numerical value.
//! \param t_value The code point's numerical value; it must be <= code_point::max_value.
//! \return A code point object corresponding to t_value.
constexpr code_point operator""_uc(unsigned long long int t_value);

}

}

namespace km
{

inline namespace literals
{
using namespace ::km::unicode::literals;
}

}

#include "unicode.inl"
