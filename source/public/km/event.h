//!
//! \file   km/event.h
//! \author KanjiMachine
//! \brief  Synchronization event.
//!

#pragma once

// C++
#include <chrono>
#include <condition_variable>
#include <optional>
#include <mutex>

#include "platform.h"

#if KM_HAS_ATOMIC_WAIT
#include <atomic>
#endif

namespace km
{

//! \brief Synchronization event object that can be used to synchronize two or more threads.
//! \details An event can be in 2 different states at a certain time:
//! - Non-signaled: Waiters will block when calling wait() until the event goes to the signaled state.
//! - Signaled: Waiters will not block when calling wait().
//! The event's state can be changed from non-signaled to signaled using signal(), waking all the waiters in the process.
//! An event in the signaled state must be brought to non-signaled state with reset() in order to be reused.
//! An event can carry data which is returned to the waiter when the wait ends.
template<typename Data = void>
class event
{
public:
	using data_t = Data;

public:
	//! \brief Construct an event in a non-signaled state.
	explicit event();

	//! \brief Change this event's state to signaled and wake up all the waiters.
	//! \details If the event data is already in the signaled state, then nothing happens.
	//! \param t_data_args Arguments to forward to the event data constructor.
	template<typename ...Args>
	void signal(Args&& ...t_data_args);

	//! \brief Change this event's state to non-signaled.
	void reset();

	//! \brief Wait until the event is in the signaled state.
	//! \details If the event is in the signaled state when the function is called, then it returns immediately.
	//! \return The data associated to this event by the first call to signal().
	data_t wait();

	//! \brief Wait until the event is in the signaled state or a certain amount of time has passed.
	//! \details If the event is in the signaled state when the function is called, then it returns immediately.
	//! \param t_timeout The maximum amount of time to wait for the event to be in the signaled state.
	//! \return An optional containing the event data if the event reached the signaled state before the timeout; an empty optional if the event was not in the signaled state after the timeout.
	template<class Rep, class Period>
	std::optional<data_t> wait_for(std::chrono::duration<Rep, Period> const& t_timeout);

private:
	std::mutex m_mutex;
	std::condition_variable m_cv;
	std::optional<data_t> m_data;
};

//! \brief Specialization of km::event that doesn't carry any data, and that might be implemented more efficiently than the general case (e.g. lock-free).
//! \note This specialization doesn't have a wait_for() method due to std::atomic_flag not having wait_for() as of C++20.
template<>
class event<void>
{
public:
	//! \brief Construct an event in a non-signaled state.
	explicit event();

	//! \brief Change this event's state to signaled and wake up all the waiters.
	void signal();

	//! \brief Change this event's state to non-signaled.
	void reset();

	//! \brief Wait until the event is in the signaled state.
	//! \details If the event is in the signaled state when the function is called, then it returns immediately.
	void wait();

private:
#if KM_HAS_ATOMIC_WAIT
	std::atomic_flag m_is_signaled;
#else
	std::mutex m_mutex;
	std::condition_variable m_cv;
	bool m_is_signaled;
#endif
};

}

#include "event.inl"
