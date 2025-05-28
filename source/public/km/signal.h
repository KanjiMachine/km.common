//!
//! \file   km/signal.h
//! \author KanjiMachine
//! \brief  Synchronous, one-to-many notification tool.
//!

#pragma once

#include "id.h"
#include "invoke_greedy.h"
#include "macro_utils.h"

// C++
#include <memory>
#include <type_traits>

namespace km
{

enum class _signal_connection_tag
{
	value
};

//! \brief ID type representing a connection to a signal.
//! \details Signals are allowed to re-use IDs of connections that have been previously
//! disconnected. At any point in time, any two valid connections to the same signal always have
//! distinct connection IDs. There's no correlation between connection IDs of different signals.
using signal_connection = id<
	_signal_connection_tag,
	_signal_connection_tag::value,
	std::uint32_t,
	std::numeric_limits<std::uint32_t>::max()
>;

//! \brief Synchronous, one-to-many notification tool.
//! \details A signal is a tool for decoupling notifiers from subscribers. A notifier owns and
//! activates a signal. A subscriber reacts to a signal by connecting a handler (a function) through
//! a sink associated to the signal. Many handlers may be connected to the same signal at the same
//! time. No guarantee is given on the order in which handlers are dispatched, not even for
//! consecutive activations of the same signal. Signal may carry data (the signal arguments) that is
//! sent from the notifier to the connected subscribers. Connections have IDs, which can be used to
//! disconnect handlers at any point. Signals are not copyable, but can be moved. A moved-from
//! signal cannot be used; use 'reset()' to bring it back to a well-defined state. The only safe
//! operations on a moved-from signal are 'reset()', 'sink()' and the destructor. For more details,
//! check the API of the 'signal' class and the related classes.
//! \tparam ...Args The signal's arguments types.
template<typename ...Args>
class signal
{
	KM_NO_COPY(signal)

	struct _connection;
	struct _state;

public:
	//! \brief The function type associated to this signal.
	//! \details Signal handlers must be compatible with this signature. However, it's not necessary
	//! to accept all the arguments; it's possible to connect handlers that accept less arguments than
	//! what the signal provides.
	using function_type = void(Args...);

	//! \brief The signal sink type.
	class sink_type
	{
	public:
		//! \brief The sink's signal type.
		using signal_type = signal;

	public:
		//! \brief Create a sink that is not attached to any signal.
		explicit sink_type() noexcept;

		//! \brief Create a sink attached to a signal.
		//! \param t_signal The signal that the sink will attach to.
		explicit sink_type(signal& t_signal) noexcept;

		//! \brief Check whether this sink is attached to a signal or not.
		//! \return true if it's attached to a signal; false otherwise.
		bool has_signal() const noexcept { return m_signal != nullptr; }

		//! \brief Connect a signal handler to this signal.
		//! \param t_callable The handler to connect; it must be compatible with the signal's function
		//! type.
		//! \return An identifier for the establied connection on success; an invalid ID otherwise.
		template<typename F, std::enable_if_t<is_invocable_greedy_v<F, Args...>>* = nullptr>
		signal_connection connect(F&& t_callable);

		//! \brief Connect a signal handler to this signal.
		//! \details This version of 'connect()' also assigns an object to the connection. Beware that
		//! signals DON'T track move or copy operations performed on the associated objects, so it's the
		//! responsibility of the caller to ensure that object references stay valid until the handler
		//! is disconnected.
		//! \param t_object The object to associate to the connection.
		//! \param t_callable The handler to connect; it must be compatible with the signal's function
		//! type.
		//! \return An identifier for the establied connection on success; an invalid ID otherwise.
		template<typename O, typename F, std::enable_if_t<is_invocable_greedy_v<F, Args...>>* = nullptr>
		signal_connection connect(O& t_object, F&& t_callable);

