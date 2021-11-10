#pragma once

#include "IArchive.h"

// C++
#include <vector>

namespace km::serialization
{

//! Serialization function for std::vector<T>.
template<typename T>
bool serialize(IArchive& t_archive, std::vector<T>& t_value)
{
  size_t size = t_value.size();
  KM_REQUIRED(t_archive(size, "Size"));
  if (t_archive.IsInput())
  {
    t_value.resize(size);
  }

  for (T& item : t_value)
  {
    KM_REQUIRED(t_archive(item, "Item"));
  }

  return true;
}

}
// namespace km::serialization
