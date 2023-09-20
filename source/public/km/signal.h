//!
//! @file   km/signal.h
//! @author KanjiMachine
//! @brief  Synchronous, one-to-many and self-contained notification mechanism.
//!

#pragma once

// C++
#include <type_traits>

#include "id.h"
#include "macro_utils.h"

//! @brief Define a global signal.
//! @param T_NAME The name of the signal variable.
//! @param T_ARGS The signal's arguments, wrapped in parenthesis; parameter names can be included as comments; e.g. '(int /*t_id*/, std::string const& /*t_data*/)'.
#define KM_GLOBAL_SIGNAL(T_NAME, T_ARGS) ::km::signal<KM_UNPACK T_ARGS> T_NAME

//! @brief Define a member signal.
//! Member signals are usually placed in the public section of a class definition.
//! @param T_NAME The name of the member signal variable.
//! @param T_ARGS The signal's arguments, wrapped in parenthesis; parameter names can be included as comments; e.g. '(int /*t_id*/, std::string const& /*t_data*/)'.
#define KM_SIGNAL(T_NAME, T_ARGS) mutable ::km::signal<KM_UNPACK T_ARGS> T_NAME

namespace km
{

enum class _signal_connection_tag
{
	value
};

//! @brief ID type representing a connection to a signal.
//! The ID is meaningful only to a specific signal object; two valid connections to the same signals always have distinct IDs.
using signal_connection = id<_signal_connection_tag, _signal_connection_tag::value>;

//! @brief Synchronous, one-to-many notification tool.
//! A signal is a tool for decoupling the sender of a certain information (who triggers the signal) from the potentially many receivers (those who connect to the signal).
//! Receivers can subscribe to a signal by establishing a "connection", which is a link between the signal object and a handler; when the signal is triggered, all the connected handlers will be invoked, receiving the signals' arguments.
//! @tparam ...Args The signal's arguments types.
template<typename ...Args>
class signal final
{
public:
	//! @brief The function type associated to this signal.
	//! Signal handlers must be compatible with this signature.
	using function_type = void(Args...);

	//! @brief Member function type associated to this signal.
	//! Signal handers that are member functions must be compatible with this signature.
	//! @tparam Object The object's type.
	template<typename Object>
	using member_function_type = std::conditional_t<
		std::is_const_v<Object>,
		void(Object::*)(Args...) const,
		void(Object::*)(Args...)
	>;

private:
	struct connection_info;

public:
	//! @brief Create a signal.
	signal();

	signal(signal const&) = delete;
	signal(signal&&) noexcept = delete;
	~signal();

	//! @brief Connect a callable object to this signal.
	//! The callable object is registered as handler for this signal.
	//! @param t_callable The callable object to connect; it must be compatible with the signal's function type.
	//! @return An identifier representing the connection.
	template<typename Callable, typename = std::enable_if_t<std::is_invocable_v<Callable, Args...>>>
	signal_connection connect(Callable&& t_callable);

	//! @brief Connect a callable object to this signal.
	//! The callable object is registered as handler for this signal, and the object is associated to its connection.
	//! @param t_object The object to associate to the connection.
	//! @param t_callable The callable object to connect; it must be compatible with the signal's function type.
	//! @return An identifier representing the connection.
	template<typename Object, typename Callable, typename = std::enable_if_t<std::is_invocable_v<Callable, Args...>>>
	signal_connection connect(Object& t_object, Callable&& t_callable);

	//! @brief Connect an object's member function to this signal.
	//! The member function (invoked on the associated object) is registered as handler for the signal, and the object is associated to its connection.
	//! @param t_object The object to associate to the connection.
	//! @param t_member_function The member function to connect; it will be invoked on the associated object and it must be compatible with the signal's member function type.
	//! @return An identifier representing the connection.
	template<typename Object>
	signal_connection connect(Object& t_object, member_function_type<Object> t_member_function);

	//! @brief Disconnect a connection previously established by connect().
	//! Connections are disconnected automatically only when the signal itself goes out of scope; if the handler is destroyed before the signal, then the handler must be disconnected.
	//! @param t_connection Identifier representing the connection to disconnect.
	void disconnect(signal_connection t_connection);

	//! @brief Disconnect all the connections associated to a specific object.
	//! @param t_object The object whose connections will be disconnected.
	template<typename Object>
	void disconnect_object(Object& t_object);

	//! @brief Disconnect all the existing connections to this signal.
	void disconnect_all();

	//! @brief Enable or disable this signal.
	//! @param t_enable Whether to enable this signal or not.
	//! @return true if this signal was enabled; false otherwise.
	bool enable(bool t_enable) noexcept;

	//! @brief Enable this signal.
	void enable() noexcept;

	//! @brief Disable this signal.
	//! A disabled signal won't execute the registered handlers when triggered.
	void disable() noexcept;

	signal& operator=(signal const&) = delete;
	signal& operator=(signal&&) noexcept = delete;

	//! @brief Trigger this signal.
	//! @param ...t_args The actual arguments passed to the signal.
	template<typename ...ActualArgs, typename = std::enable_if_t<std::is_invocable_v<function_type, ActualArgs...>>>
	void operator()(ActualArgs&& ...t_args);

private:
	//! @brief Emplace a new connection.
	//! @tparam Handler The handler's type.
	//! @param t_object The object associated to the connection.
	//! @param ...t_handler_args Arguments to forward to the handler's constructor.
	//! @return The new connection's ID.
	template<typename Object, typename Handler, typename ...HandlerArgs>
	signal_connection emplace_connection(Object* t_object, HandlerArgs&&... t_handler_args);

private:
	std::vector<connection_info> m_connections;
	std::vector<signal_connection> m_free_ids;
	signal_connection::value_type m_last_id_value;
	bool m_is_enabled : 1;
	bool m_is_executing : 1;
	bool m_needs_cleanup : 1;
};

//! @brief Class that automatically disposes of all the signal connections associated to itself upon destruction.
//! Any class that needs such functionality can inherit (must be public) from this class, then connect to signals as usual.
//! Only the signal connections that are bound to an object of this type will be automatically disconnected on destruction.
class signal_receiver
{
	template<typename ...Args>
	friend class signal;

	struct signal_info;

protected:
	signal_receiver();
	signal_receiver(signal_receiver const&) = delete;
	signal_receiver(signal_receiver&&) = delete;

	//! @brief Disconnect all the signal connections associated to this object.
	~signal_receiver();

	signal_receiver& operator=(signal_receiver const&) = delete;
	signal_receiver& operator=(signal_receiver&&) = delete;

private:
	//! @brief Add a signal to the list of signals to disconnect from this object on destruction.
	//! @param t_signal The signal to add.
	template<typename ...Args>
	void register_signal(signal<Args...>& t_signal) const;

private:
	mutable std::vector<signal_info> m_signals;
};

//! @brief RAII wrapper for temporary disabling a signal until the end of the enclosing scope is reached.
//! Signal blockers can be nested (more than one blocker on the same signal); the signal will remain disabled until the oldest blocker is destroyed.
//! @tparam ...Args The signal's arguments types.
template<typename ...Args>
class signal_blocker
{
public:
	//! @brief Block a signal until the end of the enclosing scope is reached.
	//! @param t_signal The signal to block.
	signal_blocker(signal<Args...>& t_signal);

	//! @brief Unblock this signal.
	//! If this signal was already blocked before this signal blocker was created, then it will remain blocked.
	~signal_blocker();

private:
	signal<Args...>& m_signal;
	bool m_was_enabled;
};

}

#include "signal.inl"
