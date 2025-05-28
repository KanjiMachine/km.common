//!
//! \file   km/invoke_greedy.h
//! \author KanjiMachine
//! \brief  Invoke a callable with the provided arguments, discarding the last arguments that the
//!         callable cannot accept.
//!

#pragma once

#include "traits.h"

namespace km
{

inline namespace traits
{

template<typename ...Args>
struct _greedy_invoker
{
	template<typename F>
	static void execute(F&& t_callable, Args&& ...t_args, ...)
	{
		std::invoke(std::forward<F>(t_callable), std::forward<Args>(t_args)...);
	}
};

template<typename F, typename ArgsList>
struct _greedy_invoker_for {};

template<typename F>
struct _greedy_invoker_for<F, type_list<>> : std::enable_if<
	std::is_invocable_v<F>,
	_greedy_invoker<>
> {};

template<typename F, typename ...Args>
struct _greedy_invoker_for<F, type_list<Args...>> : std::conditional_t<
	std::is_invocable_v<F, Args...>,
	type_identity<_greedy_invoker<Args...>>,
	_greedy_invoker_for<F, pop_type_list_t<type_list<Args...>>>
> {};

template<typename F, typename ArgsList>
using _greedy_invoker_for_t = typename _greedy_invoker_for<F, ArgsList>::type;

template<typename F, typename ...Args>
struct is_invocable_greedy
{
private:
	template<typename TypeList, typename = void>
	struct _impl : std::false_type {};

	template<typename ...Types>
	struct _impl<type_list<Types...>, std::void_t<
		_greedy_invoker_for_t<F, type_list<Types...>>
		>> : std::true_type {};

public:
	static constexpr bool value = _impl<type_list<Args...>>::value;
};

template<typename F, typename ...Args>
static constexpr bool is_invocable_greedy_v = is_invocable_greedy<F, Args...>::value;

}

//! \brief Invoke a callable with the provided arguments, discarding the last arguments that the
//! callable cannot accept.
//! \details This function is similar to 'std::invoke', but it accepts an arbitrary number of
//! additional arguments at the end that will be ignored, hence 'greedy'.
//! \param t_callable The callable to invoke.
//! \param ...t_args The arguments.
template<typename F, typename ...Args, std::enable_if_t<
	is_invocable_greedy_v<F, Args...>
>* = nullptr>
void invoke_greedy(F&& t_callable, Args&& ...t_args);

}

#include "invoke_greedy.inl"
