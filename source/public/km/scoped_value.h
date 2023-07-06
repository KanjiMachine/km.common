//!
//! @file   km/scoped_value.h
//! @author KanjiMachine
//! @brief  RAII value change utility.
//!

#pragma once

// C++
#include <type_traits>

namespace km
{
namespace traits
{
//! @brief Type traits class that determines whether a certain class is a ScopedValue setter or not.
//! @tparam TSetter The setter class.
//! @tparam TValue The type of the value being assigned to.
//! @tparam UValue The type of the value being assigned from.
template<typename TSetter, typename TValue, typename UValue>
struct IsScopedValueSetter : std::bool_constant<
	std::conjunction_v<
		std::is_copy_constructible<TSetter>,
		std::is_same<decltype(std::declval<TSetter>()(std::declval<TValue&>(), std::declval<UValue>())), TValue>
	>
>
{
};
}

//! @brief Default value setter class implementation that performs move/copy assignment via exchange.
//! @tparam T The type on which the setter operates.
template<typename T>
struct DefaultScopedValueSetter
{
	//! @brief Set operation.
	//! @param t_object The object to assign.
	//! @param t_newValue The new value.
	//! @return The previous value of t_object.
	template<typename U, typename = std::enable_if_t<std::is_assignable_v<T&, U>>>
	T operator()(T& t_object, U&& t_newValue);
};

//! @brief RAII utility class that sets the value of an object and reverts it back when it goes out of scope.
//! Objects of this class are usually created on the stack, which guarantees that the previous value gets
//! restored even if an exception passes through the current scope.
//! @tparam T The type of the object to modify.
//! @tparam TSetter Value setter class that provides the set operations.
template<typename TValue, typename TSetter = DefaultScopedValueSetter<TValue>>
class ScopedValue : private TSetter
{
	static_assert(std::disjunction_v<
		traits::IsScopedValueSetter<TSetter, TValue, TValue const&>,
		traits::IsScopedValueSetter<TSetter, TValue, TValue&&>
	>, "TSetter must be a valid setter for type TValue.");

public:
	using Setter = TSetter;

public:
	//! @brief Create a scoped setter.
	//! This constructor is enabled iff the value setter class is default constructible.
	//! @param t_object The object to modify.
	//! @param t_newValue The value to assign to the object for the duration of the current scope.
	template<typename UValue, typename USetter = TSetter, typename = std::enable_if_t<std::conjunction_v<std::is_default_constructible<USetter>, traits::IsScopedValueSetter<USetter, TValue, UValue>>>>
	explicit ScopedValue(TValue& t_object, UValue&& t_newValue);

	//! @brief Create a scoped setter.
	//! This constructor is enabled iff the value setter class is copy constructible.
	//! @param t_object The object to modify.
	//! @param t_newValue The value to assign to the object for the duration of the current scope.
	//! @param t_setter The setter object used to initialize this scoped value's setter.
	template<typename UValue, typename USetter = TSetter, typename = std::enable_if_t<std::conjunction_v<std::is_copy_constructible<USetter>, traits::IsScopedValueSetter<USetter, TValue, UValue>>>>
	explicit ScopedValue(TValue& t_object, UValue&& t_newValue, TSetter const& t_setter);

	//! @brief Create a scoped setter.
	//! This constructor is enabled iff the value setter class is move constructible.
	//! @param t_object The object to modify.
	//! @param t_newValue The value to assign to the object for the duration of the current scope.
	//! @param t_setter The setter object used to initialize this scoped value's setter.
	template<typename UValue, typename USetter = TSetter, typename = std::enable_if_t<std::conjunction_v<std::is_move_constructible<USetter>, traits::IsScopedValueSetter<USetter, TValue, UValue>>>>
	explicit ScopedValue(TValue& t_object, UValue&& t_newValue, TSetter&& t_setter);

	~ScopedValue();

private:
	TValue& m_object;
	TValue m_previousValue;
};

//! @brief Create a scoped setter using the default value setter.
//! This function is enabled iff the default value setter class is default constructible.
//! @param t_object The object to modify.
//! @param t_newValue The value to assign to the object for the duration of the current scope.
template<typename T, typename U, typename = std::enable_if_t<std::conjunction_v<std::is_default_constructible<typename ScopedValue<T>::Setter>, traits::IsScopedValueSetter<typename ScopedValue<T>::Setter, T, U>>>>
[[nodiscard]] ScopedValue<T> makeScopedValue(T& t_object, U&& t_newValue);
}

#include "scoped_value.inl"
