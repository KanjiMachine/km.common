//!
//! @file   KM/ScopedValue.h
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
//! @brief Traits class for ScopedValue setters.
//! @tparam TSetter The value setter class.
//! @tparam T The type that the value setter is evaluated against.
template<typename TSetter, typename TValue>
struct ScopedValueTraits
{
	//! @brief Trait that determines whether the value setter class has a copy set operation with the following signature:
	//!   TValue operator()(TValue& t_object, TValue const& t_value)
	struct HasCopySet : std::is_same<decltype(std::declval<TSetter>()(std::declval<TValue&>(), std::declval<TValue const&>())), TValue>
	{
	};

	//! @brief Bool constant that evaluates to true if the value setter class has a copy set operation for TValue.
	static constexpr bool kHasCopySet = HasCopySet::value;

	//! @brief Trait that determines whether the value setter class has a move set operation with the following signature:
	//!   TValue operator()(TValue& t_object, TValue&& t_value)
	struct HasMoveSet : std::is_same<decltype(std::declval<TSetter>()(std::declval<TValue&>(), std::declval<TValue&&>())), TValue>
	{
	};

	//! @brief Bool constant that evaluates to true if the value setter class has a move set operation for TValue.
	static constexpr bool kHasMoveSet = HasMoveSet::value;

	//! @brief Bool constant that evaluates to true if the value setter class is valid for TValue.
	static constexpr bool kIsSetter = std::conjunction_v<std::is_copy_constructible<TSetter>, std::disjunction<HasCopySet, HasMoveSet>>;
};
}

//! @brief Default value setter class implementation that performs move/copy assignment via std::exchange.
//! @tparam T The type on which the setter operates.
template<typename T>
struct DefaultScopedValueSetter
{
	//! @brief Copy set operation.
	//! @param t_object The object to assign.
	//! @param t_newValue The new value.
	//! @return The previous value of t_object.
	template<typename U = T, typename = std::enable_if_t<std::is_copy_assignable_v<U>>>
	T operator()(T& t_object, T const& t_newValue);

	//! @brief Move set operation.
	//! @param t_object The object to assign.
	//! @param t_newValue The new value.
	//! @return The previous value of t_object.
	template<typename U = T, typename = std::enable_if_t<std::is_move_assignable_v<U>>>
	T operator()(T& t_object, T&& t_newValue);
};

//! @brief RAII utility class that sets the value of an object and reverts it back when it goes out of scope.
//! Objects of this class are usually created on the stack, which guarantees that the previous value gets
//! restored even if an exception passes through the current scope.
//! @tparam T The type of the object to modify.
//! @tparam TSetter Value setter class that provides the set operations.
template<typename T, typename TSetter = DefaultScopedValueSetter<T>>
class ScopedValue : public TSetter
{
	static_assert(traits::ScopedValueTraits<TSetter, T>::kIsSetter, "TSetter is not a valid setter for T.");

public:
	using ValueType = T;
	using ValueSetter = TSetter;

public:
	//! @brief Create a scoped setter.
	//! This constructor is enabled iff the value setter class is default constructible and a copy set operation is available.
	//! @param t_object The object to modify.
	//! @param t_newValue The value to assign to the object for the duration of the current scope.
	template<typename U = ValueType, typename USetter = ValueSetter, typename = std::enable_if_t<std::conjunction_v<std::is_default_constructible<USetter>, typename traits::ScopedValueTraits<USetter, U>::HasCopySet>>>
	explicit ScopedValue(ValueType& t_object, ValueType const& t_newValue);

	//! @brief Create a scoped setter.
	//! This constructor is enabled iff the value setter class is default constructible and a move set operation is available.
	//! @param t_object The object to modify.
	//! @param t_newValue The value to assign to the object for the duration of the current scope.
	template<typename U = ValueType, typename USetter = ValueSetter, typename = std::enable_if_t<std::conjunction_v<std::is_default_constructible<USetter>, typename traits::ScopedValueTraits<USetter, U>::HasMoveSet>>>
	explicit ScopedValue(ValueType& t_object, ValueType&& t_newValue);

	//! @brief Create a scoped setter.
	//! This constructor is enabled iff a copy set operation is available.
	//! @param t_object The object to modify.
	//! @param t_newValue The value to assign to the object for the duration of the current scope.
	template<typename U = ValueType, typename USetter = ValueSetter, typename = std::enable_if_t<traits::ScopedValueTraits<USetter, U>::kHasCopySet>>
	explicit ScopedValue(ValueType& t_object, ValueType const& t_newValue, ValueSetter const& t_setter);

	//! @brief Create a scoped setter.
	//! This constructor is enabled iff a move set operation is available.
	//! @param t_object The object to modify.
	//! @param t_newValue The value to assign to the object for the duration of the current scope.
	template<typename U = ValueType, typename USetter = ValueSetter, typename = std::enable_if_t<traits::ScopedValueTraits<USetter, U>::kHasMoveSet>>
	explicit ScopedValue(ValueType& t_object, ValueType&& t_newValue, ValueSetter const& t_setter);

	~ScopedValue();

private:
	ValueType& m_object;
	ValueType  m_previousValue;
};

//! @brief Create a scoped setter using the default setter.
//! This function is enabled iff the value setter class is default constructible and a copy set operation is available.
//! @param t_object The object to modify.
//! @param t_newValue The value to assign to the object for the duration of the current scope.
template<typename T, typename = std::enable_if_t<std::conjunction_v<std::is_default_constructible<typename ScopedValue<T>::ValueSetter>, typename traits::ScopedValueTraits<typename ScopedValue<T>::ValueSetter, T>::HasCopySet>>>
[[nodiscard]]
ScopedValue<T> makeScopedValue(T& t_object, T const& t_newValue);

//! @brief Create a scoped setter using the default setter.
//! This function is enabled iff the value setter class is default constructible and a move set operation is available.
//! @param t_object The object to modify.
//! @param t_newValue The value to assign to the object for the duration of the current scope.
template<typename T, typename = std::enable_if_t<std::conjunction_v<std::is_default_constructible<typename ScopedValue<T>::ValueSetter>, typename traits::ScopedValueTraits<typename ScopedValue<T>::ValueSetter, T>::HasMoveSet>>>
[[nodiscard]]
ScopedValue<T> makeScopedValue(T& t_object, T&& t_newValue);
}

#include "ScopedValue.inl"
