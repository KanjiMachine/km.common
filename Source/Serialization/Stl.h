//!
//! @file   Stl.h
//! @author KanjiMachine
//! @brief  Serialization functions for STL types.
//!

#pragma once

#include "IArchive.h"
#include "Size.h"

// C++
#include <array>
#include <vector>

namespace km::serialization
{

//! Serialization function for std::vector<T, Allocator>.
template<typename T, typename Allocator>
bool serialize(IArchive& t_archive, std::vector<T, Allocator>& t_value)
{
  Size size{ t_value.size() };
  KM_REQUIRED(t_archive(size, "Size"));
  if (t_archive.IsInput())
  {
    t_value.resize(size_t(size));
  }

  for (T& item : t_value)
  {
    KM_REQUIRED(t_archive(item, "Item"));
  }

  return true;
}

//! Serialization function for std::array<T, ArraySize>.
template<typename T, size_t ArraySize>
bool serialize(IArchive& t_archive, std::array<T, ArraySize>& t_value)
{
  Size size{ ArraySize };
  KM_REQUIRED(t_archive(size, "Size"));
  if (t_archive.IsInput() && (size_t(size) != ArraySize))
  {
    // std::array has a fixed size and must match.
    return false;
  }

  for (T& item : t_value)
  {
    KM_REQUIRED(t_archive(item, "Item"));
  }

  return true;
}

}
