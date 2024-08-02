//!
//! \file   km/class_utils.h
//! \author KanjiMachine
//! \brief  Class definition utilities.
//!

#pragma once

namespace km
{

//! \brief Utility base class that inhibits copy semantics.
//! \details A class that needs to be non-copyable can inherit (private) from this class.
class no_copy
{
protected:
	no_copy() = default;
	no_copy(no_copy const&) = delete;
	no_copy(no_copy&&) noexcept = default;
	~no_copy() = default;

	no_copy& operator=(no_copy const&) = delete;
	no_copy& operator=(no_copy&&) noexcept = default;
};

//! \brief Utility base class that inhibits move semantics.
//! \details A class that needs to be non-movable can inherit (private) from this class.
class no_move
{
protected:
	no_move() = default;
	no_move(no_move const&) = default;
	no_move(no_move&&) noexcept = delete;
	~no_move() = default;

	no_move& operator=(no_move const&) = default;
	no_move& operator=(no_move&&) noexcept = delete;
};

//! \brief Utility base class that inhibits copy and move semantics.
//! \details A class that needs to be non-copyable and non-movable can inherit (private) from this class.
class no_copy_no_move
{
protected:
	no_copy_no_move() = default;
	no_copy_no_move(no_copy_no_move const&) = delete;
	no_copy_no_move(no_copy_no_move&&) noexcept = delete;
	~no_copy_no_move() = default;

	no_copy_no_move& operator=(no_copy_no_move const&) = delete;
	no_copy_no_move& operator=(no_copy_no_move&&) noexcept = delete;
};

//! \brief Utility base class that defines the inheriting class as a namespace class.
//! \details Namespace classes are non-instantiable classes that are functionally similar to namespaces, although they're not exactly equivalent.
//! Namespace classes can only have static member functions, static member variables, nested types and typedef/using declarations.
class namespace_class
{
protected:
	namespace_class() = delete;
	namespace_class(namespace_class const&) = delete;
	namespace_class(namespace_class&&) = delete;
	~namespace_class() = delete;
	namespace_class& operator=(namespace_class const&) = delete;
	namespace_class& operator=(namespace_class&&) = delete;
};

// MSVC complains that inheriting from base classes with inaccessible or deleted destructor would generate an error if instantiated (which is true).
// However, it seems like the standard allows defining such types, although they cannot be instantiated because the implicitly defined destructor is deleted (but that's the point of 'km::namespace_class').
// MSVC treats the class declaration itself as an error, which shouldn't be the case (the implicit destructor CAN be deleted according to the standard).
// A workaround would be to add a deleted user-provided destructor in each derived class (MSVC only complains when the destructor is implicitly defined); however, this solution looks inferior to using 'km::namespace_class' as base class when it comes to verbosity and clearness of intent.
// Disabling this bogus error (C4624) shouldn't have any major drawbacks; for these reasons, we're (permanently) disabling the error.
#pragma warning(disable:4624)

}
