//!
//! \file   km/platform/target.h
//! \author KanjiMachine
//! \brief  Platform target detection header.
//!

#pragma once

// UNIX
#if !defined(_WIN32) && (defined(__unix__) || defined(__unix) || (defined(__APPLE__) && defined(__MACH__)))
//! \brief The target platform is a UNIX system.
#define KM_PLATFORM_UNIX 1
#endif

// POSIX
#if __has_include(<unistd.h>)
#include <unistd.h>
#if defined(_POSIX_VERSION)
//! \brief The target platform is a POSIX-compliant OS.
#define KM_PLATFORM_POSIX 1
#endif
#endif

// Windows
#if defined(_WIN32)
//! \brief The target platform is Windows.
#define KM_PLATFORM_WINDOWS 1
#if defined(_WIN64)
//! \brief The target platform is 64-bit Windows.
#define KM_PLATFORM_WINDOWS_64BIT 1
#else
//! \brief The target platform is 32-bit Windows.
#define KM_PLATFORM_WINDOWS_32BIT 1
#endif
#endif

// Linux
#if defined(__linux__)
//! \brief The target platform is Linux.
#define KM_PLATFORM_LINUX 1
#endif

// Cygwin
#if defined(__CYGWIN__)
//! \brief The target platform is Cygwin.
#define KM_PLATFORM_CYGWIN 1
#endif

// Darwin
#if defined(__APPLE__) && defined(__MACH__)
//! \brief The target platform is a Darwin-based OS (Apple systems).
#define KM_PLATFORM_DARWIN 1
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE == 1
//! \brief The target platform is iOS (iPhone, iPad, iPod touch etc.).
#define KM_PLATFORM_IOS 1
#if TARGET_IPHONE_SIMULATOR == 1
//! \brief The target platform is iOS running inside Xcode's simulator.
#define KM_PLATFORM_IOS_SIMULATOR 1
#endif
#elif TARGET_OS_MAC == 1
//! \brief The target platform is Mac OSX.
#define KM_PLATFORM_OSX 1
#endif
#endif