		//! \brief Connect a signal handler to this signal.
		//! \details This version of 'connect()' also assigns an object to the connection. When the
		//! signal is activated, the object will be passed as first argument to the handler before the
		//! signal arguments. This version is used to connect e.g. member functions as signal handlers.
		//! Beware that signals DON'T track move or copy operations performed on the associated objects,
		//! so it's the responsibility of the caller to ensure that object references stay valid until
		//! the handler is disconnected.
		//! \param t_object The object to associate to the connection.
		//! \param t_member_callable The handler to connect; it must be compatible with the signal's
		//! function type and also accept 't_object' as first argument.
		//! \return An identifier for the establied connection on success; an invalid ID otherwise.
		template<typename O, typename F, std::enable_if_t<
			is_invocable_greedy_v<F, O&&, Args...>
		>* = nullptr>
		signal_connection connect(O& t_object, F&& t_member_callable);

		//! \brief Disconnect a signal handler given its connection ID.
		//! \details Signal handlers that are not associated to a signal receiver MUST be disconnected
		//! before the signal is destroyed.
		//! \param t_connection Connection ID of the handler to disconnect.
		void disconnect(signal_connection t_connection);

		//! \brief Disconnect all the signal handlers associated to a specific object.
		//! \param t_object The object whose handlers will be disconnected.
		template<typename O>
		void disconnect_object(O& t_object);

		//! \brief Disconnect all the signal handlers.
		void disconnect_all();

		explicit operator bool() const noexcept { return has_signal(); }

	private:
		explicit sink_type(void* t_signal) noexcept;

		template<typename HandlerType, typename O, typename ...HandlerArgs>
		signal_connection _connect(O* t_object, HandlerArgs&&... t_handler_args);
		template<typename F>
		void _disconnect(F&& t_filter);
		void _invalidate_object(_connection& t_info);

	private:
		_state* m_signal;
	};

	//! \brief Signal blocker type for this signal.
	class blocker_type
	{
	public:
		//! \brief The signal type for this signal blocker.
		using signal_type = signal;

	public:
		//! \brief Create a signal blocker that doesn't refer to any signal.
		explicit blocker_type() noexcept;
		blocker_type(blocker_type const&) noexcept;
		blocker_type(blocker_type&&) noexcept;

		//! \brief Block a signal until the end of the enclosing scope.
		//! \param t_signal The signal to block.
		//! \sa signal::is_enabled
		explicit blocker_type(signal& t_signal) noexcept;

		//! \brief Unblock the signal.
		//! \details Under certain circumstances, the signal might stay blocked.
		//! \sa signal::is_enabled
		~blocker_type();

		blocker_type& operator=(blocker_type const&) noexcept;
		blocker_type& operator=(blocker_type&&) noexcept;

	private:
		void _disable() noexcept;
		void _enable() noexcept;

	private:
		_state* m_signal;
	};

public:
	//! \brief Create a signal.
	explicit signal();
	signal(signal&&) noexcept = default;
	~signal();

	//! \brief Get a sink object for this signal.
	//! \details This operation is always safe, even if the signal is in a moved-from state.
	//! \return A sink object for 'this'.
	sink_type sink() noexcept;

	//! \brief Check whether this signal is enabled (unblocked) or not.
	//! \details Signals use a reference counter to keep track of whether they're blocked or not.
	//! To unblock a signal, it must be unblocked as many times as it was blocked.
	//! \return true if it's enabled; false otherwise.
	bool is_enabled() const noexcept;

	//! \brief Block or unblock this signal.
	//! \details Prefer 'signal_blocker' if you need to block a signal within a scope.
	//! \param t_enable Whether to block (false) or unblock (true) this signal.
	//! \return The signal's enabled state after the operation.
	//! \sa signal_blocker
	bool enable(bool t_enable) noexcept;

	//! \brief Unblock/enable this signal.
	//! \details If the signal was blocked multiple times, then it might stay blocked.
	//! Prefer 'signal_blocker' if you need to block a signal within a scope.
	//! \return The signal's enabled state after the operation.
	//! \sa signal_blocker
	bool enable() noexcept;

