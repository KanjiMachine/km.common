//!
//! @file   km/traits.h
//! @author KanjiMachine
//! @brief  An extension of <type_traits>.
//!

#pragma once

#include "platform.h"

// C++
#include <cstddef>
#include <type_traits>

namespace km::traits
{
//! @brief Check if a number is a power of 2 or not.
//! This function can be used in constant evaluation.
//! @param t_value The numeric value to check.
//! @return true if it's a power of 2; false otherwise.
template<typename T, typename = std::enable_if_t<std::is_unsigned_v<T>>>
constexpr bool isPowerOf2(T t_value)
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

//! @brief Trait class to determine whether a type is a char type or not.
//! @tparam T The type to check.
template<typename T>
struct IsCharType : std::false_type
{
};

template<>
struct IsCharType<char> : std::true_type
{
};

template<>
struct IsCharType<wchar_t> : std::true_type
{
};

#if KM_HAS_CHAR8
template<>
struct IsCharType<char8_t> : std::true_type
{
};
#endif

template<>
struct IsCharType<char16_t> : std::true_type
{
};

template<>
struct IsCharType<char32_t> : std::true_type
{
};

//! @brief Boolean trait to determine whether a type is a char type or not.
//! @tparam T The type to check.
template<typename T>
static constexpr bool kIsCharType = IsCharType<T>::value;

//! @brief Boolean constant that can be used as condition for a static_assert() inside a template to explicitly state that the check should always fail if the containing code path is instantiated.
//! Any template type parameter from the enclosing template can be used.
template<typename>
static constexpr bool kStaticError = false;

//! @brief Logical XOR for trait classes.
//! All the trait types passed as argument are evaluated.
//! @tparam TTraits The trait types to combine.
template<typename ...TTraits>
struct Xor : std::bool_constant<(false ^ ... ^ TTraits::value)>
{
};

//! @brief Logical XOR for trait classes.
//! All the trait types passed as argument are evaluated.
//! @tparam TTraits The trait types to combine with a XOR operation.
template<typename ...TTraits>
static constexpr bool kXor = Xor<TTraits...>::value;

//! @brief Check that only one trait class is active.
//! All the trait types passed as argument are evaluated.
//! @tparam TTraits The trait types to combine.
template<typename ...TTraits>
struct OnlyOne : std::bool_constant<((0 + ... + int(TTraits::value)) == 1)>
{
};

//! @brief Check that only one trait class is active.
//! All the trait types passed as argument are evaluated.
//! @tparam TTraits The trait types to combine.
template<typename ...TTraits>
static constexpr bool kOnlyOne = OnlyOne<TTraits...>::value;

template<typename T, typename U, typename... TOtherTypes>
struct IsAny {};

template<typename T, typename U>
struct IsAny<T, U> : std::is_same<T, U> {};

template<typename T, typename U, typename V, typename... TOtherTypes>
struct IsAny<T, U, V, TOtherTypes...> : std::disjunction<
  std::is_same<T, U>,
  IsAny<T, V, TOtherTypes...>
> {};

//! Compile-time constant that equals to true if the type T is the same as at least one of the other types, false otherwise.
template<typename T, typename U, typename... TOtherTypes>
static constexpr bool kIsAny = IsAny<T, U, TOtherTypes...>::value;

//! @brief Template trait that provides the index of the first occurrence of a type in a list of types.
//! If the type is not in the list, then a compile-time error is generated.
template<typename T, typename ...TOthers>
struct IndexOf
{
  // Triggered only in case of empty list.
  static_assert(std::is_same_v<T, T>, "T is not in the provided list of types.");
};

template<typename T, typename TFirstType, typename ...TOtherTypes>
struct IndexOf<T, TFirstType, TOtherTypes...> : std::integral_constant<size_t, std::is_same_v<T, TFirstType> ? 0 : (1 + IndexOf<T, TOtherTypes...>::value)> {};

template<typename T, typename ...TOtherTypes>
static constexpr std::size_t kIndexOf = IndexOf<T, TOtherTypes...>::value;

//! @brief Trait that provides the type at a specific index in a type list.
template<std::size_t KIndex, typename ...TOtherTypes>
struct TypeAt {};

template<typename TFirstType, typename ...TOtherTypes>
struct TypeAt<0, TFirstType, TOtherTypes...>
{
  using Type = TFirstType;
};

template<std::size_t KIndex, typename TFirstType, typename ...TOtherTypes>
struct TypeAt<KIndex, TFirstType, TOtherTypes...>
{
  using Type = TypeAt<KIndex - 1, TOtherTypes...>;
};

//! @brief Trait that tells whether T is convertible to U only by adding cv qualifiers.
template<typename T, typename U>
struct IsCvConvertible : std::conjunction<
  std::is_same<std::remove_cv_t<T>, std::remove_cv_t<U>>,
  std::is_convertible<T*, U*>
> {};

template<typename T, typename U>
static constexpr bool kIsCvConvertible = IsCvConvertible<T, U>::value;

//! List of types.
template<typename ...TTypes>
struct TypeList
{
  static constexpr size_t kSize = sizeof...(TTypes);

