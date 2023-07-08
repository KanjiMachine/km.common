//!
//! @file   km/traits.h
//! @author KanjiMachine
//! @brief  An extension of STL header <type_traits>.
//!

#pragma once

// C++
#include <cstddef>
#include <type_traits>

#include "platform.h"

namespace km::traits
{

//! @brief Check if a number is a power of 2 or not.
//! This function can be used in constant evaluation.
//! @param t_value The numeric value to check.
//! @return true if it's a power of 2; false otherwise.
template<typename T, typename = std::enable_if_t<std::is_unsigned_v<T>>>
constexpr bool is_power_of_2(T t_value)
{
	return (t_value != 0) && ((t_value & (t_value - 1)) == 0);
}

//! Replacement of std::type_identity (C++20).
template<typename T>
struct type_identity
{
	using type = T;
};

//! Replacement of std::type_identity_t (C++20).
template<typename T>
using type_identity_t = typename type_identity<T>::type;

//! @brief Trait class that determines if the type is a char type or not.
//! @tparam T The type to check.
template<typename T>
struct is_char_type : std::false_type {};

template<>
struct is_char_type<char> : std::true_type {};

template<>
struct is_char_type<wchar_t> : std::true_type {};

#if KM_HAS_CHAR8
template<>
struct is_char_type<char8_t> : std::true_type {};
#endif

template<>
struct is_char_type<char16_t> : std::true_type {};

template<>
struct is_char_type<char32_t> : std::true_type {};

//! @brief Compile-time constant equal to true iff the type is a char type.
//! @tparam T The type to check.
template<typename T>
constexpr bool is_char_type_v = is_char_type<T>::value;

//! @brief Compile-time constant that can be used as condition for a static_assert() inside a template to explicitly state that the check should always fail if the containing code path is instantiated.
//! Any template type parameter from the enclosing template can be used.
template<typename>
constexpr bool static_error_v = false;

//! @brief Trait class that computes the logical XOR between the trait classes in the list.
//! All the trait classes passed as argument are evaluated.
//! @tparam ...Traits List of trait classes to combine.
template<typename ...Traits>
struct exclusive_disjunction : std::bool_constant<(false ^ ... ^ Traits::value)> {};

//! @brief Compile-time constant equal to the logical XOR between the trait classes in the list.
//! All the trait classes passed as argument are evaluated.
//! @tparam ...Traits List of trait classes to combine.
template<typename ...Traits>
constexpr bool exclusive_disjunction_v = exclusive_disjunction<Traits...>::value;

//! @brief Trait class that checks if only one trait class in a list of classes is active.
//! All the trait classes passed as argument are evaluated.
//! @tparam ...Traits List of trait classes.
template<typename ...Traits>
struct only_one : std::bool_constant<((0 + ... + int(Traits::value)) == 1)> {};

//! @brief Compile-time constant equal to true iff only one trait class in a list of classes is active.
//! All the trait classes passed as argument are evaluated.
//! @tparam ...Traits List of trait classes.
template<typename ...Traits>
constexpr bool only_one_v = only_one<Traits...>::value;

//! @brief Trait class that checks if a type belongs to a types list.
//! @tparam T The type to check.
//! @tparam U The head of the types list.
//! @tparam ...OtherTypes The rest of the types list.
template<typename T, typename U, typename ...OtherTypes>
struct is_any_of {};

template<typename T, typename U>
struct is_any_of<T, U> : std::is_same<T, U> {};

template<typename T, typename U, typename V, typename ...OtherTypes>
struct is_any_of<T, U, V, OtherTypes...> : std::disjunction<
	std::is_same<T, U>,
	is_any_of<T, V, OtherTypes...>
> {};

//! @brief Compile-time constant equal to true if a type belongs to a list of types.
//! @tparam T The type to check.
//! @tparam U The head of the list of types.
//! @tparam ...OtherTypes The rest of the list of types.
template<typename T, typename U, typename... OtherTypes>
constexpr bool is_any_of_v = is_any_of<T, U, OtherTypes...>::value;

//! @brief Trait class that provides the index of the first occurrence of a type in a list of types.
//! If the type is not in the list, then a compile-time error occurs.
//! @tparam T The type whose index is requested.
//! @tparam ...Types The list of types.
template<typename T, typename ...Types>
struct index_of
{
	// Triggered only in case of empty list.
	static_assert(std::is_same_v<T, T>, "T is not in the provided list of types.");
};

template<typename T, typename FirstType, typename ...OtherTypes>
struct index_of<T, FirstType, OtherTypes...> : std::integral_constant<
	std::size_t,
	std::is_same_v<T, FirstType> ? 0 : (1 + index_of<T, OtherTypes...>::value)
> {};

//! @brief Compile-time constant that equals to the index of the first occurrence of a type in a list of types.
//! If the type is not in the list, then a compile-time error occurs.
//! @tparam T The type whose index is requested.
//! @tparam ...Types The list of types.
template<typename T, typename ...Types>
static constexpr std::size_t index_of_v = index_of<T, Types...>::value;

//! @brief Trait class that provides the type at a specific index in a list of types.
//! @tparam Index The index of the type in the list.
//! @tparam ...Types The list of types.
template<std::size_t Index, typename ...Types>
struct type_at {};

template<typename FirstType, typename ...OtherTypes>
struct type_at<0, FirstType, OtherTypes...>
{
	using type = FirstType;
};

template<std::size_t Index, typename FirstType, typename ...OtherTypes>
struct type_at<Index, FirstType, OtherTypes...>
{
	using type = type_at<Index - 1, OtherTypes...>;
};

//! @brief Trait class that tells whether a type is convertible to another type only by adding cv (const/volatile) qualifiers.
//! @tparam T The type to convert from.
//! @tparam U The type to convert to.
template<typename T, typename U>
struct is_cv_convertible : std::conjunction<
	std::is_same<std::remove_cv_t<T>, std::remove_cv_t<U>>,
	std::is_convertible<T*, U*>
> {};

//! @brief Compile-time constant equal to true if a type is convertible to another type only by adding cv (const/volatile) qualifiers.
//! @tparam T The type to convert from.
//! @tparam U The type to convert to.
template<typename T, typename U>
static constexpr bool is_cv_convertible_v = is_cv_convertible<T, U>::value;

//! @brief Compile-time list of types.
//! @tparam ...Types The types in the list.
template<typename ...Types>
struct type_list
{
	//! @brief The length of this type list.
	static constexpr std::size_t size = sizeof...(Types);

