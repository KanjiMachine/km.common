//!
//! @file   SectionScope.h
//! @author KanjiMachine
//! @brief  RAII object for creating sections inside a serialization function.
//!

#pragma once

#include "IArchive.h"

//! Create a scope named name in archive.
//! Use it like this:
//! @code
//!   KM_SECTION(archive, "MySection")
//!   {
//!     // Fields serialized here will be placed inside "MySection".
//!   }
//! @endcode
#define KM_SECTION(archive, name) if (::km::serialization::SectionScope((archive), (name)))

namespace km::serialization
{

//! RAII object that opens a scope named t_szName inside t_archive.
//! The scope is closed when the object is destroyed.
//! It's recommended to use the KM_SECTION() macro for creating scopes.
class SectionScope
{
public:
  SectionScope(IArchive& t_archive, const char* t_szName);
  ~SectionScope();

  operator bool() const { return m_pArchive != nullptr; }

private:
  IArchive* m_pArchive;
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

}
