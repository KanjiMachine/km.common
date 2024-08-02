//!
//! \file   km/macro_utils.inl
//! \author KanjiMachine
//! \brief  Collection of useful macros.
//!

#pragma once

#include "macro_utils.h"

#include "platform.h"

#define KM_JOIN_(T_PREFIX, T_SUFFIX) \
	T_PREFIX ## T_SUFFIX

// Cygwin platform and MinGW compilers produce Windows executables (PE format).
// GNU compilers ignore the visibility attribute for PE binaries with a warning; in such case, the attribute is actually not needed at all.
#if KM_COMPILER_GNU && !KM_COMPILER_MINGW && !KM_PLATFORM_CYGWIN
#define KM_MODULE_LOCAL_ \
	[[gnu::visibility("hidden")]]
#else
#define KM_MODULE_LOCAL_
#endif

#if KM_COMPILER_MSVC
#define KM_HINT_EBCO_ \
	__declspec(empty_bases)
#else
#define KM_HINT_EBCO_
#endif