  template<typename T>
  static constexpr bool kIndexOf = IndexOf<T, TTypes...>::value;

  template<std::size_t KIndex>
  using TypeAt = typename traits::TypeAt<KIndex, TTypes...>::Type;
};

//! Trait class that extracts the return type and argument types from a function.
template<typename T>
struct FunctionTraits {};

template<typename TReturnType, typename ...TArgs>
struct FunctionTraits<TReturnType(*)(TArgs...)>
{
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
};

//! Trait class that extracts the object type and variable type from a pointer to member object.
template<typename T>
struct MemberObjectPointerTraits {};

template<typename TObject, typename TType>
struct MemberObjectPointerTraits<TType (TObject::*)>
{
  using ObjectType = TObject;
  using Type = TType;
};

//! Trait class that extracts the object type, return type, argument types and object cvr-qualifiers from a pointer to member function.
template<typename T>
struct MemberFunctionPointerTraits {};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...)>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = false;
  static constexpr bool kObjectIsVolatile = false;
  static constexpr bool kObjectIsReference = false;
  static constexpr bool kObjectIsRValueReference = false;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) const>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject const;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = true;
  static constexpr bool kObjectIsVolatile = false;
  static constexpr bool kObjectIsReference = false;
  static constexpr bool kObjectIsRValueReference = false;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) volatile>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject volatile;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = false;
  static constexpr bool kObjectIsVolatile = true;
  static constexpr bool kObjectIsReference = false;
  static constexpr bool kObjectIsRValueReference = false;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) const volatile>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject const volatile;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = true;
  static constexpr bool kObjectIsVolatile = true;
  static constexpr bool kObjectIsReference = false;
  static constexpr bool kObjectIsRValueReference = false;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) &>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject&;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = false;
  static constexpr bool kObjectIsVolatile = false;
  static constexpr bool kObjectIsReference = true;
  static constexpr bool kObjectIsRValueReference = false;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) const&>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject const&;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = true;
  static constexpr bool kObjectIsVolatile = false;
  static constexpr bool kObjectIsReference = true;
  static constexpr bool kObjectIsRValueReference = false;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) volatile&>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject volatile&;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = false;
  static constexpr bool kObjectIsVolatile = true;
  static constexpr bool kObjectIsReference = true;
  static constexpr bool kObjectIsRValueReference = false;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) const volatile&>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject const volatile&;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = true;
  static constexpr bool kObjectIsVolatile = true;
  static constexpr bool kObjectIsReference = true;
  static constexpr bool kObjectIsRValueReference = false;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) &&>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject&&;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = false;
  static constexpr bool kObjectIsVolatile = false;
  static constexpr bool kObjectIsReference = true;
  static constexpr bool kObjectIsRValueReference = true;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) const&&>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject const&&;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = true;
  static constexpr bool kObjectIsVolatile = false;
  static constexpr bool kObjectIsReference = true;
  static constexpr bool kObjectIsRValueReference = true;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) volatile&&>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject volatile&&;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = false;
  static constexpr bool kObjectIsVolatile = true;
  static constexpr bool kObjectIsReference = true;
  static constexpr bool kObjectIsRValueReference = true;
};

