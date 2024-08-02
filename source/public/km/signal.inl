//!
//! \file   km/signal.inl
//! \author KanjiMachine
//! \brief  Synchronous, one-to-many and self-contained notification mechanism.
//!

#pragma once

#include "signal.h"

// C++
#include <functional>
#include <memory>

#include "constexpr_utils.h"
#include "scope.h"

namespace km
{

namespace detail_signal
{

//! \brief Interface for signal handler functionoids.
//! \tparam ...Args The signal's arguments types.
template<typename ...Args>
class handler
{
public:
	virtual ~handler() {}

	virtual void execute(Args... t_args) = 0;
};

//! \brief Signal handler functionoid based on a generic callable.
//! \details The callable is stored inside the object.
//! \tparam Callable Type of the callable being wrapped.
//! \tparam ...Args The signal's arguments types.
template<typename Callable, typename ...Args>
class callable_handler : public handler<Args...>
{
public:
	callable_handler(Callable&& t_callable) :
		m_callable{ std::move(t_callable) }
	{
	}

	// handler
	virtual void execute(Args... t_args) override
	{
		m_callable(std::forward<Args>(t_args)...);
	}
	// ~handler

private:
	Callable m_callable;
};

//! \brief Signal handler functionoid based on a generic callable.
//! \details A reference to the callable is stored inside the object.
//! \tparam Callable Type of the callable being wrapped.
//! \tparam ...Args The signal's arguments types.
template<typename Callable, typename ...Args>
class callable_ref_handler : public handler<Args...>
{
public:
	callable_ref_handler(Callable& t_callable) :
		m_callable{ t_callable }
	{
	}

	// handler
	virtual void execute(Args... t_args) override
	{
		m_callable(std::forward<Args>(t_args)...);
	}
	// ~handler

private:
	Callable& m_callable;
};

//! \brief Signal handler functionoid based on a member function and an object.
//! \details A reference to the object is stored inside the object, together with the member function to invoke.
//! \tparam Object Type of the object being wrapped.
//! \tparam ...Args The signal's arguments types.
template<typename Object, typename ...Args>
class object_member_handler : public handler<Args...>
{
public:
	using member_function_type = typename signal<Args...>::template member_function_type<Object>;

public:
	object_member_handler(Object& t_object, member_function_type t_member_function) :
		m_object{ t_object },
		m_member_function{ t_member_function }
	{
	}

	// handler
	virtual void execute(Args... t_args) override
	{
		std::invoke(m_member_function, m_object, std::forward<Args>(t_args)...);
	}
	// ~handler

private:
	Object& m_object;
	member_function_type m_member_function;
};

}

//! \brief Struct describing a connection to this signal.
template<typename ...Args>
struct signal<Args...>::connection_info
{
	using handler_type = detail_signal::handler<Args...>;

	//! \brief The connection's ID.
	signal_connection id;

	//! \brief The object associated to the connection.
	void const* object;

