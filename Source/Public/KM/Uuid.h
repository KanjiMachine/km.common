//!
//! @file   KM/Uuid.h
//! @author KanjiMachine
//! @brief  Universally unique identifier (UUID).
//!

#pragma once

#include "MacAddress.h"
#include "Platform.h"
#include "Time.h"

// C++
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

#if !KM_HAS_UINT64
#error km::Uuid requires 64-bit integer type std::uint64_t, but the target platform doesn't define it.
#endif

#if KM_HAS_INT64
//! @brief If defined, then km::Uuid::Time is defined as a type based on km::Time.
#define KM_UUID_HAS_TIME 1
#endif

namespace km
{
class Uuid;

inline namespace literals
{
//! Converts the canonical string representation of an UUID (8-4-4-4-12) to a km::Uuid object.
//! @param t_szString The UUID as string.
//! @param t_length The length of t_szString.
//! @return An Uuid object that corresponds to t_szString. If t_szString is not a valid representation of an UUID then it throws an exception.
constexpr Uuid operator""_uuid(char const* t_szString, std::size_t t_length);
}

//! @brief Universally unique identifier (UUID).
class Uuid
{
public:
#if KM_UUID_HAS_TIME
  //! @brief Time type used when extracting the time fields out of an UUID. It has a precision of 100 nanoseconds.
  using Time = Time<std::int64_t, Date<std::int64_t>::kSecondsPerDay * 10000000>;
#endif

public:
  //! Construct a nil UUID.
  //! It's the same as Nil().
  constexpr Uuid() noexcept;
  constexpr Uuid(Uuid const&) noexcept = default;
  Uuid(Uuid&&) noexcept;

  //! Return the length in chars of a canonical representation of an UUID.
  //! It's the minimum buffer length required by ToString(char*).
  //! @return The length in chars of a canonical representation of an UUID.
  static constexpr std::size_t CanonicalStringLength() noexcept;

  //! Return the size of an UUID in bytes.
  //! It's the minimum buffer length required by ToByteArray(uint8_t*).
  //! @return The length in chars of a canonical representation of an UUID.
  static constexpr std::size_t ByteArrayLength() noexcept;

  //! @return The nil UUID (00000000-0000-0000-0000-000000000000).
  static constexpr Uuid Nil() noexcept;

  //! Construct an Uuid object from the string representation of an UUID.
  //! This is similar to operator""_uuid, but if the given string is not a valid UUID representation then it returns the nil UUID, no exception is thrown.
  //! @param t_string The string representation of an UUID to be converted.
  //! @return An Uuid object that corresponds to t_string, or the nil UUID if the conversion failed.
  static constexpr Uuid FromString(std::string_view t_string) noexcept;

  //! Construct an Uuid object from the string representation of an UUID.
  //! This is similar to FromString(const char*), with the addition that it reports whether the parsing was successful or not via the additional parameter.
  //! @param t_string The string representation of an UUID to be converted.
  //! @param t_isSuccessful Output parameter that will be set to true upon successful conversion, or false otherwise.
  //! @return An Uuid object that corresponds to t_string, or the nil UUID if the conversion failed.
  static constexpr Uuid FromString(std::string_view t_string, bool& t_isSuccessful) noexcept;

  //! Construct an Uuid object from an array of bytes.
  //! The bytes in an UUID are stored in network byte order (big-endian); however, for UUID variant 2, the first 3 fields of the canonical representation are stored little-endian.
  //! @param t_pBytes The array of bytes from which to construct the object.
  //! @return An Uuid object that corresponds to t_pBytes.
  //! @todo We need C++20 in order to make this constexpr.
  static /*constexpr*/ Uuid FromByteArray(std::byte const* t_pBytes) noexcept;

  //! Generates a random UUID (version 4, variant 1).
  //! @return A randomly-generated UUID.
  static Uuid Random();