template<typename TObject, typename TReturnType, typename ...TArgs>
struct MemberFunctionPointerTraits<TReturnType(TObject::*)(TArgs...) const volatile&&>
{
  using ObjectType = TObject;
  using ObjectCvrType = TObject const volatile&&;
  using ReturnType = TReturnType;
  using ArgumentTypes = TypeList<TArgs...>;
  using FunctionType = TReturnType(TArgs...);
  static constexpr bool kObjectIsConst = true;
  static constexpr bool kObjectIsVolatile = true;
  static constexpr bool kObjectIsReference = true;
  static constexpr bool kObjectIsRValueReference = true;
};

//! @brief Boolean trait class to determine whether a certain type is a pointer to non-member variable or not.
template<typename T>
struct IsVariablePointerType : std::conjunction<
  std::is_pointer<T>,
  std::negation<
    std::is_function<
      std::remove_pointer_t<T>
    >
  >
> {};

template<typename T>
constexpr bool kIsVariablePointerType = IsVariablePointerType<T>::value;

//! @brief Boolean trait class to determine whether a certain type is a pointer to non-member function or not.
template<typename T>
struct IsFunctionPointerType : std::conjunction<
  std::is_pointer<T>,
  std::is_function<
    std::remove_pointer_t<T>
  >
> {};

template<typename T>
constexpr bool kIsFunctionPointerType = IsFunctionPointerType<T>::value;

//! Trait class that determines whether a class provide a class-specific operator new that accepts parameters with specific types.
template<typename T, typename TArgs, typename = void>
struct HasClassSpecificOperatorNew : std::false_type {};

template<typename T, typename ...TArgs>
struct HasClassSpecificOperatorNew<T, TypeList<TArgs...>, std::enable_if_t<std::is_same_v<void*, decltype(T::operator new(std::declval<std::size_t>(), std::declval<TArgs>()...))>>> : std::true_type {};

template<typename T, typename ...TArgs>
constexpr bool kHasClassSpecificOperatorNew = HasClassSpecificOperatorNew<T, TypeList<TArgs...>>::value;

//! Trait class that determines whether a class provide a class-specific operator delete that accepts parameters with specific types.
template<typename T, typename TArgs, typename = void>
struct HasClassSpecificOperatorDelete : std::false_type {};

template<typename T, typename ...TArgs>
struct HasClassSpecificOperatorDelete<T, TypeList<TArgs...>, std::enable_if_t<std::is_same_v<void*, decltype(T::operator delete(std::declval<void*>(), std::declval<TArgs>()...))>>> : std::true_type {};

template<typename T, typename ...TArgs>
constexpr bool kHasClassSpecificOperatorDelete = HasClassSpecificOperatorDelete<T, TypeList<TArgs...>>::value;

//! @brief Get the address of an overloaded function by specifying its arguments types.
template<typename ...TArgs, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(*t_pFunction)(TArgs...)) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...)) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) const) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) volatile) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) const volatile) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) &) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) const&) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) volatile&) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) const volatile&) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) &&) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) const&&) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) volatile&&) { return t_pFunction; }

//! @brief Get the address of an overloaded member function by specifying its arguments types.
template<typename ...TArgs, typename TObject, typename TReturnType>
constexpr auto getOverloadedFunction(TReturnType(TObject::* t_pFunction)(TArgs...) const volatile&&) { return t_pFunction; }
}
