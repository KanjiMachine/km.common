//!
//! @file   Decorators.h
//! @author KanjiMachine
//! @brief  Decorators that can be used in a serialization function.
//!

#pragma once

#include "IArchive.h"

// C++
#include <algorithm>
#include <cstdint>

//! Macro that allows to serialize value by using function instead of the default one.
#define KM_SERIALIZE_WITH_FUNCTION(value, function) \
  (::km::serialization::SerializeWithFunction<decltype(value), decltype(&(function))>((value), &(function)))

//! Macro for serializing a numeric value with a minimum value of minValue.
//! For input archives, the value read will be set to minValue if smaller.
#define KM_NUMBER_WITH_MIN(value, minValue) \
  (::km::serialization::NumberWithMinimum<decltype(value)>((value), (minValue)))

//! Macro for serializing a numeric value with a maximum value of maxValue.
//! For input archives, the value read will be set to maxValue if greater.
#define KM_NUMBER_WITH_MAX(value, maxValue) \
  (::km::serialization::NumberWithMaximum<decltype(value)>((value), (maxValue)))

//! Macro for serializing a numeric value that must be limited into range [minValue, maxValue].
//! For input archives, the value read will be clamped into that range.
#define KM_NUMBER_WITH_RANGE(value, minValue, maxValue) \
  (::km::serialization::NumberWithRange<decltype(value)>((value), (minValue), (maxValue)))

namespace km::serialization
{

//! Decorator that allows to serialize an object using a specific serialization function instead of the default one.
template<typename T, typename FunctionType>
class SerializeWithFunction
{
};

//! Implementation of the SerializeWithFunction decorator that uses a member function.
template<typename T>
class SerializeWithFunction<T, bool (T::*)(IArchive&)>
{
public:
  using FunctionType = bool (T::*)(IArchive&);

public:
  SerializeWithFunction(T& t_value, FunctionType t_pFunction);

  bool Serialize(IArchive& t_archive);

private:
  T& m_value;
  FunctionType m_pFunction;
};

//! Implementation of the SerializeWithFunction decorator that uses a free function.
template<typename T>
class SerializeWithFunction<T, bool (*)(IArchive&, T&)>
{
public:
  using FunctionType = bool (*)(IArchive&, T&);

public:
  SerializeWithFunction(T& t_value, FunctionType t_pFunction);

  bool Serialize(IArchive& t_archive);

private:
  T& m_value;
  FunctionType m_pFunction;
};

template<typename T>
class NumberWithMinimum
{
public:
  NumberWithMinimum(T& t_value, T t_minValue);

  bool Serialize(IArchive& t_archive);

private:
  T& m_value;
  T m_minValue;
};

template<typename T>
class NumberWithMaximum
{
public:
  NumberWithMaximum(T& t_value, T t_maxValue);

  bool Serialize(IArchive& t_archive);

private:
  T& m_value;
  T m_maxValue;
};

template<typename T>
class NumberWithRange
{
public:
  NumberWithRange(T& t_value, T t_minValue, T t_maxValue);

  bool Serialize(IArchive& t_archive);

private:
  T& m_value;
  T m_minValue;
  T m_maxValue;
};

template<typename T>
inline SerializeWithFunction<T, bool (T::*)(IArchive&)>::SerializeWithFunction(T& t_value, FunctionType t_pFunction) :
  m_value(t_value),
  m_pFunction(t_pFunction)
{
}

template<typename T>
inline bool SerializeWithFunction<T, bool (T::*)(IArchive&)>::Serialize(IArchive& t_archive)
{
  return m_value.*m_pFunction(t_archive);
}

template<typename T>
inline SerializeWithFunction<T, bool (*)(IArchive&, T&)>::SerializeWithFunction(T& t_value, FunctionType t_pFunction) :
  m_value(t_value),
  m_pFunction(t_pFunction)
{
}

template<typename T>
inline bool SerializeWithFunction<T, bool (*)(IArchive&, T&)>::Serialize(IArchive& t_archive)
{
  return m_pFunction(t_archive, m_value);
}

template<typename T>
inline NumberWithMinimum<T>::NumberWithMinimum(T& t_value, T t_minValue) :
  m_value(t_value),
  m_minValue(t_minValue)
{
}

template<typename T>
inline bool NumberWithMinimum<T>::Serialize(IArchive& t_archive)
{
  KM_REQUIRED(t_archive(m_value));
  if (t_archive.IsInput())
  {
    // m_value cannot be smaller than m_minValue.
    m_value = std::max(m_value, m_minValue);
  }
  return true;
}

template<typename T>
inline NumberWithMaximum<T>::NumberWithMaximum(T& t_value, T t_maxValue) :
  m_value(t_value),
  m_maxValue(t_maxValue)
{
}

template<typename T>
inline bool NumberWithMaximum<T>::Serialize(IArchive& t_archive)
{
  KM_REQUIRED(t_archive(m_value));
  if (t_archive.IsInput())
  {
    // m_value cannot be greater than m_maxValue.
    m_value = std::min(m_value, m_maxValue);
  }
  return true;
}

template<typename T>
inline NumberWithRange<T>::NumberWithRange(T& t_value, T t_minValue, T t_maxValue) :
  m_value(t_value),
  m_minValue(t_minValue),
  m_maxValue(t_maxValue)
{
}

template<typename T>
inline bool NumberWithRange<T>::Serialize(IArchive& t_archive)
{
  KM_REQUIRED(t_archive(m_value));
  if (t_archive.IsInput())
  {
    // m_value must be between m_minValue and m_maxValue.
    m_value = std::clamp(m_value, m_minValue, m_maxValue);
  }
  return true;
}

}
