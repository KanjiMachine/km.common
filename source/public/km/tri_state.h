//!
//! \file   km/tri_state.h
//! \author KanjiMachine
//! \brief  3-value logic type.
//!

#pragma once

namespace km
{

//! \brief Type that can hold 3 possible values (true, false and undetermined).
enum class tri_state : unsigned char
{
	false_value        = 0, //!< False state (F).
	true_value         = 2, //!< True state (T).
	undetermined_value = 1  //!< Undetermined state (U).
};

//! \brief Logical NOT operator for tri-state values.
//! \details The following truth table applies:
//! F -> T
//! T -> F
//! U -> U
//! \param t_value The operand.
constexpr tri_state operator!(tri_state t_value) noexcept;

//! \brief Logical AND operator for tri-state values.
//! \details The following truth table applies:
//!   F T U
//! F F F F
//! T F T U
//! U F U U
//! \param t_left The left operand.
//! \param t_right The right operand.
constexpr tri_state operator&&(tri_state t_left, tri_state t_right) noexcept;

//! \brief Logical OR operator for tri-state values.
//! \details The following truth table applies:
//!   F T U
//! F F T U
//! T T T T
//! U U T U
//! \param t_left The left operand.
//! \param t_right The right operand.
constexpr tri_state operator||(tri_state t_left, tri_state t_right) noexcept;

//! \brief Convert a bool value to a tri-state value.
//! \return tri_state::true_value if t_value is true, tri_state::false_value otherwise.
constexpr tri_state to_tri_state(bool t_value) noexcept;

//! \brief Check if a tri-state value is true.
//! \param t_value The value to check.
//! \return true if t_value == tri_state::true_value; false otherwise.
constexpr bool is_true(tri_state t_value) noexcept;

//! \brief Check if a tri-state value is not true.
//! \param t_value The value to check.
//! \return true if t_value != tri_state::true_value; false otherwise.
constexpr bool is_not_true(tri_state t_value) noexcept;

//! \brief Check if a tri-state value is false.
//! \param t_value The value to check.
//! \return true if t_value == tri_state::false_value; false otherwise.
constexpr bool is_false(tri_state t_value) noexcept;

//! \brief Check if a tri-state value is not false.
//! \param t_value The value to check.
//! \return true if t_value != tri_state::false_value; false otherwise.
constexpr bool is_not_false(tri_state t_value) noexcept;

//! \brief Check if a tri-state value is undetermined.
//! \param t_value The value to check.
//! \return true if t_value == tri_state::undetermined_value; false otherwise.
constexpr bool is_undetermined(tri_state t_value) noexcept;

//! \brief Check if a tri-state value is not undetermined.
//! \param t_value The value to check.
//! \return true if t_value != tri_state::undetermined_value; false otherwise.
constexpr bool is_not_undetermined(tri_state t_value) noexcept;

}

#include "tri_state.inl"
