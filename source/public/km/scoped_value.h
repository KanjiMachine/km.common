//!
//! \file   km/scoped_value.h
//! \author KanjiMachine
//! \brief  RAII value change utility.
//!

#pragma once

// C++
#include <type_traits>

namespace km
{

namespace traits
{

//! \brief Type traits class that determines whether a certain class is a scoped_value setter or not.
//! \tparam Setter The setter class.
//! \tparam To The type of the value being assigned to.
//! \tparam From The type of the value being assigned from.
template<typename Setter, typename To, typename From>
struct is_scoped_value_setter : std::bool_constant<
	std::conjunction_v<
		std::is_copy_constructible<Setter>,
		std::is_same<decltype(std::declval<Setter>()(std::declval<To&>(), std::declval<From>())), To>
	>
> {};

//! \brief Compile-time constant equal to true if a type is a scoped_value setter.
//! \tparam Setter The type to check.
//! \tparam To The type of the value to assign to.
//! \tparam From The type of the value to assign from.
template<typename Setter, typename To, typename From>
constexpr bool is_scoped_value_setter_v = is_scoped_value_setter<Setter, To, From>::value;

}

//! \brief Default value setter class implementation that performs move/copy assignment via exchange.
//! \tparam T The type on which the setter operates.
template<typename T>
class default_scoped_value_setter
{
public:
	//! \brief Set operation.
	//! \param t_object The object to assign.
	//! \param t_value The new value.
	//! \return The previous value of t_object.
	template<typename U, std::enable_if_t<std::is_assignable_v<T&, U>>* = nullptr>
	T operator()(T& t_object, U&& t_value);
};

//! \brief RAII utility class that sets the value of an object and reverts it back when it goes out of scope.
//! \details Objects of this class are usually created on the stack, which guarantees that the previous value gets
//! restored even if an exception passes through the current scope.
//! \tparam T The type of the object to modify.
//! \tparam Setter Value setter class that provides the set operations.
template<typename T, typename Setter = default_scoped_value_setter<T>>
class scoped_value : private Setter
{
	static_assert(std::disjunction_v<
		traits::is_scoped_value_setter<Setter, T, T const&>,
		traits::is_scoped_value_setter<Setter, T, T&&>
	>, "Setter must be a valid setter for T.");

public:
	//! \brief Create a scoped setter.
	//! \param t_object The object to modify.
	//! \param t_value The value to assign to the object for the duration of the current scope.
	//! \param t_setter_args Arguments to forward to the constructor of Setter.
	template<typename U, typename ...Args, std::enable_if_t<traits::is_scoped_value_setter_v<Setter, T, U>>* = nullptr>
	explicit scoped_value(T& t_object, U&& t_value, Args&& ...t_setter_args);

	~scoped_value();

private:
	T& m_object;
	T m_previous_value;
};

//! \brief Create a scoped setter using the default value setter.
//! \param t_object The object to modify.
//! \param t_value The value to assign to the object for the duration of the current scope.
template<typename T, typename U, std::enable_if_t<traits::is_scoped_value_setter_v<default_scoped_value_setter<T>, T, U>>* = nullptr>
[[nodiscard]] scoped_value<T, default_scoped_value_setter<T>> make_scoped_value(T& t_object, U&& t_value);

}

#include "scoped_value.inl"
