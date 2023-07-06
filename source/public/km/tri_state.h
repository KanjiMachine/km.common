//!
//! @file   km/tri_state.h
//! @author KanjiMachine
//! @brief  Type for 3-value logic.
//!

#pragma once

namespace km
{
//! Type that can hold 3 possible values (true, false and undetermined).
enum class TriState : unsigned char
{
  False        = 0, //!< False state (F).
  True         = 2, //!< True state (T).
  Undetermined = 1  //!< Undetermined state (U).
};

//! Logical NOT operator for TriState values.
//! The following table applies:
//! F -> T
//! T -> F
//! U -> U
constexpr TriState operator!(TriState t_value) noexcept;

//! Logical AND operator for TriState values.
//! The following table applies:
//!   F T U
//! F F F F
//! T F T U
//! U F U U
constexpr TriState operator&&(TriState t_left, TriState t_right) noexcept;

//! Logical OR operator for TriState values.
//! The following table applies:
//!   F T U
//! F F T U
//! T T T T
//! U U T U
constexpr TriState operator||(TriState t_left, TriState t_right) noexcept;

//! Converts a bool value to a TriState value.
//! @return TriState::True if t_value is true, TriState::False otherwise.
constexpr TriState AsTriState(bool t_value) noexcept;

//! @return t_value == TriState::True.
constexpr bool IsTrue(TriState t_value) noexcept;

//! @return t_value != TriState::True.
constexpr bool IsNotTrue(TriState t_value) noexcept;

//! @return t_value == TriState::False.
constexpr bool IsFalse(TriState t_value) noexcept;

//! @return t_value != TriState::False.
constexpr bool IsNotFalse(TriState t_value) noexcept;

//! @return t_value == TriState::Undetermined.
constexpr bool IsUndetermined(TriState t_value) noexcept;

//! @return t_value != TriState::Undetermined.
constexpr bool IsNotUndetermined(TriState t_value) noexcept;
}

#include "tri_state.inl"
