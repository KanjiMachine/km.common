//!
//! \file   km/macro_utils.h
//! \author KanjiMachine
//! \brief  Collection of useful macros.
//!

#pragma once

//! \brief Join two tokens into one.
//! \details Use this macro if the tokens are macro parameters and you need to use their expanded
//! value.
//! \param T_PREFIX The first part to join.
//! \param T_SUFFIX The second part to join.
#define KM_JOIN(T_PREFIX, T_SUFFIX) KM_JOIN_(T_PREFIX, T_SUFFIX)

//! \brief Macro that unpacks a list of arguments wrapped in parenthesis.
//! \details If you need arguments that can contain commas, then you can require the arguments to be
//! wrapped inside an additional pair of parenthesis, then do the following to unpack the
//! parenthesis during the final expansion.:
//! \code{.cpp}
//!   #define MY_MACRO(MY_ARG) KM_UNPACK MY_ARG
//! \endcode
#define KM_UNPACK(...) __VA_ARGS__

//! \brief Macro that unpacks a list of arguments wrapped in parenthesis and stringifies them.
//! \details If you need arguments that can contain commas, then you can require the arguments to be
//! wrapped inside an additional pair of parenthesis, then do the following to unpack the
//! parenthesis during the final expansion.:
//! \code{.cpp}
//!   #define MY_MACRO(MY_ARG) KM_UNPACK_STRINGIFY MY_ARG
//! \endcode
#define KM_UNPACK_STRINGIFY(...) #__VA_ARGS__

//! \brief Force the compiler/linker to not discard a variable/function even if it's not used.
//! \details This attribute can be used to ensure that static variables whose initializers have side
//! effects are never discarded.
//! \note A note about the attributes:
//! - [[maybe_unused]] Standard attribute that informs the compiler to not omit warnings if the
//!   given name is unused.
//! - [[gnu::used]] (GCC, Clang) Forces the compiler to not discard the symbol, even if it appears
//!   as unused.
//! - [[gnu::retain]] (GCC, Clang) Forces the linker to not discard the symbol, even if it appears
//!   as unused. It seems like it's supported only for ELF targets, so we omit it for the moment.
#define KM_USED KM_USED_

//! \brief Mark a symbol (variable/function/type) as module-local ("hidden", as far as symbol
//! visibility is concerned).
//! \details Module-local symbols won't be exposed nor shared across shared module objects
//! (DLLs/DSOs).
#define KM_MODULE_LOCAL KM_MODULE_LOCAL_

//! \brief Give an hint to the compiler that it should apply Empty Base Class Optimization (EBCO) to
//! the class if possible.
//! \details This macro should be placed in a class definition, between the 'class' keyword and the
//! class name.
//! This hint currently affects only MSVC, which doesn't apply proper empty base class optimization
//! when the class inherits from more than one base class.
#define KM_HINT_EBCO KM_HINT_EBCO_

//! \brief Disable copy semantics for the enclosing class type.
//! \param T_TYPE The class type name. It MUST match the enclosing class' name.
#define KM_NO_COPY(T_TYPE) KM_NO_COPY_(T_TYPE)

//! \brief Disable move semantics for the enclosing class type.
//! \param T_TYPE The class type name. It MUST match the enclosing class' name.
#define KM_NO_MOVE(T_TYPE) KM_NO_MOVE_(T_TYPE)

//! \brief Disable copy and move semantics for the enclosing class type.
//! \param T_TYPE The class type name. It MUST match the enclosing class' name.
#define KM_NO_COPY_NO_MOVE(T_TYPE) KM_NO_COPY_NO_MOVE_(T_TYPE)

//! \brief Declare the enclosing class type as a namespace class.
//! \details Namespace classes are non-instantiable classes that are functionally similar (but not
//! exactly equivalent) to namespaces.
//! \param T_TYPE The class type name. It MUST match the enclosing class' name.
#define KM_NAMESPACE_CLASS(T_TYPE) KM_NAMESPACE_CLASS_(T_TYPE)

#include "macro_utils.inl"
