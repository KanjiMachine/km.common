//!
//! @file   KM/Event.h
//! @author KanjiMachine
//! @brief  Synchronization event.
//!

#pragma once

#include "Platform.h"

// C++
#include <chrono>
#include <condition_variable>
#include <optional>
#include <mutex>

#if KM_HAS_ATOMIC_WAIT
#include <atomic>
#endif

namespace km
{

//! @brief Synchronization event object that can be used to synchronize two or more threads.
//! An event can be in 2 different states at a certain time:
//! - Non-signaled: Waiters will block when calling Wait() until the event goes to the signaled state.
//! - Signaled: Waiters will not block when calling Wait().
//! The event's state can be changed from non-signaled to signaled using Signal(), waking all the waiters in the process.
//! An event in the signaled state must be brought to non-signaled state with Reset() in order to be reused.
//! An event can carry data which is returned to the waiter when the wait ends.
template<typename TEventData = void>
class Event
{
public:
	using DataType = TEventData;

public:
	//! @brief Construct an event in a non-signaled state.
	explicit Event();

	//! @brief Change this event's state to signaled and wake up all the waiters.
	//! If the event data is already in the signaled state, then nothing happens.
	//! @param t_eventDataArgs Arguments to forward to the event data constructor.
	template<typename ...TArgs>
	void Signal(TArgs&& ...t_eventDataArgs);

	//! @brief Change this event's state to non-signaled.
	void Reset();

	//! @brief Wait until the event is in the signaled state.
	//! If the event is in the signaled state when the function is called, then it returns immediately.
	//! @return The data associated to this event by the first call to Signal().
	DataType Wait();

	//! @brief Wait until the event is in the signaled state or a certain amount of time has passed.
	//! If the event is in the signaled state when the function is called, then it returns immediately.
	//! @param t_timeout The maximum amount of time to wait for the event to be in the signaled state.
	//! @return An optional containing the event data if the event reached the signaled state before the timeout; an empty optional if the event was not in the signaled state after the timeout.
	template<class TRep, class TPeriod>
	std::optional<DataType> WaitFor(std::chrono::duration<TRep, TPeriod> const& t_timeout);

private:
	std::mutex m_mutex;
	std::condition_variable m_cv;
	std::optional<DataType> m_data;
};

//! @brief Specialization of km::Event that doesn't carry any data, and that might be implemented more efficiently than the general case (e.g. lock-free).
//! This specialization doesn't have a WaitFor() method due to std::atomic_flag not having wait_for() as of C++20.
template<>
class Event<void>
{
public:
	//! @brief Construct an event in a non-signaled state.
	explicit Event();

	//! @brief Change this event's state to signaled and wake up all the waiters.
	void Signal();

	//! @brief Change this event's state to non-signaled.
	void Reset();

	//! @brief Wait until the event is in the signaled state.
	//! If the event is in the signaled state when the function is called, then it returns immediately.
	void Wait();

private:
#if KM_HAS_ATOMIC_WAIT
	std::atomic_flag m_isSignaled;
#else
	std::mutex m_mutex;
	std::condition_variable m_cv;
	bool m_isSignaled;
#endif
};

}

#include "Event.inl"
