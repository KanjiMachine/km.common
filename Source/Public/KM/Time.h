//!
//! @file   KM/Time.h
//! @author KanjiMachine
//! @brief  Class that represents a point in time.
//!

#pragma once

#include "Platform.h"

// C++
#include <cstdint>
#include <functional>
#include <limits>
#include <type_traits>

namespace km
{
template<typename TStorageType, TStorageType KUnitsPerDay>
class Time;

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay> operator+(Time<TStorageType, KUnitsPerDay> t_left, Time<TStorageType, KUnitsPerDay> t_right) noexcept;

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay> operator-(Time<TStorageType, KUnitsPerDay> t_left, Time<TStorageType, KUnitsPerDay> t_right) noexcept;

//! An object representing a point in time.
//! Time is stored as amount of time units since a predefined moment called "epoch".
//! @param TStorageType The type used as underlying storage. It must be an integral signed type.
//! @param KUnitsPerDay The amount of time units in a day. It must be > 0.
template<typename TStorageType, TStorageType KUnitsPerDay>
class Time
{
public:
  //! The storage type used by this class.
  using StorageType = TStorageType;
  static_assert(std::is_integral_v<StorageType> && std::is_signed_v<StorageType>, "km::Time requires a signed integral type as template parameter.");
  //! The amount of time units per day.
  static constexpr StorageType kUnitsPerDay = KUnitsPerDay;
  static_assert(kUnitsPerDay > StorageType{ 0 }, "km::Time requires a positive amount of units per day (minimum is 1).");

  //! The amount of seconds in a minute.
  static constexpr StorageType kSecondsPerMinute = 60;
  //! The amount of minutes in an hour.
  static constexpr StorageType kMinutesPerHour = 60;
  //! The amount of hours in a day.
  static constexpr StorageType kHoursPerDay = 24;
  //! The amount of seconds in a day.
  static constexpr StorageType kSecondsPerDay = kHoursPerDay * kMinutesPerHour * kSecondsPerMinute;
  //! Boolean constant that tells whether this type can store seconds accurately.
  static constexpr bool kHasSeconds = (kUnitsPerDay % kSecondsPerDay) == 0;
  //! The amount of units in a second. This value is reliable only if kHasSeconds is true.
  static constexpr StorageType kUnitsPerSecond = kUnitsPerDay / kSecondsPerDay;

public:
  //! Constructs an invalid time.
  constexpr Time() noexcept;

  //! Construct a time object.
  //! @param t_year The year.
  //! @param t_month The month of the year.
  //! @param t_day The day of the month.
  //! @param t_hour The hour.
  //! @param t_minute The minute.
  //! @param t_second The second.
  //! @param t_remainderUnits The fractional part of the second, in time units.
  explicit constexpr Time(StorageType t_year, StorageType t_month = 1, StorageType t_day = 1, StorageType t_hour = 0, StorageType t_minute = 0, StorageType t_second = 0, StorageType t_remainderUnits = 0) noexcept;

  //! Converting constructor that converts between time types with the same storage type but different precision.
  //! Note that the conversion will be inaccurate due to rounding if (OtherUnitsPerDay % kUnitsPerDay) != 0.
  //! @param t_other The time object to construct from.
  template<StorageType KOtherUnitsPerDay>
  explicit constexpr Time(Time<StorageType, KOtherUnitsPerDay> t_other) noexcept;

  //! Copy constructor.
  constexpr Time(Time const&) noexcept = default;

  //! Move constructor.
  constexpr Time(Time&&) noexcept;

  //! @return The time representing the "epoch".
  static constexpr Time Epoch() noexcept;

  //! Construct a time object from the given amount of time units since the "epoch".
  //! @param t_units The amount of time units.
  //! @return A time object of t_units units.
  static constexpr Time FromUnits(StorageType t_units) noexcept;

  //! @return The current time.
  static Time Now() noexcept;

  //! @return true if this object represents a valid time, false otherwise.
  constexpr bool IsValid() const noexcept;

  //! @return The year of this time, or 0 if this object is invalid.
  constexpr StorageType GetYear() const noexcept;

  //! @return The month of this time in range [1,12], or 0 if this object is invalid.
  constexpr StorageType GetMonth() const noexcept;

  //! @return The day of this time in range [1,31], or 0 if this object is invalid.
  constexpr StorageType GetDay() const noexcept;

