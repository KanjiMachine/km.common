//!
//! @file   KM/Base64.inl
//! @author KanjiMachine
//! @brief  Base64 conversion functions.
//!

#pragma once

#include "Base64.h"

#include "ConstexprUtils.h"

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

inline std::string toBase64(Span<std::byte const> t_data)
{
	// Compute the size of the buffer required for base64 encoding; 4 characters encode 3 bytes.
	std::size_t const encodedSize = ((t_data.GetSize() + 2) / 3) << 2;
	std::string result;
	result.resize(encodedSize, '\0');

	// Convert all the full triplets.
	std::size_t inOffset = 0;
	std::size_t outOffset = 0;
	while (inOffset + 2 < t_data.GetSize())
	{
		std::uint32_t as24bitValue{};
		as24bitValue |= (std::uint32_t(t_data[inOffset++]) << 16);
		as24bitValue |= (std::uint32_t(t_data[inOffset++]) << 8);
		as24bitValue |= std::uint32_t(t_data[inOffset++]);

		result[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 18) & 0x0000003F);
		result[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 12) & 0x0000003F);
		result[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 6) & 0x0000003F);
		result[outOffset++] = detail_km::toBase64Digit(as24bitValue & 0x0000003F);
	}

	// Handle the last incomplete triplet, if present.
	if (inOffset < t_data.GetSize())
	{
		switch (t_data.GetSize() - inOffset)
		{
		case 2:
		{
			// 16 bits encoded into 3 6-bit values plus padding.
			std::uint32_t as24bitValue{};
			as24bitValue |= (std::uint32_t(t_data[inOffset++]) << 16);
			as24bitValue |= (std::uint32_t(t_data[inOffset++]) << 8);

			result[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 18) & 0x0000003F);
			result[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 12) & 0x0000003F);
			result[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 6) & 0x0000003F);
			result[outOffset++] = '=';
			break;
		}

		case 1:
		{
			// 8 bits encoded into 2 6-bit values plus padding.
			std::uint32_t as24bitValue{};
			as24bitValue |= (std::uint32_t(t_data[inOffset++]) << 16);

			result[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 18) & 0x0000003F);
			result[outOffset++] = detail_km::toBase64Digit((as24bitValue >> 12) & 0x0000003F);
			result[outOffset++] = '=';
			result[outOffset++] = '=';
			break;
		}

		default:
			// Algorithm error.
			return {};
		}
	}

	return result;
}

inline std::vector<std::byte> fromBase64(ConstStringView t_data)
{
	// Compute the size of the buffer required for base64 encoding; 4 characters encode 3 bytes.
	if (t_data.IsEmpty() || ((t_data.GetLength() & 3) != 0))
	{
		// Not a valid base64-encoded string.
		return {};
	}

	std::size_t decodedSize = (t_data.GetSize() >> 2) * 3;
	bool hasPadding = false;
	if (t_data[t_data.GetSize() - 1] == '=')
	{
		--decodedSize;
		hasPadding = true;
	}
	if (t_data[t_data.GetSize() - 2] == '=')
	{
		--decodedSize;
		hasPadding = true;
	}
	std::vector<std::byte> result;
	result.resize(decodedSize);

	// Decode all the full triplets.
	std::size_t inOffset = 0;
	std::size_t outOffset = 0;
	std::size_t endInOffset = t_data.GetSize();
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
			int value = detail_km::fromBase64Digit(t_data[inOffset++]);
			if (value < 0)
			{
				// Not a valid base64 digit.
				return {};
			}

			as24bitValue <<= 6;
			as24bitValue |= value;
		}

		result[outOffset++] = std::byte((as24bitValue >> 16) & 0xFF);
		result[outOffset++] = std::byte((as24bitValue >> 8) & 0xFF);
		result[outOffset++] = std::byte(as24bitValue & 0xFF);
	}

	// Handle the last incomplete triplet, if present.
	if (outOffset < result.size())
	{
		switch (result.size() - outOffset)
		{
		case 2:
		{
			// 16 bits encoded into 3 6-bit values plus padding.
			std::uint32_t as24bitValue{};
			for (std::size_t i = 0; i < 3; ++i)
			{
				int value = detail_km::fromBase64Digit(t_data[inOffset++]);
				if (value < 0)
				{
					// Not a valid base64 digit.
					return {};
				}

				as24bitValue <<= 6;
				as24bitValue |= value;
			}
			as24bitValue <<= 6;
			if (as24bitValue & 0xFF0000FF)
			{
				// The least significant 8 bits must be 0.
				return {};
			}

			result[outOffset++] = std::byte((as24bitValue >> 16) & 0xFF);
			result[outOffset++] = std::byte((as24bitValue >> 8) & 0xFF);
			break;
		}

		case 1:
		{
			// 8 bits encoded into 2 6-bit values plus padding.
			std::uint32_t as24bitValue{};
			for (std::size_t i = 0; i < 2; ++i)
			{
				int value = detail_km::fromBase64Digit(t_data[inOffset++]);
				if (value < 0)
				{
					// Not a valid base64 digit.
					return {};
				}

				as24bitValue <<= 6;
				as24bitValue |= value;
			}
			as24bitValue <<= 12;
			if (as24bitValue & 0xFF00FFFF)
			{
				// The least significant 16 bits must be 0.
				return {};
			}

			result[outOffset++] = std::byte((as24bitValue >> 16) & 0xFF);
			break;
		}

		default:
			// Algorithm error.
			return {};
		}
	}

	return result;
}
}
