//!
//! \file   km/invoke_greedy.inl
//! \author KanjiMachine
//! \brief  Invoke a callable with the provided arguments, discarding the last arguments that the
//!         callable cannot accept.
//!

#pragma once

#include "invoke_greedy.h"

namespace km
{

template<typename F, typename ...Args, std::enable_if_t<is_invocable_greedy_v<F, Args...>>*>
void invoke_greedy(F&& t_callable, Args&& ...t_args)
{
	using greedy_invoker_type = _greedy_invoker_for_t<F, type_list<Args...>>;
	greedy_invoker_type::execute(std::forward<F>(t_callable), std::forward<Args>(t_args)...);
}

}