  //! @return The hour of this time in range [0,23], or 0 if this object is invalid.
  constexpr StorageType GetHour() const noexcept;

  //! @return The minute of this time in range [0,59], or 0 if this object is invalid.
  constexpr StorageType GetMinute() const noexcept;

  //! @return The second of this time in range [0,59], or 0 if this object is invalid. Leap seconds are not handled.
  constexpr StorageType GetSecond() const noexcept;

  //! @return The fractional part fo the second (in time units), or 0 if this object is invalid.
  constexpr StorageType GetRemainderUnits() const noexcept;

  //! @return The amount of time units since the "epoch".
  constexpr StorageType GetUnits() const noexcept;

  //! Get all the parts of this time object.
  //! This method is more efficient than calling each Get...() method separately.
  //! @param t_year Input parameter that will be filled with the year.
  //! @param t_month Input parameter that will be filled with the month of the year.
  //! @param t_day Input parameter that will be filled with the day of the month.
  //! @param t_hour Input parameter that will be filled with the hour.
  //! @param t_minute Input parameter that will be filled with the minute.
  //! @param t_second Input parameter that will be filled with the second.
  //! @param t_remainderUnits Input parameter that will be filled with the fractional part of the second, in time units.
  constexpr void GetParts(StorageType& t_year, StorageType& t_month, StorageType& t_day, StorageType& t_hour, StorageType& t_minute, StorageType& t_second, StorageType& t_remainderUnits) const noexcept;

  //! @brief Swap this time object with another one of the same type.
  //! @param t_other The time object to swap with.
  constexpr void Swap(Time& t_other) noexcept;

  //! @brief Compute the hash for this time object.
  //! @return The hash for this time object.
  std::size_t GetHash() const noexcept;

  //! Copy-assignment operator.
  constexpr Time& operator=(Time) noexcept;

  //! Perform the sum of two time objects.
  friend constexpr Time<TStorageType, KUnitsPerDay> operator+<>(Time<TStorageType, KUnitsPerDay> t_left, Time<TStorageType, KUnitsPerDay> t_right) noexcept;

  //! Compute the difference between two time objects.
  friend constexpr Time<TStorageType, KUnitsPerDay> operator-<>(Time<TStorageType, KUnitsPerDay> t_left, Time<TStorageType, KUnitsPerDay> t_right) noexcept;

private:
  StorageType m_units;
};

//! @brief Swap two time objects of the same type.
//! @param t_left The first time object.
//! @param t_right The second time object.
template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr void swap(Time<TStorageType, KUnitsPerDay>& t_left, Time<TStorageType, KUnitsPerDay>& t_right) noexcept;

//! Time type with a precision of 1 day.
template<typename TStorageType>
using Date = Time<TStorageType, TStorageType{ 1 }>;

#if KM_HAS_INT32
//! Time type with a precision of 1 day and 32 bits of storage.
using Date32 = Date<std::int32_t>;
#endif

#if KM_HAS_INT64
//! Time type with a precision of 1 day and 64 bits of storage.
using Date64 = Date<std::int64_t>;
#endif

//! Time type with a precision of 1 second.
template<typename TStorageType>
using Seconds = Time<TStorageType, Date<TStorageType>::kSecondsPerDay>;

#if KM_HAS_INT32
//! Time type with a precision of 1 second and 32 bits of storage.
using Seconds32 = Seconds<std::int32_t>;
static_assert(Seconds32::kHasSeconds, "Seconds32 must be able to store seconds.");
#endif

#if KM_HAS_INT64
//! Time type with a precision of 1 second and 64 bits of storage.
using Seconds64 = Seconds<std::int64_t>;
static_assert(Seconds64::kHasSeconds, "Seconds64 must be able to store seconds.");

//! Time type with a precision of 1 nanosecond and 64 bits of storage.
using NanoSeconds = Time<std::int64_t, Date<std::int64_t>::kSecondsPerDay * 1000000000>;
static_assert(NanoSeconds::kHasSeconds, "NanoSeconds must be able to store seconds.");
#endif
}

//! Specialization of std::hash for km::Time.
template<typename TStorageType, TStorageType KUnitsPerDay>
struct std::hash<km::Time<TStorageType, KUnitsPerDay>>
{
  std::size_t operator()(km::Time<TStorageType, KUnitsPerDay> t_value) const noexcept { return t_value.GetHash(); }
};

#include "Time.inl"
