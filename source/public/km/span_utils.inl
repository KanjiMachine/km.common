//!
//! @file   km/span_utils.inl
//! @author KanjiMachine
//! @brief  Utility functions for inter-operation with STL containers.
//!

#pragma once

#include "span_utils.h"

namespace km
{

template<typename T, typename Allocator>
span<T> to_span(std::vector<T, Allocator>& t_vector) noexcept
{
	if (t_vector.empty())
	{
		return {};
	}

	return { &t_vector.front(), t_vector.size() };
}

template<typename T, typename Allocator>
span<T const> to_span(std::vector<T, Allocator> const& t_vector) noexcept
{
	if (t_vector.empty())
	{
		return {};
	}

	return { &t_vector.front(), t_vector.size() };
}

template<typename T, typename Allocator>
span<T const> to_const_span(std::vector<T, Allocator> const& t_vector) noexcept
{
	return to_span(t_vector);
}

template<typename T, std::size_t Size>
constexpr span<T> to_span(std::array<T, Size>& t_array) noexcept
{
	if constexpr (Size > 0)
	{
		return { &t_array.front(), Size };
	}
	else
	{
		return {};
	}
}

template<typename T, std::size_t Size>
constexpr span<T const> to_span(std::array<T, Size> const& t_array) noexcept
{
	if constexpr (Size > 0)
	{
		return { &t_array.front(), Size };
	}
	else
	{
		return {};
	}
}

template<typename T, std::size_t Size>
constexpr span<T const> to_const_span(std::array<T, Size> const& t_array) noexcept
{
	return to_span(t_array);
}

}
