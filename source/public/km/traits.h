//!
//! \file   km/traits.h
//! \author KanjiMachine
//! \brief  An extension to the STL header <type_traits>.
//!

#pragma once

#include "platform.h"

// C++
#include <climits>
#include <cstddef>
#include <limits>
#include <type_traits>

namespace km
{

//! \brief Namespace that collects extensions to the standard header <type_traits>.
inline namespace traits
{

//! \brief Compile-time constant that can be used as condition for a static_assert() inside a
//! template to explicitly state that the check should always fail if the containing code path is
//! instantiated.
//! \details Any template type parameter from the enclosing template can be used.
template<typename>
constexpr bool static_error_v = false;

//! \brief Replacement of std::type_identity (C++20).
//! \tparam T The type.
template<typename T>
struct type_identity
{
	using type = T;
};

//! \brief Replacement of std::type_identity_t (C++20).
//! \tparam T The type.
template<typename T>
using type_identity_t = typename type_identity<T>::type;

//! \brief Replacement of std::remove_cvref (C++20).
//! \tparam T The type.
template<typename T>
struct remove_cvref : std::remove_cv<std::remove_reference_t<T>> {};

//! \brief Replacement of std::remove_cvref_t (C++20).
//! \tparam T The type.
template<typename T>
using remove_cvref_t = typename remove_cvref<T>::type;

//! \brief Compile-time switch case statement.
//! \details Case statements are evaluated in the order they appear.
//! If a case statement matches, then the following statements are not evaluated.
//! \tparam CaseType The type to match against the switch statement's type argument.
//! \tparam CaseValue The type to choose if the switch statement's type argument matches CaseType.
//! \sa switch_type
template<typename CaseType, typename CaseValue>
struct switch_case
{
	using type = CaseType;
	using value = CaseValue;
};

//! \brief Compile-time switch default statement.
//! \details The default statement is optional, and can be used only as the very last statement.
//! \tparam DefaultValue The type to choose if the switch statement reaches the default statement.
//! \sa switch_type
template<typename DefaultValue>
struct switch_default
{
	using value = DefaultValue;
};

//! \brief Compile-time switch statement for types.
//! \details This trait is the equivalent of std::conditional for switch statements.
//! If no case statement could be satisfied and there's no default statement, then it fails at
//! compile-time. Use it like this:
//! \code{.cpp}
//!   using my_type = typename switch_type<some_type_to_check,
//!     switch_case<int, bool>,
//!     switch_case<bool, float>,
//!     switch_case<double, my_class>,
//!     // More switch cases...
//!     switch_default<void>
//!   >::type;
//! \endcode
//! \tparam T The type to check.
//! \tparam ...CaseStatements Switch case statements; a sequence of 'switch_case', optionally
//! terminated by 'switch_default'.
//! \sa switch_case
//! \sa switch_default
//! \sa switch_type_t
template<typename T, typename ...CaseStatements>
struct switch_type
{
	static_assert(
		static_error_v<T>,
		"Template switch statement must contain a sequence of 'switch_case' statements and be optionally terminated by a 'default_case' statement."
	);
};

template<typename T>
struct switch_type<T>
{
	static_assert(static_error_v<T>, "Template switch statement cannot be satisfied.");
};

template<typename T, typename DefaultValue>
struct switch_type<T, switch_default<DefaultValue>>
{
	using type = DefaultValue;
};

template<typename T, typename FirstCaseValue, typename ...OtherCaseStatements>
struct switch_type<T, switch_case<T, FirstCaseValue>, OtherCaseStatements...>
{
	using type = FirstCaseValue;
};

template<
	typename T, typename FirstCaseType, typename FirstCaseValue, typename ...OtherCaseStatements>
struct switch_type<T, switch_case<FirstCaseType, FirstCaseValue>, OtherCaseStatements...>
{
	using type = typename switch_type<T, OtherCaseStatements...>::type;
};

//! \brief Compile-time switch statement for types.
//! \details This trait is the equivalent of std::conditional_t for switch statements.
//! If no case statement could be satisfied and there's no default statement, then it fails at
//! compile-time.
//! Use it like this:
//! \code{.cpp}
//!   using my_type = switch_type_t<some_type_to_check,
//!     switch_case<int, bool>,
//!     switch_case<bool, float>,
//!     switch_case<double, my_class>,
//!     // More switch cases...
//!     switch_default<void>
//!   >;
//! \endcode
//! \tparam T The type to check.
//! \tparam ...CaseStatements Switch case statements; a sequence of 'switch_case', optionally
//! terminated by 'switch_default'.
//! \sa switch_case
//! \sa switch_default
//! \sa switch_type
template<typename T, typename ...CaseStatements>
using switch_type_t = typename switch_type<T, CaseStatements...>::type;

//! \brief Trait class that determines if a type is an unqualified type (without cvr-qualifiers).
//! \tparam T The type.
template<typename T>
struct is_unqualified : std::is_same<T, remove_cvref_t<T>> {};

//! \brief Compile-time constant equal to true iff the type is an unqualified type (without
//! cvr-qualifiers).
//! \tparam T The type.
template<typename T>
constexpr bool is_unqualified_v = is_unqualified<T>::value;

//! \brief Trait class that determines whether a floating-point type uses IEEE 754 single precision
//! format (binary32).
//! \tparam T The floating-point type to check.
//! \sa is_ieee_754_single_precision_type_v
template<typename T>
struct is_ieee_754_single_precision_type : std::bool_constant<
	std::numeric_limits<T>::is_iec559 &&
	((sizeof(T) * CHAR_BIT) >= 32) &&
	(std::numeric_limits<T>::radix == 2) &&
	(std::numeric_limits<T>::digits == 24) &&
	(std::numeric_limits<T>::max_exponent == 128)
> {};

//! \brief Compile-time constant equal to true iff the floating-point type uses IEEE 754 single
//! precision format (binary32).
//! \tparam T The floating-point type to check.
//! \sa is_ieee_754_single_precision_type
template<typename T>
constexpr bool is_ieee_754_single_precision_type_v = is_ieee_754_single_precision_type<T>::value;

//! \brief Trait class that determines whether a floating-point type uses IEEE 754 double precision
//! format (binary64).
//! \tparam T The floating-point type to check.
//! \sa is_ieee_754_double_precision_type_v
template<typename T>
struct is_ieee_754_double_precision_type : std::bool_constant<
	std::numeric_limits<T>::is_iec559 &&
	((sizeof(T) * CHAR_BIT) >= 64) &&
	(std::numeric_limits<T>::radix == 2) &&
	(std::numeric_limits<T>::digits == 53) &&
	(std::numeric_limits<T>::max_exponent == 1024)
> {};

//! \brief Compile-time constant equal to true iff the floating-point type uses IEEE 754 double
//! precision format (binary64).
//! \tparam T The floating-point type to check.
//! \sa is_ieee_754_double_precision_type
template<typename T>
constexpr bool is_ieee_754_double_precision_type_v = is_ieee_754_double_precision_type<T>::value;

//! \brief Trait class that determines whether a floating-point type uses IEEE 754 quadruple
//! precision format (binary128).
//! \tparam T The floating-point type to check.
//! \sa is_ieee_754_quadruple_precision_type_v
template<typename T>
struct is_ieee_754_quadruple_precision_type : std::bool_constant<
	std::numeric_limits<T>::is_iec559 &&
	((sizeof(T) * CHAR_BIT) >= 128) &&
	(std::numeric_limits<T>::radix == 2) &&
	(std::numeric_limits<T>::digits == 113) &&
	(std::numeric_limits<T>::max_exponent == 16384)
> {};

//! \brief Compile-time constant equal to true iff the floating-point type uses IEEE 754 quadruple
//! precision format (binary128).
//! \tparam T The floating-point type to check.
//! \sa is_ieee_754_quadruple_precision_type
template<typename T>
constexpr bool is_ieee_754_quadruple_precision_type_v =
	is_ieee_754_quadruple_precision_type<T>::value;

//! \brief Trait class that determines whether a floating-point type uses IEEE 754 double extended
//! precision format (Intel 80-bit format).
//! \tparam T The floating-point type to check.
//! \sa is_ieee_754_double_extended_precision_type_v
template<typename T>
struct is_ieee_754_double_extended_precision_type : std::bool_constant<
	std::numeric_limits<T>::is_iec559 &&
	((sizeof(T) * CHAR_BIT) >= 80) &&
	(std::numeric_limits<T>::radix == 2) &&
	(std::numeric_limits<T>::digits == 64) &&
	(std::numeric_limits<T>::max_exponent == 16384)
> {};

//! \brief Compile-time constant equal to true iff the floating-point type uses IEEE 754 double
//! extended precision format (Intel 80-bit format).
//! \tparam T The floating-point type to check.
//! \sa is_ieee_754_double_extended_precision_type
template<typename T>
constexpr bool is_ieee_754_double_extended_precision_type_v =
	is_ieee_754_double_extended_precision_type<T>::value;

//! \brief Trait class that determines if the type is a char type or not.
//! \tparam T The type to check.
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

template<typename T>
struct is_char_type<T const> : is_char_type<T> {};

template<typename T>
struct is_char_type<T volatile> : is_char_type<T> {};

template<typename T>
struct is_char_type<T const volatile> : is_char_type<T> {};

//! \brief Compile-time constant equal to true iff the type is a char type.
//! \tparam T The type to check.
template<typename T>
constexpr bool is_char_type_v = is_char_type<T>::value;

//! \brief Replacement of std::is_bounded_array (C++20).
//! \tparam T The type to check.
template<typename T>
struct is_bounded_array : std::false_type {};

template<typename T, std::size_t N>
struct is_bounded_array<T[N]> : std::true_type {};

//! \brief Replacement of std::is_bounded_array_v (C++20).
//! \tparam T The type to check.
template<typename T>
constexpr bool is_bounded_array_v = is_bounded_array<T>::value;

//! \brief Replacement of std::is_unbounded_array (C++20).
//! \tparam T The type to check.
template<typename T>
struct is_unbounded_array : std::false_type {};

template<typename T>
struct is_unbounded_array<T[]> : std::true_type {};

//! \brief Replacement of std::is_unbounded_array_v (C++20).
//! \tparam T The type to check.
template<typename T>
constexpr bool is_unbounded_array_v = is_unbounded_array<T>::value;

//! \brief Trait class that determines if it's possible to convert from one arithmetic type to
//! another without performing a narrowing conversion.
//! \tparam To The destination type.
//! \tparam From The source type.
template<typename To, typename From, typename = void>
struct is_non_narrowing_conversion : std::false_type {};

template<typename To, typename From>
struct is_non_narrowing_conversion<
	To,
	From,
	std::enable_if_t<
		std::conjunction_v<
			std::is_arithmetic<To>,
			std::is_arithmetic<From>
		>,
		std::void_t<decltype(To{ std::declval<From>() })>
	>
> : std::true_type {};

//! \brief Compile-time constant equal to true iff it's possible to convert from one arithmetic type
//! to another without performing a narrowing conversion.
//! \tparam To The destination type.
//! \tparam From The source type.
template<typename To, typename From>
constexpr bool is_non_narrowing_conversion_v = is_non_narrowing_conversion<To, From>::value;

//! \brief Trait class that computes the logical XOR between the trait classes in the list.
//! \details All the trait classes passed as argument are evaluated.
//! \tparam ...Traits List of trait classes to combine.
template<typename ...Traits>
struct exclusive_disjunction : std::bool_constant<(false ^ ... ^ Traits::value)> {};

//! \brief Compile-time constant equal to the logical XOR between the trait classes in the list.
//! \details All the trait classes passed as argument are evaluated.
//! \tparam ...Traits List of trait classes to combine.
template<typename ...Traits>
constexpr bool exclusive_disjunction_v = exclusive_disjunction<Traits...>::value;

//! \brief Trait class that checks if only one trait class in a list of classes is active.
//! \details All the trait classes passed as argument are evaluated.
//! \tparam ...Traits List of trait classes.
template<typename ...Traits>
struct only_one : std::bool_constant<((0 + ... + int(Traits::value)) == 1)> {};

//! \brief Compile-time constant equal to true iff only one trait class in a list of classes is
//! active.
//! \details All the trait classes passed as argument are evaluated.
//! \tparam ...Traits List of trait classes.
template<typename ...Traits>
constexpr bool only_one_v = only_one<Traits...>::value;

//! \brief Trait class that checks if at most one trait class in a list of classes is active.
//! \details All the trait classes passed as argument are evaluated.
//! \tparam ...Traits List of trait classes.
template<typename ...Traits>
struct at_most_one : std::bool_constant<((0 + ... + int(Traits::value)) <= 1)> {};

//! \brief Compile-time constant equal to true iff at most one trait class in a list of classes is
//! active.
//! \details All the trait classes passed as argument are evaluated.
//! \tparam ...Traits List of trait classes.
template<typename ...Traits>
constexpr bool at_most_one_v = at_most_one<Traits...>::value;

//! \brief Trait class that checks if a type belongs to a types list.
//! \tparam T The type to check.
//! \tparam ...Types The types list.
template<typename T, typename ...Types>
struct is_any_of : std::false_type {};

template<typename T, typename ...Types>
struct is_any_of<T, T, Types...> : std::true_type {};

template<typename T, typename FirstType, typename ...OtherTypes>
struct is_any_of<T, FirstType, OtherTypes...> : is_any_of<T, OtherTypes...> {};

//! \brief Compile-time constant equal to true if a type belongs to a list of types.
//! \tparam T The type to check.
//! \tparam ...Types The types list.
template<typename T, typename ...Types>
constexpr bool is_any_of_v = is_any_of<T, Types...>::value;

//! \brief Trait class that tells whether a type is convertible to another type by only adding cv
//! (const/volatile) qualifiers.
//! \tparam T The type to convert from.
//! \tparam U The type to convert to.
template<typename T, typename U>
struct is_cv_convertible : std::conjunction<
	std::is_same<std::remove_cv_t<T>, std::remove_cv_t<U>>,
	std::is_convertible<T*, U*>
> {};

//! \brief Compile-time constant equal to true iff a type is convertible to another type by only
//! adding cv (const/volatile) qualifiers.
//! \tparam T The type to convert from.
//! \tparam U The type to convert to.
template<typename T, typename U>
static constexpr bool is_cv_convertible_v = is_cv_convertible<T, U>::value;

//! \brief Trait class that tells whether a type can be initialized from a specific list of argument
//! types using the brace syntax.
//! \tparam T The type to check.
//! \tparam ...Args The initialization arguments types.
template<typename T, typename ...Args>
struct is_brace_initializable
{
private:
	template<typename U, typename = void>
	struct _impl : std::false_type {};

	template<typename U>
	struct _impl<U, std::void_t<decltype(U{ std::declval<Args>()... })>> : std::true_type {};

public:
	static constexpr bool value = _impl<T>::value;
};

//! \brief Compile-time constant equal to true iff a type can be initialized from a specific list of
//! argument types using the brace syntax.
//! \tparam T The type to check.
//! \tparam ...Args The initialization arguments types.
template<typename T, typename ...Args>
static constexpr bool is_brace_initializable_v = is_brace_initializable<T, Args...>::value;

//! \brief Trait class that tells whether a type is an aggregate type that can be initialized from
//! a specific list of argument types via aggregate initialization.
//! \tparam T The type to check.
//! \tparam ...Args The initialization arguments types.
template<typename T, typename ...Args>
struct is_aggregate_initializable : std::conjunction<
	std::is_aggregate<T>,
	is_brace_initializable<T, Args...>
> {};

//! \brief Compile-time constant equal to true iff a type is an aggregate type that can be
//! initialized from a specific list of argument types via aggregate initialization.
//! \tparam T The type to check.
//! \tparam ...Args The initialization arguments types.
template<typename T, typename ...Args>
static constexpr bool is_aggregate_initializable_v = is_aggregate_initializable<T, Args...>::value;

//! \brief Trait class that provides the index of the first occurrence of a type in a list of types.
//! \details If the type is not in the list, then a compile-time error occurs.
//! \tparam T The type whose index is requested.
//! \tparam ...Types The list of types.
template<typename T, typename ...Types>
struct index_of
{
	static_assert(static_error_v<T>, "The type is not in the list.");
};

template<typename T, typename ...Types>
struct index_of<T, T, Types...> : std::integral_constant<std::size_t, 0> {};

template<typename T, typename FirstType, typename ...OtherTypes>
struct index_of<T, FirstType, OtherTypes...> : std::integral_constant<
	std::size_t,
	1 + index_of<T, OtherTypes...>::value
> {};

//! \brief Compile-time constant that equals to the index of the first occurrence of a type in a
//! list of types.
//! \details If the type is not in the list, then a compile-time error occurs.
//! \tparam T The type whose index is requested.
//! \tparam ...Types The list of types.
template<typename T, typename ...Types>
static constexpr std::size_t index_of_v = index_of<T, Types...>::value;

//! \brief Trait class that provides the type at a specific index in a list of types.
//! \tparam Index The index of the type in the list.
//! \tparam ...Types The list of types.
template<std::size_t Index, typename ...Types>
struct type_at
{
	static_assert(
		static_error_v<std::integral_constant<std::size_t, Index>>,
		"Index is out of range."
	);
};

template<typename FirstType, typename ...OtherTypes>
struct type_at<0, FirstType, OtherTypes...> : type_identity<FirstType> {};

template<std::size_t Index, typename FirstType, typename ...OtherTypes>
struct type_at<Index, FirstType, OtherTypes...> : type_at<Index - 1, OtherTypes...> {};

//! \brief Typedef for the type at a specific index in a list of types.
//! \tparam Index The index of the type in the list.
//! \tparam ...Types The list of types.
template<std::size_t Index, typename ...Types>
using type_at_t = typename type_at<Index, Types...>::type;

//! \brief Compile-time list of types.
//! \tparam ...Types The types in the list.
template<typename ...Types>
struct type_list
{
	//! \brief The length of this type list.
	static constexpr std::size_t size = sizeof...(Types);

	//! \brief km::traits::is_any_of for this type list.
	//! \tparam T The type to check.
	template<typename T>
	using contains = is_any_of<T, Types...>;

	//! \brief km::traits::is_any_of_v for this type list.
	//! \tparam T The type to check.
	template<typename T>
	static constexpr bool contains_v = contains<T>::value;

	//! \brief km::traits::index_of for this type list.
	//! \tparam T The type to get the index of.
	template<typename T>
	using index_of = traits::index_of<T, Types...>;

	//! \brief km::traits::index_of_v for this type list.
	//! \tparam T The type to get the index of.
	template<typename T>
	static constexpr bool index_of_v = index_of<T>::value;

	//! \brief km::traits::type_at for this type list.
	//! \tparam Index The index of the type.
	template<std::size_t Index>
	using type_at = traits::type_at<Index, Types...>;

	//! \brief km::traits::type_at_t for this type list.
	//! \tparam Index The index of the type.
	template<std::size_t Index>
	using type_at_t = typename type_at<Index>::type;

	//! \brief Trait class that builds a new type list by appending the given list of types to this
	//! list.
	//! \tparam ...OtherTypes The types to append.
	template<typename ...OtherTypes>
	using append = type_identity<type_list<Types..., OtherTypes...>>;

	//! \brief Typedef for the type list obtained by appending the given list of types to this list.
	//! \tparam ...OtherTypes The types to append.
	template<typename ...OtherTypes>
	using append_t = typename append<OtherTypes...>::type;
};

//! \brief Trait class that combines 2 type lists into one.
//! \tparam T The first type list.
//! \tparam U The second type list.
template<typename T, typename U>
struct concat_type_lists {};

template<typename ...FirstListTypes, typename ...SecondListTypes>
struct concat_type_lists<
	type_list<FirstListTypes...>, type_list<SecondListTypes...>
> : type_list<FirstListTypes...>::append<SecondListTypes...> {};

//! \brief Typedef for the concatenation of 2 type lists.
//! \tparam T The first type list.
//! \tparam U The second type list.
template<typename T, typename U>
using concat_type_lists_t = typename concat_type_lists<T, U>::type;

//! \brief Trait class that removes the last elements from a type list.
//! \tparam TypeList The type list type.
//! \tparam Count How many elements to remove from the end of the list.
template<typename TypeList, std::size_t Count = 1>
struct pop_type_list
{
private:
	template<typename InList, std::size_t C, typename OutList = type_list<>>
	struct _impl {};

	template<typename ...OutTypes>
	struct _impl<type_list<>, 0, type_list<OutTypes...>> : type_identity<
		type_list<OutTypes...>
	> {};

	template<typename FirstInType, typename ...OtherInTypes, typename ...OutTypes>
	struct _impl<type_list<FirstInType, OtherInTypes...>, 0, type_list<OutTypes...>> : type_identity<
		type_list<OutTypes...>
	> {};

	template<typename FirstInType, typename ...OtherInTypes, std::size_t C, typename ...OutTypes>
	struct _impl<type_list<FirstInType, OtherInTypes...>, C, type_list<OutTypes...>> : _impl<
		type_list<OtherInTypes...>, C - 1, type_list<OutTypes..., FirstInType>
	> {};

public:
	using type = typename _impl<TypeList, TypeList::size - Count>::type;
};

//! \brief Typedef for the removal of elements from the end of a type list.
//! \tparam TypeList The type list type.
//! \tparam Count How many elements to remove from the end of the list.
template<typename TypeList, std::size_t Count = 1>
using pop_type_list_t = typename pop_type_list<TypeList, Count>::type;

//! \brief Trait class that extracts the return type, argument types and exception specification
//! from a pointer-to-function type.
//! \tparam T The pointer-to-function type.
template<typename T>
struct function_traits {};

template<typename ReturnValue, typename ...Args>
struct function_traits<ReturnValue(*)(Args...)>
{
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename ReturnValue, typename ...Args>
struct function_traits<ReturnValue(*)(Args...) noexcept>
{
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

//! \brief Trait class that extracts the object type and variable type from a
//! pointer-to-member-object type.
//! \tparam T The pointer-to-member-object type.
template<typename T>
struct member_object_traits {};

template<typename Object, typename Type>
struct member_object_traits<Type (Object::*)>
{
	using object_type = Object;
	using type = Type;
};

//! \brief Trait class that extracts the object type, return type, argument types, object
//! cvr-qualifiers and exception specification from a pointer-to-member-function type.
//! \tparam T The pointer-to-member-function type.
template<typename T>
struct member_function_traits {};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...)>
{
	using object_type = Object;
	using object_cvr_type = Object;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const>
{
	using object_type = Object;
	using object_cvr_type = Object const;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) volatile>
{
	using object_type = Object;
	using object_cvr_type = Object volatile;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const volatile>
{
	using object_type = Object;
	using object_cvr_type = Object const volatile;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) &>
{
	using object_type = Object;
	using object_cvr_type = Object&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const&>
{
	using object_type = Object;
	using object_cvr_type = Object const&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) volatile&>
{
	using object_type = Object;
	using object_cvr_type = Object volatile&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const volatile&>
{
	using object_type = Object;
	using object_cvr_type = Object const volatile&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) &&>
{
	using object_type = Object;
	using object_cvr_type = Object&&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const&&>
{
	using object_type = Object;
	using object_cvr_type = Object const&&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) volatile&&>
{
	using object_type = Object;
	using object_cvr_type = Object volatile&&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const volatile&&>
{
	using object_type = Object;
	using object_cvr_type = Object const volatile&&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = false;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object const;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) volatile noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object volatile;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const volatile noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object const volatile;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) & noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const& noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object const&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) volatile& noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object volatile&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const volatile& noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object const volatile&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) && noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object&&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const&& noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object const&&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) volatile&& noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object volatile&&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

template<typename Object, typename ReturnValue, typename ...Args>
struct member_function_traits<ReturnValue(Object::*)(Args...) const volatile&& noexcept>
{
	using object_type = Object;
	using object_cvr_type = Object const volatile&&;
	using return_type = ReturnValue;
	using arguments_types = type_list<Args...>;
	using function_type = ReturnValue(Args...);
	static constexpr bool is_noexcept = true;
};

//! \brief Trait class that checks whether the type is a pointer to non-member object or not.
//! \tparam T The type to check.
template<typename T>
struct is_object_pointer : std::conjunction<
	std::is_pointer<T>,
	std::negation<
		std::is_function<
			std::remove_pointer_t<T>
		>
	>
> {};

//! \brief Compile-time constant equal to true iff the type is a pointer to non-member object or
//! not.
//! \tparam T The type to check.
template<typename T>
constexpr bool is_object_pointer_v = is_object_pointer<T>::value;

//! \brief Trait class that checks whether the type is a pointer to non-member function or not.
//! \tparam T The type to check.
template<typename T>
struct is_function_pointer : std::conjunction<
	std::is_pointer<T>,
	std::is_function<
		std::remove_pointer_t<T>
	>
> {};

//! \brief Compile-time constant equal to true iff the type is a pointer to non-member function or
//! not.
//! \tparam T The type to check.
template<typename T>
constexpr bool is_function_pointer_v = is_function_pointer<T>::value;

//! \brief Trait class that determines whether the class type provides a static member operator new
//! with a specific signature.
//! \tparam T The type to check.
//! \tparam ArgsList Type list of the arguments used to invoke operator new.
template<typename T, typename ArgsList, typename = void>
struct has_member_operator_new : std::false_type {};

template<typename T, typename ...Args>
struct has_member_operator_new<
	T,
	type_list<Args...>,
	std::enable_if_t<
		std::is_same_v<
			void*,
			decltype(T::operator new(std::declval<std::size_t>(), std::declval<Args>()...))
		>
	>
> : std::true_type {};

//! \brief Compile-time constant equal to true if the class type provides a static member operator
//! new with a specific signature.
//! \tparam T The type to check.
//! \tparam ...Args The type of the arguments used to invoke operator new.
template<typename T, typename ...Args>
constexpr bool has_member_operator_new_v = has_member_operator_new<T, type_list<Args...>>::value;

//! \brief Trait class that determines whether the class type provides a static member operator
//! delete with a specific signature.
//! \tparam T The type to check.
//! \tparam ArgsList Type list of the arguments used to invoke operator delete.
template<typename T, typename ArgsList, typename = void>
struct has_member_operator_delete : std::false_type {};

template<typename T, typename ...Args>
struct has_member_operator_delete<
	T,
	type_list<Args...>,
	std::enable_if_t<
		std::is_same_v<
			void,
			decltype(T::operator delete(std::declval<void*>(), std::declval<Args>()...))
		>
	>
> : std::true_type {};

//! \brief Compile-time constant equal to true if the class type provides a static member operator
//! delete with a specific signature.
//! \tparam T The type to check.
//! \tparam ...Args The type of the arguments used to invoke operator delete.
template<typename T, typename ...Args>
constexpr bool has_member_operator_delete_v =
	has_member_operator_delete<T, type_list<Args...>>::value;

//! \brief Get the address of an overloaded function by specifying its arguments types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded function.
//! \param t_function Pointer to the overloaded function.
template<typename ...Args, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(*t_function)(Args...)) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...)) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) const) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) volatile) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) const volatile) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) &) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) const&) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) volatile&) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) const volatile&) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) &&) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) const&&) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) volatile&&) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select noexcept functions, use 'get_overloaded_noexcept_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_function(
	ReturnValue(Object::* t_function)(Args...) const volatile&&) noexcept { return t_function; }

//! \brief Get the address of an overloaded noexcept function by specifying its arguments types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded function.
//! \param t_function Pointer to the overloaded function.
template<typename ...Args, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(*t_function)(Args...) noexcept) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) noexcept) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) const noexcept) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) volatile noexcept) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) const volatile noexcept
) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) & noexcept) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) const& noexcept) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) volatile& noexcept) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) const volatile& noexcept
) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) && noexcept) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) const&&
	noexcept) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) volatile&& noexcept) noexcept { return t_function; }

//! \brief Get the address of an overloaded non-static member function by specifying its arguments
//! types.
//! \details To select potentially throwing functions, use 'get_overloaded_function()'.
//! \tparam ...Args The argument types for the overloaded non-static member function.
//! \param t_function Pointer to the overloaded non-static member function.
template<typename ...Args, typename Object, typename ReturnValue>
constexpr auto get_overloaded_noexcept_function(
	ReturnValue(Object::* t_function)(Args...) const volatile&& noexcept
) noexcept { return t_function; }

}

}
