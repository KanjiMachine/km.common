//!
//! \file   km/uuid.inl
//! \author KanjiMachine
//! \brief  Universally unique identifier (UUID).
//!

#pragma once

#include "uuid.h"

// C++
#include <array>
#include <random>
#include <utility>

#include "constexpr_utils.h"
#include "endian.h"
#include "number_utils.h"
#include "span_utils.h"
#include "string_view_utils.h"

namespace km
{

namespace detail_uuid
{

//! \brief The canonical string representation of the nil UUID.
//! \warning The format of this string is very important, as it determines the length of the string representation
//! supported by the uuid class API, as well as the parsing logic in uuid::from_string() and uuid::to_string().
constexpr char nil_uuid_canonical_format[] = "00000000-0000-0000-0000-000000000000";

//! \brief Bit mask that extracts the bits that specify the UUID version, from its high part.
constexpr std::uint64_t high_part_version_mask = 0x000000000000F000ull;

//! \brief Bit shift for the UUID version value.
constexpr int high_part_version_shift = 12;

//! \brief Bit mask that extracts the bits that specify the UUID variant, from its low part.
constexpr std::uint64_t low_part_variant_mask = 0xE000000000000000ull;

//! \brief Bit shift for the UUID variant value.
constexpr int low_part_variant_shift = 61;

//! \brief Bit mask used to check for UUID variant 0.
constexpr std::uint64_t variant0_mask = 0b100;

//! \brief Value used to check for UUID variant 0, after applying the mask.
constexpr std::uint64_t variant0_value = 0b000;

//! \brief Bit mask used to check for UUID variant 1.
constexpr std::uint64_t variant1_mask = 0b110;

//! \brief Value used to check for UUID variant 1, after applying the mask.
constexpr std::uint64_t variant1_value = 0b100;

//! \brief Bit mask used to check for UUID variant 2.
constexpr std::uint64_t variant2_mask = 0b111;

//! \brief Value used to check for UUID variant 2, after applying the mask.
constexpr std::uint64_t variant2_value = 0b110;

//! \brief Filter out the bits used for the variant field.
constexpr std::uint64_t get_low_part_without_variant_bits(std::uint64_t t_low_part) noexcept
{
	// Different variant values use different amount of bits.
	// We determine which mask to use and then mask the specified bits from t_low_part.
	std::uint64_t const n = (t_low_part & low_part_variant_mask) >> low_part_variant_shift;
	std::uint64_t variant_mask = 0;
	if ((n & variant0_mask) == variant0_value)
	{
		// Variant 0.
		variant_mask = variant0_mask;
	}
	else if ((n & variant1_mask) == variant1_value)
	{
		// Variant 1.
		variant_mask = variant1_mask;
	}
	else if ((n & variant2_mask) == variant2_value)
	{
		// Variant 2.
		variant_mask = variant2_mask;
	}
	return t_low_part & ~(variant_mask << low_part_variant_shift);
}

//! \brief Seed sequence used to seed the random number generator used by uuid::random().
//! \details The idea comes from this article: https://probablydance.com/2016/12/29/random_seed_seq-a-small-utility-to-properly-seed-random-number-generators-in-c/.
class random_seed_sequence
{
public:
	using result_type = std::random_device::result_type;

public:
	//! \return The seed sequence instance.
	static random_seed_sequence& get_instance()
	{
		static thread_local random_seed_sequence s_sequence;
		return s_sequence;
	}

