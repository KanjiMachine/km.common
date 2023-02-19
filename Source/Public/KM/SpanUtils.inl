//!
//! @file   KM/SpanUtils.inl
//! @author KanjiMachine
//! @brief  Utility functions for inter-operation with STL containers.
//!

#pragma once

#include "SpanUtils.h"

namespace km
{
template<typename TElement, typename TAllocator>
Span<TElement> toSpan(std::vector<TElement, TAllocator>& t_vector)
{
  if (t_vector.empty())
  {
    return {};
  }

  return { &t_vector.front(), t_vector.size() };
}

template<typename TElement, typename TAllocator>
Span<TElement const> toSpan(std::vector<TElement, TAllocator> const& t_vector)
{
  if (t_vector.empty())
  {
    return {};
  }

  return { &t_vector.front(), t_vector.size() };
}

template<typename TElement, typename TAllocator>
Span<TElement const> toConstSpan(std::vector<TElement, TAllocator> const& t_vector)
{
  return toSpan(t_vector);
}

template<typename TElement, std::size_t KSize>
constexpr Span<TElement> toSpan(std::array<TElement, KSize>& t_array)
{
  if constexpr (KSize > 0)
  {
    return { &t_array.front(), KSize };
  }
  else
  {
    return { nullptr, 0 };
  }
}

template<typename TElement, std::size_t KSize>
constexpr Span<TElement const> toSpan(std::array<TElement, KSize> const& t_array)
{
  if constexpr (KSize > 0)
  {
    return { &t_array.front(), KSize };
  }
  else
  {
    return { nullptr, 0 };
  }
}

template<typename TElement, std::size_t KSize>
constexpr Span<TElement const> toConstSpan(std::array<TElement, KSize> const& t_array)
{
  return toSpan(t_array);
}
}
