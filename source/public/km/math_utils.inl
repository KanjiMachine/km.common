//!
//! \file   km/math_utils.inl
//! \author KanjiMachine
//! \brief  Generic math-related utility functions.
//!

#pragma once

#include "math_utils.h"

// C++
#include <limits>

#include "platform.h"

namespace km
{

template<typename T, std::enable_if_t<traits::is_non_bool_integral_v<T>>*>
constexpr T sum_no_overflow(T t_a, T t_b)
{
#if KM_COMPILER_GNU
	// Use compiler intrinsics.
	T result{};
	if (__builtin_add_overflow(t_a, t_b, &result))
	{
		// Overflow/underflow occurred.
		if constexpr (std::is_unsigned_v<T>)
		{
			// With unsigned it's always overflow.
			result = std::numeric_limits<T>::max();
		}
		else
		{
			result = (t_b >= 0) ? std::numeric_limits<T>::max() : std::numeric_limits<T>::min();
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

template<typename T, std::enable_if_t<traits::is_non_bool_integral_v<T>>*>
constexpr T diff_no_overflow(T t_a, T t_b)
{
#if KM_COMPILER_GNU
	// Use compiler intrinsics.
	T result{};
	if (__builtin_sub_overflow(t_a, t_b, &result))
	{
		// Overflow/underflow occurred.
		if constexpr (std::is_unsigned_v<T>)
		{
			// With unsigned it's always underflow.
			result = std::numeric_limits<T>::min();
		}
		else
		{
			result = (t_b >= 0) ? std::numeric_limits<T>::min() : std::numeric_limits<T>::max();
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

template<typename T, std::enable_if_t<traits::is_non_bool_integral_v<T>>*>
constexpr T div_floor(T t_a, T t_b)
{
	return (t_a / t_b) - ((t_a % t_b) < 0);
}

template<typename T, std::enable_if_t<traits::is_non_bool_integral_v<T>>*>
constexpr T div_ceil(T t_a, T t_b)
{
	return (t_a / t_b) + ((t_a % t_b) > 0);
}

template<typename T, std::enable_if_t<std::is_integral_v<T>>*>
constexpr T euclidean_div(T t_a, T t_b) noexcept
{
	return div_floor(t_a, t_b);
}

template<typename T, std::enable_if_t<std::is_integral_v<T>>*>
constexpr T euclidean_mod(T t_a, T t_b) noexcept
{
	return (t_a % t_b) + (t_b * ((t_a % t_b) < 0));
}

template<typename T, std::enable_if_t<traits::is_non_bool_unsigned_v<T>>*>
constexpr T rotl(T t_value, unsigned int t_count) noexcept
{
	constexpr unsigned int mask = (std::numeric_limits<T>::digits - 1);
	t_count &= mask;
	return (t_value << t_count) | (t_value >> ((-t_count) & mask));
}

template<typename T, size_t Size>
constexpr std::remove_cv_t<T> array_sum(T (&t_array)[Size]) noexcept
{
	std::remove_cv_t<T> total{};
	for (std::size_t i = 0; i < Size; ++i)
	{
		total += t_array[i];
	}
	return total;
}

template<typename T, std::size_t Size>
constexpr std::remove_cv_t<T> array_min(T(&t_array)[Size]) noexcept
{
	std::remove_cv_t<T> current_min = t_array[0];
	for (std::size_t i = 1; i < Size; ++i)
	{
		std::remove_cv_t<T> const current = t_array[i];
		if (current_min > current)
		{
			current_min = current;
		}
	}
	return current_min;
}

template<typename T, std::size_t Size>
constexpr std::remove_cv_t<T> array_max(T(&t_array)[Size]) noexcept
{
	std::remove_cv_t<T> current_max = t_array[0];
	for (std::size_t i = 1; i < Size; ++i)
	{
		std::remove_cv_t<T> const current = t_array[i];
		if (current_max < current)
		{
			current_max = current;
		}
	}
	return current_max;
}

template<typename T, std::enable_if_t<std::is_unsigned_v<T>>*>
constexpr bool is_power_of_2(T t_value) noexcept
{
	return (t_value != 0) && ((t_value & (t_value - 1)) == 0);
}

template<typename T, std::enable_if_t<std::is_unsigned_v<T>>*>
constexpr T log_floor(T t_base, T t_value)
{
	return static_cast<T>(t_value > 1) * ((t_value < t_base) ? 0 : (1 + log_floor(t_base, div_floor(t_value, t_base))));
}

template<typename T, std::enable_if_t<std::is_unsigned_v<T>>*>
constexpr T log_ceil(T t_base, T t_value)
{
	return static_cast<T>(t_value > 1) * ((t_value < t_base) ? 1 : (1 + log_ceil(t_base, div_ceil(t_value, t_base))));
}

#if !KM_COMMON_DISABLE_COMPILE_TIME_TESTS

// sum_no_overflow()
static_assert(sum_no_overflow<unsigned>(1, 2) == unsigned(3), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<unsigned>((std::numeric_limits<unsigned>::max() / 2) + 1, std::numeric_limits<unsigned>::max() / 2) == std::numeric_limits<unsigned>::max(), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<unsigned>((std::numeric_limits<unsigned>::max() / 2) + 1, (std::numeric_limits<unsigned>::max() / 2) + 1) == std::numeric_limits<unsigned>::max(), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<unsigned>(std::numeric_limits<unsigned>::max(), std::numeric_limits<unsigned>::max()) == std::numeric_limits<unsigned>::max(), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<signed>(1, 2) == signed(3), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<signed>(1, -2) == signed(-1), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<signed>((std::numeric_limits<signed>::max() / 2) + 1, std::numeric_limits<signed>::max() / 2) == std::numeric_limits<signed>::max(), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<signed>((std::numeric_limits<signed>::max() / 2) + 1, (std::numeric_limits<signed>::max() / 2) + 1) == std::numeric_limits<signed>::max(), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<signed>(std::numeric_limits<signed>::max(), std::numeric_limits<signed>::max()) == std::numeric_limits<signed>::max(), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<signed>(std::numeric_limits<signed>::min() / 2, std::numeric_limits<signed>::min() / 2) == std::numeric_limits<signed>::min(), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<signed>((std::numeric_limits<signed>::min() / 2) - 1, std::numeric_limits<signed>::min() / 2) == std::numeric_limits<signed>::min(), "Wrong implementation for km::sum_no_overflow().");
static_assert(sum_no_overflow<signed>(std::numeric_limits<signed>::min(), std::numeric_limits<signed>::min()) == std::numeric_limits<signed>::min(), "Wrong implementation for km::sum_no_overflow().");

// diff_no_overflow()
static_assert(diff_no_overflow<unsigned>(3, 1) == unsigned(2), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<unsigned>(1, 1) == unsigned(0), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<unsigned>(0, 1) == unsigned(0), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<unsigned>(0, std::numeric_limits<unsigned>::max()) == unsigned(0), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<signed>(1, 2) == signed(-1), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<signed>(1, -2) == signed(3), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<signed>(std::numeric_limits<signed>::min() + 1, 1) == std::numeric_limits<signed>::min(), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<signed>(std::numeric_limits<signed>::min(), 1) == std::numeric_limits<signed>::min(), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<signed>(std::numeric_limits<signed>::min(), std::numeric_limits<signed>::max()) == std::numeric_limits<signed>::min(), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<signed>(std::numeric_limits<signed>::max() - 1, -1) == std::numeric_limits<signed>::max(), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<signed>(std::numeric_limits<signed>::max(), -1) == std::numeric_limits<signed>::max(), "Wrong implementation for km::diff_no_overflow().");
static_assert(diff_no_overflow<signed>(std::numeric_limits<signed>::max(), std::numeric_limits<signed>::min()) == std::numeric_limits<signed>::max(), "Wrong implementation for km::diff_no_overflow().");

// log_floor()
static_assert(log_floor(10u, 1u) == 0);
static_assert(log_floor(10u, 2u) == 0);
static_assert(log_floor(10u, 9u) == 0);
static_assert(log_floor(10u, 10u) == 1);
static_assert(log_floor(10u, 11u) == 1);
static_assert(log_floor(10u, 99u) == 1);
static_assert(log_floor(10u, 100u) == 2);
static_assert(log_floor(10u, 101u) == 2);
static_assert(log_floor(10u, 999u) == 2);
static_assert(log_floor(10u, 1000u) == 3);
static_assert(log_floor(10u, 1001u) == 3);

// log_ceil()
static_assert(log_ceil(10u, 1u) == 0);
static_assert(log_ceil(10u, 2u) == 1);
static_assert(log_ceil(10u, 9u) == 1);
static_assert(log_ceil(10u, 10u) == 1);
static_assert(log_ceil(10u, 11u) == 2);
static_assert(log_ceil(10u, 99u) == 2);
static_assert(log_ceil(10u, 100u) == 2);
static_assert(log_ceil(10u, 101u) == 3);
static_assert(log_ceil(10u, 999u) == 3);
static_assert(log_ceil(10u, 1000u) == 3);
static_assert(log_ceil(10u, 1001u) == 4);

#endif

}