	//! See the SeedSequence named requirement.
	template<typename Iterator>
	void generate(Iterator t_begin, Iterator t_end)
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

constexpr uuid::uuid() noexcept :
	uuid{ UINT64_C(0), UINT64_C(0) }
{
}

constexpr uuid::uuid(uuid&& t_other) noexcept :
	m_high_part{ exchange(t_other.m_high_part, UINT64_C(0)) },
	m_low_part{ exchange(t_other.m_low_part, UINT64_C(0)) }
{
}

constexpr uuid::uuid(std::uint64_t t_high_part, std::uint64_t t_low_part) noexcept :
	m_high_part{ t_high_part },
	m_low_part{ t_low_part }
{
}

constexpr std::size_t uuid::canonical_string_length() noexcept
{
	return strlen(detail_uuid::nil_uuid_canonical_format);
}

constexpr std::size_t uuid::byte_array_length() noexcept
{
	return sizeof(m_high_part) + sizeof(m_low_part);
}

constexpr uuid uuid::nil() noexcept
{
	return {};
}

inline std::optional<uuid> uuid::from_string(const_string_view t_string) noexcept
{
	std::optional<uuid> result{ std::in_place };
	if (from_string(t_string, *result))
	{
		return result;
	}
	return std::nullopt;
}

constexpr bool uuid::from_string(const_string_view t_string, uuid& t_out) noexcept
{
	// Check that the string view has the correct size.
	constexpr std::size_t length = canonical_string_length();
	if (t_string.get_length() != length)
	{
		return false;
	}

	// The content of nil_uuid_canonical_format drives the parsing logic.
	constexpr std::size_t byte_count = byte_array_length();
	std::uint64_t high_part = 0;
	std::uint64_t low_part = 0;
	std::size_t j = 0;
	for (std::size_t i = 0; i < length; ++i)
	{
		char const c = t_string[i];
		char const ref = detail_uuid::nil_uuid_canonical_format[i];
		if (ref == '0')
		{
			// Parse an hex digit.
			int const value = hex_digit_to_int(c);
			if (value < 0)
			{
				// Invalid hex digit.
				return false;
			}

			if (j < byte_count)
			{
				// High part digit.
				high_part <<= 4;
				high_part |= uint64_t(value);
			}
			else
			{
				// Low part digit.
				low_part <<= 4;
				low_part |= uint64_t(value);
			}

			++j;
		}
		else
		{
			// Parse the same char.
			if (c != ref)
			{
				return false;
			}
		}
	}

	if (j != (2 * byte_count))
	{
		// This should never happen; it means that the reference string has an incorrect format (it must contain exactly 2*byte_count '0's).
		return false;
	}

	t_out.m_high_part = high_part;
	t_out.m_low_part = low_part;
	return true;
}

inline std::optional<uuid> uuid::from_byte_array(span<std::byte const> t_bytes) noexcept
{
	std::optional<uuid> result{ std::in_place };
	if (from_byte_array(t_bytes, *result))
	{
		return result;
	}
	return std::nullopt;
}

inline bool uuid::from_byte_array(span<std::byte const> t_bytes, uuid& t_out) noexcept
{
	static_assert(CHAR_BIT == 8, "km::uuid::from_byte_array() assumes 8-bit bytes, but a byte on the target platform has a different size.");

#if KM_NUMBER_TO_BYTES_NO_BUFFER_CHECK
	// Check that the span is big enough to contain a valid representation.
	constexpr std::size_t size = byte_array_length();
	if (t_bytes.get_size() < size)
	{
		return false;
	}
#endif

	std::byte const* in = t_bytes.get_data();
	std::byte const* const end = in + t_bytes.get_size();

	// Low part is always big-endian.
	std::uint64_t low_part;
	in = bytes_to_number<endian::big>(low_part, in, end);
	if (in == nullptr)
	{
		return false;
	}

	// High part is either little- or big-endian, depending on the UUID variant.
	std::uint64_t const n = (low_part & detail_uuid::low_part_variant_mask) >> detail_uuid::low_part_variant_shift;
	endian const high_part_endian = ((n & detail_uuid::variant2_mask) == detail_uuid::variant2_value) ? endian::little : endian::big;
	std::uint64_t high_part;
	in = bytes_to_number(high_part, in, end, high_part_endian);
	if (in == nullptr)
	{
		return false;
	}

	t_out.m_high_part = high_part;
	t_out.m_low_part = low_part;
	return true;
}

inline uuid uuid::random()
{
	// Generate two 64-bit random numbers. Mask out the bits that have a special meaning.
	static thread_local std::mt19937_64 s_generator(detail_uuid::random_seed_sequence::get_instance());
	std::uint64_t high_part = s_generator();
	std::uint64_t low_part = s_generator();

	// The UUID version must be 4.
	constexpr std::uint64_t high_part_version_mask_inverted = ~detail_uuid::high_part_version_mask;
	high_part &= high_part_version_mask_inverted;
	high_part |= (4 << detail_uuid::high_part_version_shift);

	// The UUID variant must be 1.
	constexpr std::uint64_t low_part_variant1_mask_inverted = ~(detail_uuid::variant1_mask << detail_uuid::low_part_variant_shift);
	constexpr std::uint64_t low_part_variant1_value = (detail_uuid::variant1_value << detail_uuid::low_part_variant_shift);
	low_part &= low_part_variant1_mask_inverted;
	low_part |= low_part_variant1_value;

	return { high_part, low_part };
}

constexpr bool uuid::is_random() const noexcept
{
	return (4 == get_version()) && (1 == get_variant());
}

constexpr int uuid::get_version() const noexcept
{
	return (m_high_part & detail_uuid::high_part_version_mask) >> detail_uuid::high_part_version_shift;
}

constexpr int uuid::get_variant() const noexcept
{
	std::uint64_t const n = (m_low_part & detail_uuid::low_part_variant_mask) >> detail_uuid::low_part_variant_shift;
	if ((n & detail_uuid::variant0_mask) == detail_uuid::variant0_value)
	{
		// Variant 0.
		return 0;
	}
	else if ((n & detail_uuid::variant1_mask) == detail_uuid::variant1_value)
	{
		// Variant 1.
		return 1;
	}
	else if ((n & detail_uuid::variant2_mask) == detail_uuid::variant2_value)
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
constexpr uuid::time uuid::get_time() const noexcept
{
	int const version = get_version();
	if ((version == 1) || (version == 2))
	{
		// The time field is 60 bits (the lower 32 bits are all 0 for version 2).
		std::uint64_t const high_part_without_version = m_high_part & ~detail_uuid::high_part_version_mask;
		std::uint64_t const time_low = (version == 1) ? ((high_part_without_version >> 32) & 0xFFFFFFFF) : 0;
		std::uint64_t const time_mid = (high_part_without_version >> 16) & 0xFFFF;
		// time_hi is actually a 12-bit value.
		std::uint64_t const time_hi = high_part_without_version & 0xFFFF;
		// time is actually a signed 60-bit value, so we need to transform it into a proper 64-bit signed integer.
		std::int64_t const time_units = from_signed_with_bits<60>(std::int64_t(time_low | (time_mid << 32) | (time_hi << 48)));
		// UUID times are counted since midnight 1582/10/15.
		constexpr time uuid_epoch(1582, 10, 15);
		return time::from_units(time_units) + uuid_epoch;
	}
	else
	{
		// Other UUID versions don't have a time field.
		return {};
	}
}
#endif

constexpr int uuid::get_clock_sequence() const noexcept
{
	int const version = get_version();
	if ((version == 1) || (version == 2))
	{
		// The clock_seq field is 13-14 bits (5-6 bits in version 2).
		std::uint64_t const low_part_without_variant = detail_uuid::get_low_part_without_variant_bits(m_low_part);
		std::uint64_t const clock_seq_hi = (low_part_without_variant >> 56) & 0xFF;
		std::uint64_t const clock_seq_low = (low_part_without_variant >> 48) & 0xFF;
		return int(clock_seq_low | (clock_seq_hi << 8));
	}
	else
	{
		// Other UUID versions don't have a clock_seq field.
		return 0;
	}
}

constexpr mac_address uuid::get_node() const noexcept
{
	int const version = get_version();
	if ((version == 1) || (version == 2))
	{
		// The node field is 48 bits, like a MAC address.
		std::uint64_t const low_part_without_variant = detail_uuid::get_low_part_without_variant_bits(m_low_part);
		return mac_address{
			std::uint8_t(low_part_without_variant >> 40),
			std::uint8_t(low_part_without_variant >> 32),
			std::uint8_t(low_part_without_variant >> 24),
			std::uint8_t(low_part_without_variant >> 16),
			std::uint8_t(low_part_without_variant >> 8),
			std::uint8_t(low_part_without_variant)
		};
	}
	else
	{
		// Other UUID versions don't have a node field.
		return {};
	}
}

constexpr bool uuid::to_string(string_view t_string) const noexcept
{
	// Check that the string buffer is big enough.
	constexpr std::size_t length = canonical_string_length();
	if (t_string.get_length() < length)
	{
		return false;
	}

	// The steps here are the opposite of what from_string() does (iterate in reverse order).
	constexpr std::size_t byte_count = byte_array_length();
	std::uint64_t high_part = m_high_part;
	std::uint64_t low_part = m_low_part;
	std::size_t j = 2 * byte_count;
	for (std::size_t i = length; i-- > 0;)
	{
		char& c = t_string[i];
		char const ref = detail_uuid::nil_uuid_canonical_format[i];
		if (ref == '0')
		{
			// Put an hex digit.
			--j;
			int d{};
			if (j < byte_count)
			{
				// High part digit.
				d = high_part & 0xF;
				high_part >>= 4;
			}
			else
			{
				// Low part digit.
				d = low_part & 0xF;
				low_part >>= 4;
			}
			c = hex_digit_to_char(d);
		}
		else
		{
			// Put the same char.
			c = ref;
		}
	}

	if (j != 0)
	{
		// This should never happen; it means that the reference string has an incorrect format (it must contain exactly 2*byte_count '0's).
		return false;
	}

	return true;
}

inline std::string uuid::to_string() const
{
	constexpr std::size_t length = canonical_string_length();
	// Using brace initialization would pick the std::initializer_list constructor, which has different semantics.
	std::string result(length, '\0');
	if (!to_string(to_string_view(result)))
	{
		return {};
	}

	return result;
}

inline bool uuid::to_byte_array(span<std::byte> t_bytes) const noexcept
{
	static_assert(CHAR_BIT == 8, "km::uuid::to_byte_array() assumes 8-bit bytes, but a byte on the target platform has a different size.");

#if KM_NUMBER_TO_BYTES_NO_BUFFER_CHECK
	// Check that the span is big enough to contain a valid representation.
	constexpr std::size_t size = byte_array_length();
	if (t_bytes.get_size() < size)
	{
		return false;
	}
#endif

	std::byte* out = t_bytes.get_data();
	std::byte* const end = out + t_bytes.get_size();

	// Low part is always big-endian.
	out = number_to_bytes<endian::big>(m_low_part, out, end);
	if (out == nullptr)
	{
		return false;
	}

	// High part is either little- or big-endian, depending on the UUID variant.
	endian const high_part_endian = (get_variant() == 2) ? endian::little : endian::big;
	out = number_to_bytes(m_high_part, out, end, high_part_endian);

	return out != nullptr;
}

inline std::vector<std::byte> uuid::to_byte_array() const
{
	std::vector<std::byte> result;
	result.resize(byte_array_length());
	to_byte_array(to_span(result));
	return result;
}

inline void uuid::swap(uuid& t_other) noexcept
{
	using std::swap;
	swap(m_high_part, t_other.m_high_part);
	swap(m_low_part, t_other.m_low_part);
}

template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>*>
constexpr void uuid::hash(Hash& t_hash) const noexcept
{
	hashing::process(t_hash, hashing::object, m_high_part);
	hashing::process(t_hash, hashing::object, m_low_part);
}

constexpr uuid& uuid::operator=(uuid t_other) noexcept
{
	m_high_part = t_other.m_high_part;
	m_low_part = t_other.m_low_part;
	return *this;
}

constexpr bool uuid::operator==(uuid t_other) const noexcept
{
	return (m_high_part == t_other.m_high_part) && (m_low_part == t_other.m_low_part);
}

constexpr bool uuid::operator!=(uuid t_other) const noexcept
{
	return !operator==(t_other);
}

constexpr bool uuid::operator<(uuid t_other) const noexcept
{
	return (m_high_part < t_other.m_high_part) || ((m_high_part == t_other.m_high_part) && (m_low_part < t_other.m_low_part));
}

constexpr bool uuid::operator<=(uuid t_other) const noexcept
{
	return (m_high_part < t_other.m_high_part) || ((m_high_part == t_other.m_high_part) && (m_low_part <= t_other.m_low_part));
}

constexpr bool uuid::operator>(uuid t_other) const noexcept
{
	return !operator<=(t_other);
}

constexpr bool uuid::operator>=(uuid t_other) const noexcept
{
	return !operator<(t_other);
}

inline void swap(uuid& t_left, uuid& t_right) noexcept
{
	t_left.swap(t_right);
}

inline namespace literals
{

constexpr uuid operator""_uuid(char const* t_string, std::size_t t_length)
{
	uuid value;
	if (uuid::from_string(to_string_view(t_string), value))
	{
		return value;
	}
	// Unrecognized format.
	throw "The UUID uses an unrecognized format. Please use the canonical 8-4-4-4-12 representation.";
}

}

}
