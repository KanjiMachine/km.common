//!
//! @file   Size.h
//! @author KanjiMachine
//! @brief  Integral types that represent a container's size.
//!

#pragma once

// C++
#include <cstddef>
#include <cstdint>

namespace km::serialization
{

//! A special integral type that is used when serializing a container's size.
//! The amount of space taken by this value is the same as size_t.
//! Archives can handle this information in the way they prefer.
enum class Size : size_t {};

//! A special integral type with the same role as Size, but with the size of uint8_t.
//! Archives can handle this information in the way they prefer.
enum class Size8 : uint8_t {};

//! A special integral type with the same role as Size, but with the size of uint16_t.
//! Archives can handle this information in the way they prefer.
enum class Size16 : uint16_t {};

//! A special integral type with the same role as Size, but with the size of uint32_t.
//! Archives can handle this information in the way they prefer.
enum class Size32 : uint32_t {};

//! A special integral type with the same role as Size, but with the size of uint64_t.
//! Archives can handle this information in the way they prefer.
enum class Size64 : uint64_t {};

}
