//!
//! @file   km/math_utils.inl
//! @author KanjiMachine
//! @brief  Generic math-related utility functions.
//!

#pragma once

#include "math_utils.h"

#include "platform.h"

// C++
#include <limits>

namespace km
{
template<typename T, typename>
constexpr T sumNoOverflow(T t_a, T t_b)
{
#if KM_COMPILER_GNU
	// Use compiler intrinsics.
	T result;
	if (__builtin_add_overflow(t_a, t_b, &result))
	{
		// Overflow/underflow occurred.
		if constexpr (std::is_unsigned_v<T>)
		{
			// With unsigned it's always overflow.
			return std::numeric_limits<T>::max();
}
		else
		{
			return (t_b >= 0) ? std::numeric_limits<T>::max() : std::numeric_limits<T>::min();
		}
}
	return result;
#else
	// Generic version (the compiler might not optimize it).
	if constexpr (std::is_unsigned_v<T>)
	{
		// Unsigned overflow is well-defined.
		T const result = t_a + t_b;
		return (result < t_a) ? std::numeric_limits<T>::max() : result;
	}
	else
	{
		// Signed overflow/underflow is UB, so we must detect it in advance.
		if (t_b >= 0)
		{
			if ((std::numeric_limits<T>::max() - t_b) < t_a)
			{
				return std::numeric_limits<T>::max();
			}
			else
			{
				return t_a + t_b;
			}
		}
		else
		{
			if ((std::numeric_limits<T>::min() - t_b) > t_a)
			{
				return std::numeric_limits<T>::min();
			}
			else
			{
				return t_a + t_b;
			}
		}
	}
#endif
}

static_assert(sumNoOverflow<unsigned>(1, 2) == unsigned(3), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<unsigned>((std::numeric_limits<unsigned>::max() / 2) + 1, std::numeric_limits<unsigned>::max() / 2) == std::numeric_limits<unsigned>::max(), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<unsigned>((std::numeric_limits<unsigned>::max() / 2) + 1, (std::numeric_limits<unsigned>::max() / 2) + 1) == std::numeric_limits<unsigned>::max(), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<unsigned>(std::numeric_limits<unsigned>::max(), std::numeric_limits<unsigned>::max()) == std::numeric_limits<unsigned>::max(), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<signed>(1, 2) == signed(3), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<signed>(1, -2) == signed(-1), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<signed>((std::numeric_limits<signed>::max() / 2) + 1, std::numeric_limits<signed>::max() / 2) == std::numeric_limits<signed>::max(), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<signed>((std::numeric_limits<signed>::max() / 2) + 1, (std::numeric_limits<signed>::max() / 2) + 1) == std::numeric_limits<signed>::max(), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<signed>(std::numeric_limits<signed>::max(), std::numeric_limits<signed>::max()) == std::numeric_limits<signed>::max(), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<signed>(std::numeric_limits<signed>::min() / 2, std::numeric_limits<signed>::min() / 2) == std::numeric_limits<signed>::min(), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<signed>((std::numeric_limits<signed>::min() / 2) - 1, std::numeric_limits<signed>::min() / 2) == std::numeric_limits<signed>::min(), "Wrong implementation for km::sumNoOverflow().");
static_assert(sumNoOverflow<signed>(std::numeric_limits<signed>::min(), std::numeric_limits<signed>::min()) == std::numeric_limits<signed>::min(), "Wrong implementation for km::sumNoOverflow().");

template<typename T, typename>
constexpr T diffNoOverflow(T t_a, T t_b)
{
#if KM_COMPILER_GNU
	// Use compiler intrinsics.
	T result;
	if (__builtin_sub_overflow(t_a, t_b, &result))
	{
		// Overflow/underflow occurred.
		if constexpr (std::is_unsigned_v<T>)
		{
			// With unsigned it's always underflow.
			return std::numeric_limits<T>::min();
		}
		else
		{
			return (t_b >= 0) ? std::numeric_limits<T>::min() : std::numeric_limits<T>::max();
		}
	}
	return result;
#else
	if constexpr (std::is_unsigned_v<T>)
	{
		// Unsigned underflow is well-defined.
		T const result = t_a - t_b;
		return (result > t_a) ? std::numeric_limits<T>::min() : result;
	}
	else
	{
		// Signed overflow/underflow is UB, so we must detect it in advance.
		if (t_b >= 0)
		{
			if ((std::numeric_limits<T>::min() + t_b) > t_a)
			{
				return std::numeric_limits<T>::min();
			}
			else
			{
				return t_a - t_b;
			}
		}
		else
		{
			if ((std::numeric_limits<T>::max() + t_b) < t_a)
			{
				return std::numeric_limits<T>::max();
			}
			else
			{
				return t_a - t_b;
			}
		}
	}
#endif
}

static_assert(diffNoOverflow<unsigned>(3, 1) == unsigned(2), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<unsigned>(1, 1) == unsigned(0), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<unsigned>(0, 1) == unsigned(0), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<unsigned>(0, std::numeric_limits<unsigned>::max()) == unsigned(0), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<signed>(1, 2) == signed(-1), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<signed>(1, -2) == signed(3), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<signed>(std::numeric_limits<signed>::min() + 1, 1) == std::numeric_limits<signed>::min(), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<signed>(std::numeric_limits<signed>::min(), 1) == std::numeric_limits<signed>::min(), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<signed>(std::numeric_limits<signed>::min(), std::numeric_limits<signed>::max()) == std::numeric_limits<signed>::min(), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<signed>(std::numeric_limits<signed>::max() - 1, -1) == std::numeric_limits<signed>::max(), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<signed>(std::numeric_limits<signed>::max(), -1) == std::numeric_limits<signed>::max(), "Wrong implementation for km::diffNoOverflow().");
static_assert(diffNoOverflow<signed>(std::numeric_limits<signed>::max(), std::numeric_limits<signed>::min()) == std::numeric_limits<signed>::max(), "Wrong implementation for km::diffNoOverflow().");

template<typename T, typename>
constexpr T rotl(T t_value, unsigned int t_count) noexcept
{
	constexpr unsigned int kMask = (std::numeric_limits<T>::digits - 1);
	t_count &= kMask;
	return (t_value << t_count) | (t_value >> ((-t_count) & kMask));
}
}
