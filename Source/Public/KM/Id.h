//!
//! @file   KM/Id.h
//! @author KanjiMachine
//! @brief  Identifier template class.
//!

#pragma once

// C++
#include <cstddef>
#include <cstdint>
#include <functional>

namespace km
{
//! @brief Template for identifier types.
//! This template is useful when you need unique types to act as identifiers in order to better express intent and avoid misuse and mixing.
//! A tag type/value pair is used to define unique identifier types.
//! The value stored in the identifier should be a simple arithmethic type, as identifiers are usually meant to act as indices in a map or similar.
//! @tparam TTagType The tag type to use for this identifier; it's usually a custom enum type.
//! @tparam KTagValue The tag value to use for this identifier; together with TTagType, it defines the identifier type uniquely.
//! @tparam TValueType The type of the value stored inside the identifier.
//! @tparam KInvalidValue The special value that corresponds to an invalid identifier; no valid identifier can hold this value.
template<typename TTagType, TTagType KTagValue, typename TValueType = std::uintptr_t, TValueType KInvalidValue = TValueType{}>
class Id
{
public:
  //! @brief Construct an invalid identifier.
  constexpr Id() noexcept;

  //! @brief Construct an identifier.
  //! @param t_value The value of the identifier.
  explicit constexpr Id(TValueType t_value) noexcept;

  constexpr Id(Id const&) noexcept = default;
  constexpr Id(Id&& t_other) noexcept;

  //! @brief Construct an invalid identifier.
  //! @return An invalid identifier.
  static constexpr Id Invalid() noexcept;

  //! @brief Check whether this identifier is valid or not; a valid identifier might still be "invalid" in terms of what it refers to.
  //! @return true if this identifier is valid (it doesn't hold the invalid value); false otherwise.
  constexpr bool IsValid() const noexcept;

  //! @brief Swap this identifier object with another one of the same type.
  //! @param t_other The identifier object to swap with.
  constexpr void Swap(Id& t_other) noexcept;

  //! @brief Compute the hash for this identifier object.
  //! @return The hash for this identifier object.
  std::size_t GetHash() const noexcept;

  constexpr Id& operator=(Id t_other) noexcept;
  constexpr bool operator==(Id t_other) const noexcept;
  constexpr bool operator!=(Id t_other) const noexcept;
  constexpr bool operator<(Id t_other) const noexcept;
  constexpr bool operator<=(Id t_other) const noexcept;
  constexpr bool operator>(Id t_other) const noexcept;
  constexpr bool operator>=(Id t_other) const noexcept;

private:
  TValueType m_value;
};

//! @brief Swap two identifier objects of the same type.
//! @param t_left The first identifier object.
//! @param t_right The second identifier object.
template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
constexpr void swap(Id<TTagType, KTagValue, TValueType, KInvalidValue>& t_left, Id<TTagType, KTagValue, TValueType, KInvalidValue>& t_right) noexcept;
}

//! Specialization of std::hash for km::Id.
template<typename TTagType, TTagType KTagValue, typename TValueType, TValueType KInvalidValue>
struct std::hash<km::Id<TTagType, KTagValue, TValueType, KInvalidValue>>
{
  std::size_t operator()(km::Id<TTagType, KTagValue, TValueType, KInvalidValue> t_value) const noexcept { return t_value.GetHash(); }
};

#include "Id.inl"
