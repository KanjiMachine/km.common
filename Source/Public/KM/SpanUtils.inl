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
Span<TElement> ToSpan(std::vector<TElement, TAllocator>& t_vector)
{
  if (t_vector.empty())
  {
    return {};
  }

  return { &t_vector.front(), t_vector.size() };
}

template<typename TElement, typename TAllocator>
Span<TElement const> ToSpan(const std::vector<TElement, TAllocator>& t_vector)
{
  if (t_vector.empty())
  {
    return {};
  }

  return { &t_vector.front(), t_vector.size() };
}

template<typename TElement, std::size_t KSize>
Span<TElement> ToSpan(std::array<TElement, KSize>& t_array)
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
Span<TElement const> ToSpan(const std::array<TElement, KSize>& t_array)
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
}
