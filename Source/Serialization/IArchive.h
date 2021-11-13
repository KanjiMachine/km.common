//!
//! @file   IArchive.h
//! @author KanjiMachine
//! @brief  Serialization archive interface.
//!

#pragma once

#include "../BitMask.h"
#include "../TypeId.h"
#include "Traits.h"

// C++
#include <cstdint>

#define KM_REQUIRED(step) if (!(step)) return false

namespace km::serialization
{

//! Interface for serialization archives.
struct IArchive
{
  friend class SectionScope;

protected:
  //! Enum describing the capabilities of an archive.
  enum class ECapability : uint32_t
  {
    Input  = bit32(0), //!< The archive is an input archive (it can modify the serialized value).
    Stream = bit32(1), //!< The archive is a stream archive (the order in which fields are serialized matters).
    Raw    = bit32(2)  //!< The archive ignores EnterSection() and ExitSection().
  };
  KM_DEFINE_INNER_BITMASK_TYPE(Capabilities, ECapability)

public:
  virtual ~IArchive() {}

  //! Return true if this archive is an input archive (it can modify the serialized value), false otherwise.
  inline bool IsInput() const { return GetCapabilities() & ECapability::Input; }

  //! Return true if this archive is a stream archive (order of serialized fields matters), false otherwise.
  inline bool IsStream() const { return GetCapabilities() & (ECapability::Stream | ECapability::Raw); }

  //! Return true if this archive is a raw archive, false otherwise.
  //! Raw archives don't use names and sections.
  //! It implies IsStream().
  inline bool IsRaw() const { return GetCapabilities() & ECapability::Raw; }

  //! Serialize t_value. If t_szKey is valid (not nullptr), it will be serialized in a dedicated section named t_szKey.
  //! It's possible to have multiple sub-sections with the same name inside a section.
  //! For non-raw archives, serializing more than 1 value in the same section without t_szKey results in undefined behaviour.
  template<typename T>
  bool operator()(T& t_value, const char* t_szKey = nullptr);

  //! Overload of operator() for serializing const objects. It works only with non-input archives (they don't modify the serialized values).
  template<typename T>
  bool operator()(const T& t_value, const char* t_szKey = nullptr);

  //! Overload of operator() for serializing temporary objects (e.g. decorators).
  template<typename T>
  bool operator()(T&& t_value, const char* t_szKey = nullptr);

protected:
  //! Return the capabilities for this archive.
  virtual Capabilities GetCapabilities() const = 0;

  //! Process a fundamental value.
  //! Return true if the value was processed.
  //! If the value's type is not supported, return false and do nothing.
  virtual bool Process(void* t_pValue, TypeId t_typeId) = 0;

  //! Create a new section named t_szName. All the values serialized after this function will be stored in this new section.
  //! Return true if the section was created successfully, false otherwise.
  virtual bool EnterSection(const char* t_szName) = 0;

  //! Close the last created section.
  virtual void ExitSection() = 0;

private:
  template<typename T>
  bool SerializeValue(T& t_value);
};

template<typename T>
inline bool IArchive::operator()(T& t_value, const char* t_szKey)
{
  // Enter a new section if key is valid.
  const bool hasValidKey = t_szKey && t_szKey[0];
  if (hasValidKey && !EnterSection(t_szKey))
  {
    return false;
  }

  const bool success = SerializeValue(t_value);

  if (hasValidKey)
  {
    ExitSection();
  }

  return success;
}

template<typename T>
inline bool IArchive::operator()(const T& t_value, const char* t_szKey)
{
  if (IsInput())
  {
    // Input archives cannot process const values.
    return false;
  }

  return operator()(const_cast<T&>(t_value), t_szKey);
}

template<typename T>
inline bool IArchive::operator()(T&& t_value, const char* t_szKey)
{
  return operator()(t_value, t_szKey);
}

template<typename T>
inline bool IArchive::SerializeValue(T& t_value)
{
  // Try to process the value immediately.
  constexpr TypeId typeId = TypeId::Of<T>();
  if (Process(&t_value, typeId))
  {
    return true;
  }

  // The archive doesn't handle T. Try with the type's serialization function.
  if constexpr (traits::kHasSerialize<T>)
  {
    static_assert(traits::kHasUnambiguousSerialize<T>, "Type cannot have both member Serialize() function and free serialize() function.");
    if constexpr (traits::kHasMemberSerialize<T>)
    {
      return t_value.Serialize(*this);
    }
    else
    {
      return serialize(*this, t_value);
    }
  }

  // Serialization of this value is not supported.
  return false;
}

}
