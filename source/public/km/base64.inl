//!
//! @file   km/base64.inl
//! @author KanjiMachine
//! @brief  Base64 conversion functions.
//!

#pragma once

#include "base64.h"

// C++
#include <limits>

#include "constexpr_utils.h"
#include "span_utils.h"
#include "string_view_utils.h"

namespace km
{

namespace detail_km
{

constexpr char to_base64_digit(int t_value) noexcept
{
	if (t_value < 26)
	{
		return char('A' + t_value);
	}
	else if (t_value < 52)
	{
		return char('a' + t_value - 26);
	}
	else if (t_value < 62)
	{
		return char('0' + t_value - 52);
	}
	else if (t_value < 63)
	{
		return '+';
	}
	else
	{
		return '/';
	}
}

constexpr int from_base64_digit(char t_value) noexcept
{
	if ((t_value >= 'A') && (t_value <= 'Z'))
	{
		return t_value - 'A';
	}
	else if ((t_value >= 'a') && (t_value <= 'z'))
	{
		return t_value - 'a' + 26;
	}
	else if ((t_value >= '0') && (t_value <= '9'))
	{
		return t_value - '0' + 52;
	}
	else if (t_value == '+')
	{
		return 62;
	}
	else if (t_value == '/')
	{
		return 63;
	}
	else
	{
		return -1;
	}
}

}

constexpr std::size_t base64_encoded_length(span<std::byte const> t_decoded_data) noexcept
{
	// 4 characters encode 3 bytes; the base64-encoded string's length is always a multiple of 4.
	return ((t_decoded_data.get_size() + 2) / 3) << 2;
}

constexpr std::size_t base64_decoded_length(const_string_view t_encoded_data) noexcept
{
	// 4 characters encode 3 bytes.
	if ((t_encoded_data.get_length() & 3) != 0)
	{
		// Not a valid base64-encoded string.
		return std::numeric_limits<std::size_t>::max();
	}

	// An empty string translates to an empty buffer.
	if (t_encoded_data.is_empty())
	{
		return 0;
	}

	// The last 4 characters could be the encoding of less than 3 bytes.
	std::size_t decoded_size = (t_encoded_data.get_size() >> 2) * 3;
	if (t_encoded_data[t_encoded_data.get_size() - 1] == '=')
	{
		--decoded_size;
	}
	if (t_encoded_data[t_encoded_data.get_size() - 2] == '=')
	{
		--decoded_size;
	}

	return decoded_size;
}

inline bool to_base64(span<std::byte const> t_decoded_data, string_view t_encoded_output_data) noexcept
{
	std::size_t const encoded_size = base64_encoded_length(t_decoded_data);
	if (t_encoded_output_data.get_length() < encoded_size)
	{
		// The buffer is not big enough.
		return false;
	}

	// Convert all the full triplets.
	std::size_t in_offset = 0;
	std::size_t out_offset = 0;
	std::size_t const data_size = t_decoded_data.get_size();
	while (in_offset + 2 < data_size)
	{
		std::uint32_t as_24bit_value{};
		as_24bit_value |= (std::uint32_t(t_decoded_data[in_offset++]) << 16);
		as_24bit_value |= (std::uint32_t(t_decoded_data[in_offset++]) << 8);
		as_24bit_value |= std::uint32_t(t_decoded_data[in_offset++]);

		t_encoded_output_data[out_offset++] = detail_km::to_base64_digit((as_24bit_value >> 18) & 0x0000003F);
		t_encoded_output_data[out_offset++] = detail_km::to_base64_digit((as_24bit_value >> 12) & 0x0000003F);
		t_encoded_output_data[out_offset++] = detail_km::to_base64_digit((as_24bit_value >> 6) & 0x0000003F);
		t_encoded_output_data[out_offset++] = detail_km::to_base64_digit(as_24bit_value & 0x0000003F);
	}

	// Handle the last incomplete triplet, if present.
	if (in_offset < data_size)
	{
		switch (data_size - in_offset)
		{
		case 2:
		{
			// 16 bits encoded into 3 6-bit values plus padding.
			std::uint32_t as_24bit_value{};
			as_24bit_value |= (std::uint32_t(t_decoded_data[in_offset++]) << 16);
			as_24bit_value |= (std::uint32_t(t_decoded_data[in_offset++]) << 8);

			t_encoded_output_data[out_offset++] = detail_km::to_base64_digit((as_24bit_value >> 18) & 0x0000003F);
			t_encoded_output_data[out_offset++] = detail_km::to_base64_digit((as_24bit_value >> 12) & 0x0000003F);
			t_encoded_output_data[out_offset++] = detail_km::to_base64_digit((as_24bit_value >> 6) & 0x0000003F);
			t_encoded_output_data[out_offset++] = '=';
			break;
		}

		case 1:
		{
			// 8 bits encoded into 2 6-bit values plus padding.
			std::uint32_t as_24bit_value{};
			as_24bit_value |= (std::uint32_t(t_decoded_data[in_offset++]) << 16);

			t_encoded_output_data[out_offset++] = detail_km::to_base64_digit((as_24bit_value >> 18) & 0x0000003F);
			t_encoded_output_data[out_offset++] = detail_km::to_base64_digit((as_24bit_value >> 12) & 0x0000003F);
			t_encoded_output_data[out_offset++] = '=';
			t_encoded_output_data[out_offset++] = '=';
			break;
		}

		default:
			// Algorithm error.
			return false;
		}
	}

	// Encoding successful.
	return true;
}

inline bool from_base64(const_string_view t_encoded_data, span<std::byte> t_decoded_output_data) noexcept
{
	std::size_t const decoded_length = base64_decoded_length(t_encoded_data);
	if ((decoded_length == std::numeric_limits<std::size_t>::max()) || (t_decoded_output_data.get_size() < decoded_length))
	{
		// The output buffer is not big enough, or the input string is not valid base64-encoded data.
		return false;
	}

	if (!t_encoded_data.is_empty())
	{
		bool const has_padding = (decoded_length % 3) != 0;

		// Decode all the full triplets.
		std::size_t in_offset = 0;
		std::size_t out_offset = 0;
		std::size_t end_in_offset = t_encoded_data.get_size();
		if (has_padding)
		{
			// Process the last 4 chars separately.
			end_in_offset -= 4;
		}
		while (in_offset < end_in_offset)
		{
			std::uint32_t as_24bit_value{};
			for (std::size_t i = 0; i < 4; ++i)
			{
				int value = detail_km::from_base64_digit(t_encoded_data[in_offset++]);
				if (value < 0)
				{
					// Not a valid base64 digit.
					return false;
				}

				as_24bit_value <<= 6;
				as_24bit_value |= value;
			}

			t_decoded_output_data[out_offset++] = std::byte((as_24bit_value >> 16) & 0xFF);
			t_decoded_output_data[out_offset++] = std::byte((as_24bit_value >> 8) & 0xFF);
			t_decoded_output_data[out_offset++] = std::byte(as_24bit_value & 0xFF);
		}

		// Handle the last incomplete triplet, if present.
		if (out_offset < decoded_length)
		{
			switch (decoded_length - out_offset)
			{
			case 2:
			{
				// 16 bits encoded into 3 6-bit values plus padding.
				std::uint32_t as_24bit_value{};
				for (std::size_t i = 0; i < 3; ++i)
				{
					int value = detail_km::from_base64_digit(t_encoded_data[in_offset++]);
					if (value < 0)
					{
						// Not a valid base64 digit.
						return false;
					}

					as_24bit_value <<= 6;
					as_24bit_value |= value;
				}
				as_24bit_value <<= 6;
				if (as_24bit_value & 0xFF0000FF)
				{
					// The least significant 8 bits must be 0.
					return false;
				}

				t_decoded_output_data[out_offset++] = std::byte((as_24bit_value >> 16) & 0xFF);
				t_decoded_output_data[out_offset++] = std::byte((as_24bit_value >> 8) & 0xFF);
				break;
			}

			case 1:
			{
				// 8 bits encoded into 2 6-bit values plus padding.
				std::uint32_t as_24bit_value{};
				for (std::size_t i = 0; i < 2; ++i)
				{
					int value = detail_km::from_base64_digit(t_encoded_data[in_offset++]);
					if (value < 0)
					{
						// Not a valid base64 digit.
						return false;
					}

					as_24bit_value <<= 6;
					as_24bit_value |= value;
				}
				as_24bit_value <<= 12;
				if (as_24bit_value & 0xFF00FFFF)
				{
					// The least significant 16 bits must be 0.
					return false;
				}

				t_decoded_output_data[out_offset++] = std::byte((as_24bit_value >> 16) & 0xFF);
				break;
			}

			default:
				// Algorithm error.
				return false;
			}
		}
	}

	// Decoding successful.
	return true;
}

inline std::optional<std::string> to_base64(span<std::byte const> t_data)
{
	std::string result;
	result.resize(base64_encoded_length(t_data), '\0');
	if (!to_base64(t_data, to_string_view(result)))
	{
		// Encoding failed.
		return std::nullopt;
	}

	return std::make_optional<std::string>(std::move(result));
}

inline std::optional<std::vector<std::byte>> from_base64(const_string_view t_data)
{
	std::size_t const decoded_length = base64_decoded_length(t_data);
	if (decoded_length == std::numeric_limits<std::size_t>::max())
	{
		// Not a valid base64-encoded string.
		return std::nullopt;
	}

	std::vector<std::byte> result;
	result.resize(decoded_length);
	if (!from_base64(t_data, to_span(result)))
	{
		// Decoding failed.
		return std::nullopt;
	}

	return std::make_optional<std::vector<std::byte>>(std::move(result));
}

}
