//!
//! @file   km/span_utils.inl
//! @author KanjiMachine
//! @brief  Utility functions for inter-operation with STL containers.
//!

#pragma once

#include "span_utils.h"

namespace km
{
template<typename TElement, typename TAllocator>
Span<TElement> toSpan(std::vector<TElement, TAllocator>& t_vector) noexcept
{
  if (t_vector.empty())
  {
    return {};
  }

  return { &t_vector.front(), t_vector.size() };
}

template<typename TElement, typename TAllocator>
Span<TElement const> toSpan(std::vector<TElement, TAllocator> const& t_vector) noexcept
{
  if (t_vector.empty())
  {
    return {};
  }

  return { &t_vector.front(), t_vector.size() };
}

template<typename TElement, typename TAllocator>
Span<TElement const> toConstSpan(std::vector<TElement, TAllocator> const& t_vector) noexcept
{
  return toSpan(t_vector);
}

template<typename TElement, std::size_t KSize>
constexpr Span<TElement> toSpan(std::array<TElement, KSize>& t_array) noexcept
{
  if constexpr (KSize > 0)
  {
    return { &t_array.front(), KSize };
  }
  else
  {
    return {};
  }
}

template<typename TElement, std::size_t KSize>
constexpr Span<TElement const> toSpan(std::array<TElement, KSize> const& t_array) noexcept
{
  if constexpr (KSize > 0)
  {
    return { &t_array.front(), KSize };
  }
  else
  {
    return {};
  }
}

template<typename TElement, std::size_t KSize>
constexpr Span<TElement const> toConstSpan(std::array<TElement, KSize> const& t_array) noexcept
{
  return toSpan(t_array);
}
}
