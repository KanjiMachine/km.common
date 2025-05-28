//!
//! \file   km/signal.inl
//! \author KanjiMachine
//! \brief  Synchronous, one-to-many notification tool.
//!

#pragma once

#include "signal.h"

#include "constexpr_utils.h"
#include "macro_utils.h"
#include "scope.h"

// C++
#include <algorithm>
#include <memory>

namespace km
{

namespace _signal
{

//! \brief Interface for signal handler functionoids.
//! \tparam ...Args The signal arguments types.
template<typename ...Args>
class handler
{
public:
	virtual ~handler() {}

	//! \brief Execute this handler.
	//! \param ...t_args The handler's arguments.
	virtual void execute(Args... t_args) = 0;
};

//! \brief Signal handler functionoid that stores a simple callable.
//! \details The callable can be stored either by value or by lvalue reference.
//! \tparam F The callable's type.
//! \tparam ...Args The signal arguments types.
template<typename F, typename ...Args>
class simple_handler : public handler<Args...>
{
	KM_NO_COPY_NO_MOVE(simple_handler)

public:
	explicit simple_handler(F&& t_callable) :
		m_callable{ std::forward<F>(t_callable) }
	{}

	// handler
	virtual void execute(Args... t_args) override
	{
		invoke_greedy(m_callable, std::forward<Args>(t_args)...);
	}
	// ~handler

private:
	F m_callable;
};

//! \brief Signal handler functionoid that stores a member callable and a reference to the context
//! object (this) that is passed down to the callable upon invocation.
//! \details The callable can be stored either by value or by lvalue reference.
//! \tparam O The object's type.
//! \tparam F The callable's type.
//! \tparam ...Args The signal arguments types.
template<typename O, typename F, typename ...Args>
class object_handler : public handler<Args...>
{
	KM_NO_COPY_NO_MOVE(object_handler)

public:
	explicit object_handler(O& t_this, F&& t_callable) :
		m_this{ t_this },
		m_callable{ std::forward<F>(t_callable) }
	{
	}

