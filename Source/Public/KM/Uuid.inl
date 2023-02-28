//!
//! @file   KM/Uuid.inl
//! @author KanjiMachine
//! @brief  Universally unique identifier (UUID).
//!

#pragma once

#include "Uuid.h"

#include "ConstexprUtils.h"
#include "Endian.h"
#include "Hash/Fnv1a.h"
#include "SpanUtils.h"
#include "StringViewUtils.h"

// C++
#include <array>
#include <random>
#include <utility>

namespace km
{
namespace detail_Uuid
{
//! The canonical string representation of the nil UUID.
//! The format of this string is very important, as it determines the length of the string representation
//! supported by the Uuid class API, as well as the parsing logic in Uuid::FromString() and Uuid::ToString().
constexpr char kNilUuidCanonicalFormat[] = "00000000-0000-0000-0000-000000000000";
//! Bit mask that extracts the bits that specify the UUID version, from its high part.
constexpr std::uint64_t kHighPartVersionMask = 0x000000000000F000ull;
//! Bit shift for the UUID version value.
constexpr int kHighPartVersionShift = 12;
//! Bit mask that extracts the bits that specify the UUID variant, from its low part.
constexpr std::uint64_t kLowPartVariantMask = 0xE000000000000000ull;
//! Bit shift for the UUID variant value.
constexpr int kLowPartVariantShift = 61;
//! Bit mask used to check for UUID variant 0.
constexpr std::uint64_t kVariant0Mask = 0b100;
//! Value used to check for UUID variant 0, after applying the mask.
constexpr std::uint64_t kVariant0Value = 0b000;
//! Bit mask used to check for UUID variant 1.
constexpr std::uint64_t kVariant1Mask = 0b110;
//! Value used to check for UUID variant 1, after applying the mask.
constexpr std::uint64_t kVariant1Value = 0b100;
//! Bit mask used to check for UUID variant 2.
constexpr std::uint64_t kVariant2Mask = 0b111;
//! Value used to check for UUID variant 2, after applying the mask.
constexpr std::uint64_t kVariant2Value = 0b110;

constexpr std::uint64_t GetLowPartWithoutVariantBits(std::uint64_t t_lowPart) noexcept
{
  // Different variant values use different amount of bits.
  // We determine which mask to use and then mask the specified bits from t_lowPart.
  std::uint64_t const n = (t_lowPart & kLowPartVariantMask) >> kLowPartVariantShift;
  std::uint64_t variantMask = 0;
  if ((n & kVariant0Mask) == kVariant0Value)
  {
    // Variant 0.
    variantMask = kVariant0Mask;
  }
  else if ((n & kVariant1Mask) == kVariant1Value)
  {
    // Variant 1.
    variantMask = kVariant1Mask;
  }
  else if ((n & kVariant2Mask) == kVariant2Value)
  {
    // Variant 2.
    variantMask = kVariant2Mask;
  }
  return t_lowPart & ~(variantMask << kLowPartVariantShift);
}

//! @brief Seed sequence used to seed the random number generator used by Uuid::Random().
//! The idea comes from this article: https://probablydance.com/2016/12/29/random_seed_seq-a-small-utility-to-properly-seed-random-number-generators-in-c/.
class UuidRandomSeedSequence
{
public:
  using result_type = std::random_device::result_type;

public:
  //! @return The seed sequence instance.
  static UuidRandomSeedSequence& GetInstance()
  {
    static thread_local UuidRandomSeedSequence s_sequence;
    return s_sequence;
  }

