//!
//! @file   KM/Base64.h
//! @author KanjiMachine
//! @brief  Base64 conversion functions.
//!

#pragma once

#include "Span.h"
#include "StringView.h"

// C++
#include <cstddef>
#include <string>
#include <vector>

namespace km
{
//! @brief Transform a span of bytes into a base64-encoded string.
//! @param t_data The bytes to encode.
//! @return A string containing the base64-encoding of t_data.
std::string toBase64(Span<std::byte const> t_data);

//! @brief Transform a base64-encoded string into a vector of bytes.
//! @param t_data The string to decode.
//! @return A vector containing the result of base64-decoding t_data on success; an empty vector otherwise.
std::vector<std::byte> fromBase64(ConstStringView t_data);
}

#include "Base64.inl"
