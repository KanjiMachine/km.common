//!
//! \file    km/posix/gnu_source.h
//! \author  KanjiMachine
//! \brief   Definition of macro _GNU_SOURCE on POSIX systems.
//! \details Include this header to define the macro _GNU_SOURCE when the target system is a
//!          POSIX-compliant system. On non-POSIX platforms, including this header has no effect, so
//!          it's safe to always include it. This header should be included as soon as possible,
//!          possibly as the first include in your .h/.cc file (even before including the
//!          corresponding header file in the .cc file).
//!

#pragma once

#if !defined(_GNU_SOURCE) && __has_include(<unistd.h>)
#define _GNU_SOURCE
#endif
