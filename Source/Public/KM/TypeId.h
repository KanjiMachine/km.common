//!
//! @file   KM/TypeId.h
//! @author KanjiMachine
//! @brief  Type identifier.
//!

#pragma once

#include "BitMask.h"

// C++
#include <functional>

namespace km
{
class CvrTypeId;

//! @brief Lightweight and undecorated type identifier.
//! A type identifier object can be either invalid (not representing any type) or holding an implementation-defined value that represents a specific C++ type.
//! Type identifiers for different types are guaranteed to be different.
//! A type identifier is guaranteed to be stable only inside the same program execution, so they're not suitable for any kind of serialization;
//! they should be used only as run-time identifiers within the same program instance.
//! @see CvrTypeId
class TypeId
{
  friend class CvrTypeId;

public:
  //! @brief Construct an invalid type identifier.
  constexpr TypeId() noexcept;

  constexpr TypeId(TypeId const&) noexcept = default;
  constexpr TypeId(TypeId&&) noexcept;

  //! @brief Construct an invalid type identifier.
  //! @return An invalid type identifier.
  static constexpr TypeId Invalid() noexcept;

  //! @brief Construct a type identifier for the given type.
  //! @tparam T The type whose identifier will be created.
  //! @return A type identifier for T.
  template<typename T>
  static TypeId Of() noexcept;

  //! @brief Check whether this type identifier is valid or not.
  //! @return true if it's valid; false otherwise.
  constexpr bool IsValid() const noexcept;

  //! @brief Check whether this type identifier represents a specific type.
  //! @tparam T The type to check against this identifier.
  //! @return true if this type identifier represents the type T; false otherwise.
  template<typename T>
  bool Is() const noexcept;

  //! @brief Swap this type identifier object with another one.
  //! @param t_other The type identifier object to swap with.
  void Swap(TypeId& t_other) noexcept;

  //! @brief Compute the hash for this type identifier object.
  //! @return The hash for this type identifier object.
  std::size_t GetHash() const noexcept;

  constexpr TypeId& operator=(TypeId) noexcept;
  constexpr bool operator==(TypeId) const noexcept;
  constexpr bool operator!=(TypeId) const noexcept;
  constexpr bool operator<(TypeId) const noexcept;
  constexpr bool operator<=(TypeId) const noexcept;
  constexpr bool operator>(TypeId) const noexcept;
  constexpr bool operator>=(TypeId) const noexcept;

private:
  //! @brief Construct a type identifier from a pointer.
  //! @param t_pId The pointer representing the type.
  explicit constexpr TypeId(void const* t_pId) noexcept;

  //! @brief Internal implementation of the method Of().
  template<typename T>
  static TypeId Of_() noexcept;

private:
  void const* m_pId;
};

//! @brief Lightweight type identifier similar to TypeId that holds additional info about cvr-qualifiers.
//! The same usage recommendations and restrictions that apply to TypeId apply to CvrTypeId as well.
//! @see TypeId
class CvrTypeId
{
  enum class ECvrFlag
  {
    None = 0,
    Const = bit(0),
    Volatile = bit(1),
    Reference = bit(2),
    RValueReference = bit(3)
  };
  KM_DEFINE_CLASS_BITMASK_TYPE(CvrFlags, ECvrFlag)

public:
  //! @brief Construct an invalid type identifier.
  constexpr CvrTypeId() noexcept;

  //! @brief Construct a type identifier.
  //! @param t_typeId The unqualified type identifier.
  //! @param t_isConst If true, then this type identifier will be const qualified.
  //! @param t_isVolatile If true, then this type identifier will be volatile qualified.
  //! @param t_isReference If true, then this type identifier will be a reference type.
  //! @param t_isRValueReference If true and t_isReference is also true, then this type identifier will be an rvalue reference type.
  constexpr CvrTypeId(TypeId t_typeId, bool t_isConst = false, bool t_isVolatile = false, bool t_isReference = false, bool t_isRValueReference = false) noexcept;

  constexpr CvrTypeId(CvrTypeId const&) noexcept = default;
  constexpr CvrTypeId(CvrTypeId&&) noexcept = default;

  //! @brief Construct an invalid type identifier.
  //! @return An invalid type identifier.
  static constexpr CvrTypeId Invalid() noexcept;

  //! @brief Construct a type identifier for the given type, including its cvr-qualifiers.
  //! @tparam T The type whose identifier will be created.
  //! @return A type identifier for T.
  template<typename T>
  static CvrTypeId Of() noexcept;

  //! @brief Check whether this type identifier is valid or not.
  //! @return true if it's valid; false otherwise.
  constexpr bool IsValid() const noexcept;

  //! @brief Check whether this type identifier represents a specific type, including its cvr-qualifiers.
  //! @tparam T The type to check against this identifier.
  //! @return true if this type identifier represents the type T; false otherwise.
  template<typename T>
  bool Is() const noexcept;

  //! @brief Get the unqualified type identifier associated to this one.
  //! @return The unqualified type identifier associated to this.
  constexpr TypeId GetUnqualifiedTypeId() const noexcept;

