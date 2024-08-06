//!
//! \file   km/time.h
//! \author KanjiMachine
//! \brief  Class that represents a point in time.
//!

#pragma once

// C++
#include <cstdint>
#include <functional>
#include <limits>
#include <type_traits>

#include "hashing/fnv1a.h"
#include "hashing/functions.h"
#include "platform.h"

namespace km
{

template<typename StorageType, StorageType UnitsPerDay>
class time;

template<typename StorageType, StorageType UnitsPerDay>
constexpr time<StorageType, UnitsPerDay> operator+(time<StorageType, UnitsPerDay> t_left, time<StorageType, UnitsPerDay> t_right) noexcept;

template<typename StorageType, StorageType UnitsPerDay>
constexpr time<StorageType, UnitsPerDay> operator-(time<StorageType, UnitsPerDay> t_left, time<StorageType, UnitsPerDay> t_right) noexcept;

//! \brief An object representing a point in time.
//! \details Time is stored as amount of time units since a predefined moment called "epoch".
//! \tparam StorageType The type used as underlying storage. It must be an integral signed type.
//! \tparam UnitsPerDay The amount of time units in a day. It must be > 0.
template<typename StorageType, StorageType UnitsPerDay>
class time
{
	static_assert(std::is_integral_v<StorageType> && std::is_signed_v<StorageType>, "km::time: StorageType must be a signed integral type.");
	static_assert(UnitsPerDay > StorageType(0), "km::time: UnitsPerDay must be > 0.");

public:
	//! \brief The storage type used by this class.
	using storage_type = StorageType;
	//! \brief The amount of time units per day.
	static constexpr storage_type units_per_day = UnitsPerDay;

	//! \brief The amount of seconds in a minute.
	static constexpr storage_type seconds_per_minute = 60;
	//! \brief The amount of minutes in an hour.
	static constexpr storage_type minutes_per_hour = 60;
	//! \brief The amount of hours in a day.
	static constexpr storage_type hours_per_day = 24;
	//! \brief The amount of seconds in a day.
	static constexpr storage_type seconds_per_day = hours_per_day * minutes_per_hour * seconds_per_minute;
	//! \brief Boolean constant that tells whether this type can store seconds accurately.
	static constexpr bool has_seconds = (units_per_day % seconds_per_day) == 0;
	//! \brief The amount of units in a second. This value is reliable only if has_seconds is true.
	static constexpr storage_type units_per_second = units_per_day / seconds_per_day;

public:
	//! \brief Constructs an invalid time.
	constexpr time() noexcept;

	//! \brief Construct a time object.
	//! \param t_year The year.
	//! \param t_month The month of the year.
	//! \param t_day The day of the month.
	//! \param t_hour The hour.
	//! \param t_minute The minute.
	//! \param t_second The second.
	//! \param t_remainder_units The fractional part of the second, in time units.
	explicit constexpr time(storage_type t_year, storage_type t_month = 1, storage_type t_day = 1, storage_type t_hour = 0, storage_type t_minute = 0, storage_type t_second = 0, storage_type t_remainder_units = 0) noexcept;

	//! \brief Converting constructor that converts between time types with the same storage type but different precision.
	//! \note Note that the conversion will be inaccurate due to rounding if (OtherUnitsPerDay % units_per_day) != 0.
	//! \param t_other The time object to construct from.
	template<storage_type OtherUnitsPerDay>
	explicit constexpr time(time<storage_type, OtherUnitsPerDay> t_other) noexcept;

	constexpr time(time const&) noexcept = default;
	constexpr time(time&&) noexcept;

	//! \return The time representing the "epoch".
	static constexpr time epoch() noexcept;

	//! \brief Construct a time object from the given amount of time units since the "epoch".
	//! \param t_units The amount of time units.
	//! \return A time object of t_units units.
	static constexpr time from_units(storage_type t_units) noexcept;

	//! \return The current time.
	static time now() noexcept;

	//! \return true if this object represents a valid time, false otherwise.
	constexpr bool is_valid() const noexcept;

	//! \return The year of this time, or 0 if this object is invalid.
	constexpr storage_type get_year() const noexcept;

	//! \return The month of this time in range [1,12], or 0 if this object is invalid.
	constexpr storage_type get_month() const noexcept;

	//! \return The day of this time in range [1,31], or 0 if this object is invalid.
	constexpr storage_type get_day() const noexcept;

