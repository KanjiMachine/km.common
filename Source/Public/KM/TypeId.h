//!
//! @file   KM/TypeId.h
//! @author KanjiMachine
//! @brief  Type identifier.
//!

#pragma once

#include "Platform.h"

// C++
#include <cstdint>
#include <functional>

#if !KM_HAS_UINT64
#error km::TypeId requires 64-bit integer type std::uint64_t, but the target platform doesn't define it.
#endif

#define KM_TYPEID(type) (::km::TypeId::Of<type>())
#define KM_CVRTYPEID(type) (::km::CvrTypeId::Of<type>())

namespace km
{
class TypeId
{
public:
  using ValueType = std::uint64_t;

public:
  template<typename T>
  static constexpr TypeId Of();
  static constexpr TypeId FromString(char const* t_szValue);

public:
  constexpr TypeId();

  constexpr bool IsValid() const { return m_value != 0; }
  template<typename T>
  constexpr bool Is() const { return (*this) == Of<T>(); }
  constexpr ValueType GetValue() const { return m_value; }
  constexpr operator ValueType() const { return GetValue(); }

  constexpr bool operator==(TypeId t_other) const { return m_value == t_other.m_value; }
  constexpr bool operator!=(TypeId t_other) const { return m_value != t_other.m_value; }

private:
  template<typename T>
  static constexpr ValueType ValueOf();

private:
  constexpr TypeId(ValueType t_value);

private:
  ValueType m_value;
};

class CvrTypeId
{
public:
  template<typename T>
  static constexpr CvrTypeId Of();

  static constexpr CvrTypeId From(TypeId t_typeId);

public:
  constexpr CvrTypeId();
  constexpr CvrTypeId(TypeId t_typeId, bool t_isConst, bool t_isVolatile, bool t_isReference, bool t_isRValueReference);

  constexpr bool IsValid() const { return m_typeId.IsValid(); }
  template<typename T>
  constexpr bool Is() const { return (*this) == Of<T>(); }
  constexpr TypeId GetUnqualifiedTypeId() const { return m_typeId; }
  constexpr bool IsConst() const { return m_isConst; }
  constexpr bool IsVolatile() const { return m_isVolatile; }
  constexpr bool IsReference() const { return m_isReference; }
  constexpr bool IsLValueReference() const { return m_isReference && !m_isRValueReference; }
  constexpr bool IsRValueReference() const { return m_isRValueReference; } // m_isRValueReference implies m_isReference.
  constexpr bool IsCvrQualified() const;
  constexpr bool IsPure() const { return !IsCvrQualified(); }
  //! @return true if this is the same as cvrTypeId without cvr qualifiers and can be converted to cvrTypeId without the need of const_cast<>, false otherwise.
  constexpr bool IsCvrConvertibleTo(CvrTypeId t_cvrTypeId) const;
  template<typename T>
  constexpr bool IsCvrConvertibleTo() const;

  constexpr CvrTypeId AddConst() const;
  constexpr CvrTypeId RemoveConst() const;

  constexpr CvrTypeId AddVolatile() const;
  constexpr CvrTypeId RemoveVolatile() const;

