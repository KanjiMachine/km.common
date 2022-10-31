//!
//! @file   KM/TypeId.h
//! @author KanjiMachine
//! @brief  Type identifier.
//!

#pragma once

// C++
#include <cstdint>
#include <functional>

#define KM_TYPEID(type) ::km::TypeId::Of<type>()
#define KM_CVRTYPEID(type) ::km::CvrTypeId::Of<type>()

namespace km
{

class TypeId
{
public:
  using ValueType = uint64_t;

public:
  template<typename T>
  static constexpr TypeId Of();
  static constexpr TypeId FromString(const char* szValue);

public:
  constexpr TypeId();

  constexpr bool IsValid() const { return m_value != 0; }
  template<typename T>
  constexpr bool Is() const { return (*this) == Of<T>(); }
  constexpr ValueType GetValue() const { return m_value; }
  constexpr operator ValueType() const { return GetValue(); }

  constexpr bool operator==(TypeId other) const { return m_value == other.m_value; }
  constexpr bool operator!=(TypeId other) const { return m_value != other.m_value; }

private:
  template<typename T>
  static constexpr ValueType ValueOf();

private:
  constexpr TypeId(ValueType value);

private:
  ValueType m_value;
};

class CvrTypeId
{
public:
  template<typename T>
  static constexpr CvrTypeId Of();

  static constexpr CvrTypeId From(TypeId typeId);

public:
  constexpr CvrTypeId();
  constexpr CvrTypeId(TypeId typeId, bool isConst, bool isVolatile, bool isReference, bool isRValueReference);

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
  constexpr bool IsCvrConvertibleTo(CvrTypeId cvrTypeId) const;
  template<typename T>
  constexpr bool IsCvrConvertibleTo() const;

  constexpr CvrTypeId AddConst() const;
  constexpr CvrTypeId RemoveConst() const;

  constexpr CvrTypeId AddVolatile() const;
  constexpr CvrTypeId RemoveVolatile() const;

  constexpr bool operator==(const CvrTypeId& other) const;
  constexpr bool operator!=(const CvrTypeId& other) const { return !(*this == other); }

private:
  TypeId m_typeId;
  bool m_isConst : 1;
  bool m_isVolatile : 1;
  bool m_isReference : 1;
  bool m_isRValueReference : 1;
};

namespace detail
{
inline constexpr uint64_t strhash(const char* szString)
{
  uint64_t result = 0x811c9dc5;
  while (*szString != '\0')
  {
    result ^= *szString;
    result *= 16777619;
    ++szString;
  }
  return result;
}
}

inline constexpr TypeId::TypeId() :
  m_value(0)
{}

inline constexpr TypeId::TypeId(ValueType value) :
  m_value(value)
{}

template<typename T>
constexpr TypeId TypeId::Of()
{
  // Cvr qualifiers are discarded.
  return TypeId(ValueOf<std::remove_cv_t<std::remove_reference_t<T>>>());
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

inline constexpr TypeId TypeId::FromString(const char* szValue)
{
  return TypeId(detail::strhash(szValue));
}

inline constexpr CvrTypeId::CvrTypeId() :
  m_typeId(),
  m_isConst(false),
  m_isVolatile(false),
  m_isReference(false),
  m_isRValueReference(false)
{}

inline constexpr CvrTypeId::CvrTypeId(TypeId typeId, bool isConst, bool isVolatile, bool isReference, bool isRValueReference) :
  m_typeId(typeId),
  m_isConst(isConst),
  m_isVolatile(isVolatile),
  m_isReference(isReference || isRValueReference),
  m_isRValueReference(isRValueReference)
{}

template<typename T>
constexpr CvrTypeId CvrTypeId::Of()
{
  return CvrTypeId(
    TypeId::Of<T>(),
    std::is_const_v<std::remove_reference_t<T>>,
    std::is_volatile_v<std::remove_reference_t<T>>,
    std::is_reference_v<T>,
    std::is_rvalue_reference_v<T>
  );
}

inline constexpr CvrTypeId CvrTypeId::From(TypeId typeId)
{
  return CvrTypeId(typeId, false, false, false, false);
}

inline constexpr bool CvrTypeId::IsCvrQualified() const
{
  return m_isConst || m_isVolatile || m_isReference;
}

inline constexpr bool CvrTypeId::IsCvrConvertibleTo(CvrTypeId cvrTypeId) const
{
  if (m_typeId != cvrTypeId.m_typeId)
  {
    // Different types.
    return false;
  }

  if (m_isConst && !cvrTypeId.m_isConst)
  {
    // const_cast<> required.
    return false;
  }

  if (m_isVolatile && !cvrTypeId.m_isVolatile)
  {
    // const_cast<> required.
    return false;
  }

  return true;
}

template<typename T>
inline constexpr bool CvrTypeId::IsCvrConvertibleTo() const
{
  constexpr CvrTypeId cvrTypeId = Of<T>();
  return IsCvrConvertibleTo(cvrTypeId);
}

inline constexpr CvrTypeId CvrTypeId::AddConst() const
{
  return CvrTypeId(m_typeId, true, m_isVolatile, m_isReference, m_isRValueReference);
}

inline constexpr CvrTypeId CvrTypeId::RemoveConst() const
{
  return CvrTypeId(m_typeId, false, m_isVolatile, m_isReference, m_isRValueReference);
}

inline constexpr CvrTypeId CvrTypeId::AddVolatile() const
{
  return CvrTypeId(m_typeId, m_isConst, true, m_isReference, m_isRValueReference);
}

inline constexpr CvrTypeId CvrTypeId::RemoveVolatile() const
{
  return CvrTypeId(m_typeId, m_isConst, false, m_isReference, m_isRValueReference);
}

inline constexpr bool CvrTypeId::operator==(const CvrTypeId& other) const
{
  return
    (m_typeId == other.m_typeId) &&
    (m_isConst == other.m_isConst) &&
    (m_isVolatile == other.m_isVolatile) &&
    (m_isReference == other.m_isReference) &&
    (m_isRValueReference == other.m_isRValueReference);
}

}
// namespace km

inline constexpr km::TypeId operator ""_km_type_id(const char* szValue)
{
  return km::TypeId::FromString(szValue);
}

namespace std
{

template<>
struct hash<km::TypeId>
{
  inline size_t operator()(const km::TypeId& value) const
  {
    return hash<uint64_t>{}(value.GetValue());
  }
};

}
// namespace std