  //! @brief Check if this type identifier has no cvr-qualifiers.
  //! @return true if this type identifier is valid and has no cvr-qualifiers; false otherwise.
  constexpr bool IsPure() const noexcept;

  //! @brief Check if this type identifier is const qualified.
  //! @return true if this type identifier is valid and const qualified; false otherwise.
  constexpr bool IsConst() const noexcept;

  //! @brief Check if this type identifier is volatile qualified.
  //! @return true if this type identifier is valid and volatile qualified; false otherwise.
  constexpr bool IsVolatile() const noexcept;

  //! @brief Check if this type identifier is a reference type.
  //! @return true if this type identifier is a valid reference type; false otherwise.
  constexpr bool IsReference() const noexcept;

  //! @brief Check if this type identifier is a lvalue reference type.
  //! @return true if this type identifier is a valid lvalue reference type; false otherwise.
  constexpr bool IsLValueReference() const noexcept;

  //! @brief Check if this type identifier is a rvalue reference type.
  //! @return true if this type identifier is a valid rvalue reference type; false otherwise.
  constexpr bool IsRValueReference() const noexcept;

  //! @brief Create a new type identifier that is the const qualified version of this.
  //! @return A const qualified version of this type identifier.
  constexpr CvrTypeId WithConst() const noexcept;

  //! @brief Create a new type identifier that is the non-const qualified version of this.
  //! @return A non-const qualified version of this type identifier.
  constexpr CvrTypeId WithoutConst() const noexcept;

  //! @brief Create a new type identifier that is the volatile qualified version of this.
  //! @return A volatile qualified version of this type identifier.
  constexpr CvrTypeId WithVolatile() const noexcept;

  //! @brief Create a new type identifier that is the non-volatile qualified version of this.
  //! @return A non-volatile qualified version of this type identifier.
  constexpr CvrTypeId WithoutVolatile() const noexcept;

  //! @brief Create a new type identifier that is the lvalue reference version of this.
  //! @return A lvalue reference version of this type identifier.
  constexpr CvrTypeId WithLValueReference() const noexcept;

  //! @brief Create a new type identifier that is the rvalue reference version of this.
  //! @return A rvalue reference version of this type identifier.
  constexpr CvrTypeId WithRValueReference() const noexcept;

  //! @brief Create a new type identifier that is the non-reference version of this.
  //! @return A non-reference version of this type identifier.
  constexpr CvrTypeId WithoutReference() const noexcept;

  //! @brief Check if a type identifier is a potentially more cv-qualified version of this.
  //! @param t_targetTypeId The type identifier to check.
  //! @return true if it's the same as this or a more cv-qualified version of this; false otherwise.
  constexpr bool IsCvConvertibleTo(CvrTypeId t_targetTypeId) const noexcept;

  //! @brief Check if a type is a potentially more cv-qualified version of this.
  //! @tparam T The type to check.
  //! @return true if it's the same as this or a more cv-qualified version of this; false otherwise.
  template<typename T>
  constexpr bool IsCvConvertibleTo() const noexcept;

  //! @brief Swap this type identifier object with another object.
  //! @param t_other The type identifier object to swap with.
  void Swap(CvrTypeId& t_other) noexcept;

  //! @brief Compute the hash for this type identifier object.
  //! @return The hash for this type identifier object.
  std::size_t GetHash() const noexcept;

  constexpr CvrTypeId& operator=(CvrTypeId) noexcept;
  constexpr bool operator==(CvrTypeId) const noexcept;
  constexpr bool operator!=(CvrTypeId) const noexcept;
  constexpr bool operator<(CvrTypeId) const noexcept;
  constexpr bool operator<=(CvrTypeId) const noexcept;
  constexpr bool operator>(CvrTypeId) const noexcept;
  constexpr bool operator>=(CvrTypeId) const noexcept;

private:
  //! @brief Create a type identifier with the given type and cvr-qualifiers.
  //! @param t_typeId The unqualified type identifier.
  //! @param t_cvrFlags The cvr-qualifiers.
  constexpr CvrTypeId(TypeId t_typeId, CvrFlags t_cvrFlags) noexcept;

private:
  TypeId m_typeId;
  CvrFlags m_cvrFlags;
};

//! @brief Swap two type identifiers.
//! @param t_left The first type identifier.
//! @param t_right The second type identifier.
void swap(TypeId& t_left, TypeId& t_right) noexcept;

//! @brief Swap two cvr-qualified type identifiers.
//! @param t_left The first type identifier.
//! @param t_right The second type identifier.
void swap(CvrTypeId& t_left, CvrTypeId& t_right) noexcept;
}

//! Specialization of std::hash for km::TypeId.
template<>
struct std::hash<km::TypeId>
{
  std::size_t operator()(km::TypeId t_value) const { return t_value.GetHash(); }
};

//! Specialization of std::hash for km::CvrTypeId.
template<>
struct std::hash<km::CvrTypeId>
{
  std::size_t operator()(km::CvrTypeId t_value) const { return t_value.GetHash(); }
};

#include "TypeId.inl"
