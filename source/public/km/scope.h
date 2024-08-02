//!
//! \file   km/scope.h
//! \author KanjiMachine
//! \brief  Execute functions upon exiting a scope.
//!

#pragma once

// C++
#include <type_traits>

namespace km
{

//! \brief Alternative to std::experimental::scope_exit (a standard library extension as of C++20).
//! \details It allows to call a function (the exit function) when the scope containing this object is exited.
//! Upon construction, the scope object is 'active' (the exit function is called on destroy); calling 'release()' makes the scope object 'inactive' (the exit function is not called anymore).
//! \tparam ExitFunction The type of the function to call on scope exit; it must be a callable object with signature 'void(void)'.
template<typename ExitFunction>
class scope_exit
{
	static_assert(std::is_invocable_v<ExitFunction>, "km::scope_exit: ExitFunction must be a callable object with signature 'void(void)'.");

public:
	//! \brief Create an 'active' scope object.
	//! \param t_exit_function The function to call when the scope is exited.
	scope_exit(ExitFunction&& t_exit_function);
	scope_exit(scope_exit const&) = delete;
	scope_exit(scope_exit&&) noexcept;
	~scope_exit();

	//! \brief Make this scope object 'inactive' (the exit function won't be called anymore).
	void release();

	scope_exit& operator=(scope_exit const&) = delete;
	scope_exit& operator=(scope_exit&&) noexcept;

private:
	ExitFunction m_exit_function;
	bool m_call_exit_function_on_destroy;
};

}

#include "scope.inl"
