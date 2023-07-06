//!
//! @file   km/base64.inl
//! @author KanjiMachine
//! @brief  Base64 conversion functions.
//!

#pragma once

#include "base64.h"

#include "constexpr_utils.h"
#include "span_utils.h"
#include "string_view_utils.h"

// C++
#include <limits>

namespace km
{
namespace detail_km
{
constexpr char toBase64Digit(int t_value) noexcept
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

constexpr int fromBase64Digit(char t_value) noexcept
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

constexpr std::size_t base64EncodedLength(Span<std::byte const> t_decodedData) noexcept
{
	// 4 characters encode 3 bytes; the base64-encoded string's length is always a multiple of 4.
	return ((t_decodedData.GetSize() + 2) / 3) << 2;
}

constexpr std::size_t base64DecodedLength(ConstStringView t_encodedData) noexcept
{
	// 4 characters encode 3 bytes.
	if ((t_encodedData.GetLength() & 3) != 0)
	{
		// Not a valid base64-encoded string.
		return std::numeric_limits<std::size_t>::max();
	}

	// An empty string translates to an empty buffer.
	if (t_encodedData.IsEmpty())
	{
		return 0;
	}

	// The last 4 characters could be the encoding of less than 3 bytes.
	std::size_t decodedSize = (t_encodedData.GetSize() >> 2) * 3;
	if (t_encodedData[t_encodedData.GetSize() - 1] == '=')
	{
		--decodedSize;
	}
	if (t_encodedData[t_encodedData.GetSize() - 2] == '=')
	{
		--decodedSize;
	}

	return decodedSize;
}

inline bool toBase64(Span<std::byte const> t_decodedData, StringView t_encodedOutputData) noexcept
{
	std::size_t const encodedSize = base64EncodedLength(t_decodedData);
	if (t_encodedOutputData.GetLength() < encodedSize)
	{
		// The buffer is not big enough.
		return false;
	}

	// Convert all the full triplets.
	std::size_t inOffset = 0;
	std::size_t outOffset = 0;
	std::size_t const dataSize = t_decodedData.GetSize();
	while (inOffset + 2 < dataSize)
	{
		std::uint32_t as24bitValue{};
		as24bitValue |= (std::uint32_t(t_decodedData[inOffset++]) << 16);
		as24bitValue |= (std::uint32_t(t_decodedData[inOffset++]) << 8);
		as24bitValue |= std::uint32_t(t_decodedData[inOffset++]);

		t_encodedOutputData[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 18) & 0x0000003F);
		t_encodedOutputData[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 12) & 0x0000003F);
		t_encodedOutputData[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 6) & 0x0000003F);
		t_encodedOutputData[outOffset++] = detail_km::toBase64Digit(as24bitValue & 0x0000003F);
	}

	// Handle the last incomplete triplet, if present.
	if (inOffset < dataSize)
	{
		switch (dataSize - inOffset)
		{
		case 2:
		{
			// 16 bits encoded into 3 6-bit values plus padding.
			std::uint32_t as24bitValue{};
			as24bitValue |= (std::uint32_t(t_decodedData[inOffset++]) << 16);
			as24bitValue |= (std::uint32_t(t_decodedData[inOffset++]) << 8);

			t_encodedOutputData[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 18) & 0x0000003F);
			t_encodedOutputData[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 12) & 0x0000003F);
			t_encodedOutputData[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 6) & 0x0000003F);
			t_encodedOutputData[outOffset++] = '=';
			break;
		}

		case 1:
		{
			// 8 bits encoded into 2 6-bit values plus padding.
			std::uint32_t as24bitValue{};
			as24bitValue |= (std::uint32_t(t_decodedData[inOffset++]) << 16);

			t_encodedOutputData[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 18) & 0x0000003F);
			t_encodedOutputData[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 12) & 0x0000003F);
			t_encodedOutputData[outOffset++] = '=';
			t_encodedOutputData[outOffset++] = '=';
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