	// handler
	virtual void execute(Args... t_args) override
	{
		invoke_greedy(m_callable, m_this, std::forward<Args>(t_args)...);
	}
	// ~handler

private:
	O& m_this;
	F m_callable;
};

//! \brief Enum that describes the type of connection and specifies the meaning of the 'object'
//! field.
//! \details We could have used 'std::variant'; however, this way we have more control over the
//! memory layout of the 'signal::_connection' struct and it allows better optimization of the
//! struct's size.
enum class connection_type : std::uint32_t
{
	//! \brief The connection is invalid; no object is stored.
	invalid,
	//! \brief The connection is valid; a (potentially nullptr) arbitrary object is connected.
	object,
	//! \brief The connection is valid; a (potentially nullptr) signal receiver is connected.
	signal_receiver
};

}

//! \brief Information about a connection to this signal.
template<typename ...Args>
struct signal<Args...>::_connection
{
	//! \brief The connection's ID.
	signal_connection id;
	//! \brief What kind of connection it is.
	_signal::connection_type type;
	//! \brief The object associated to the connection.
	//! \details The meaning of this field varies slightly depending on 'type'.
	void const* object;
	//! \brief The handler functionoid.
	std::unique_ptr<_signal::handler<Args...>> handler;
};

//! \brief Signal internal state.
template<typename ...Args>
struct signal<Args...>::_state
{
	//! \brief List of signal connections.
	std::vector<_connection> connections;
	//! \brief Index of the first free connection.
	//! \details All the connections whose index is < free_list_head are valid connections.
	//! \details All the connections whose index is >= free_list_head are invalid connections that
	//! can be recycled.
	std::uint32_t free_list_head = 0;
	//! \brief Disabled counter for this signal.
	//! \details The signal is disabled if 'disabled_counter > 0'.
	std::uint32_t disabled_counter = 0;
	//! \brief Whether the signal is currently being executed or not.
	bool is_executing = false;
	//! \brief Whether cleanup is necessary at the end of the current signal execution.
	bool needs_cleanup = false;
};

template<typename ...Args>
signal<Args...>::sink_type::sink_type() noexcept :
	m_signal{}
{
}

template<typename ...Args>
signal<Args...>::sink_type::sink_type(signal& t_signal) noexcept :
	m_signal{ t_signal.m_state.get() }
{}

//! \brief "Recycling" constructor.
//! \details This constructor is used to re-create a sink to disconnect signals when a signal
//! handler is destroyed. It MUST NOT be used of any other purpose.
//! \param t_signal Type-erased pointer to the signal state object.
template<typename ...Args>
signal<Args...>::sink_type::sink_type(void* t_signal) noexcept :
	m_signal{ static_cast<_state*>(t_signal) }
{}

template<typename ...Args>
template<typename F, std::enable_if_t<is_invocable_greedy_v<F, Args...>>*>
signal_connection signal<Args...>::sink_type::connect(F&& t_callable)
{
	return _connect<_signal::simple_handler<F, Args...>>(
		static_cast<void const*>(nullptr), std::forward<F>(t_callable));
}

template<typename ...Args>
template<typename O, typename F, std::enable_if_t<is_invocable_greedy_v<F, Args...>>*>
signal_connection signal<Args...>::sink_type::connect(O& t_object, F&& t_callable)
{
	return _connect<_signal::simple_handler<F, Args...>>(
		std::addressof(t_object), std::forward<F>(t_callable));
}

template<typename ...Args>
template<typename O, typename F, std::enable_if_t<is_invocable_greedy_v<F, O&&, Args...>>*>
signal_connection signal<Args...>::sink_type::connect(O& t_object, F&& t_member_callable)
{
	return _connect<_signal::object_handler<O, F, Args...>>(
		std::addressof(t_object), t_object, std::forward<F>(t_member_callable));
}

//! \brief Emplace a new connection.
//! \tparam Handler The handler's type.
//! \param t_object Pointer to the object to associate to the connection.
//! \param ...t_handler_args Arguments to forward to the handler's constructor.
//! \return The new connection's ID.
template<typename ...Args>
template<typename HandlerType, typename O, typename ...HandlerArgs>
signal_connection signal<Args...>::sink_type::_connect(
	O* t_object, HandlerArgs&&... t_handler_args)
{
	if (!m_signal)
	{
		return signal_connection::invalid();
	}
	_connection* new_connection;
	if (m_signal->free_list_head == m_signal->connections.size())
	{
		// Allocate a new connection.
		new_connection = &m_signal->connections.emplace_back();
		new_connection->id = signal_connection(
			static_cast<signal_connection::value_type>(new_connection - &m_signal->connections.front()));
	}
	else
	{
		// Re-use an invalid connection.
		new_connection = &m_signal->connections[m_signal->free_list_head];
	}
	++m_signal->free_list_head;
	if constexpr (std::is_base_of_v<signal_receiver, std::remove_cv_t<O>>)
	{
		// Connections for signal receivers are slightly different than connections for arbitrary
		// objects. We store a pointer to the signal receiver base class instead of the actual object.
		// See '_disconnect()'.
		new_connection->type = _signal::connection_type::signal_receiver;
		auto const receiver = static_cast<signal_receiver const*>(t_object);
		new_connection->object = receiver;
		if (receiver)
		{
			receiver->register_signal(
				m_signal,
				[](signal_receiver& t_receiver, void* t_signal)
				{
					sink_type{ t_signal }.disconnect_object(t_receiver);
				}
			);
		}
	}
	else
	{
		new_connection->type = _signal::connection_type::object;
		new_connection->object = t_object;
	}
	new_connection->handler =
		std::make_unique<HandlerType>(std::forward<HandlerArgs>(t_handler_args)...);
	return new_connection->id;
}

template<typename ...Args>
void signal<Args...>::sink_type::disconnect(signal_connection t_connection)
{
	return _disconnect(
		[t_connection](_connection const& t_info)
		{
			return t_info.id == t_connection;
		}
	);
}

template<typename ...Args>
template<typename O>
void signal<Args...>::sink_type::disconnect_object(O& t_object)
{
	if constexpr (std::is_base_of_v<signal_receiver, std::remove_cv_t<O>>)
	{
		// Connections for signal receivers are slightly different than connections for arbitrary
		// objects. We store a pointer to the signal receiver base class instead of the actual object.
		// See '_connect()'.
		return _disconnect(
			[
				receiver = std::addressof(static_cast<signal_receiver const&>(t_object))
			](_connection const& t_info)
			{
				return (t_info.type == _signal::connection_type::signal_receiver) &&
					(t_info.object == receiver);
			}
		);
	}
	else
	{
		return _disconnect(
			[
				object = std::addressof(t_object)
			](_connection const& t_info)
			{
				return (t_info.type == _signal::connection_type::object) && (t_info.object == object);
			}
		);
	}
}

template<typename ...Args>
void signal<Args...>::sink_type::disconnect_all()
{
	return _disconnect([](_connection const&) { return true; });
}

//! \brief Invalidate connections according to some criteria.
//! \param t_filter The filter function that determines which connections will be invalidated.
template<typename ...Args>
template<typename F>
void signal<Args...>::sink_type::_disconnect(F&& t_filter)
{
	static_assert(std::is_invocable_v<F, _connection const&>, "Wrong signature for 't_filter'.");
	if (!m_signal)
	{
		return;
	}
	auto const begin = m_signal->connections.begin();
	auto const end = begin + m_signal->free_list_head;
	if (m_signal->is_executing)
	{
		// Invalidate connections. The rest will be done when the signal completes execution.
		std::for_each(
			begin, end,
			[&](_connection& t_info)
			{
				if (t_filter(t_info))
				{
					_invalidate_object(t_info);
					m_signal->needs_cleanup = true;
					return true;
				}
				return false;
			}
		);
	}
	else
	{
		// Invalidate connections and destroy their handlers.
		std::for_each(
			begin, end,
			[&](_connection& t_info)
			{
				if (t_filter(t_info))
				{
					_invalidate_object(t_info);
					t_info.handler.reset();
				}
			}
		);
		// Move invalid connections to the end.
		auto const new_end = std::partition(
			begin, end,
			[&](_connection const& t_info)
			{
				return t_info.type != _signal::connection_type::invalid;
			}
		);
		m_signal->free_list_head = static_cast<std::size_t>(new_end - begin);
	}
}

//! \brief Invalidate a connection's object information.
//! \details The connection handler is not affected.
//! \param t_info The connection to invalidate.
template<typename ...Args>
void signal<Args...>::sink_type::_invalidate_object(_connection& t_info)
{
	if (t_info.type == _signal::connection_type::signal_receiver)
	{
		// Unregister the signal receiver for this connection.
		static_cast<signal_receiver const*>(t_info.object)->unregister_signal(m_signal);
	}
	t_info.type = _signal::connection_type::invalid;
	t_info.object = nullptr;
}

template<typename ...Args>
signal<Args...>::blocker_type::blocker_type() noexcept :
	m_signal{}
{
}

template<typename ...Args>
signal<Args...>::blocker_type::blocker_type(signal& t_signal) noexcept :
	m_signal{ t_signal.m_state.get() }
{
	_disable();
}

template<typename ...Args>
signal<Args...>::blocker_type::blocker_type(blocker_type const& t_other) noexcept :
	m_signal{ t_other.m_signal }
{
	_disable();
}

template<typename ...Args>
signal<Args...>::blocker_type::blocker_type(blocker_type&& t_other) noexcept :
	m_signal{ km::exchange(t_other.m_signal, nullptr) }
{
}

template<typename ...Args>
signal<Args...>::blocker_type::~blocker_type()
{
	_enable();
}

template<typename ...Args>
auto signal<Args...>::blocker_type::operator=(blocker_type const& t_other) noexcept -> blocker_type&
{
	if (this != &t_other)
	{
		_enable();
		m_signal = t_other.m_signal;
		_disable();
	}
	return *this;
}

template<typename ...Args>
auto signal<Args...>::blocker_type::operator=(blocker_type&& t_other) noexcept -> blocker_type&
{
	if (this != &t_other)
	{
		_enable();
		m_signal = km::exchange(t_other.m_signal, nullptr);
	}
	return *this;
}

//! \brief Disable the associated signal.
template<typename ...Args>
void signal<Args...>::blocker_type::_disable() noexcept
{
	if (m_signal)
	{
		++m_signal->disabled_count;
	}
}

//! \brief Enable the associated signal.
template<typename ...Args>
void signal<Args...>::blocker_type::_enable() noexcept
{
	if (m_signal && (m_signal->disabled_count > 0))
	{
		--m_signal->disabled_count;
	}
}

template<typename ...Args>
signal<Args...>::signal() :
	m_state{ std::make_unique<_state>() }
{
	m_state->is_executing = false;
	m_state->needs_cleanup = false;
}

template<typename ...Args>
signal<Args...>::~signal()
{
	if (m_state)
	{
		sink().disconnect_all();
	}
}

template<typename ...Args>
auto signal<Args...>::sink() noexcept -> sink_type
{
	return sink_type(*this);
}

template<typename ...Args>
bool signal<Args...>::is_enabled() const noexcept
{
	return (m_state->disabled_counter == 0);
}

template<typename ...Args>
bool signal<Args...>::enable(bool t_enable) noexcept
{
	return t_enable ? enable() : (disable(), false);
}

template<typename ...Args>
bool signal<Args...>::enable() noexcept
{
	if (m_state->disabled_counter == 0)
	{
		return true;
	}
	return --m_state->disabled_counter == 0;
}

template<typename ...Args>
void signal<Args...>::disable() noexcept
{
	++m_state->disabled_counter;
}

template<typename ...Args>
template<typename ...ActualArgs, std::enable_if_t<
	std::is_invocable_v<void(Args...), ActualArgs...>
>*>
void signal<Args...>::activate(ActualArgs&& ...t_args)
{
	if (!is_enabled() || m_state->is_executing)
	{
		return;
	}
	m_state->is_executing = true;
	scope_exit const revert_after_signal_execution{ [this] { m_state->is_executing = false; } };
	// Don't use iterators because adding connections can invalidate them.
	// For the same reason, we store the connections count before iterating, in order to ignore
	// connections added while the signal is executing.
	std::size_t const connections_count = m_state->free_list_head;
	for (std::size_t i = 0; i < connections_count; ++i)
	{
		m_state->connections[i].handler->execute(std::forward<ActualArgs>(t_args)...);
	}
	if (m_state->needs_cleanup)
	{
		// Destroy the signal handlers of all the connections that have been invalidated during the
		// signal's execution.
		auto const begin = m_state->connections.begin();
		auto const end = begin + m_state->free_list_head;
		std::for_each(
			begin, end,
			[this](_connection& t_info)
			{
				if (t_info.type == _signal::connection_type::invalid)
				{
					t_info.handler.reset();
				}
			}
		);
		// Move invalid connections to the end.
		auto const new_end = std::partition(
			begin, end,
			[this](_connection const& t_info)
			{
				return t_info.type != _signal::connection_type::invalid;
			}
		);
		m_state->free_list_head = static_cast<std::size_t>(new_end - begin);
		m_state->needs_cleanup = false;
	}
}

template<typename ...Args>
void signal<Args...>::reset()
{
	if (!m_state)
	{
		// Bring back the signal to an usable state.
		m_state = std::make_unique<_state>();
	}
	else if (!m_state->is_executing)
	{
		sink().disconnect_all();
		m_state->disabled_counter = 0;
	}
}

//! \brief Information about a signal connected to this receiver.
struct signal_receiver::_info
{
	//! \brief Opaque signal handle.
	void* signal;
	//! \brief Function that will disconnect the receiver from the signal.
	disconnect_function disconnect;
	//! \brief How many connections exist between the owning receiver and the signal.
	std::size_t count;
};

inline signal_receiver::signal_receiver() :
	m_signals{}
{
}

inline signal_receiver::~signal_receiver()
{
	while (!m_signals.empty())
	{
		auto const& [signal, disconnect, count] = m_signals.front();
		disconnect(*this, signal);
		// Repeat until no connections with signal are left.
	}
}

//! \brief Add a signal to the list of signals to disconnect from this object on destruction.
//!	\details Registering the same signal multiple times will increase the connection counter of the
//! existing connection info.
//! \param t_signal Opaque handle for the signal to register.
//! \param t_disconnect Signal disconnection function.
inline void signal_receiver::register_signal(void* t_signal, disconnect_function t_disconnect) const
{
	auto const it = std::find_if(
		m_signals.begin(),
		m_signals.end(),
		[t_signal](_info const& t_info)
		{
			return t_info.signal == t_signal;
		}
	);
	if (it == m_signals.end())
	{
		_info& new_info = m_signals.emplace_back();
		new_info.signal = t_signal;
		new_info.disconnect = t_disconnect;
		new_info.count = 1;
	}
	else
	{
		_info& new_info = *it;
		++new_info.count;
	}
}

//! \brief Remove a previously registered signal.
//!	\details If the signal was registered multiple times, then the connection counter will be
//! decreased. The connection info is removed when the counter reaches 0.
//! \param t_signal Opaque handle for the signal to unregister.
inline void signal_receiver::unregister_signal(void* t_signal) const
{
	auto const it = std::find_if(
		m_signals.begin(),
		m_signals.end(),
		[t_signal](_info const& t_info)
		{
			return t_info.signal == t_signal;
		}
	);
	if (it != m_signals.end())
	{
		_info& info= *it;
		if (--info.count == 0)
		{
			// Delete the info.
			_info& last_info = m_signals.back();
			if (&info != &last_info)
			{
				using std::swap;
				swap(info, last_info);
			}
			m_signals.pop_back();
		}
	}
}

}
