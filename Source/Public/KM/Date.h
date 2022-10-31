//!
//! @file   KM/Date.h
//! @author KanjiMachine
//! @brief  Class that represents dates.
//!

#pragma once

// C++
#include <cstdint>
#include <limits>
#include <type_traits>

namespace km
{
//! An object representing a date. It stores the amount of days since a fixed date called "epoch" (the year 0).
template<typename T>
class Date
{
public:
  using StorageType = T;
  static_assert(std::is_integral_v<StorageType> && std::is_signed_v<StorageType>, "km::Date requires a signed integral type as template parameter.");

public:
  //! Constructs an invalid date.
  constexpr Date() noexcept;

  //! Constructs a date object from the given year, month and day.
  //! @param t_year The year.
  //! @param t_month The month of the year.
  //! @param t_day The day of the month.
  explicit constexpr Date(StorageType t_year, StorageType t_month = 1, StorageType t_day = 1) noexcept;

  //! Copy constructor.
  constexpr Date(const Date&) noexcept = default;

  //! Move constructor.
  constexpr Date(Date&&) noexcept;

  //! @return The date representing the epoch.
  static constexpr Date Epoch() noexcept;

  //! Construct a date object with a specific distance from the epoch.
  //! @param t_daysSinceEpoch The amount of days since epoch.
  //! @return The date that is t_daysSinceEpoch after the epoch.
  static constexpr Date FromDaysSinceEpoch(StorageType t_daysSinceEpoch) noexcept;

  //! @return Today as a Date object.
  static Date Today() noexcept;

  //! @return true if this object represents a valid date, false otherwise.
  constexpr bool IsValid() const noexcept;

  //! @return The year of this date, or 0 if this object is invalid.
  constexpr StorageType GetYear() const noexcept;

  //! @return The month of this date in range [1,12], or 0 if this object is invalid.
  constexpr StorageType GetMonth() const noexcept;

  //! @return The day of this date in range [1,31], or 0 if this object is invalid.
  constexpr StorageType GetDay() const noexcept;

  //! @return The amount of days since epoch, or an unspecified value if this object is invalid.
  constexpr StorageType GetDaysSinceEpoch() const noexcept;

  //! Copy-assignment operator.
  Date& operator=(const Date&) noexcept = default;

  //! Move-assignment operator.
  Date& operator=(Date&&) noexcept;

private:
  StorageType m_days;
};

//! A date type that uses int32_t as internal storage.
using Date32 = Date<int32_t>;

//! A date type that uses int64_t as internal storage.
using Date64 = Date<int64_t>;
}

#include "Date.inl"