  //! Return the UUID's version.
  //! The standard defines the nil UUID (version 0) and 5 different versions, numbered from 1 to 5.
  //! @return The UUID's version.
  constexpr int GetVersion() const noexcept;

  //! Return the UUID's variant.
  //! The standard defines 3 variants, numbered from 0 to 2; the nil UUID is always variant 0.
  //! @return The UUID's variant, or -1 if it's not recognized.
  constexpr int GetVariant() const noexcept;

#if KM_UUID_HAS_TIME
  //! Return the time field of this UUID.
  //! This field is part of the UUID version 1 and 2 specification, so it's not available for other versions.
  //! @return The value of the time field, or invalid if the UUID is not version 1 or 2.
  constexpr Time GetTime() const noexcept;
#endif

  //! Return the clock sequence field (clock_seq) of this UUID.
  //! This field is part of the UUID version 1 and 2 specification, so it's not available for other versions.
  //! @return The value of the clock_seq field, or 0 if the UUID is not version 1 or 2.
  constexpr int GetClockSequence() const noexcept;

  //! Return the node field of this UUID, as a MAC address.
  //! This field is part of the UUID version 1 and 2 specification, so it's not available for other versions.
  //! @return The value of the node field, or a zero MAC address if the UUID is not version 1 or 2.
  constexpr MacAddress GetNode() const noexcept;

  //! Convert this UUID to its string representation using the canonical format 8-4-4-4-12.
  //! The string representation is written to t_szOutString, which must be big enough to contain the representation.
  //! @see CanonicalStringLength().
  //! @param t_szOutString Buffer where to write the string representation of this UUID.
  constexpr void ToString(char* t_szOutString) const noexcept;

  //! Convert this UUID to its string representation using the canonical format 8-4-4-4-12.
  //! @return An std::string containing the string representation of this UUID.
  std::string ToString() const;

  //! Convert this UUID to a byte array.
  //! The data is written to the given byte array, which must be big enough to contain the representation.
  //! @see ByteArrayLength().
  //! @see FromByteArray() about the endianness of the data in the resulting byte array.
  //! @param t_pBytes Byte array where to write the bytes of this UUID.
  //! @todo We need C++20 in order to make this constexpr.
  /*constexpr*/ void ToByteArray(std::byte* t_pBytes) const noexcept;

  //! Convert this UUID to a byte array.
  //! @see FromByteArray() about the endianness of the data in the resulting byte array.
  //! @return A vector containing the bytes of this UUID.
  std::vector<std::byte> ToByteArray() const;

  //! @brief Swap this object with another object.
  //! @param t_other The object to swap with.
  constexpr void Swap(Uuid& t_other) noexcept;

  //! @brief Compute an hash for this object.
  //! @return The hash for this object.
  constexpr std::size_t GetHash() const noexcept;

  //! @brief Copy assignment operator.
  constexpr Uuid& operator=(Uuid) noexcept;

  //! @brief Equality operator.
  constexpr bool operator==(Uuid) const noexcept;

  //! @brief Inequality operator.
  constexpr bool operator!=(Uuid) const noexcept;

  //! @brief Less-than operator.
  constexpr bool operator<(Uuid) const noexcept;

private:
  //! Construct an UUID from the given high part and low part values.
  //! @param t_highPart The high part of the UUID (the first 64 bits).
  //! @param t_lowPart The low part of the UUID (the last 64 bits).
  constexpr Uuid(std::uint64_t t_highPart, std::uint64_t t_lowPart) noexcept;

private:
  std::uint64_t m_highPart;
  std::uint64_t m_lowPart;
};

//! @brief Swap two UUID objects.
//! @param t_left The first UUID object.
//! @param t_right The second UUID object.
constexpr void swap(Uuid& t_left, Uuid& t_right) noexcept;
}

//! Specialization of std::hash for km::Uuid.
template<>
struct std::hash<km::Uuid>
{
  constexpr std::size_t operator()(km::Uuid t_value) const noexcept { return t_value.GetHash(); }
};

#include "Uuid.inl"