inline bool fromBase64(ConstStringView t_encodedData, Span<std::byte> t_decodedOutputData) noexcept
{
	std::size_t const decodedLength = base64DecodedLength(t_encodedData);
	if ((decodedLength == std::numeric_limits<std::size_t>::max()) || (t_decodedOutputData.GetSize() < decodedLength))
	{
		// The output buffer is not big enough, or the input string is not valid base64-encoded data.
		return false;
	}

	if (!t_encodedData.IsEmpty())
	{
		bool const hasPadding = (decodedLength % 3) != 0;

		// Decode all the full triplets.
		std::size_t inOffset = 0;
		std::size_t outOffset = 0;
		std::size_t endInOffset = t_encodedData.GetSize();
		if (hasPadding)
		{
			// Process the last 4 chars separately.
			endInOffset -= 4;
		}
		while (inOffset < endInOffset)
		{
			std::uint32_t as24bitValue{};
			for (std::size_t i = 0; i < 4; ++i)
			{
				int value = detail_km::fromBase64Digit(t_encodedData[inOffset++]);
				if (value < 0)
				{
					// Not a valid base64 digit.
					return false;
				}

				as24bitValue <<= 6;
				as24bitValue |= value;
			}

			t_decodedOutputData[outOffset++] = std::byte((as24bitValue >> 16) & 0xFF);
			t_decodedOutputData[outOffset++] = std::byte((as24bitValue >> 8) & 0xFF);
			t_decodedOutputData[outOffset++] = std::byte(as24bitValue & 0xFF);
		}

		// Handle the last incomplete triplet, if present.
		if (outOffset < decodedLength)
		{
			switch (decodedLength - outOffset)
			{
			case 2:
			{
				// 16 bits encoded into 3 6-bit values plus padding.
				std::uint32_t as24bitValue{};
				for (std::size_t i = 0; i < 3; ++i)
				{
					int value = detail_km::fromBase64Digit(t_encodedData[inOffset++]);
					if (value < 0)
					{
						// Not a valid base64 digit.
						return false;
					}

					as24bitValue <<= 6;
					as24bitValue |= value;
				}
				as24bitValue <<= 6;
				if (as24bitValue & 0xFF0000FF)
				{
					// The least significant 8 bits must be 0.
					return false;
				}

				t_decodedOutputData[outOffset++] = std::byte((as24bitValue >> 16) & 0xFF);
				t_decodedOutputData[outOffset++] = std::byte((as24bitValue >> 8) & 0xFF);
				break;
			}

			case 1:
			{
				// 8 bits encoded into 2 6-bit values plus padding.
				std::uint32_t as24bitValue{};
				for (std::size_t i = 0; i < 2; ++i)
				{
					int value = detail_km::fromBase64Digit(t_encodedData[inOffset++]);
					if (value < 0)
					{
						// Not a valid base64 digit.
						return false;
					}

					as24bitValue <<= 6;
					as24bitValue |= value;
				}
				as24bitValue <<= 12;
				if (as24bitValue & 0xFF00FFFF)
				{
					// The least significant 16 bits must be 0.
					return false;
				}

				t_decodedOutputData[outOffset++] = std::byte((as24bitValue >> 16) & 0xFF);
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

inline std::optional<std::string> toBase64(Span<std::byte const> t_data)
{
	std::string result;
	result.resize(base64EncodedLength(t_data), '\0');
	if (!toBase64(t_data, toStringView(result)))
	{
		// Encoding failed.
		return std::nullopt;
	}

	return std::make_optional<std::string>(std::move(result));
}

inline std::optional<std::vector<std::byte>> fromBase64(ConstStringView t_data)
{
	std::size_t const decodedLength = base64DecodedLength(t_data);
	if (decodedLength == std::numeric_limits<std::size_t>::max())
	{
		// Not a valid base64-encoded string.
		return std::nullopt;
	}

	std::vector<std::byte> result;
	result.resize(decodedLength);
	if (!fromBase64(t_data, toSpan(result)))
	{
		// Decoding failed.
		return std::nullopt;
	}

	return std::make_optional<std::vector<std::byte>>(std::move(result));
}
}
