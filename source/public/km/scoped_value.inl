//!
//! \file   km/scoped_value.inl
//! \author KanjiMachine
//! \brief  RAII value change utility.
//!

#pragma once

#include "scoped_value.h"

// C++
#include <utility>

#include "constexpr_utils.h"

namespace km
{

template<typename T>
template<typename U, std::enable_if_t<std::is_assignable_v<T&, U>>*>
T default_scoped_value_setter<T>::operator()(T& t_object, U&& t_value)
{
	using km::exchange;
	return exchange(t_object, std::forward<U>(t_value));
}

template<typename T, typename Setter>
template<typename U, typename ...Args, std::enable_if_t<traits::is_scoped_value_setter_v<Setter, T, U>>*>
scoped_value<T, Setter>::scoped_value(T& t_object, U&& t_value, Args&& ...t_setter_args) :
	Setter{ std::forward<Args>(t_setter_args)... },
	m_object{ t_object },
	m_previous_value{ Setter::operator()(m_object, std::forward<U>(t_value)) }
{
}

template<typename T, typename Setter>
scoped_value<T, Setter>::~scoped_value()
{
	// Prioritize move over copy.
	if constexpr (traits::is_scoped_value_setter_v<Setter, T, T&&>)
	{
		Setter::operator()(m_object, std::move(m_previous_value));
	}
	else
	{
		Setter::operator()(m_object, m_previous_value);
	}
}

template<typename T, typename U, std::enable_if_t<traits::is_scoped_value_setter_v<default_scoped_value_setter<T>, T, U>>*>
scoped_value<T, default_scoped_value_setter<T>> make_scoped_value(T& t_object, U&& t_value)
{
	return scoped_value<T, default_scoped_value_setter<T>>{ t_object, std::forward<U>(t_value) };
}

}
