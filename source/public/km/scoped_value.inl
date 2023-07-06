//!
//! @file   km/scoped_value.inl
//! @author KanjiMachine
//! @brief  RAII value change utility.
//!

#pragma once

#include "scoped_value.h"

#include "constexpr_utils.h"

// C++
#include <utility>

namespace km
{
template<typename TValue>
template<typename UValue, typename>
TValue DefaultScopedValueSetter<TValue>::operator()(TValue& t_object, UValue&& t_newValue)
{
	return km::exchange(t_object, std::forward<UValue>(t_newValue));
}

template<typename TValue, typename TSetter>
template<typename UValue, typename, typename>
ScopedValue<TValue, TSetter>::ScopedValue(TValue& t_object, UValue&& t_newValue) :
	TSetter{},
	m_object{ t_object },
	m_previousValue{ TSetter::operator()(m_object, std::forward<UValue>(t_newValue)) }
{
}

template<typename TValue, typename TSetter>
template<typename UValue, typename, typename>
ScopedValue<TValue, TSetter>::ScopedValue(TValue& t_object, UValue&& t_newValue, TSetter const& t_setter) :
	TSetter{ t_setter },
	m_object{ t_object },
	m_previousValue{ TSetter::operator()(m_object, std::forward<UValue>(t_newValue)) }
{
}

template<typename TValue, typename TSetter>
template<typename UValue, typename, typename>
ScopedValue<TValue, TSetter>::ScopedValue(TValue& t_object, UValue&& t_newValue, TSetter&& t_setter) :
	TSetter{ std::move(t_setter) },
	m_object{ t_object },
	m_previousValue{ TSetter::operator()(m_object, std::forward<UValue>(t_newValue)) }
{
}

template<typename TValue, typename TSetter>
ScopedValue<TValue, TSetter>::~ScopedValue()
{
	// Prioritize move over copy.
	if constexpr (traits::IsScopedValueSetter<TSetter, TValue, TValue&&>::value)
	{
		TSetter::operator()(m_object, std::move(m_previousValue));
	}
	else
	{
		TSetter::operator()(m_object, m_previousValue);
	}
}

template<typename T, typename U, typename>
ScopedValue<T> makeScopedValue(T& t_object, U&& t_newValue)
{
	return ScopedValue<T>{ t_object, std::forward<U>(t_newValue) };
}
}
