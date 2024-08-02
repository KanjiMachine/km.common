//!
//! \file   km/span_utils.h
//! \author KanjiMachine
//! \brief  Utility functions for inter-operation with STL containers.
//!

#pragma once

// C++
#include <array>
#include <cstddef>
#include <vector>

#include "span.h"

namespace km
{

//! \brief Create a km::span from std::vector.
template<typename T, typename Allocator>
span<T> to_span(std::vector<T, Allocator>& t_vector) noexcept;

//! \brief Create a const km::span from const std::vector.
template<typename T, typename Allocator>
span<T const> to_span(std::vector<T, Allocator> const& t_vector) noexcept;

//! \brief Create a const km::span from std::vector.
template<typename T, typename Allocator>
span<T const> to_const_span(std::vector<T, Allocator> const& t_vector) noexcept;

//! \brief Create a km::span from std::array.
template<typename T, std::size_t Size>
constexpr span<T> to_span(std::array<T, Size>& t_array) noexcept;

//! \brief Create a const km::span from const std::array.
template<typename T, std::size_t Size>
constexpr span<T const> to_span(std::array<T, Size> const& t_array) noexcept;

//! \brief Create a const km::span from std::array.
template<typename T, std::size_t Size>
constexpr span<T const> to_const_span(std::array<T, Size> const& t_array) noexcept;

}

#include "span_utils.inl"
