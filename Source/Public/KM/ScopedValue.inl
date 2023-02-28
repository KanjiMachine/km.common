//!
//! @file   KM/ScopedValue.inl
//! @author KanjiMachine
//! @brief  RAII value change utility.
//!

#pragma once

#include "ScopedValue.h"

#include "ConstexprUtils.h"

// C++
#include <utility>

namespace km
{
template<typename T>
template<typename, typename>
T DefaultScopedValueSetter<T>::operator()(T& t_object, T const& t_newValue)
{
	return km::exchange(t_object, t_newValue);
}

template<typename T>
template<typename, typename>
T DefaultScopedValueSetter<T>::operator()(T& t_object, T&& t_newValue)
{
	return km::exchange(t_object, std::move(t_newValue));
}

template<typename T, typename TSetter>
template<typename, typename, typename>
ScopedValue<T, TSetter>::ScopedValue(T& t_object, T const& t_newValue) :
	TSetter(),
	m_object(t_object),
	m_previousValue(static_cast<TSetter&>(*this)(m_object, t_newValue))
{
}

template<typename T, typename TSetter>
template<typename, typename, typename>
ScopedValue<T, TSetter>::ScopedValue(T& t_object, T&& t_newValue) :
	TSetter(),
	m_object(t_object),
	m_previousValue(static_cast<TSetter&>(*this)(m_object, std::move(t_newValue)))
{
}

template<typename T, typename TSetter>
template<typename, typename, typename>
ScopedValue<T, TSetter>::ScopedValue(T& t_object, T const& t_newValue, TSetter const& t_setter) :
	TSetter(t_setter),
	m_object(t_object),
	m_previousValue(static_cast<TSetter&>(*this)(m_object, t_newValue))
{
}

template<typename T, typename TSetter>
template<typename, typename, typename>
ScopedValue<T, TSetter>::ScopedValue(T& t_object, T&& t_newValue, TSetter const& t_setter) :
	TSetter(t_setter),
	m_object(t_object),
	m_previousValue(static_cast<TSetter&>(*this)(m_object, std::move(t_newValue)))
{
}

template<typename T, typename TSetter>
ScopedValue<T, TSetter>::~ScopedValue()
{
	// Prioritize move set over copy set.
	if constexpr (traits::ScopedValueTraits<TSetter, T>::kHasMoveSet)
	{
		static_cast<TSetter&>(*this)(m_object, std::move(m_previousValue));
	}
	else
	{
		static_cast<TSetter&>(*this)(m_object, m_previousValue);
	}
}

template<typename T, typename>
ScopedValue<T> makeScopedValue(T& t_object, T const& t_newValue)
{
	return ScopedValue<T>{ t_object, t_newValue };
}

template<typename T, typename>
ScopedValue<T> makeScopedValue(T& t_object, T&& t_newValue)
{
	return ScopedValue<T>{ t_object, std::move(t_newValue) };
}
}
