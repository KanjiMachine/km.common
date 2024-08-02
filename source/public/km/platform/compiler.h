//!
//! \file   km/platform/compiler.h
//! \author KanjiMachine
//! \brief  Platform compiler detection header.
//!

#pragma once

// MSVC
#if defined(_MSC_VER)
//! \brief The compiler is the Microsoft Visual C++ compiler.
#define KM_COMPILER_MSVC 1
#endif

// GCC and Clang
#if defined(__GNUC__)
//! \brief The compiler is a GNU-compatible compiler (GCC / Clang).
#define KM_COMPILER_GNU 1
#if defined(__clang__)
//! \brief The compiler is Clang.
#define KM_COMPILER_CLANG 1
#else
//! \brief The compiler is GCC.
#define KM_COMPILER_GCC 1
#endif
#endif

// LLVM
#if defined(__llvm__)
//! \brief The compiler is LLVM-based (e.g. Clang).
#define KM_COMPILER_LLVM 1
#endif

// MinGW
#if defined(__MINGW32__)
//! \brief The compiler is MinGW.
#define KM_COMPILER_MINGW 1
// Additional macros are defined by including cstdlib.
#include <cstdlib>
#if defined(__MINGW64_VERSION_MAJOR)
//! \brief The compiler is MinGW-w64.
#define KM_COMPILER_MINGW_W64 1
#if defined(__MINGW64__)
//! \brief The compiler is MinGW-w64 for 64-bit.
#define KM_COMPILER_MINGW_W64_64BIT 1
#else
//! \brief The compiler is MinGW-w64 for 32-bit.
#define KM_COMPILER_MINGW_W64_32BIT 1
#endif
#else
//! \brief The compiler is MinGW (formerly MinGW32).
#define KM_COMPILER_MINGW32 1
#endif
#endif

// ICC
#if defined(__INTEL_COMPILER)
//! \brief The compiler is the Intel C/C++ compiler.
#define KM_COMPILER_ICC 1
#endif