	//! \return The hour of this time in range [0,23], or 0 if this object is invalid.
	constexpr storage_type get_hour() const noexcept;

	//! \return The minute of this time in range [0,59], or 0 if this object is invalid.
	constexpr storage_type get_minute() const noexcept;

	//! \return The second of this time in range [0,59], or 0 if this object is invalid. Leap seconds are not handled.
	constexpr storage_type get_second() const noexcept;

	//! \return The fractional part fo the second (in time units), or 0 if this object is invalid.
	constexpr storage_type get_remainder_units() const noexcept;

	//! \return The amount of time units since the "epoch".
	constexpr storage_type get_units() const noexcept;

	//! \brief Get all the parts of this time object.
	//! \note This method is more efficient than calling each Get...() method separately.
	//! \param t_year Input parameter that will be filled with the year.
	//! \param t_month Input parameter that will be filled with the month of the year.
	//! \param t_day Input parameter that will be filled with the day of the month.
	//! \param t_hour Input parameter that will be filled with the hour.
	//! \param t_minute Input parameter that will be filled with the minute.
	//! \param t_second Input parameter that will be filled with the second.
	//! \param t_remainder_units Input parameter that will be filled with the fractional part of the second, in time units.
	constexpr void get_parts(storage_type& t_year, storage_type& t_month, storage_type& t_day, storage_type& t_hour, storage_type& t_minute, storage_type& t_second, storage_type& t_remainder_units) const noexcept;

	//! \brief swap this time object with another one of the same type.
	//! \param t_other The time object to swap with.
	void swap(time& t_other) noexcept;

	//! \brief Compute the hash for this time object.
	//! \note This function is constexpr iff processing storage_type with Hash is constexpr.
	//! \param t_hash The hash object to use.
	template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>* = nullptr>
	constexpr void hash(Hash& t_hash) const noexcept;

	constexpr time& operator=(time) noexcept;

	friend constexpr time<StorageType, UnitsPerDay> operator+<>(time<StorageType, UnitsPerDay> t_left, time<StorageType, UnitsPerDay> t_right) noexcept;
	friend constexpr time<StorageType, UnitsPerDay> operator-<>(time<StorageType, UnitsPerDay> t_left, time<StorageType, UnitsPerDay> t_right) noexcept;

private:
	storage_type m_units;
};

//! \brief Swap two time objects of the same type.
//! \param t_left The first time object.
//! \param t_right The second time object.
template<typename StorageType, StorageType UnitsPerDay>
void swap(time<StorageType, UnitsPerDay>& t_left, time<StorageType, UnitsPerDay>& t_right) noexcept;

//! \brief Time type with a precision of 1 day.
template<typename StorageType>
using date = time<StorageType, StorageType{ 1 }>;

#if KM_HAS_INT32
//! \brief Time type with a precision of 1 day and 32 bits of storage.
using date32 = date<std::int32_t>;
#endif

#if KM_HAS_INT64
//! \brief Time type with a precision of 1 day and 64 bits of storage.
using date64 = date<std::int64_t>;
#endif

//! \brief Time type with a precision of 1 second.
template<typename StorageType>
using seconds = time<StorageType, date<StorageType>::seconds_per_day>;

#if KM_HAS_INT32
//! \brief Time type with a precision of 1 second and 32 bits of storage.
using seconds32 = seconds<std::int32_t>;
static_assert(seconds32::has_seconds, "km::seconds32 must be able to store seconds.");
#endif

#if KM_HAS_INT64
//! \brief Time type with a precision of 1 second and 64 bits of storage.
using seconds64 = seconds<std::int64_t>;
static_assert(seconds64::has_seconds, "km::seconds64 must be able to store seconds.");

//! \brief Time type with a precision of 1 nanosecond and 64 bits of storage.
using nanoseconds = time<std::int64_t, date<std::int64_t>::seconds_per_day * 1000000000>;
static_assert(nanoseconds::has_seconds, "km::nanoseconds must be able to store seconds.");
#endif

}

// The specialization of std::hash for km::time is based on FNV-1a.
template<typename StorageType, StorageType UnitsPerDay>
struct std::hash<km::time<StorageType, UnitsPerDay>> : km::hasher<km::time<StorageType, UnitsPerDay>, km::hashing::fnv1a<std::size_t>> {};

#include "time.inl"