  //! See the SeedSequence named requirement.
  template<typename TIterator>
  void generate(TIterator t_begin, TIterator t_end)
  {
    for (; t_begin != t_end; ++t_begin)
    {
      *t_begin = m_device();
    }
  }

private:
  std::random_device m_device;
};
}

constexpr Uuid::Uuid() noexcept :
  Uuid{ 0, 0 }
{
}

constexpr Uuid::Uuid(Uuid&& t_other) noexcept :
  m_highPart{ exchange(t_other.m_highPart, UINT64_C(0)) },
  m_lowPart{ exchange(t_other.m_lowPart, UINT64_C(0)) }
{
}

constexpr Uuid::Uuid(std::uint64_t t_highPart, std::uint64_t t_lowPart) noexcept :
  m_highPart{ t_highPart },
  m_lowPart{ t_lowPart }
{
}

constexpr std::size_t Uuid::CanonicalStringLength() noexcept
{
  return strlen(detail_Uuid::kNilUuidCanonicalFormat);
}

constexpr std::size_t Uuid::ByteArrayLength() noexcept
{
  return sizeof(Uuid);
}

constexpr Uuid Uuid::Nil() noexcept
{
  return {};
}

constexpr std::optional<Uuid> Uuid::FromString(ConstStringView t_string) noexcept
{
  // Check that the string view has the correct size.
  constexpr std::size_t kLength = CanonicalStringLength();
  if (t_string.GetLength() != kLength)
  {
    return {};
  }

  // The content of kNilUuidCanonicalFormat drives the parsing logic.
  constexpr std::size_t kByteCount = ByteArrayLength();
  std::uint64_t highPart = 0;
  std::uint64_t lowPart = 0;
  std::size_t j = 0;
  for (std::size_t i = 0; i < kLength; ++i)
  {
    char const c = t_string[i];
    char const ref = detail_Uuid::kNilUuidCanonicalFormat[i];
    if (ref == '0')
    {
      // Parse an hex digit.
      int const value = hexDigitToByte(c);
      if (value < 0)
      {
        // Invalid hex digit.
        return {};
      }

      if (j < kByteCount)
      {
        // High part digit.
        highPart <<= 4;
        highPart |= uint64_t(value);
      }
      else
      {
        // Low part digit.
        lowPart <<= 4;
        lowPart |= uint64_t(value);
      }

      ++j;
    }
    else
    {
      // Parse the same char.
      if (c != ref)
      {
        return {};
      }
    }
  }

  if (j != (2 * kByteCount))
  {
    // This should never happen; it means that the reference string has an incorrect format (it must contain exactly 2*kByteCount '0's).
    return {};
  }

  // The constructor is private, so we can only hope for the compiler to elide the copy.
  auto result = std::make_optional<Uuid>();
  result->m_highPart = highPart;
  result->m_lowPart = lowPart;
  return result;
}

inline std::optional<Uuid> Uuid::FromByteArray(Span<std::byte const> t_bytes) noexcept
{
  static_assert(CHAR_BIT == 8, "km::Uuid::FromByteArray() assumes 8-bit bytes, but a byte on the target platform has a different size.");

  // Check that the span is big enough to contain a valid representation.
  constexpr std::size_t kSize = ByteArrayLength();
  if (t_bytes.GetSize() < kSize)
  {
    return {};
  }

  // Low part is always big-endian.
  std::uint64_t lowPart;
  byteArrayToNumber(t_bytes.GetData() + sizeof(std::uint64_t), lowPart, Endian::Big);

  // High part is either little- or big-endian, depending on the UUID variant.
  std::uint64_t const n = (lowPart & detail_Uuid::kLowPartVariantMask) >> detail_Uuid::kLowPartVariantShift;
  Endian const endian = ((n & detail_Uuid::kVariant2Mask) == detail_Uuid::kVariant2Value) ? Endian::Little : Endian::Big;
  std::uint64_t highPart;
  byteArrayToNumber(t_bytes.GetData(), highPart, endian);

  // The constructor is private, so we can only hope for the compiler to elide the copy.
  auto result = std::make_optional<Uuid>();
  result->m_highPart = highPart;
  result->m_lowPart = lowPart;
  return result;
}

inline Uuid Uuid::Random()
{
  // Generate two 64-bit random numbers. Mask out the bits that have a special meaning.
  static thread_local std::mt19937_64 s_generator(detail_Uuid::UuidRandomSeedSequence::GetInstance());
  std::uint64_t highPart = s_generator();
  std::uint64_t lowPart = s_generator();

  // The UUID version must be 4.
  constexpr std::uint64_t kHighPartVersionMaskInverted = ~detail_Uuid::kHighPartVersionMask;
  highPart &= kHighPartVersionMaskInverted;
  highPart |= (4 << detail_Uuid::kHighPartVersionShift);

  // The UUID variant must be 1.
  constexpr std::uint64_t kLowPartVariant1MaskInverted = ~(detail_Uuid::kVariant1Mask << detail_Uuid::kLowPartVariantShift);
  constexpr std::uint64_t kLowPartVariant1Value = (detail_Uuid::kVariant1Value << detail_Uuid::kLowPartVariantShift);
  lowPart &= kLowPartVariant1MaskInverted;
  lowPart |= kLowPartVariant1Value;

  return { highPart, lowPart };
}

constexpr int Uuid::GetVersion() const noexcept
{
  return (m_highPart & detail_Uuid::kHighPartVersionMask) >> detail_Uuid::kHighPartVersionShift;
}

constexpr int Uuid::GetVariant() const noexcept
{
  std::uint64_t const n = (m_lowPart & detail_Uuid::kLowPartVariantMask) >> detail_Uuid::kLowPartVariantShift;
  if ((n & detail_Uuid::kVariant0Mask) == detail_Uuid::kVariant0Value)
  {
    // Variant 0.
    return 0;
  }
  else if ((n & detail_Uuid::kVariant1Mask) == detail_Uuid::kVariant1Value)
  {
    // Variant 1.
    return 1;
  }
  else if ((n & detail_Uuid::kVariant2Mask) == detail_Uuid::kVariant2Value)
  {
    // Variant 2.
    return 2;
  }
  else
  {
    // The bit pattern is reserved.
    return -1;
  }
}

#if KM_UUID_HAS_TIME
constexpr Uuid::Time Uuid::GetTime() const noexcept
{
  int const version = GetVersion();
  if ((version == 1) || (version == 2))
  {
    // The time field is 60 bits (the lower 32 bits are all 0 for version 2).
    std::uint64_t const highPartNoVersion = m_highPart & ~detail_Uuid::kHighPartVersionMask;
    std::uint64_t const timeLow = (version == 1) ? ((highPartNoVersion >> 32) & 0xFFFFFFFF) : 0;
    std::uint64_t const timeMid = (highPartNoVersion >> 16) & 0xFFFF;
    // timeHi is actually a 12-bit value.
    std::uint64_t const timeHi = highPartNoVersion & 0xFFFF;
    // time is actually a signed 60-bit value, so we need to transform it into a proper 64-bit signed integer.
    std::int64_t const time = fromSignedWithBits<60>(std::int64_t(timeLow | (timeMid << 32) | (timeHi << 48)));
    // UUID times are counted since midnight 1582/10/15.
    constexpr Time uuidEpoch(1582, 10, 15);
    return Time::FromUnits(time) + uuidEpoch;
  }
  else
  {
    // Other UUID versions don't have a time field.
    return {};
  }
}
#endif

constexpr int Uuid::GetClockSequence() const noexcept
{
  int const version = GetVersion();
  if ((version == 1) || (version == 2))
  {
    // The clock_seq field is 13-14 bits (5-6 bits in version 2).
    std::uint64_t const lowPartNoVariant = detail_Uuid::GetLowPartWithoutVariantBits(m_lowPart);
    std::uint64_t const clockSeqHi = (lowPartNoVariant >> 56) & 0xFF;
    std::uint64_t const clockSeqLow = (lowPartNoVariant >> 48) & 0xFF;
    return int(clockSeqLow | (clockSeqHi << 8));
  }
  else
  {
    // Other UUID versions don't have a clock_seq field.
    return 0;
  }
}

constexpr MacAddress Uuid::GetNode() const noexcept
{
  int const version = GetVersion();
  if ((version == 1) || (version == 2))
  {
    // The node field is 48 bits, like a MAC address.
    std::uint64_t const lowPartNoVariant = detail_Uuid::GetLowPartWithoutVariantBits(m_lowPart);
    return MacAddress{
      std::uint8_t(lowPartNoVariant >> 40),
      std::uint8_t(lowPartNoVariant >> 32),
      std::uint8_t(lowPartNoVariant >> 24),
      std::uint8_t(lowPartNoVariant >> 16),
      std::uint8_t(lowPartNoVariant >> 8),
      std::uint8_t(lowPartNoVariant)
    };
  }
  else
  {
    // Other UUID versions don't have a node field.
    return {};
  }
}

constexpr bool Uuid::ToString(StringView t_string) const noexcept
{
  // Check that the string buffer is big enough.
  constexpr std::size_t kLength = CanonicalStringLength();
  if (t_string.GetLength() < kLength)
  {
    return false;
  }

  // The steps here are the opposite of what FromString() does (iterate in reverse order).
  constexpr std::size_t kByteCount = ByteArrayLength();
  std::uint64_t highPart = m_highPart;
  std::uint64_t lowPart = m_lowPart;
  std::size_t j = 2 * kByteCount;
  for (std::size_t i = kLength; i-- > 0;)
  {
    char& c = t_string[i];
    char const ref = detail_Uuid::kNilUuidCanonicalFormat[i];
    if (ref == '0')
    {
      // Put an hex digit.
      --j;
      int d;
      if (j < kByteCount)
      {
        // High part digit.
        d = highPart & 0xF;
        highPart >>= 4;
      }
      else
      {
        // Low part digit.
        d = lowPart & 0xF;
        lowPart >>= 4;
      }
      c = hexDigitToChar(d);
    }
    else
    {
      // Put the same char.
      c = ref;
    }
  }

  if (j != 0)
  {
    // This should never happen; it means that the reference string has an incorrect format (it must contain exactly 2*kByteCount '0's).
    return false;
  }

  return true;
}

inline std::string Uuid::ToString() const
{
  constexpr std::size_t kLength = CanonicalStringLength();
  // Using brace initialization would pick the std::initializer_list constructor, which has different semantics.
  std::string result(kLength, '\0');
  if (!ToString(toStringView(result)))
  {
    return {};
  }

  return result;
}

inline bool Uuid::ToByteArray(Span<std::byte> t_bytes) const noexcept
{
  static_assert(CHAR_BIT == 8, "km::Uuid::ToByteArray() assumes 8-bit bytes, but a byte on the target platform has a different size.");

  // Check that the span is big enough to contain a valid representation.
  constexpr std::size_t kSize = ByteArrayLength();
  if (t_bytes.GetSize() < kSize)
  {
    return false;
  }

  // Low part is always big-endian.
  numberToByteArray(m_lowPart, t_bytes.GetData() + sizeof(std::uint64_t), Endian::Big);

  // High part is either little- or big-endian, depending on the UUID variant.
  Endian const endian = (GetVariant() == 2) ? Endian::Little : Endian::Big;
  numberToByteArray(m_highPart, t_bytes.GetData(), endian);

  return true;
}

inline std::vector<std::byte> Uuid::ToByteArray() const
{
  std::vector<std::byte> result;
  result.resize(ByteArrayLength());
  ToByteArray(toSpan(result));
  return result;
}

constexpr void Uuid::Swap(Uuid& t_other) noexcept
{
  using std::swap;
  swap(m_highPart, t_other.m_highPart);
  swap(m_lowPart, t_other.m_lowPart);
}

inline std::size_t Uuid::GetHash() const noexcept
{
  return hash::Fnv1a<std::size_t>{}
    .Process(hash::kObject, m_highPart)
    .Process(hash::kObject, m_lowPart)
    .Finalize();
}

constexpr Uuid& Uuid::operator=(Uuid t_other) noexcept
{
  m_highPart = t_other.m_highPart;
  m_lowPart = t_other.m_lowPart;
  return *this;
}

constexpr bool Uuid::operator==(Uuid t_other) const noexcept
{
  return (m_highPart == t_other.m_highPart) && (m_lowPart == t_other.m_lowPart);
}

constexpr bool Uuid::operator!=(Uuid t_other) const noexcept
{
  return !operator==(t_other);
}

constexpr bool Uuid::operator<(Uuid t_other) const noexcept
{
  return (m_highPart < t_other.m_highPart) || ((m_highPart == t_other.m_highPart) && (m_lowPart < t_other.m_lowPart));
}

constexpr bool Uuid::operator<=(Uuid t_other) const noexcept
{
  return (m_highPart < t_other.m_highPart) || ((m_highPart == t_other.m_highPart) && (m_lowPart <= t_other.m_lowPart));
}

constexpr bool Uuid::operator>(Uuid t_other) const noexcept
{
  return !operator<=(t_other);
}

constexpr bool Uuid::operator>=(Uuid t_other) const noexcept
{
  return !operator<(t_other);
}

constexpr void swap(Uuid& t_left, Uuid& t_right) noexcept
{
  t_left.Swap(t_right);
}

inline namespace literals
{
constexpr Uuid operator""_uuid(char const* t_szString, std::size_t t_length)
{
  std::optional<Uuid> const uuid = Uuid::FromString({ t_szString, t_length });
  if (!uuid)
  {
    // Unrecognized format.
    throw "The UUID uses an unrecognized format. Please use the canonical 8-4-4-4-12 representation.";
  }

  return *uuid;
}
}
}
