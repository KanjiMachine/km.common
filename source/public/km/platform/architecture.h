//!
//! \file   km/platform/architecture.h
//! \author KanjiMachine
//! \brief  Platform hardware architecture detection header.
//!

#pragma once

#if defined(i386) || defined(__i386__) || defined(__i386) || defined(_M_IX86)
//! \brief The architecture is a 32-bit Intel/AMD CPU.
#define KM_ARCHITECTURE_X86 1
#endif

#if defined(__X86_64__) || defined(_M_X64)
//! \brief The architecture is a 64-bit Intel/AMD CPU.
#define KM_ARCHITECTURE_X86_64 1
#endif
