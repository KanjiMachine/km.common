//!
//! @file   km/scope.inl
//! @author KanjiMachine
//! @brief  Execute functions upon exiting a scope.
//!

#pragma once

#include "scope.h"

// C++
#include <utility>

namespace km
{

template<typename ExitFunction>
scope_exit<ExitFunction>::scope_exit(ExitFunction&& t_exit_function) :
	m_exit_function{ std::move(t_exit_function) },
	m_call_exit_function_on_destroy{ true }
{
}

template<typename ExitFunction>
scope_exit<ExitFunction>::scope_exit(scope_exit&& t_other) noexcept :
	m_exit_function{ std::move(t_other.m_exit_function) },
	m_call_exit_function_on_destroy{ std::exchange(t_other.m_call_exit_function_on_destroy, false) }
{
}

template<typename ExitFunction>
scope_exit<ExitFunction>::~scope_exit()
{
	if (m_call_exit_function_on_destroy)
	{
		m_exit_function();
	}
}

template<typename ExitFunction>
void scope_exit<ExitFunction>::release()
{
	m_call_exit_function_on_destroy = false;
}

template<typename ExitFunction>
scope_exit<ExitFunction>& scope_exit<ExitFunction>::operator=(scope_exit&& t_other) noexcept
{
	if (this != &t_other)
	{
		m_exit_function = std::move(t_other.m_exit_function);
		m_call_exit_function_on_destroy = std::exchange(t_other.m_call_exit_function_on_destroy, false);
	}
	return *this;
}

}