	//! @brief km::traits::index_of_v for this type list.
	//! @tparam T The type to get the index of.
	template<typename T>
	static constexpr bool index_of_v = index_of<T, Types...>::value;

	//! @brief km::traits::type_at for this type list.
	//! @tparam Index The index of the type.
	template<std::size_t Index>
	using type_at_t = typename type_at<Index, Types...>::type;
};

//! @brief Trait class that extracts the return type and argument types from a pointer-to-function type.
//! @tparam T The pointer-to-function type.
template<typename T>
struct function_traits {};

template<typename ReturnValue, typename ...Args>
struct function_traits<ReturnValue(*)(Args...)>
{
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
};

//! @brief Trait class that extracts the object type and variable type from a pointer-to-member-object type.
//! @tparam T The pointer-to-member-object type.
template<typename T>
struct member_object_traits {};

template<typename Object, typename Type>
struct member_object_traits<Type (Object::*)>
{
	using object_type = Object;
	using type = Type;
};

//! @brief Trait class that extracts the object type, return type, argument types and object cvr-qualifiers from a pointer-to-member-function type.
//! @tparam T The pointer-to-member-function type.
template<typename T>
struct member_function_traits {};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...)>
{
	using object_type = Object;
	using object_cvr_type = Object;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = false;
	static constexpr bool object_is_volatile = false;
	static constexpr bool object_is_reference = false;
	static constexpr bool object_is_rvalue_reference = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const>
{
	using object_type = Object;
	using object_cvr_type = Object const;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = true;
	static constexpr bool object_is_volatile = false;
	static constexpr bool object_is_reference = false;
	static constexpr bool object_is_rvalue_reference = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) volatile>
{
	using object_type = Object;
	using object_cvr_type = Object volatile;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = false;
	static constexpr bool object_is_volatile = true;
	static constexpr bool object_is_reference = false;
	static constexpr bool object_is_rvalue_reference = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const volatile>
{
	using object_type = Object;
	using object_cvr_type = Object const volatile;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = true;
	static constexpr bool object_is_volatile = true;
	static constexpr bool object_is_reference = false;
	static constexpr bool object_is_rvalue_reference = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) &>
{
	using object_type = Object;
	using object_cvr_type = Object&;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = false;
	static constexpr bool object_is_volatile = false;
	static constexpr bool object_is_reference = true;
	static constexpr bool object_is_rvalue_reference = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const&>
{
	using object_type = Object;
	using object_cvr_type = Object const&;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = true;
	static constexpr bool object_is_volatile = false;
	static constexpr bool object_is_reference = true;
	static constexpr bool object_is_rvalue_reference = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) volatile&>
{
	using object_type = Object;
	using object_cvr_type = Object volatile&;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = false;
	static constexpr bool object_is_volatile = true;
	static constexpr bool object_is_reference = true;
	static constexpr bool object_is_rvalue_reference = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const volatile&>
{
	using object_type = Object;
	using object_cvr_type = Object const volatile&;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = true;
	static constexpr bool object_is_volatile = true;
	static constexpr bool object_is_reference = true;
	static constexpr bool object_is_rvalue_reference = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) &&>
{
	using object_type = Object;
	using object_cvr_type = Object&&;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = false;
	static constexpr bool object_is_volatile = false;
	static constexpr bool object_is_reference = true;
	static constexpr bool object_is_rvalue_reference = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const&&>
{
	using object_type = Object;
	using object_cvr_type = Object const&&;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = true;
	static constexpr bool object_is_volatile = false;
	static constexpr bool object_is_reference = true;
	static constexpr bool object_is_rvalue_reference = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) volatile&&>
{
	using object_type = Object;
	using object_cvr_type = Object volatile&&;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = false;
	static constexpr bool object_is_volatile = true;
	static constexpr bool object_is_reference = true;
	static constexpr bool object_is_rvalue_reference = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const volatile&&>
{
	using object_type = Object;
	using object_cvr_type = Object const volatile&&;
	using return_type = ReturnValue;
	using argument_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool object_is_const = true;
	static constexpr bool object_is_volatile = true;
	static constexpr bool object_is_reference = true;
	static constexpr bool object_is_rvalue_reference = true;
};

//! @brief Trait class that checks whether the type is a pointer to non-member object or not.
//! @tparam T The type to check.
template<typename T>
struct is_object_pointer : std::conjunction<
	std::is_pointer<T>,
	std::negation<
		std::is_function<
			std::remove_pointer_t<T>
		>
	>
> {};

//! @brief Compile-time constant equal to true iff the type is a pointer to non-member object or not.
//! @tparam T The type to check.
template<typename T>
constexpr bool is_object_pointer_v = is_object_pointer<T>::value;

//! @brief Trait class that checks whether the type is a pointer to non-member function or not.
//! @tparam T The type to check.
template<typename T>
struct is_function_pointer : std::conjunction<
	std::is_pointer<T>,
	std::is_function<
		std::remove_pointer_t<T>
	>
> {};

//! @brief Compile-time constant equal to true iff the type is a pointer to non-member function or not.
//! @tparam T The type to check.
template<typename T>
constexpr bool is_function_pointer_v = is_function_pointer<T>::value;

//! @brief Trait class that determines whether the class type provides a static member operator new with a specific signature.
//! @tparam T The type to check.
//! @tparam ArgsList Type list of the arguments used to invoke operator new.
template<typename T, typename ArgsList, typename = void>
struct has_member_operator_new : std::false_type {};

template<typename T, typename ...Args>
struct has_member_operator_new<T, type_list<Args...>, std::enable_if_t<std::is_same_v<void*, decltype(T::operator new(std::declval<std::size_t>(), std::declval<Args>()...))>>> : std::true_type {};

//! @brief Compile-time constant equal to true if the class type provides a static member operator new with a specific signature.
//! @tparam T The type to check.
//! @tparam ...Args The type of the arguments used to invoke operator new.
template<typename T, typename ...Args>
constexpr bool has_member_operator_new_v = has_member_operator_new<T, type_list<Args...>>::value;

//! @brief Trait class that determines whether the class type provides a static member operator delete with a specific signature.
//! @tparam T The type to check.
//! @tparam ArgsList Type list of the arguments used to invoke operator delete.
template<typename T, typename ArgsList, typename = void>
struct has_member_operator_delete : std::false_type {};

template<typename T, typename ...Args>
struct has_member_operator_delete<T, type_list<Args...>, std::enable_if_t<std::is_same_v<void*, decltype(T::operator delete(std::declval<void*>(), std::declval<Args>()...))>>> : std::true_type {};

//! @brief Compile-time constant equal to true if the class type provides a static member operator delete with a specific signature.
//! @tparam T The type to check.
//! @tparam ...Args The type of the arguments used to invoke operator delete.
template<typename T, typename ...Args>
constexpr bool has_member_operator_delete_v = has_member_operator_delete<T, type_list<Args...>>::value;

//! @brief Get the address of an overloaded function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded function.
//! @param t_function Pointer to the overloaded function.
template<typename ...Args, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(*t_function)(Args...)) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...)) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) const) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) volatile) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) const volatile) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) &) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) const&) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) volatile&) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) const volatile&) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) &&) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) const&&) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) volatile&&) { return t_function; }

//! @brief Get the address of an overloaded non-static member function by specifying its arguments types.
//! @tparam ...Args The argument types for the overloaded non-static member function.
//! @param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(ReturnValue(Object::* t_function)(Args...) const volatile&&) { return t_function; }

}
