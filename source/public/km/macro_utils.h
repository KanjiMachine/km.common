//!
//! \file   km/macro_utils.h
//! \author KanjiMachine
//! \brief  Collection of useful macros.
//!

#pragma once

//! \brief Join two tokens into one.
//! \details Use this macro if the tokens are macro parameters and you need to use their expanded value.
//! \param T_PREFIX The first part to join.
//! \param T_SUFFIX The second part to join.
#define KM_JOIN(T_PREFIX, T_SUFFIX) \
	KM_JOIN_(T_PREFIX, T_SUFFIX)

//! \brief Macro that unpacks a list of arguments wrapped in parenthesis.
//! \details If you need arguments that can contain commas, then you can require the arguments to be wrapped inside an additional pair of parenthesis,
//! then do the following to unpack the parenthesis during the final expansion.:
//! \code{.cpp}
//!   #define MY_MACRO(MY_ARG) KM_UNPACK MY_ARG
//! \endcode
#define KM_UNPACK(...) __VA_ARGS__

#define KM_UNPACK_STRINGIFY(...) #__VA_ARGS__

//! \brief Force the compiler/linker to not discard a variable/function even if it's not used.
//! \details This attribute can be used to ensure that static variables whose initializers have side effects are never discarded.
//! \note A note about the attributes:
//! - [[maybe_unused]] Standard attribute that informs the compiler to not omit warnings if the given name is unused.
//! - [[gnu::used]] (GCC, Clang) Forces the compiler to not discard the symbol, even if it appears as unused.
//! - [[gnu::retain]] (GCC, Clang) Forces the linker to not discard the symbol, even if it appears as unused. It seems like it's supported only for ELF targets, so we omit it for the moment.
#define KM_USED \
	[[maybe_unused, gnu::used/*, gnu::retain*/]]

//! \brief Mark a symbol (variable/function/type) as module-local ("hidden", as far as symbol visibility is concerned).
//! \details Module-local symbols won't be exposed nor shared across shared module objects (DLLs/DSOs).
#define KM_MODULE_LOCAL \
	KM_MODULE_LOCAL_

//! \brief Give an hint to the compiler that it should apply Empty Base Class Optimization (EBCO) to the class if possible.
//! \details This macro should be placed in a class definition, between the 'class' keyword and the class name.
//! This hint currently affects only MSVC, which doesn't apply proper empty base class optimization when the class inherits from more than one base class.
#define KM_HINT_EBCO \
	KM_HINT_EBCO_

#include "macro_utils.inl"
