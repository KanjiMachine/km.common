//!
//! @file   km/event.inl
//! @author KanjiMachine
//! @brief  Synchronization event.
//!

#pragma once

#include "event.h"

namespace km
{

template<typename Data>
event<Data>::event() :
	m_mutex{},
	m_cv{},
	m_data{}
{
}

template<typename Data>
template<typename ...Args>
void event<Data>::signal(Args&& ...t_data_args)
{
	std::lock_guard<std::mutex> const lock{ m_mutex };
	if (!m_data.has_value())
	{
		m_data.emplace(std::forward<Args>(t_data_args)...);
		m_cv.notify_all();
	}
}

template<typename Data>
void event<Data>::reset()
{
	std::lock_guard<std::mutex> const lock{ m_mutex };
	m_data.reset();
}

template<typename Data>
typename event<Data>::data_t event<Data>::wait()
{
	std::unique_lock<std::mutex> lock{ m_mutex };
	m_cv.wait(lock, [this] { return m_data.has_value(); });
	return *m_data;
}

template<typename Data>
template<class Rep, class Period>
std::optional<typename event<Data>::data_t> event<Data>::wait_for(std::chrono::duration<Rep, Period> const& t_timeout)
{
	std::unique_lock<std::mutex> lock{ m_mutex };
	m_cv.wait_for(lock, t_timeout, [this] { return m_data.has_value(); });
	return m_data;
}

inline event<void>::event() :
#if KM_HAS_ATOMIC_WAIT
	m_is_signaled{}
#else
	m_mutex{},
	m_cv{},
	m_is_signaled{ false }
#endif
{
}

inline void event<void>::signal()
{
#if KM_HAS_ATOMIC_WAIT
	if (!m_is_signaled.test_and_set(std::memory_order::release))
	{
		m_is_signaled.notify_all();
	}
#else
	std::lock_guard<std::mutex> const lock{ m_mutex };
	if (!m_is_signaled)
	{
		m_is_signaled = true;
		m_cv.notify_all();
	}
#endif
}

inline void event<void>::reset()
{
#if KM_HAS_ATOMIC_WAIT
	m_is_signaled.clear(std::memory_order::release);
#else
	std::lock_guard<std::mutex> const lock{ m_mutex };
	m_is_signaled = false;
#endif
}

inline void event<void>::wait()
{
#if KM_HAS_ATOMIC_WAIT
	m_is_signaled.wait(false, std::memory_order::acquire);
#else
	std::unique_lock<std::mutex> lock{ m_mutex };
	m_cv.wait(lock, [this] { return m_is_signaled; });
#endif
}

}
