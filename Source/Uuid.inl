//!
//! @file   Uuid.inl
//! @author KanjiMachine
//! @brief  Universally unique identifier (UUID).
//!

#pragma once

#include "ConstexprUtils.h"
#include "Endian.h"

// C++
#include <random>

namespace km
{
namespace detail_Uuid
{
//! The canonical string representation of the nil UUID.
//! The format of this string is very important, as it determines the length of the string representation
//! supported by the Uuid class API, as well as the parsing logic in Uuid::FromString() and Uuid::ToString().
constexpr char kNilUuidCanonicalFormat[] = "00000000-0000-0000-0000-000000000000";
//! Bit mask that extracts the bits that specify the UUID version, from its high part.
constexpr uint64_t kHighPartVersionMask = 0x000000000000F000ull;
//! Bit shift for the UUID version value.
constexpr int kHighPartVersionShift = 12;
//! Bit mask that extracts the bits that specify the UUID variant, from its low part.
constexpr uint64_t kLowPartVariantMask = 0xE000000000000000ull;
//! Bit shift for the UUID variant value.
constexpr int kLowPartVariantShift = 61;
//! Bit mask used to check for UUID variant 0.
constexpr uint64_t kVariant0Mask = 0b100;
//! Value used to check for UUID variant 0, after applying the mask.
constexpr uint64_t kVariant0Value = 0b000;
//! Bit mask used to check for UUID variant 1.
constexpr uint64_t kVariant1Mask = 0b110;
//! Value used to check for UUID variant 1, after applying the mask.
constexpr uint64_t kVariant1Value = 0b100;
//! Bit mask used to check for UUID variant 2.
constexpr uint64_t kVariant2Mask = 0b111;
//! Value used to check for UUID variant 2, after applying the mask.
constexpr uint64_t kVariant2Value = 0b110;

constexpr uint64_t GetLowPartWithoutVariantBits(uint64_t t_lowPart) noexcept
{
  // Different variant values use different amount of bits.
  // We determine which mask to use and then mask the specified bits from t_lowPart.
  const uint64_t n = (t_lowPart & kLowPartVariantMask) >> kLowPartVariantShift;
  uint64_t variantMask = 0;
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

//! Seed sequence used to seed the random number generator used by Uuid::Random().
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
  template<typename It>
  void generate(It t_begin, It t_end)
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

inline constexpr Uuid::Uuid() noexcept :
  Uuid(0, 0)
{
}

inline constexpr Uuid::Uuid(Uuid&& t_other) noexcept :
  Uuid(t_other.m_highPart, t_other.m_lowPart)
{
  t_other.m_highPart = 0;
  t_other.m_lowPart = 0;
}

inline constexpr Uuid::Uuid(uint64_t t_highPart, uint64_t t_lowPart) noexcept :
  m_highPart(t_highPart),
  m_lowPart(t_lowPart)
{
}

inline constexpr size_t Uuid::CanonicalStringLength() noexcept
{
  return strlen(detail_Uuid::kNilUuidCanonicalFormat);
}

inline constexpr size_t Uuid::ByteArrayLength() noexcept
{
  return sizeof(Uuid);
}

inline constexpr Uuid Uuid::Nil() noexcept
{
  return Uuid();
}

inline constexpr Uuid Uuid::FromString(const char* t_szString) noexcept
{
  constexpr int byteCount = int(ByteArrayLength());
  constexpr int length = int(CanonicalStringLength());
  if (strlen(t_szString) != length)
  {
    // Invalid format.
    return Nil();
  }

  // The content of kNilUuidCanonicalFormat drives the parsing logic.
  uint64_t highPart = 0;
  uint64_t lowPart = 0;
  int j = 0;
  for (int i = 0; i < length; ++i)
  {
    const char c = t_szString[i];
    const char ref = detail_Uuid::kNilUuidCanonicalFormat[i];
    if (ref == '0')
    {
      // Parse an hex digit.
      const int value = hexDigitToByte(c);
      if (value < 0)
      {
        // Invalid hex digit.
        return Nil();
      }

      if (j < byteCount)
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
        return Nil();
      }
    }
  }

  if (j != (2 * byteCount))
  {
    // This should never happen; it means that the reference string has an incorrect format (it must contain exactly 2*byteCount '0's).
    return Nil();
  }

  return Uuid(highPart, lowPart);
}

inline Uuid Uuid::FromString(const char* t_szString, bool& t_isSuccessful) noexcept
{
  const Uuid uuid = Uuid::FromString(t_szString);
  // If uuid is nil then t_szString must be the nil UUID in canonical string format.
  t_isSuccessful = (uuid != Uuid::Nil()) || (strcmp(t_szString, detail_Uuid::kNilUuidCanonicalFormat) == 0);
  return uuid;
}

inline /*constexpr*/ Uuid Uuid::FromByteArray(const uint8_t* t_pArray) noexcept
{
  // Low part is always big-endian.
  const uint64_t lowPart = byteArrayToNumber<uint64_t>(t_pArray + sizeof(uint64_t), Endian::Big);

  // High part is either little- or big-endian, depending on the UUID variant.
  const uint64_t n = (lowPart & detail_Uuid::kLowPartVariantMask) >> detail_Uuid::kLowPartVariantShift;
  const Endian endian = ((n & detail_Uuid::kVariant2Mask) == detail_Uuid::kVariant2Value) ? Endian::Little : Endian::Big;
  const uint64_t highPart = byteArrayToNumber<uint64_t>(t_pArray, endian);

  return Uuid(highPart, lowPart);
}

inline Uuid Uuid::Random()
{
  // Generate two 64-bit random numbers. Mask out the bits that have a special meaning.
  static thread_local std::mt19937_64 s_generator(detail_Uuid::UuidRandomSeedSequence::GetInstance());
  uint64_t highPart = s_generator();
  uint64_t lowPart = s_generator();

  // The UUID version must be 4.
  constexpr uint64_t kHighPartVersionMaskInverted = ~detail_Uuid::kHighPartVersionMask;
  highPart &= kHighPartVersionMaskInverted;
  highPart |= (4 << detail_Uuid::kHighPartVersionShift);

  // The UUID variant must be 1.
  constexpr uint64_t kLowPartVariant1MaskInverted = ~(detail_Uuid::kVariant1Mask << detail_Uuid::kLowPartVariantShift);
  constexpr uint64_t kLowPartVariant1Value = (detail_Uuid::kVariant1Value << detail_Uuid::kLowPartVariantShift);
  lowPart &= kLowPartVariant1MaskInverted;
  lowPart |= kLowPartVariant1Value;

  return Uuid(highPart, lowPart);
}

inline constexpr int Uuid::GetVersion() const noexcept
{
  return (m_highPart & detail_Uuid::kHighPartVersionMask) >> detail_Uuid::kHighPartVersionShift;
}

inline constexpr int Uuid::GetVariant() const noexcept
{
  const uint64_t n = (m_lowPart & detail_Uuid::kLowPartVariantMask) >> detail_Uuid::kLowPartVariantShift;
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

constexpr Uuid::Time Uuid::GetTime() const noexcept
{
  const int version = GetVersion();
  if ((version == 1) || (version == 2))
  {
    // The time field is 60 bits (the lower 32 bits are all 0 for version 2).
    const uint64_t highPartNoVersion = m_highPart & ~detail_Uuid::kHighPartVersionMask;
    const uint64_t timeLow = (version == 1) ? ((highPartNoVersion >> 32) & 0xFFFFFFFF) : 0;
    const uint64_t timeMid = (highPartNoVersion >> 16) & 0xFFFF;
    // timeHi is actually a 12-bit value.
    const uint64_t timeHi = highPartNoVersion & 0xFFFF;
    // time is actually a signed 60-bit value, so we need to transform it into a proper 64-bit signed integer.
    const int64_t time = fromSignedWithBits<60>(int64_t(timeLow | (timeMid << 32) | (timeHi << 48)));
    // @todo Adjust time to consider the epoch. UUID times are counted since midnight 1582/10/15.
    constexpr Time uuidEpoch(1582, 10, 15);
    return Time::FromUnits(time) + uuidEpoch;
  }
  else
  {
    // Other UUID versions don't have a time field.
    return Time();
  }
}

constexpr inline uint16_t Uuid::GetClockSequence() const noexcept
{
  const int version = GetVersion();
  if ((version == 1) || (version == 2))
  {
    // The clock_seq field is 13-14 bits (5-6 bits in version 2).
    const uint64_t lowPartNoVariant = detail_Uuid::GetLowPartWithoutVariantBits(m_lowPart);
    const uint64_t clockSeqHi = (lowPartNoVariant >> 56) & 0xFF;
    const uint64_t clockSeqLow = (lowPartNoVariant >> 48) & 0xFF;
    return uint16_t(clockSeqLow | (clockSeqHi << 8));
  }
  else
  {
    // Other UUID versions don't have a clock_seq field.
    return 0;
  }
}

inline constexpr MacAddress Uuid::GetNode() const noexcept
{
  const int version = GetVersion();
  if ((version == 1) || (version == 2))
  {
    // The node field is 48 bits, like a MAC address.
    const uint64_t lowPartNoVariant = detail_Uuid::GetLowPartWithoutVariantBits(m_lowPart);
    return MacAddress(
      uint8_t(lowPartNoVariant >> 40),
      uint8_t(lowPartNoVariant >> 32),
      uint8_t(lowPartNoVariant >> 24),
      uint8_t(lowPartNoVariant >> 16),
      uint8_t(lowPartNoVariant >> 8),
      uint8_t(lowPartNoVariant));
  }
  else
  {
    // Other UUID versions don't have a node field.
    return MacAddress();
  }
}

inline void Uuid::ToString(char* t_szOutString) const noexcept
{
  // The steps here are the opposite of what FromString() does (iterate in reverse order).
  constexpr int byteCount = int(ByteArrayLength());
  constexpr int length = int(CanonicalStringLength());
  uint64_t highPart = m_highPart;
  uint64_t lowPart = m_lowPart;
  int j = 2 * byteCount - 1;
  for (int i = length - 1; i >= 0; --i)
  {
    char& c = t_szOutString[i];
    const char ref = detail_Uuid::kNilUuidCanonicalFormat[i];
    if (ref == '0')
    {
      // Put an hex digit.
      int d;
      if (j < byteCount)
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
      --j;
    }
    else
    {
      // Put the same char.
      c = ref;
    }
  }
}

inline std::string Uuid::ToString() const
{
  constexpr size_t kCanonicalStringLength = CanonicalStringLength();
  std::string result(kCanonicalStringLength, '\0');
  ToString(result.data());
  return result;
}

inline void Uuid::ToByteArray(uint8_t* t_pOutArray) const noexcept
{
  // Low part is always big-endian.
  numberToByteArray(m_lowPart, t_pOutArray + sizeof(uint64_t), Endian::Big);

  // High part is either little- or big-endian, depending on the UUID variant.
  const Endian endian = (GetVariant() == 2) ? Endian::Little : Endian::Big;
  numberToByteArray(m_highPart, t_pOutArray, endian);
}

inline std::vector<uint8_t> Uuid::ToByteArray() const
{
  std::vector<uint8_t> result;
  result.resize(ByteArrayLength());
  ToByteArray(result.data());
  return result;
}

inline Uuid& Uuid::operator=(Uuid&& t_other) noexcept
{
  m_highPart = t_other.m_highPart;
  m_lowPart = t_other.m_lowPart;
  t_other.m_highPart = 0;
  t_other.m_lowPart = 0;
  return *this;
}

inline constexpr bool Uuid::operator==(const Uuid& t_other) const noexcept
{
  return (m_highPart == t_other.m_highPart) && (m_lowPart == t_other.m_lowPart);
}

inline constexpr bool Uuid::operator!=(const Uuid& t_other) const noexcept
{
  return !operator==(t_other);
}

inline constexpr bool Uuid::operator<(const Uuid& t_other) const noexcept
{
  return (m_highPart < t_other.m_highPart) || ((m_highPart == t_other.m_highPart) && (m_lowPart < t_other.m_lowPart));
}

inline namespace literals
{
inline constexpr Uuid operator""_uuid(const char* t_szString, size_t /*t_length*/)
{
  const Uuid uuid = Uuid::FromString(t_szString);
  if ((uuid == Uuid::Nil()) && (strcmp(t_szString, detail_Uuid::kNilUuidCanonicalFormat) != 0))
  {
    // Unrecognized format.
    throw "The UUID uses an unrecognized format. Please use the canonical 8-4-4-4-12 representation.";
  }

  return uuid;
}
}
}
