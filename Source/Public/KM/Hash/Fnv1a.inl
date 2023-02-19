//!
//! @file   KM/Hash/Fnv1a.inl
//! @author KanjiMachine
//! @brief  Fowler-Noll-Vo hashing algorithm FNV-1a.
//!

#pragma once

#include "Fnv1a.h"

// C++
#include <limits>

namespace km::hash
{
template<typename T, typename E>
constexpr Fnv1a<T, E>::Fnv1a() noexcept :
  m_result{ Basis() }
{
}

template<typename T, typename E>
constexpr typename Fnv1a<T, E>::ValueType Fnv1a<T, E>::Prime() noexcept
{
  constexpr std::size_t kSizeDigits = std::numeric_limits<T>::digits;
  if constexpr (kSizeDigits == 64)
  {
    return 0x100000001B3;
  }
  else if constexpr (kSizeDigits == 32)
  {
    return 0x1000193;
  }
  else
  {
    static_assert(!std::is_same_v<T, T>, "km::hash::Fnv1a::Prime() not implemented for this type.");
  }
}

template<typename T, typename E>
constexpr typename Fnv1a<T, E>::ValueType Fnv1a<T, E>::Basis() noexcept
{
  constexpr std::size_t kSizeDigits = std::numeric_limits<T>::digits;
  if constexpr (kSizeDigits == 64)
  {
    return 0xCBF29CE484222325;
  }
  else if constexpr (kSizeDigits == 32)
  {
    return 0x811C9DC5;
  }
  else
  {
    static_assert(!std::is_same_v<T, T>, "km::hash::Fnv1a::Basis() not implemented for this type.");
  }
}

template<typename T, typename E>
constexpr Fnv1a<T, E>& Fnv1a<T, E>::ProcessBytes(Span<std::byte const> t_bytes) & noexcept
{
  constexpr ValueType kFnvPrime = Prime();
  for (std::byte b : t_bytes)
  {
    m_result ^= ValueType(b);
    m_result *= kFnvPrime;
  }

  return *this;
}

template<typename T, typename E>
constexpr Fnv1a<T, E> Fnv1a<T, E>::ProcessBytes(Span<std::byte const> t_bytes) && noexcept
{
  return ProcessBytes(t_bytes);
}

template<typename T, typename E>
template<typename U, typename>
constexpr Fnv1a<T, E>& Fnv1a<T, E>::ProcessObject(U const& t_object) & noexcept
{
  return ProcessBytes({ reinterpret_cast<std::byte const*>(&t_object), sizeof(U) });
}

template<typename T, typename E>
template<typename U, typename>
constexpr Fnv1a<T, E> Fnv1a<T, E>::ProcessObject(U const& t_object) && noexcept
{
  return ProcessBytes({ reinterpret_cast<std::byte const*>(&t_object), sizeof(U) });
}

template<typename T, typename>
constexpr T fnv1a(Span<std::byte const> t_bytes) noexcept
{
  return Fnv1a<T>{}.ProcessBytes(t_bytes).Finalize();
}

template<typename T, typename U, typename>
constexpr T fnv1a(U const& t_object) noexcept
{
  return Fnv1a<T>{}.ProcessObject(t_object).Finalize();
}
}
