//!
//! @file   km/hash/common.h
//! @author KanjiMachine
//! @brief  Common logic shared by hash function implementations.
//!

#pragma once

//! @brief Namespace hosting constexpr hashing classes and functions.
namespace km::hash
{

//! @brief Tag type that selects hashing of an object's object representation.
struct object_tag {};

//! @brief Tag constant for hashing an object's object representation.
inline constexpr object_tag object;

}
