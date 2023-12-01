//!
//! @file   km/tri_state.inl
//! @author KanjiMachine
//! @brief  3-value logic type.
//!

#pragma once

#include "tri_state.h"

// C++
#include <algorithm>
#include <type_traits>

#include "constexpr_utils.h"

namespace km
{

constexpr tri_state operator!(tri_state t_value) noexcept
{
	using value_type_t = std::underlying_type_t<tri_state>;
	return static_cast<tri_state>(static_cast<value_type_t>(tri_state::true_value) - static_cast<value_type_t>(t_value));
}

constexpr tri_state operator&&(tri_state t_left, tri_state t_right) noexcept
{
	using value_type_t = std::underlying_type_t<tri_state>;
	return static_cast<tri_state>(std::min(static_cast<value_type_t>(t_left), static_cast<value_type_t>(t_right)));
}

constexpr tri_state operator||(tri_state t_left, tri_state t_right) noexcept
{
	using value_type_t = std::underlying_type_t<tri_state>;
	return static_cast<tri_state>(std::max(static_cast<value_type_t>(t_left), static_cast<value_type_t>(t_right)));
}

constexpr tri_state to_tri_state(bool t_value) noexcept
{
	return t_value ? tri_state::true_value : tri_state::false_value;
}

constexpr bool is_true(tri_state t_value) noexcept
{
	return t_value == tri_state::true_value;
}

constexpr bool is_not_true(tri_state t_value) noexcept
{
	return t_value != tri_state::true_value;
}

constexpr bool is_false(tri_state t_value) noexcept
{
	return t_value == tri_state::false_value;
}

constexpr bool is_not_false(tri_state t_value) noexcept
{
	return t_value != tri_state::false_value;
}

constexpr bool is_undetermined(tri_state t_value) noexcept
{
	return t_value == tri_state::undetermined_value;
}

constexpr bool is_not_undetermined(tri_state t_value) noexcept
{
	return t_value != tri_state::undetermined_value;
}

#if !KM_COMMON_DISABLE_COMPILE_TIME_TESTS

// Compile-time tests for the tri_state API.

// is_false
static_assert(is_false(tri_state::false_value), "km::is_false() is not correct.");
static_assert(!is_false(tri_state::true_value), "km::is_false() is not correct.");
static_assert(!is_false(tri_state::undetermined_value), "km::is_false() is not correct.");

// is_not_false
static_assert(!is_not_false(tri_state::false_value), "km::is_not_false() is not correct.");
static_assert(is_not_false(tri_state::true_value), "km::is_not_false() is not correct.");
static_assert(is_not_false(tri_state::undetermined_value), "km::is_not_false() is not correct.");

// is_true
static_assert(!is_true(tri_state::false_value), "km::is_true() is not correct.");
static_assert(is_true(tri_state::true_value), "km::is_true() is not correct.");
static_assert(!is_true(tri_state::undetermined_value), "km::is_true() is not correct.");

// is_not_true
static_assert(is_not_true(tri_state::false_value), "km::is_not_true() is not correct.");
static_assert(!is_not_true(tri_state::true_value), "km::is_not_true() is not correct.");
static_assert(is_not_true(tri_state::undetermined_value), "km::is_not_true() is not correct.");

// is_undetermined
static_assert(!is_undetermined(tri_state::false_value), "km::is_undetermined() is not correct.");
static_assert(!is_undetermined(tri_state::true_value), "km::is_undetermined() is not correct.");
static_assert(is_undetermined(tri_state::undetermined_value), "km::is_undetermined() is not correct.");

// is_not_undetermined
static_assert(is_not_undetermined(tri_state::false_value), "km::is_not_undetermined() is not correct.");
static_assert(is_not_undetermined(tri_state::true_value), "km::is_not_undetermined() is not correct.");
static_assert(!is_not_undetermined(tri_state::undetermined_value), "km::is_not_undetermined() is not correct.");

// to_tri_state
static_assert(is_false(to_tri_state(false)), "km::to_tri_state() is not correct.");
static_assert(is_true(to_tri_state(true)), "km::to_tri_state() is not correct.");

// operator!
static_assert(is_true(!tri_state::false_value), "km::tri_state operator! is not correct.");
static_assert(is_false(!tri_state::true_value), "km::tri_state operator! is not correct.");
static_assert(is_undetermined(!tri_state::undetermined_value), "km::tri_state operator! is not correct.");

// operator&&
static_assert(is_false(tri_state::false_value && tri_state::false_value), "km::tri_state operator&& is not correct.");
static_assert(is_false(tri_state::false_value && tri_state::true_value), "km::tri_state operator&& is not correct.");
static_assert(is_false(tri_state::false_value && tri_state::undetermined_value), "km::tri_state operator&& is not correct.");
static_assert(is_false(tri_state::true_value && tri_state::false_value), "km::tri_state operator&& is not correct.");
static_assert(is_true(tri_state::true_value && tri_state::true_value), "km::tri_state operator&& is not correct.");
static_assert(is_undetermined(tri_state::true_value && tri_state::undetermined_value), "km::tri_state operator&& is not correct.");
static_assert(is_false(tri_state::undetermined_value && tri_state::false_value), "km::tri_state operator&& is not correct.");
static_assert(is_undetermined(tri_state::undetermined_value && tri_state::true_value), "km::tri_state operator&& is not correct.");
static_assert(is_undetermined(tri_state::undetermined_value && tri_state::undetermined_value), "km::tri_state operator&& is not correct.");

// operator||
static_assert(is_false(tri_state::false_value || tri_state::false_value), "km::tri_state operator|| is not correct.");
static_assert(is_true(tri_state::false_value || tri_state::true_value), "km::tri_state operator|| is not correct.");
static_assert(is_undetermined(tri_state::false_value || tri_state::undetermined_value), "km::tri_state operator|| is not correct.");
static_assert(is_true(tri_state::true_value || tri_state::false_value), "km::tri_state operator|| is not correct.");
static_assert(is_true(tri_state::true_value || tri_state::true_value), "km::tri_state operator|| is not correct.");
static_assert(is_true(tri_state::true_value || tri_state::undetermined_value), "km::tri_state operator|| is not correct.");
static_assert(is_undetermined(tri_state::undetermined_value || tri_state::false_value), "km::tri_state operator|| is not correct.");
static_assert(is_true(tri_state::undetermined_value || tri_state::true_value), "km::tri_state operator|| is not correct.");
static_assert(is_undetermined(tri_state::undetermined_value || tri_state::undetermined_value), "km::tri_state operator|| is not correct.");

#endif

}
