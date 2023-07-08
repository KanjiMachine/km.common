//!
//! @file   km/scoped_value.inl
//! @author KanjiMachine
//! @brief  RAII value change utility.
//!

#pragma once

#include "scoped_value.h"

// C++
#include <utility>

#include "constexpr_utils.h"

namespace km
{

template<typename T>
template<typename U, typename>
T default_scoped_value_setter<T>::operator()(T& t_object, U&& t_value)
{
	using km::exchange;
	return exchange(t_object, std::forward<U>(t_value));
}

template<typename T, typename Setter>
template<typename U, typename, typename>
scoped_value<T, Setter>::scoped_value(T& t_object, U&& t_value) :
	Setter{},
	m_object{ t_object },
	m_previous_value{ Setter::operator()(m_object, std::forward<U>(t_value)) }
{
}

template<typename T, typename Setter>
template<typename U, typename, typename>
scoped_value<T, Setter>::scoped_value(T& t_object, U&& t_value, Setter const& t_setter) :
	Setter{ t_setter },
	m_object{ t_object },
	m_previous_value{ Setter::operator()(m_object, std::forward<U>(t_value)) }
{
}

template<typename T, typename Setter>
template<typename U, typename, typename>
scoped_value<T, Setter>::scoped_value(T& t_object, U&& t_value, Setter&& t_setter) :
	Setter{ std::move(t_setter) },
	m_object{ t_object },
	m_previous_value{ Setter::operator()(m_object, std::forward<U>(t_value)) }
{
}

template<typename T, typename Setter>
scoped_value<T, Setter>::~scoped_value()
{
	// Prioritize move over copy.
	if constexpr (traits::is_scoped_value_setter<Setter, T, T&&>::value)
	{
		Setter::operator()(m_object, std::move(m_previous_value));
	}
	else
	{
		Setter::operator()(m_object, m_previous_value);
	}
}

template<typename T, typename U, typename>
scoped_value<T> make_scoped_value(T& t_object, U&& t_value)
{
	return scoped_value<T>{ t_object, std::forward<U>(t_value) };
}

}
