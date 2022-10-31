//!
//! @file   KM/MacroUtils.h
//! @author KanjiMachine
//! @brief  Collection of useful macros.
//!

#pragma once

//! @brief Join two tokens into one.
//! Use this macro if the tokens are macro parameters and you need to use their expanded value.
//! @param T_PREFIX The first part to join.
//! @param T_SUFFIX The second part to join.
#define KM_JOIN(T_PREFIX, T_SUFFIX) \
  KM_JOIN_(T_PREFIX, T_SUFFIX)

//! @brief Force the compiler/linker to not discard a variable/function even if it's not used.
//! This attribute can be used to ensure that static variables whose initializers have side effects are never discarded.
//! A note about the attributes:
//! - [[maybe_unused]] Standard attribute that informs the compiler to not omit warnings if the given name is unused.
//! - [[gnu::used]] (GCC, Clang) Forces the compiler to not discard the symbol, even if it appears as unused.
//! - [[gnu::retain]] (GCC, Clang) Forces the linker to not discard the symbol, even if it appears as unused. It seems like it's supported only for ELF targets, so we omit it for the moment.
#define KM_USED \
  [[maybe_unused, gnu::used/*, gnu::retain*/]]

#include "MacroUtils.inl"
