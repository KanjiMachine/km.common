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

#define KM_USED_ \
	[[maybe_unused, gnu::used/*, gnu::retain*/]]

// Cygwin platform and MinGW compilers produce Windows executables (PE format).
// GNU compilers ignore the visibility attribute for PE binaries with a warning; in such case, the
// attribute is actually not needed at all.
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

#define KM_NO_COPY_(T_TYPE) \
	T_TYPE(T_TYPE const&) = delete; \
	T_TYPE& operator=(T_TYPE const&) = delete;

#define KM_NO_MOVE_(T_TYPE) \
	T_TYPE(T_TYPE&&) = delete; \
	T_TYPE& operator=(T_TYPE&&) = delete;

#define KM_NO_COPY_NO_MOVE_(T_TYPE) \
	KM_NO_COPY_(T_TYPE) \
	KM_NO_MOVE_(T_TYPE)

#define KM_NAMESPACE_CLASS_(T_TYPE) \
	T_TYPE() = delete;\
	~T_TYPE() = delete;\
	KM_NO_COPY_NO_MOVE_(T_TYPE)
