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
//! @tparam Setter The setter class.
//! @tparam To The type of the value being assigned to.
//! @tparam From The type of the value being assigned from.
template<typename Setter, typename To, typename From>
struct is_scoped_value_setter : std::bool_constant<
	std::conjunction_v<
		std::is_copy_constructible<Setter>,
		std::is_same<decltype(std::declval<Setter>()(std::declval<To&>(), std::declval<From>())), To>
	>
>
{
};

}

//! @brief Default value setter class implementation that performs move/copy assignment via exchange.
//! @tparam T The type on which the setter operates.
template<typename T>
struct default_scoped_value_setter
{
	//! @brief Set operation.
	//! @param t_object The object to assign.
	//! @param t_value The new value.
	//! @return The previous value of t_object.
	template<typename U, typename = std::enable_if_t<std::is_assignable_v<T&, U>>>
	T operator()(T& t_object, U&& t_value);
};

//! @brief RAII utility class that sets the value of an object and reverts it back when it goes out of scope.
//! Objects of this class are usually created on the stack, which guarantees that the previous value gets
//! restored even if an exception passes through the current scope.
//! @tparam T The type of the object to modify.
//! @tparam Setter Value setter class that provides the set operations.
template<typename T, typename Setter = default_scoped_value_setter<T>>
class scoped_value : private Setter
{
	static_assert(std::disjunction_v<
		traits::is_scoped_value_setter<Setter, T, T const&>,
		traits::is_scoped_value_setter<Setter, T, T&&>
	>, "Setter must be a valid setter for T.");

public:
	using setter_t = Setter;

public:
	//! @brief Create a scoped setter.
	//! This constructor is enabled iff the value setter class is default constructible.
	//! @param t_object The object to modify.
	//! @param t_value The value to assign to the object for the duration of the current scope.
	template<typename U, typename USetter = Setter, typename = std::enable_if_t<std::conjunction_v<std::is_default_constructible<USetter>, traits::is_scoped_value_setter<USetter, T, U>>>>
	explicit scoped_value(T& t_object, U&& t_value);

	//! @brief Create a scoped setter.
	//! This constructor is enabled iff the value setter class is copy constructible.
	//! @param t_object The object to modify.
	//! @param t_value The value to assign to the object for the duration of the current scope.
	//! @param t_setter The setter object used to initialize this scoped value's setter.
	template<typename U, typename USetter = Setter, typename = std::enable_if_t<std::conjunction_v<std::is_copy_constructible<USetter>, traits::is_scoped_value_setter<USetter, T, U>>>>
	explicit scoped_value(T& t_object, U&& t_value, Setter const& t_setter);

	//! @brief Create a scoped setter.
	//! This constructor is enabled iff the value setter class is move constructible.
	//! @param t_object The object to modify.
	//! @param t_value The value to assign to the object for the duration of the current scope.
	//! @param t_setter The setter object used to initialize this scoped value's setter.
	template<typename U, typename USetter = Setter, typename = std::enable_if_t<std::conjunction_v<std::is_move_constructible<USetter>, traits::is_scoped_value_setter<USetter, T, U>>>>
	explicit scoped_value(T& t_object, U&& t_value, Setter&& t_setter);

	~scoped_value();

private:
	T& m_object;
	T m_previous_value;
};

//! @brief Create a scoped setter using the default value setter.
//! This function is enabled iff the default value setter class is default constructible.
//! @param t_object The object to modify.
//! @param t_value The value to assign to the object for the duration of the current scope.
template<typename T, typename U, typename = std::enable_if_t<std::conjunction_v<std::is_default_constructible<typename scoped_value<T>::setter_t>, traits::is_scoped_value_setter<typename scoped_value<T>::setter_t, T, U>>>>
[[nodiscard]] scoped_value<T> make_scoped_value(T& t_object, U&& t_value);

}

#include "scoped_value.inl"
