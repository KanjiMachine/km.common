//!
//! \file   km/uuid.h
//! \author KanjiMachine
//! \brief  Universally unique identifier (UUID).
//!

#pragma once

// C++
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "hashing/fnv1a.h"
#include "hashing/functions.h"
#include "mac_address.h"
#include "platform.h"
#include "span.h"
#include "string_view.h"

#if !KM_HAS_UINT64
#error "km::uuid requires 64-bit fixed-width integer type, but the target platform doesn't define it."
#endif

#if KM_HAS_INT64
#include "time.h"
//! \brief If defined, then km::uuid::time is defined as a type based on km::time.
#define KM_UUID_HAS_TIME 1
#endif

namespace km
{

class uuid;

inline namespace literals
{

//! \brief Converts the canonical string representation of an UUID (8-4-4-4-12) to a km::uuid object.
//! \param t_string The UUID as string.
//! \param t_length The length of t_string.
//! \return An uuid object that corresponds to t_string. If t_string is not a valid representation of an UUID then it throws an exception.
constexpr uuid operator""_uuid(char const* t_string, std::size_t t_length);

}

//! \brief Universally unique identifier (UUID).
class uuid
{
public:
#if KM_UUID_HAS_TIME
	//! \brief time type used when extracting the time fields out of an UUID. It has a precision of 100 nanoseconds.
	using time = time<std::int64_t, date<std::int64_t>::seconds_per_day * 10000000>;
#endif

public:
	//! \brief Construct a nil UUID.
	//! \note It's the same as nil().
	constexpr uuid() noexcept;

	constexpr uuid(uuid const&) noexcept = default;
	constexpr uuid(uuid&&) noexcept;

	//! \brief Return the length in chars of a canonical representation of an UUID.
	//! \details It's the minimum buffer length required by to_string(char*).
	//! \return The length in chars of a canonical representation of an UUID.
	static constexpr std::size_t canonical_string_length() noexcept;

	//! \brief Return the size of an UUID in bytes.
	//! \details It's the minimum buffer length required by to_byte_array(uint8_t*).
	//! \return The length in chars of a canonical representation of an UUID.
	static constexpr std::size_t byte_array_length() noexcept;

	//! \return The nil UUID (00000000-0000-0000-0000-000000000000).
	static constexpr uuid nil() noexcept;

	//! \brief Construct an uuid object from the string representation of an UUID.
	//! \details This is similar to operator""_uuid, but if the given string is not a valid UUID representation then it returns the nil UUID, no exception is thrown.
	//! \param t_string The string representation of an UUID to be converted.
	//! \return A valid optional containing the UUID object corresponding to t_string on success; an invalid optional otherwise.
	static std::optional<uuid> from_string(const_string_view t_string) noexcept;

	//! \brief Construct an uuid object from the string representation of an UUID.
	//! \details This is similar to operator""_uuid, but if the given string is not a valid UUID representation then it returns the nil UUID, no exception is thrown.
	//! \param t_string The string representation of an UUID to be converted.
	//! \param t_out Output parameter to initialize with the parsed UUID.
	//! \return true if the string contained a valid UUID; false otherwise.
	static constexpr bool from_string(const_string_view t_string, uuid& t_out) noexcept;

	//! \brief Construct an uuid object from an array of bytes.
	//! \details The bytes in an UUID are stored in network byte order (big-endian); however, for UUID variant 2, the first 3 fields of the canonical representation are stored little-endian.
	//! \param t_bytes Span of bytes from which to construct the object.
	//! \return A valid optional containing the UUID object corresponding to t_bytes on success; an invalid optional otherwise.
	static std::optional<uuid> from_byte_array(span<std::byte const> t_bytes) noexcept;

	//! \brief Construct an uuid object from an array of bytes.
	//! \details The bytes in an UUID are stored in network byte order (big-endian); however, for UUID variant 2, the first 3 fields of the canonical representation are stored little-endian.
	//! \param t_bytes Span of bytes from which to construct the object.
	//! \param t_out Output parameter to initialize with the parsed UUID.
	//! \return true if the byte array contained a valid UUID; false otherwise.
	static bool from_byte_array(span<std::byte const> t_bytes, uuid& t_out) noexcept;

	//! \brief Generates a random UUID (version 4, variant 1).
	//! \return A randomly-generated UUID.
	static uuid random();