  constexpr bool operator==(CvrTypeId const& t_other) const;
  constexpr bool operator!=(CvrTypeId const& t_other) const { return !(*this == t_other); }

private:
  TypeId m_typeId;
  bool m_isConst : 1;
  bool m_isVolatile : 1;
  bool m_isReference : 1;
  bool m_isRValueReference : 1;
};

namespace detail_TypeId
{
constexpr std::uint64_t strhash(char const* t_szString)
{
  std::uint64_t result = 0x811c9dc5;
  while (*t_szString != '\0')
  {
    result ^= *t_szString;
    result *= 16777619;
    ++t_szString;
  }
  return result;
}
}

constexpr TypeId::TypeId() :
  m_value{}
{}

constexpr TypeId::TypeId(ValueType t_value) :
  m_value{ t_value }
{}

template<typename T>
constexpr TypeId TypeId::Of()
{
  // Cvr qualifiers are discarded.
  return { ValueOf<std::remove_cv_t<std::remove_reference_t<T>>>() };
}

template<typename T>
constexpr TypeId::ValueType TypeId::ValueOf()
{
#ifdef _MSC_VER
  return detail::strhash(__FUNCSIG__);
#else
  return detail::strhash(__PRETTY_FUNCTION__);
#endif
}

constexpr TypeId TypeId::FromString(char const* t_szValue)
{
  return { detail_TypeId::strhash(t_szValue) };
}

constexpr CvrTypeId::CvrTypeId() :
  m_typeId(),
  m_isConst(false),
  m_isVolatile(false),
  m_isReference(false),
  m_isRValueReference(false)
{}

constexpr CvrTypeId::CvrTypeId(TypeId t_typeId, bool t_isConst, bool t_isVolatile, bool t_isReference, bool t_isRValueReference) :
  m_typeId(t_typeId),
  m_isConst(t_isConst),
  m_isVolatile(t_isVolatile),
  m_isReference(t_isReference || t_isRValueReference),
  m_isRValueReference(t_isRValueReference)
{}

template<typename T>
constexpr CvrTypeId CvrTypeId::Of()
{
  return {
    TypeId::Of<T>(),
    std::is_const_v<std::remove_reference_t<T>>,
    std::is_volatile_v<std::remove_reference_t<T>>,
    std::is_reference_v<T>,
    std::is_rvalue_reference_v<T>
  };
}

constexpr CvrTypeId CvrTypeId::From(TypeId t_typeId)
{
  return { t_typeId, false, false, false, false };
}

constexpr bool CvrTypeId::IsCvrQualified() const
{
  return m_isConst || m_isVolatile || m_isReference;
}

constexpr bool CvrTypeId::IsCvrConvertibleTo(CvrTypeId t_cvrTypeId) const
{
  if (m_typeId != t_cvrTypeId.m_typeId)
  {
    // Different types.
    return false;
  }

  if (m_isConst && !t_cvrTypeId.m_isConst)
  {
    // const_cast<> required.
    return false;
  }

  if (m_isVolatile && !t_cvrTypeId.m_isVolatile)
  {
    // const_cast<> required.
    return false;
  }

  return true;
}

template<typename T>
constexpr bool CvrTypeId::IsCvrConvertibleTo() const
{
  constexpr CvrTypeId kCvrTypeId = Of<T>();
  return IsCvrConvertibleTo(kCvrTypeId);
}

constexpr CvrTypeId CvrTypeId::AddConst() const
{
  return { m_typeId, true, m_isVolatile, m_isReference, m_isRValueReference };
}

constexpr CvrTypeId CvrTypeId::RemoveConst() const
{
  return { m_typeId, false, m_isVolatile, m_isReference, m_isRValueReference };
}

constexpr CvrTypeId CvrTypeId::AddVolatile() const
{
  return { m_typeId, m_isConst, true, m_isReference, m_isRValueReference };
}

constexpr CvrTypeId CvrTypeId::RemoveVolatile() const
{
  return { m_typeId, m_isConst, false, m_isReference, m_isRValueReference };
}

constexpr bool CvrTypeId::operator==(CvrTypeId const& t_other) const
{
  return
    (m_typeId == t_other.m_typeId) &&
    (m_isConst == t_other.m_isConst) &&
    (m_isVolatile == t_other.m_isVolatile) &&
    (m_isReference == t_other.m_isReference) &&
    (m_isRValueReference == t_other.m_isRValueReference);
}

}

constexpr km::TypeId operator ""_km_type_id(char const* t_szValue)
{
  return km::TypeId::FromString(t_szValue);
}

template<>
struct std::hash<km::TypeId>
{
  std::size_t operator()(km::TypeId t_value) const { return std::hash<std::uint64_t>{}(t_value.GetValue()); }
};
