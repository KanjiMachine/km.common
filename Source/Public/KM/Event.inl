//!
//! @file   KM/Event.inl
//! @author KanjiMachine
//! @brief  Synchronization event.
//!

#pragma once

#include "Event.h"

namespace km
{

template<typename TEventData>
Event<TEventData>::Event() :
	m_mutex{},
	m_cv{},
	m_data{}
{
}

template<typename TEventData>
template<typename ...TArgs>
void Event<TEventData>::Signal(TArgs&& ...t_eventDataArgs)
{
	std::lock_guard<std::mutex> const lock{ m_mutex };
	if (!m_data.has_value())
	{
		m_data.emplace(std::forward<TArgs>(t_eventDataArgs)...);
		m_cv.notify_all();
	}
}

template<typename TEventData>
void Event<TEventData>::Reset()
{
	std::lock_guard<std::mutex> const lock{ m_mutex };
	m_data.reset();
}

template<typename TEventData>
TEventData Event<TEventData>::Wait()
{
	std::unique_lock<std::mutex> lock{ m_mutex };
	m_cv.wait(lock, [this] { return m_data.has_value(); });
	return *m_data;
}

template<typename TEventData>
template<class TRep, class TPeriod>
std::optional<TEventData> Event<TEventData>::WaitFor(std::chrono::duration<TRep, TPeriod> const& t_timeout)
{
	std::unique_lock<std::mutex> lock{ m_mutex };
	m_cv.wait_for(lock, t_timeout, [this] { return m_data.has_value(); });
	return m_data;
}

inline Event<void>::Event() :
#if KM_HAS_ATOMIC_WAIT
	m_isSignaled{}
#else
	m_mutex{},
	m_cv{},
	m_isSignaled{ false }
#endif
{
}

inline void Event<void>::Signal()
{
#if KM_HAS_ATOMIC_WAIT
	if (!m_isSignaled.test_and_set(std::memory_order::release))
	{
		m_isSignaled.notify_all();
	}
#else
	std::lock_guard<std::mutex> const lock{ m_mutex };
	if (!m_isSignaled)
	{
		m_isSignaled = true;
		m_cv.notify_all();
	}
#endif
}

inline void Event<void>::Reset()
{
#if KM_HAS_ATOMIC_WAIT
	m_isSignaled.clear(std::memory_order::release);
#else
	std::lock_guard<std::mutex> const lock{ m_mutex };
	m_isSignaled = false;
#endif
}

inline void Event<void>::Wait()
{
#if KM_HAS_ATOMIC_WAIT
	m_isSignaled.wait(false, std::memory_order::acquire);
#else
	std::unique_lock<std::mutex> lock{ m_mutex };
	m_cv.wait(lock, [this] { return m_isSignaled; });
#endif
}

}
