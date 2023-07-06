//!
//! @file   km/platform.h
//! @author KanjiMachine
//! @brief  Platform-related feature test macros.
//!

#pragma once

// C++
#include <cstdint>
#include <version>

// Compiler detection.

#ifdef __GNUC__
//! @brief The compiler is a GNU-compatible compiler.
#define KM_COMPILER_GNU 1
#endif

// Fixed-width integer types availability.

#ifdef INT8_MAX
//! @brief If this macro is defined, then the target platform provides std::int8_t.
#define KM_HAS_INT8 1
#endif

#ifdef INT16_MAX
//! @brief If this macro is defined, then the target platform provides std::int16_t.
#define KM_HAS_INT16 1
#endif

#ifdef INT32_MAX
//! @brief If this macro is defined, then the target platform provides std::int32_t.
#define KM_HAS_INT32 1
#endif

#ifdef INT64_MAX
//! @brief If this macro is defined, then the target platform provides std::int64_t.
#define KM_HAS_INT64 1
#endif

#ifdef UINT8_MAX
//! @brief If this macro is defined, then the target platform provides std::uint8_t.
#define KM_HAS_UINT8 1
#endif

#ifdef UINT16_MAX
//! @brief If this macro is defined, then the target platform provides std::uint16_t.
#define KM_HAS_UINT16 1
#endif

#ifdef UINT32_MAX
//! @brief If this macro is defined, then the target platform provides std::uint32_t.
#define KM_HAS_UINT32 1
#endif

#ifdef UINT64_MAX
//! @brief If this macro is defined, then the target platform provides std::uint64_t.
#define KM_HAS_UINT64 1
#endif

// Availability tests for various C++ standard features introduced after C++17.

// [C++20] char8_t
#if __cpp_char8_t >= 201811L
//! @brief If this macro is defined, then char8_t is available [C++20].
#define KM_HAS_CHAR8 1
#endif

// [C++20] Efficient waiting on atomic values.
#if __cpp_lib_atomic_wait >= 201907L
//! @brief If this macro is defined, then wait() and notify_one()/notify_all() functions are available for atomic types [C++20].
#define KM_HAS_ATOMIC_WAIT 1
#endif
