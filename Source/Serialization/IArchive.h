#pragma once

#include "../TypeId.h"
#include "Traits.h"

// C++
#include <stdexcept>
#include <type_traits>

#define KM_SECTION(archive, name) if (::km::serialization::SectionScope((archive), (name)))
#define KM_REQUIRED(step) if (!(step)) return false

namespace km::serialization
{

class SectionScope
{
public:
  SectionScope(IArchive& t_archive, const char* t_szName);
  ~SectionScope();

  operator bool() const { return m_pArchive != nullptr; }

private:
  IArchive* m_pArchive;
};

//! Interface for serialization archives.
struct IArchive
{
  friend class SectionScope;

public:
  virtual ~IArchive() {}

  //! Return true if this archive is an input archive (it can modify the serialized value), false otherwise.
  virtual bool IsInput() const = 0;

  //! Serialize t_value. If t_szKey is valid, it will be serialized in a dedicated section.
  //! Always specify t_szKey if you're serializing more than one value in the same serialize function, otherwise the behaviour is undefined.
  template<typename T>
  bool operator()(T& t_value, const char* t_szKey = nullptr);

  //! Overload of operator() for serializing const objects. It works only with output archives (they don't modify the serialized values).
  template<typename T>
  bool operator()(const T& t_value, const char* t_szKey = nullptr);

  //! Overload of operator() for serializing temporary objects (e.g. decorators).
  template<typename T>
  bool operator()(T&& t_value, const char* t_szKey = nullptr);

protected:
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

inline SectionScope::SectionScope(IArchive& t_archive, const char* t_szName) :
  m_pArchive(nullptr)
{
  if (t_archive.EnterSection(t_szName))
  {
    m_pArchive = &t_archive;
  }
}

inline SectionScope::~SectionScope()
{
  if (m_pArchive)
  {
    m_pArchive->ExitSection();
  }
}

template<typename T>
bool IArchive::operator()(T& t_value, const char* t_szKey)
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
bool IArchive::operator()(const T& t_value, const char* t_szKey)
{
  if (IsInput())
  {
    // Input archives cannot process const values.
    return false;
  }

  return operator()(const_cast<T&>(t_value), t_szKey);
}

template<typename T>
bool IArchive::operator()(T&& t_value, const char* t_szKey)
{
  return operator()(t_value, t_szKey);
}

template<typename T>
bool IArchive::SerializeValue(T& t_value)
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

  // Serialization of this value is not supported. This is an error and should be notified somehow.
  return false;
}

}
// namespace km::serialization