	//! \brief Check if this is a random UUID (version 4, variant 1).
	//! \note UUIDs generated via uuid::random() are of this type.
	//! \return true if it's a random UUID; false otherwise.
	constexpr bool is_random() const noexcept;

	//! \brief Return the UUID's version.
	//! \note The standard defines the nil UUID (version 0) and 5 different versions, numbered from 1 to 5.
	//! \return The UUID's version.
	constexpr int get_version() const noexcept;

	//! \brief Return the UUID's variant.
	//! \note The standard defines 3 variants, numbered from 0 to 2; the nil UUID is always variant 0.
	//! \return The UUID's variant, or -1 if it's not recognized.
	constexpr int get_variant() const noexcept;

#if KM_UUID_HAS_TIME
	//! \brief Return the time field of this UUID.
	//! \note This field is part of the UUID version 1 and 2 specification, so it's not available for other versions.
	//! \return The value of the time field, or invalid if the UUID is not version 1 or 2.
	constexpr time get_time() const noexcept;
#endif

	//! \brief Return the clock sequence field (clock_seq) of this UUID.
	//! \note This field is part of the UUID version 1 and 2 specification, so it's not available for other versions.
	//! \return The value of the clock_seq field, or 0 if the UUID is not version 1 or 2.
	constexpr int get_clock_sequence() const noexcept;

	//! \brief Return the node field of this UUID, as a MAC address.
	//! \note This field is part of the UUID version 1 and 2 specification, so it's not available for other versions.
	//! \return The value of the node field, or a zero MAC address if the UUID is not version 1 or 2.
	constexpr mac_address get_node() const noexcept;

	//! \brief Convert this UUID to its string representation using the canonical format 8-4-4-4-12.
	//! \param t_string Where to write the string representation of this UUID; the buffer must be big enough to contain the representation.
	//! \return true if the string representation was written successfully; false otherwise (e.g. string buffer too small).
	constexpr bool to_string(string_view t_string) const noexcept;

	//! \brief Convert this UUID to its string representation using the canonical format 8-4-4-4-12.
	//! \return An std::string containing the string representation of this UUID.
	std::string to_string() const;

	//! \brief Convert this UUID to a sequence of bytes.
	//! \details The data is written to the given byte span, which must be big enough to contain the representation.
	//! \sa byte_array_length().
	//! \sa from_byte_array() about the endianness of the data in the resulting byte span.
	//! \param t_bytes Byte span where to write the bytes of this UUID.
	//! \return true if the span was big enough to contain the representation; false otherwise.
	bool to_byte_array(span<std::byte> t_bytes) const noexcept;

	//! \brief Convert this UUID to a sequence of bytes.
	//! \sa from_byte_array() about the endianness of the data in the resulting byte vector.
	//! \return A vector containing the bytes of this UUID.
	std::vector<std::byte> to_byte_array() const;

	//! \brief swap this UUID object with another one.
	//! \param t_other The UUID object to swap with.
	void swap(uuid& t_other) noexcept;

	//! \brief Compute the hash for this UUID object.
	//! \note This function is constexpr iff processing std::uint64_t with Hash is constexpr.
	//! \param t_hash The hash object to use.
	template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>* = nullptr>
	constexpr void hash(Hash& t_hash) const noexcept;

	constexpr uuid& operator=(uuid) noexcept;
	constexpr bool operator==(uuid) const noexcept;
	constexpr bool operator!=(uuid) const noexcept;
	constexpr bool operator<(uuid) const noexcept;
	constexpr bool operator<=(uuid) const noexcept;
	constexpr bool operator>(uuid) const noexcept;
	constexpr bool operator>=(uuid) const noexcept;

private:
	//! \brief Construct an UUID from the given high part and low part values.
	//! \param t_high_part The high part of the UUID (the first 64 bits).
	//! \param t_low_part The low part of the UUID (the last 64 bits).
	constexpr uuid(std::uint64_t t_high_part, std::uint64_t t_low_part) noexcept;

private:
	std::uint64_t m_high_part;
	std::uint64_t m_low_part;
};

//! \brief Swap two UUID objects.
//! \param t_left The first UUID object.
//! \param t_right The second UUID object.
void swap(uuid& t_left, uuid& t_right) noexcept;

}

// The specialization of std::hash for km::uuid is based on FNV-1a.
template<>
struct std::hash<km::uuid> : km::hasher<km::uuid, km::hashing::fnv1a<std::size_t>> {};

#include "uuid.inl"
