//!
//! @file   KM/SpanUtils.h
//! @author KanjiMachine
//! @brief  Utility functions for inter-operation with STL containers.
//!

#pragma once

#include "Span.h"

// C++
#include <array>
#include <cstddef>
#include <vector>

namespace km
{
//! @brief Create a km::Span from std::vector.
template<typename TElement, typename TAllocator>
Span<TElement> toSpan(std::vector<TElement, TAllocator>& t_vector);

//! @brief Create a const km::Span from std::vector.
template<typename TElement, typename TAllocator>
Span<TElement const> toSpan(const std::vector<TElement, TAllocator>& t_vector);

//! @brief Create a km::Span from std::array.
template<typename TElement, std::size_t KSize>
Span<TElement> toSpan(std::array<TElement, KSize>& t_array);

//! @brief Create a const km::Span from std::array.
template<typename TElement, std::size_t KSize>
Span<TElement const> toSpan(const std::array<TElement, KSize>& t_array);
}

#include "SpanUtils.inl"
