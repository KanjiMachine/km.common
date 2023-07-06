//!
//! @file   km/span_utils.h
//! @author KanjiMachine
//! @brief  Utility functions for inter-operation with STL containers.
//!

#pragma once

#include "span.h"

// C++
#include <array>
#include <cstddef>
#include <vector>

namespace km
{
//! @brief Create a km::Span from std::vector.
template<typename TElement, typename TAllocator>
Span<TElement> toSpan(std::vector<TElement, TAllocator>& t_vector) noexcept;

//! @brief Create a const km::Span from const std::vector.
template<typename TElement, typename TAllocator>
Span<TElement const> toSpan(std::vector<TElement, TAllocator> const& t_vector) noexcept;

//! @brief Create a const km::Span from std::vector.
template<typename TElement, typename TAllocator>
Span<TElement const> toConstSpan(std::vector<TElement, TAllocator> const& t_vector) noexcept;

//! @brief Create a km::Span from std::array.
template<typename TElement, std::size_t KSize>
constexpr Span<TElement> toSpan(std::array<TElement, KSize>& t_array) noexcept;

//! @brief Create a const km::Span from const std::array.
template<typename TElement, std::size_t KSize>
constexpr Span<TElement const> toSpan(std::array<TElement, KSize> const& t_array) noexcept;

//! @brief Create a const km::Span from std::array.
template<typename TElement, std::size_t KSize>
constexpr Span<TElement const> toConstSpan(std::array<TElement, KSize> const& t_array) noexcept;
}

#include "span_utils.inl"
