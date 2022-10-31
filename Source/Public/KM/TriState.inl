//!
//! @file   KM/TriState.inl
//! @author KanjiMachine
//! @brief  Type for 3-value logic.
//!

#pragma once

#include "ConstexprUtils.h"

// C++
#include <algorithm>
#include <type_traits>

namespace km
{
inline constexpr TriState operator!(TriState t_value) noexcept
{
  using ValueType = std::underlying_type_t<TriState>;
  return TriState(ValueType(TriState::True) - ValueType(t_value));
}

inline constexpr TriState operator&&(TriState t_left, TriState t_right) noexcept
{
  using ValueType = std::underlying_type_t<TriState>;
  return TriState(std::min(ValueType(t_left), ValueType(t_right)));
}

inline constexpr TriState operator||(TriState t_left, TriState t_right) noexcept
{
  using ValueType = std::underlying_type_t<TriState>;
  return TriState(std::max(ValueType(t_left), ValueType(t_right)));
}

inline constexpr TriState AsTriState(bool t_value) noexcept
{
  return t_value ? TriState::True : TriState::False;
}

inline constexpr bool IsTrue(TriState t_value) noexcept
{
  return t_value == TriState::True;
}

inline constexpr bool IsNotTrue(TriState t_value) noexcept
{
  return t_value != TriState::True;
}

inline constexpr bool IsFalse(TriState t_value) noexcept
{
  return t_value == TriState::False;
}

inline constexpr bool IsNotFalse(TriState t_value) noexcept
{
  return t_value != TriState::False;
}

inline constexpr bool IsUndetermined(TriState t_value) noexcept
{
  return t_value == TriState::Undetermined;
}

inline constexpr bool IsNotUndetermined(TriState t_value) noexcept
{
  return t_value != TriState::Undetermined;
}

// Compile-time tests for the TriState API.

// IsFalse
static_assert(IsFalse(TriState::False), "IsFalse is not correct.");
static_assert(!IsFalse(TriState::True), "IsFalse is not correct.");
static_assert(!IsFalse(TriState::Undetermined), "IsFalse is not correct.");

// IsNotFalse
static_assert(!IsNotFalse(TriState::False), "IsNotFalse is not correct.");
static_assert(IsNotFalse(TriState::True), "IsNotFalse is not correct.");
static_assert(IsNotFalse(TriState::Undetermined), "IsNotFalse is not correct.");

// IsTrue
static_assert(!IsTrue(TriState::False), "IsTrue is not correct.");
static_assert(IsTrue(TriState::True), "IsTrue is not correct.");
static_assert(!IsTrue(TriState::Undetermined), "IsTrue is not correct.");

// IsNotTrue
static_assert(IsNotTrue(TriState::False), "IsNotTrue is not correct.");
static_assert(!IsNotTrue(TriState::True), "IsNotTrue is not correct.");
static_assert(IsNotTrue(TriState::Undetermined), "IsNotTrue is not correct.");

// IsUndetermined
static_assert(!IsUndetermined(TriState::False), "IsUndetermined is not correct.");
static_assert(!IsUndetermined(TriState::True), "IsUndetermined is not correct.");
static_assert(IsUndetermined(TriState::Undetermined), "IsUndetermined is not correct.");

// IsNotUndetermined
static_assert(IsNotUndetermined(TriState::False), "IsNotUndetermined is not correct.");
static_assert(IsNotUndetermined(TriState::True), "IsNotUndetermined is not correct.");
static_assert(!IsNotUndetermined(TriState::Undetermined), "IsNotUndetermined is not correct.");

// AsTriState
static_assert(IsFalse(AsTriState(false)), "AsTriState is not correct.");
static_assert(IsTrue(AsTriState(true)), "AsTriState is not correct.");

// operator!
static_assert(IsTrue(!TriState::False), "TriState operator! is not correct.");
static_assert(IsFalse(!TriState::True), "TriState operator! is not correct.");
static_assert(IsUndetermined(!TriState::Undetermined), "TriState operator! is not correct.");

// operator&&
static_assert(IsFalse(TriState::False && TriState::False), "TriState operator&& is not correct.");
static_assert(IsFalse(TriState::False && TriState::True), "TriState operator&& is not correct.");
static_assert(IsFalse(TriState::False && TriState::Undetermined), "TriState operator&& is not correct.");
static_assert(IsFalse(TriState::True && TriState::False), "TriState operator&& is not correct.");
static_assert(IsTrue(TriState::True && TriState::True), "TriState operator&& is not correct.");
static_assert(IsUndetermined(TriState::True && TriState::Undetermined), "TriState operator&& is not correct.");
static_assert(IsFalse(TriState::Undetermined && TriState::False), "TriState operator&& is not correct.");
static_assert(IsUndetermined(TriState::Undetermined && TriState::True), "TriState operator&& is not correct.");
static_assert(IsUndetermined(TriState::Undetermined && TriState::Undetermined), "TriState operator&& is not correct.");

// operator||
static_assert(IsFalse(TriState::False || TriState::False), "TriState operator|| is not correct.");
static_assert(IsTrue(TriState::False || TriState::True), "TriState operator|| is not correct.");
static_assert(IsUndetermined(TriState::False || TriState::Undetermined), "TriState operator|| is not correct.");
static_assert(IsTrue(TriState::True || TriState::False), "TriState operator|| is not correct.");
static_assert(IsTrue(TriState::True || TriState::True), "TriState operator|| is not correct.");
static_assert(IsTrue(TriState::True || TriState::Undetermined), "TriState operator|| is not correct.");
static_assert(IsUndetermined(TriState::Undetermined || TriState::False), "TriState operator|| is not correct.");
static_assert(IsTrue(TriState::Undetermined || TriState::True), "TriState operator|| is not correct.");
static_assert(IsUndetermined(TriState::Undetermined || TriState::Undetermined), "TriState operator|| is not correct.");
}