	//! \brief Block/disable this signal.
	//! \details Prefer 'signal_blocker' if you need to block a signal within a scope.
	//! \sa signal_blocker
	void disable() noexcept;

	//! \brief Activate this signal.
	//! \details Activating a blocked signal will NOT invoke the connected handlers.
	//! \param ...t_args The actual arguments for the signal activation.
	template<typename ...ActualArgs, std::enable_if_t<
		std::is_invocable_v<function_type, ActualArgs...>
	>* = nullptr>
	void activate(ActualArgs&& ...t_args);

	//! \brief Reset this signal's internal state.
	//! \details All the existing connections will be disconnected, and the signal will be enabled.
	//! If this method is called while the signal is executing, nothing will happen. Use this method
	//! to bring a moved-from signal back to a well-defined state.
	void reset();

	signal& operator=(signal&&) noexcept = default;

	//! \brief Activate this signal.
	//! \details Activating a blocked signal will NOT invoke the connected handlers.
	//! \param ...t_args The actual arguments for the signal activation.
	template<typename ...ActualArgs, std::enable_if_t<
		std::is_invocable_v<function_type, ActualArgs...>
	>* = nullptr>
	void operator()(ActualArgs&& ...t_args) { activate(std::forward<ActualArgs>(t_args)...); }

private:
	std::unique_ptr<_state> m_state;
};

//! \brief Object that can be used to connect/disconnect signal handlers to/from a signal.
//! \details Prefer exposing sink objects rather than the signals themselves, since that's all
//! subscribers need in order to connect signal handlers. E.g.:
//! \code{.cpp}
//!   class my_class
//!   {
//!     // Other parts of 'my_class' omitted for simplicity.
//!   public:
//!     auto my_signal() { return m_my_signal.sink(); }
//!   private:
//!     km::signal<...> m_my_signal;
//!   };
//! \endcode
//! \tparam ...Args The signal's arguments types.
template<typename ...Args>
using signal_sink = typename signal<Args...>::sink_type;

//! \brief RAII object for temporarily blocking a signal.
//! \details It's possible to have multiple signal blockers active on the same signal at the same
//! time. No restrictions are applied on their construction and destruction order, except that
//! the signal blocker must be destroyed before the associated signal. Signal blockers are copyable
//! and movable; copying a signal will create another signal blocker that blocks the same signal,
//! effectively increasing the block counter of the signal.
//! \tparam ...Args The signal's arguments types.
template<typename ...Args>
using signal_blocker = typename signal<Args...>::blocker_type;

//! \brief Base class that provides automatic connection management for its associated handlers.
//! \details Signal receivers are class types that inherit (via public inheritance) from this class.
//! There's no explicit API to use besides inheriting the class itself. Signal receivers are treated
//! specially by signals:
//! - Handlers associated to objects of a signal receiver class will be automatically disconnected
//!   when the signal receiver object is destroyed; no need to explicitly keep track of the handlers
//!   and the signals they are connected to, for the purpose of disconnecting them.
//! - Handlers connected by a derived class of the signal receiver will be associated to the same
//!   object.
//! Public inheritance is required for this class to work. Only handlers that are connected with
//! the signal receiver as object will behave as described above (the handler doesn't have to accept
//! the object as first argument). Signal receivers are non-copyable and non-movable, due to how
//! signals track handlers and associated objects.
class signal_receiver
{
	KM_NO_COPY_NO_MOVE(signal_receiver)

	template<typename ...Args>
	friend class signal<Args...>::sink_type;

	using disconnect_function = void(*)(signal_receiver&, void*);
	struct _info;

protected:
	explicit signal_receiver();
	~signal_receiver();

private:
	void register_signal(void* t_signal, disconnect_function t_disconnect) const;
	void unregister_signal(void* t_signal) const;

private:
	mutable std::vector<_info> m_signals;
};

}

#include "signal.inl"
