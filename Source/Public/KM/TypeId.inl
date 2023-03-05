//!
//! @file   KM/TypeId.inl
//! @author KanjiMachine
//! @brief  Type identifier.
//!

#pragma once

#include "TypeId.h"

#include "ConstexprUtils.h"
#include "Hash/Fnv1a.h"

// C++
#include <type_traits>
#include <utility>

namespace km
{
constexpr TypeId::TypeId() noexcept :
  m_pId{ nullptr }
{
}

constexpr TypeId::TypeId(void const* t_pId) noexcept :
  m_pId{ t_pId }
{
}

constexpr TypeId::TypeId(TypeId&& t_other) noexcept :
  m_pId{ exchange(t_other.m_pId, nullptr) }
{

}

constexpr TypeId TypeId::Invalid() noexcept
{
  return {};
}

template<typename T>
TypeId TypeId::Of() noexcept
{
  return Of_<std::remove_cv_t<std::remove_reference_t<T>>>();
}

template<typename T>
TypeId TypeId::Of_() noexcept
{
  static char s_id{};
  return TypeId{ &s_id };
}

constexpr bool TypeId::IsValid() const noexcept
{
  return m_pId != nullptr;
}

template<typename T>
bool TypeId::Is() const noexcept
{
  return operator==(Of<T>());
}

void TypeId::Swap(TypeId& t_other) noexcept
{
  using std::swap;
  swap(m_pId, t_other.m_pId);
}

inline std::size_t TypeId::GetHash() const noexcept
{
  return hash::fnv1a<std::size_t>(hash::kObject, m_pId);
}

constexpr TypeId& TypeId::operator=(TypeId t_other) noexcept
{
  m_pId = t_other.m_pId;
  return *this;
}

constexpr bool TypeId::operator==(TypeId t_other) const noexcept
{
  return m_pId == t_other.m_pId;
}

constexpr bool TypeId::operator!=(TypeId t_other) const noexcept
{
  return !operator==(t_other);
}

constexpr bool TypeId::operator<(TypeId t_other) const noexcept
{
  return m_pId < t_other.m_pId;
}

constexpr bool TypeId::operator<=(TypeId t_other) const noexcept
{
  return m_pId <= t_other.m_pId;
}

constexpr bool TypeId::operator>(TypeId t_other) const noexcept
{
  return !operator<=(t_other);
}

constexpr bool TypeId::operator>=(TypeId t_other) const noexcept
{
  return !operator<(t_other);
}

constexpr CvrTypeId::CvrTypeId() noexcept :
  m_typeId{},
  m_cvrFlags{ ECvrFlag::None }
{
}

constexpr CvrTypeId::CvrTypeId(TypeId t_typeId, bool t_isConst, bool t_isVolatile, bool t_isReference, bool t_isRValueReference) noexcept :
  m_typeId{ t_typeId },
  m_cvrFlags{ t_typeId.IsValid() ? ((ECvrFlag::Const * t_isConst) | (ECvrFlag::Volatile * t_isVolatile) | (ECvrFlag::Reference * t_isReference) | (ECvrFlag::RValueReference * (t_isReference && t_isRValueReference))) : ECvrFlag::None }
{
}

constexpr CvrTypeId::CvrTypeId(TypeId t_typeId, CvrFlags t_cvrFlags) noexcept :
  m_typeId{ t_typeId },
  m_cvrFlags{ t_typeId.IsValid() ? t_cvrFlags : ECvrFlag::None }
{
}

constexpr CvrTypeId CvrTypeId::Invalid() noexcept
{
  return {};
}

template<typename T>
CvrTypeId CvrTypeId::Of() noexcept
{
  using NoRefT = std::remove_reference_t<T>;
  return { TypeId::Of<T>(), std::is_const_v<NoRefT>, std::is_volatile_v<NoRefT>, std::is_reference_v<T>, std::is_rvalue_reference_v<T> };
}

constexpr bool CvrTypeId::IsValid() const noexcept
{
  return m_typeId.IsValid();
}

template<typename T>
bool CvrTypeId::Is() const noexcept
{
  return operator==(Of<T>());
}

constexpr TypeId CvrTypeId::GetUnqualifiedTypeId() const noexcept
{
  return m_typeId;
}

constexpr bool CvrTypeId::IsPure() const noexcept
{
  // Invalid CvrTypeId is not considered pure.
  return m_typeId.IsValid() && (m_cvrFlags == ECvrFlag::None);
}

constexpr bool CvrTypeId::IsConst() const noexcept
{
  // m_typeId is always valid in this case.
  return m_cvrFlags.HasAll(ECvrFlag::Const);
}

constexpr bool CvrTypeId::IsVolatile() const noexcept
{
  // m_typeId is always valid in this case.
  return m_cvrFlags.HasAll(ECvrFlag::Volatile);
}

constexpr bool CvrTypeId::IsReference() const noexcept
{
  // m_typeId is always valid in this case.
  return m_cvrFlags.HasAll(ECvrFlag::Reference);
}

constexpr bool CvrTypeId::IsLValueReference() const noexcept
{
  // m_typeId is always valid in this case.
  return (m_cvrFlags & (ECvrFlag::Reference | ECvrFlag::RValueReference)) == ECvrFlag::Reference;
}

constexpr bool CvrTypeId::IsRValueReference() const noexcept
{
  // m_typeId is always valid in this case.
  return m_cvrFlags.HasAll(ECvrFlag::Reference | ECvrFlag::RValueReference);
}

constexpr CvrTypeId CvrTypeId::WithConst() const noexcept
{
  return { m_typeId, m_cvrFlags | ECvrFlag::Const };
}

constexpr CvrTypeId CvrTypeId::WithoutConst() const noexcept
{
  return { m_typeId, m_cvrFlags & ~ECvrFlag::Const };
}

constexpr CvrTypeId CvrTypeId::WithVolatile() const noexcept
{
  return { m_typeId, m_cvrFlags | ECvrFlag::Volatile };
}

constexpr CvrTypeId CvrTypeId::WithoutVolatile() const noexcept
{
  return { m_typeId, m_cvrFlags & ~ECvrFlag::Volatile };
}

constexpr CvrTypeId CvrTypeId::WithLValueReference() const noexcept
{
  return { m_typeId, (m_cvrFlags | ECvrFlag::Reference) & ~ECvrFlag::RValueReference };
}

constexpr CvrTypeId CvrTypeId::WithRValueReference() const noexcept
{
  return { m_typeId, m_cvrFlags | (ECvrFlag::Reference | ECvrFlag::RValueReference) };
}

constexpr CvrTypeId CvrTypeId::WithoutReference() const noexcept
{
  return { m_typeId, m_cvrFlags & ~(ECvrFlag::Reference | ECvrFlag::RValueReference) };
}

constexpr bool CvrTypeId::IsCvConvertibleTo(CvrTypeId t_targetTypeId) const noexcept
{
  return
    (m_typeId == t_targetTypeId.m_typeId) &&
    (!(m_cvrFlags & ECvrFlag::Const) || (t_targetTypeId.m_cvrFlags & ECvrFlag::Const)) &&
    (!(m_cvrFlags & ECvrFlag::Volatile) || (t_targetTypeId.m_cvrFlags & ECvrFlag::Volatile));
}

template<typename T>
constexpr bool CvrTypeId::IsCvConvertibleTo() const noexcept
{
  return IsCvConvertibleTo(Of<T>());
}

void CvrTypeId::Swap(CvrTypeId& t_other) noexcept
{
  using std::swap;
  swap(m_typeId, t_other.m_typeId);
  swap(m_cvrFlags, t_other.m_cvrFlags);
}

inline std::size_t CvrTypeId::GetHash() const noexcept
{
  return hash::Fnv1a<std::size_t>{}
    .Process(hash::kObject, m_typeId.m_pId)
    .Process(hash::kObject, ECvrFlag(m_cvrFlags))
    .Finalize();
}

constexpr CvrTypeId& CvrTypeId::operator=(CvrTypeId t_other) noexcept
{
  m_typeId = t_other.m_typeId;
  m_cvrFlags = t_other.m_cvrFlags;
  return *this;
}

constexpr bool CvrTypeId::operator==(CvrTypeId t_other) const noexcept
{
  return (m_typeId == t_other.m_typeId) && (m_cvrFlags == t_other.m_cvrFlags);
}

constexpr bool CvrTypeId::operator!=(CvrTypeId t_other) const noexcept
{
  return !operator==(t_other);
}

constexpr bool CvrTypeId::operator<(CvrTypeId t_other) const noexcept
{
  return (m_typeId < t_other.m_typeId) || ((m_typeId == t_other.m_typeId) && (m_cvrFlags < t_other.m_cvrFlags));
}

constexpr bool CvrTypeId::operator<=(CvrTypeId t_other) const noexcept
{
  return (m_typeId < t_other.m_typeId) || ((m_typeId == t_other.m_typeId) && (m_cvrFlags <= t_other.m_cvrFlags));
}

constexpr bool CvrTypeId::operator>(CvrTypeId t_other) const noexcept
{
  return !operator<=(t_other);
}

constexpr bool CvrTypeId::operator>=(CvrTypeId t_other) const noexcept
{
  return !operator<(t_other);
}

void swap(TypeId& t_left, TypeId& t_right) noexcept
{
	t_left.Swap(t_right);
}

void swap(CvrTypeId& t_left, CvrTypeId& t_right) noexcept
{
	t_left.Swap(t_right);
}
}