	//! \brief The handler functionoid.
	std::unique_ptr<handler_type> handler;
};

template<typename ...Args>
signal<Args...>::signal() :
	m_connections{},
	m_free_ids{},
	m_last_id_value{},
	m_is_enabled{ true },
	m_is_executing{},
	m_needs_cleanup{}
{
}

template<typename ...Args>
signal<Args...>::~signal() = default;

template<typename ...Args>
template<typename Callable, std::enable_if_t<std::is_invocable_v<Callable, Args...>>*>
signal_connection signal<Args...>::connect(Callable&& t_callable)
{
	if constexpr (std::is_lvalue_reference_v<Callable&&>)
	{
		return emplace_connection<detail_signal::callable_ref_handler<Callable, Args...>>(&t_callable, t_callable);
	}
	else
	{
		return emplace_connection<detail_signal::callable_handler<Callable, Args...>>(static_cast<void*>(nullptr), std::move(t_callable));
	}
}

template<typename ...Args>
template<typename Object, typename Callable, std::enable_if_t<std::is_invocable_v<Callable, Args...>>*>
signal_connection signal<Args...>::connect(Object& t_object, Callable&& t_callable)
{
	if constexpr (std::is_lvalue_reference_v<Callable&&>)
	{
		return emplace_connection<detail_signal::callable_ref_handler<Callable, Args...>>(&t_object, t_callable);
	}
	else
	{
		return emplace_connection<detail_signal::callable_handler<Callable, Args...>>(&t_object, std::move(t_callable));
	}
}

template<typename ...Args>
template<typename Object>
signal_connection signal<Args...>::connect(Object& t_object, member_function_type<Object> t_member_function)
{
	return emplace_connection<detail_signal::object_member_handler<Object, Args...>>(&t_object, t_object, t_member_function);
}

template<typename ...Args>
void signal<Args...>::disconnect(signal_connection t_connection)
{
	// Find the connection starting from the end. Most of the time, connections are removed in reverse order.
	auto const it = std::find_if(
		m_connections.rbegin(),
		m_connections.rend(),
		[t_connection](connection_info const& t_info)
		{
			return t_info.id == t_connection;
		});

	if (it != m_connections.rend())
	{
		// This ID can be reused for a new connection.
		m_free_ids.push_back(it->id);
		if (!m_is_executing)
		{
			// Remove the connection.
			m_connections.erase(std::next(it).base());
		}
		else
		{
			// Invalidate the connection.
			it->id = signal_connection::invalid();
			it->object = nullptr;
			m_needs_cleanup = true;
		}
	}
}

template<typename ...Args>
template<typename Object>
void signal<Args...>::disconnect_object(Object& t_object)
{
	if (!m_is_executing)
	{
		// Remove the connections.
		auto const filter =
			[this, &t_object](connection_info const& t_connection)
			{
				if (t_connection.object != &t_object)
				{
					return false;
				}

				// This ID can be reused for a new connection.
				m_free_ids.push_back(t_connection.id);
				return true;
			};

		auto const new_end = std::remove_if(m_connections.begin(), m_connections.end(), filter);
		m_connections.erase(new_end, m_connections.end());
	}
	else
	{
		// Invalidate the connections.
		for (connection_info& connection : m_connections)
		{
			if (connection.object == &t_object)
			{
				m_free_ids.push_back(connection.id);
				connection.id = signal_connection::invalid();
				connection.object = nullptr;
				m_needs_cleanup = true;
			}
		}
	}
}

template<typename ...Args>
void signal<Args...>::disconnect_all()
{
	if (!m_is_executing)
	{
		// Remove all the connections.
		m_connections.clear();
	}
	else
	{
		// Invalidate all the connections.
		if (!m_connections.empty())
		{
			for (connection_info& connection : m_connections)
			{
				connection.id = signal_connection::invalid();
				connection.object = nullptr;
			}
			m_needs_cleanup = true;
		}
	}

	// We can re-start assigning IDs from the beginning.
	m_free_ids.clear();
	m_last_id_value = {};
}

template<typename ...Args>
bool signal<Args...>::enable(bool t_enable) noexcept
{
	// Can't use exchange() here because it's a bit field.
	bool was_enabled = m_is_enabled;
	m_is_enabled = t_enable;
	return was_enabled;
}

template<typename ...Args>
void signal<Args...>::enable() noexcept
{
	m_is_enabled = true;
}

template<typename ...Args>
void signal<Args...>::disable() noexcept
{
	m_is_enabled = false;
}

template<typename ...Args>
template<typename ...ActualArgs, std::enable_if_t<std::is_invocable_v<void(Args...), ActualArgs...>>*>
void signal<Args...>::operator()(ActualArgs&& ...t_args)
{
	// Prevent the signal from being triggered recursively.
	if (m_is_enabled && !m_is_executing)
	{
		m_is_executing = true;
		auto const signal_execution = scope_exit{ [this]{ m_is_executing = false; } };

		// Don't use iterators because adding connections can invalidate them.
		// For the same reason, we store the connections count before iterating, in order to ignore connections added while the signal is executing.
		std::size_t const connections_count = m_connections.size();
		for (std::size_t i = 0; i < connections_count; ++i)
		{
			m_connections[i].handler->execute(std::forward<ActualArgs>(t_args)...);
		}

		if (m_needs_cleanup)
		{
			// Remove the (invalid) connections that have been disconnected while the signal was executing.
			auto const filter = [this](connection_info const& t_connection) { return !t_connection.id.is_valid(); };
			auto const new_end = std::remove_if(m_connections.begin(), m_connections.end(), filter);
			m_connections.erase(new_end, m_connections.end());
			m_needs_cleanup = false;
		}
	}
}

template<typename ...Args>
template<typename Handler, typename Object, typename ...HandlerArgs>
signal_connection signal<Args...>::emplace_connection(Object* t_object, HandlerArgs&&... t_handler_args)
{
	signal_connection new_id;
	if (m_free_ids.empty())
	{
		// Allocate a new ID.
		new_id = signal_connection{ ++m_last_id_value };
	}
	else
	{
		// Get one from the free ID list.
		new_id = m_free_ids.back();
		m_free_ids.pop_back();
	}

	void const* object;
	if constexpr (std::is_base_of_v<signal_receiver, std::remove_cv_t<Object>>)
	{
		// The object is a signal receiver.
		auto const receiver = static_cast<signal_receiver const*>(t_object);
		object = receiver;
		receiver->register_signal(*this);
	}
	else
	{
		// The object is a generic object.
		object = t_object;
	}

	m_connections.push_back({
		new_id,
		object,
		std::make_unique<Handler>(std::forward<HandlerArgs>(t_handler_args)...)
	});
	return new_id;
}

struct signal_receiver::signal_info
{
	using disconnect_function = void(*)(signal_receiver&, void*);

	void* signal;
	disconnect_function disconnect;
};

inline signal_receiver::signal_receiver() :
	m_signals{}
{
}

inline signal_receiver::~signal_receiver()
{
	for (auto [signal, disconnect] : m_signals)
	{
		disconnect(*this, signal);
	}
}

template<typename ...Args>
void signal_receiver::register_signal(signal<Args...>& t_signal) const
{
	// Register the signal only once.
	void* const signal_to_register = &t_signal;
	auto const end = m_signals.cend();
	auto const it = std::lower_bound(
		m_signals.cbegin(),
		end,
		signal_to_register,
		[](signal_info const& t_info, void* t_value)
		{
			return t_info.signal < t_value;
		});

	if ((it == end) || (it->signal != signal_to_register))
	{
		// Register the signal.
		signal_info new_info{
			signal_to_register,
			[](signal_receiver& t_receiver, void* t_signal)
			{
				static_cast<signal<Args...>*>(t_signal)->disconnect_object(t_receiver);
			}
		};
		if (it == end)
		{
			m_signals.push_back(std::move(new_info));
		}
		else
		{
			m_signals.insert(it, std::move(new_info));
		}
	}
}

template<typename ...Args>
signal_blocker<Args...>::signal_blocker(signal<Args...>& t_signal) :
	m_signal{ t_signal },
	m_was_enabled{ t_signal.enable(false) }
{
}

template<typename ...Args>
signal_blocker<Args...>::~signal_blocker()
{
	m_signal.enable(m_was_enabled);
}

}
