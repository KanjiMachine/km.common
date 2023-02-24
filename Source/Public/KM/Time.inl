//!
//! @file   KM/Time.inl
//! @author KanjiMachine
//! @brief  Class that represents a point in time.
//!

#pragma once

#include "Time.h"

#include "ConstexprUtils.h"
#include "Hash/Fnv1a.h"

// C++
#include <utility>

namespace km
{
namespace detail_Time
{
// The code here is inspired by the following source: http://howardhinnant.github.io/date_algorithms.html#civil_from_days.
// The calendar can be divided into fixed periods called "eras". The calendar repeats itself exactly every era.
// In order to take into account the additional day for leap years, we change the first month of the year to be March;
// the reason is that the additional day would happen at the end of the year, after the last month (February), which makes the math easier.
// Due to this shift, we need to make some adjustment to the data at the beginning and the end of the computation.

//! @param TStorageType The underlying type used by km::Time.
//! @param KUnitsPerDay The units-per-day value used by km::Time.
template<typename TStorageType, TStorageType KUnitsPerDay>
struct Impl
{
  using TimeType = Time<TStorageType, KUnitsPerDay>;
  using StorageType = typename TimeType::StorageType;

  //! Value that identifies an invalid date object.
  static constexpr StorageType kInvalid = std::numeric_limits<StorageType>::min();

  //! Compute the sum of the last t_count elements of t_array.
  //! @param t_array The array.
  //! @param t_count How many elements to sum.
  //! @return The sum of the last t_count elements of t_array.
  template<std::size_t KSize>
  static constexpr StorageType sumArrayLast(StorageType const(&t_array)[KSize], std::size_t t_count) noexcept
  {
    StorageType total = 0;
    for (std::size_t i = 0; i < t_count; ++i)
    {
      total += t_array[KSize - 1 - i];
    }
    return total;
  }

  //! The amount of days per month.
  //! Months go from March (0) to February (11), so that the leap day happens on the last month.
  static constexpr StorageType kDaysPerMonth[] = {
    31, //!< March.
    30, //!< April.
    31, //!< May.
    30, //!< June.
    31, //!< July.
    31, //!< August.
    30, //!< September.
    31, //!< October.
    30, //!< November.
    31, //!< December.
    31, //!< January.
    28  //!< February.
  };
  //! The amount of months per year.
  static constexpr StorageType kMonthsPerYear = StorageType{ arraySize(kDaysPerMonth) };
  //! The difference between our first month of the year (March) and the normal first month of the year (January).
  static constexpr StorageType kMonthShift = 2;
  //! The reverse of kMonthShift.
  static constexpr StorageType kReverseMonthShift = kMonthsPerYear - kMonthShift;
  //! The amount of days in a normal year (not a leap one).
  static constexpr StorageType kDaysPerYear = arraySum(kDaysPerMonth);
  //! The amount of days we need to add/subtract due to the month shift and epoch difference.
  //! Our epoch is 0001/01/01, while the algorithm uses 0000/03/01 (1 b.C. or -1 year) as the reference date.
  static constexpr StorageType kDaysMonthShiftCorrectionFactor = sumArrayLast(kDaysPerMonth, kMonthShift) - kDaysPerYear;
  //! Frequency of leap years.
  static constexpr StorageType kLeapYearCycle = 4;
  //! The amount of years in a century.
  static constexpr StorageType kYearsPerCentury = 100;
  //! The amount of centuries in an era.
  static constexpr StorageType kCenturiesPerEra = 4;
  //! The amount of days in a cycle that includes 1 leap year.
  //! We must add 1 day for the leap year (the last one in the cycle).
  static constexpr StorageType kDaysPerLeapYearCycle = (kDaysPerYear * kLeapYearCycle) + 1;
  //! The amount of days in a century that is not the last of an era.
  //! The last year of a century is not a leap year, so we must subtract 1.
  static constexpr StorageType kDaysPerCentury = (kDaysPerLeapYearCycle * (kYearsPerCentury / kLeapYearCycle)) - 1;
  //! The amount of years per era.
  static constexpr StorageType kYearsPerEra = kCenturiesPerEra * kYearsPerCentury;
  //! The amount of days in an era.
  //! The last year of the era is a leap year, so we must add 1 day since it's also the last year of a century (which is normally not a leap year).
  static constexpr StorageType kDaysPerEra = kCenturiesPerEra * kDaysPerCentury + 1;
  //! The amount of seconds in a minute.
  static constexpr StorageType kSecondsPerMinute = TimeType::kSecondsPerMinute;
  //! The amount of seconds in an hour.
  static constexpr StorageType kSecondsPerHour = kSecondsPerMinute * TimeType::kMinutesPerHour;
  //! The amount of seconds in a day.
  static constexpr StorageType kSecondsPerDay = kSecondsPerHour * TimeType::kHoursPerDay;

  //! @param t_month The month.
  //! @return The day of year (doy) for the first day of t_month.
  static constexpr StorageType monthToDoy(StorageType t_month) noexcept
  {
    // The idea is to express the conversion as a linear function in the form:
    //   ax + b
    // However there's no pair of integers that gives the correct result for every valid value of t_month.
    // So we try to express it as:
    //   (ax + b) / c
    // And for a=306, b=4 and c=10 it works (306 is the sum of the days of the first 10 months).
    return ((t_month * 153) + 2) / 5;
  }

  //! @param t_doy The day of year.
  //! @return The month of t_doy.
  static constexpr StorageType doyToMonth(StorageType t_doy) noexcept
  {
    // Due to rounding, just reversing the formula in monthToDoy() doesn't give the correct value.
    // We need to adjust the value of b until it gives correct results (in this case we use b=2 instead of the expected b=-2).
    return ((t_doy * 5) + 2) / 153;
  }

  //! Perform a test of the monthToDoy() and doyToMonth() functions, in order to make sure that it gives the correct results for every valid input.
  //! This function throws upon failure, which makes compilation fail if it's constant evaluated (e.g. in a static_assert).
  static constexpr bool testMonthDoyConversion()
  {
    StorageType firstDayOfMonth = 0;
    for (StorageType i = 0; i < kMonthsPerYear; ++i)
    {
      StorageType const lastDayOfMonth = firstDayOfMonth + kDaysPerMonth[i] - 1;
      // Check that the month is mapped to its first day.
      if (monthToDoy(i) != firstDayOfMonth)
      {
        throw "monthToDoy() failed.";
      }
      // Check that the first and last day of a month map to the month itself.
      // There's no need to test in-between values as doyToMonth() is a linear function.
      if (doyToMonth(firstDayOfMonth) != i)
      {
        throw "doyToMonth() failed.";
      }
      if (doyToMonth(lastDayOfMonth) != i)
      {
        throw "doyToMonth() failed.";
      }
      firstDayOfMonth = lastDayOfMonth + 1;
    }
    return true;
  }
  static_assert(testMonthDoyConversion(), "DayOfYear <=> Month conversion is broken.");

  //! Data structure that represents a time point split into its parts.
  struct Parts
  {
    StorageType year;
    StorageType month;
    StorageType day;
    StorageType hour;
    StorageType minute;
    StorageType second;
    StorageType remainderUnits;
  };

  //! Compute the era that contains the given year.
  //! Era 0 is [0,kYearsPerEra), era 1 is [kYearsPerEra,2*kYearsPerEra), era 2 is [2*kYearsPerEra,3*kYearsPerEra), era -1 is [-kYearsPerEra,0) and so on.
  //! @param t_year The year (0-based).
  //! @return The era that contains t_year.
  static constexpr StorageType yearToEra(StorageType t_year)
  {
    return euclideanDiv(t_year, kYearsPerEra);
  }

  //! Compute the year-of-era (yoe) in range [0,kYearsPerEra).
  //! @param t_year The year (0-based).
  //! @return The year-of-era for t_year.
  static constexpr StorageType yearToYoe(StorageType t_year)
  {
    return euclideanMod(t_year, kYearsPerEra);
  }

  //! Compute the day-of-era (doe) in range [0,kDaysPerEra).
  //! @param t_doy The day-of-year.
  //! @param t_yoe The year-of-era.
  //! @return The day-of-era.
  static constexpr StorageType doyAndYoeToDoe(StorageType t_doy, StorageType t_yoe)
  {
    // We proceed in the following way:
    // - Add kDaysPerYear for each year in era (t_yoe * kDaysPerYear).
    // - Add 1 day per leap year (t_yoe / kLeapYearCycle).
    // - Subtract 1 day per century, as the last year of a century is not a leap year (t_yoe / kYearsPerCentury).
    // - No need to consider the leap day of the last year because it's the last day of the era (it's already in t_doy).
    return (t_yoe * kDaysPerYear) + (t_yoe / kLeapYearCycle) - (t_yoe / kYearsPerCentury) + t_doy;
  }

  //! Compute the amount of days since epoch.
  //! @param t_doe The day-of-era.
  //! @param t_era The era.
  //! @return The amount of days since epoch.
  static constexpr StorageType doeAndEraToDaysSinceEpoch(StorageType t_doe, StorageType t_era)
  {
    return (t_era * kDaysPerEra) + t_doe;
  }

  //! Convert a time point's parts into time units.
  //! @param t_parts The time point's parts.
  //! @return The amount of time units since the "epoch".
  static constexpr StorageType partsToUnits(Parts const& t_parts) noexcept
  {
    // Map day to a 0-based value in range [0,kDaysPerMonth[i]). The range's end depends on the month.
    StorageType const day = t_parts.day - 1;
    // Map month to a 0-based value in range [0,kMonthsPerYear), adjusted by kMonthShift since we use a different month as the first one.
    StorageType const month = (t_parts.month - 1 + kReverseMonthShift) % kMonthsPerYear;
    // Map year to a 1-based value, subtracting 1 if necessary to accomodate the month shift;
    // t_ymd.month starts from 1, so we test with <= instead of <.
    StorageType const year = t_parts.year - ((t_parts.month <= kMonthShift) ? 1 : 0);
    // Compute the era.
    StorageType const era = yearToEra(year);
    // Compute the year-of-era (yoe).
    StorageType const yoe = yearToYoe(year);
    // Compute the day-of-year (doy).
    StorageType const doy = monthToDoy(month) + day;
    // Compute the day-of-era (doe).
    StorageType const doe = doyAndYoeToDoe(doy, yoe);
    // Compute the amount of days since epoch and reverse the effect of the month shift.
    // The entire computation was made relative to 0000/03/01 (1 b.C.); our epoch is 0001/01/01,
    // so we subtract the difference between those 2 dates.
    StorageType const daysAsUnits = doeAndEraToDaysSinceEpoch(doe, era) + kDaysMonthShiftCorrectionFactor;

    if constexpr (KUnitsPerDay > 1)
    {
      // Compute the total amount of seconds in the day.
      StorageType const seconds = (t_parts.hour * kSecondsPerHour) + (t_parts.minute * kSecondsPerMinute) + t_parts.second;
      // Convert the seconds to time units.
      StorageType const subDayUnits = euclideanDiv(KUnitsPerDay * seconds, kSecondsPerDay);
      // Combine the two parts with the remainder units.
      return daysAsUnits * KUnitsPerDay + subDayUnits + t_parts.remainderUnits;
    }
    else
    {
      return daysAsUnits;
    }
  }

  //! Compute the era from the given amount of days since epoch.
  //! @param t_days The amount of days since epoch.
  //! @return The era.
  static constexpr StorageType daysSinceEpochToEra(StorageType t_days)
  {
    return euclideanDiv(t_days, kDaysPerEra);
  }

  //! Compute the day-of-era (doe) from the given amount of days since epoch.
  //! @param t_days The amount of days since epoch.
  //! @return The day-of-era.
  static constexpr StorageType daysSinceEpochToDoe(StorageType t_days)
  {
    return euclideanMod(t_days, kDaysPerEra);
  }

  //! Compute the year-of-era (yoe) from the day-of-era (doe).
  //! @param t_doe The day-of-era.
  //! @return The year-of-era.
  static constexpr StorageType doeToYoe(StorageType t_doe)
  {
    // We proceed in the following way:
    // - Every cycle of kLeapYearCycle we have 1 leap year, so we subtract 1 day for that year (t_doe / (kDaysPerLeapYearCycle - 1)).
    // - The last year of every century is not a leap year, so we re-add 1 day back (t_doe / kDaysPerCentury).
    // - The last year of the era is the last year of a century, but it's a leap year, so we subtract 1 day (t_doe / (kDaysPerEra - 1)).
    return (t_doe - (t_doe / (kDaysPerLeapYearCycle - 1)) + (t_doe / kDaysPerCentury) - (t_doe / (kDaysPerEra - 1))) / kDaysPerYear;
  }

  //! Convert time units into parts.
  //! @param t_units The amount of time units.
  //! @return The parts that correspond to t_units.
  static constexpr Parts unitsToParts(StorageType t_units) noexcept
  {
    Parts parts{};
    if constexpr (KUnitsPerDay > 1)
    {
      // Extract the time units for the part of the day.
      StorageType const subDayUnits = euclideanMod(t_units, KUnitsPerDay);
      // Compute the total amount of seconds.
      StorageType const secondsPerSubDayUnits = subDayUnits * kSecondsPerDay;
      StorageType seconds = euclideanDiv(secondsPerSubDayUnits, KUnitsPerDay);
      // Compute the amount of hours.
      parts.hour = euclideanDiv(seconds, kSecondsPerHour);
      seconds = euclideanMod(seconds, kSecondsPerHour);
      // Compute the amount of minutes.
      parts.minute = euclideanDiv(seconds, kSecondsPerMinute);
      // Compute the amount of seconds.
      parts.second = euclideanMod(seconds, kSecondsPerMinute);
      // Compute the remainder units. We need to divide by kSecondsPerDay, as we multiplied by it before.
      parts.remainderUnits = euclideanDiv(euclideanMod(secondsPerSubDayUnits, KUnitsPerDay), kSecondsPerDay);
      // Compute the actual amount of days.
      t_units = euclideanDiv(t_units, KUnitsPerDay);
    }
    // Apply the correction factor due to the month shift and the difference between our epoch and the reference date used by this algorithm (0000/03/01).
    t_units += -kDaysMonthShiftCorrectionFactor;
    // Compute the era.
    StorageType const era = daysSinceEpochToEra(t_units);
    // Compute the day-of-era (doe).
    StorageType const doe = daysSinceEpochToDoe(t_units);
    // Compute the year-of-era (yoe).
    StorageType const yoe = doeToYoe(doe);
    // Compute the day of the year (doy).
    StorageType const doy = doe - doyAndYoeToDoe(0, yoe);
    // Compute the month.
    StorageType const month = doyToMonth(doy);
    // Map the day into a 1-based value.
    parts.day = doy - monthToDoy(month) + 1;
    // Map the month into a 1-based value, and reverse the effect of the months shift.
    parts.month = ((month + kMonthShift) % kMonthsPerYear) + 1;
    // Map the year into a 1-based value, and reverse the effect of the month shift by adding back 1 year if necessary.
    parts.year = (era * kYearsPerEra) + yoe + ((month >= kReverseMonthShift) ? 1 : 0);
    return parts;
  }
};
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay>::Time() noexcept :
  m_units(detail_Time::Impl<StorageType, kUnitsPerDay>::kInvalid)
{
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay>::Time(StorageType t_year, StorageType t_month, StorageType t_day, StorageType t_hour, StorageType t_minute, StorageType t_second, StorageType t_remainderUnits) noexcept :
  m_units(detail_Time::Impl<StorageType, kUnitsPerDay>::partsToUnits({ t_year, t_month, t_day, t_hour, t_minute, t_second, t_remainderUnits }))
{
}

template<typename TStorageType, TStorageType KUnitsPerDay>
template<TStorageType KOtherUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay>::Time(Time<TStorageType, KOtherUnitsPerDay> t_other) noexcept :
  Time()
{
  using OtherTime = decltype(t_other);
  // If one of the precision values is a multiple of the other then we can use a more efficient algorithm.
  if constexpr ((OtherTime::kUnitsPerDay % kUnitsPerDay) == 0)
  {
    // OtherTime::kUnitsPerDay is a multiple of kUnitsPerDay
    constexpr StorageType kFactor = OtherTime::kUnitsPerDay / kUnitsPerDay;
    // This time type has less precision, so we might lose some information.
    m_units = euclideanDiv(t_other.m_units, kFactor);
  }
  else if constexpr ((kUnitsPerDay % OtherTime::kUnitsPerDay) == 0)
  {
    // kUnitsPerDay is a multiple of OtherTime::kUnitsPerDay
    constexpr StorageType kFactor = kUnitsPerDay / OtherTime::kUnitsPerDay;
    // This time type has more precision, so no information will be lost.
    m_units = t_other.m_units * kFactor;
  }
  else
  {
    // We need to convert to parts first, then back to units. The entire process might cause loss of information.
    using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
    using OtherImpl = detail_Time::Impl<StorageType, OtherTime::kUnitsPerDay>;
    // Perform a conversion to parts.
    typename OtherImpl::Parts const otherParts = OtherImpl::unitsToParts(t_other.m_units);
    // Convert the parts from one format to the other.
    typename Impl::Parts const parts{
      otherParts.year,
      otherParts.month,
      otherParts.day,
      otherParts.hour,
      otherParts.minute,
      otherParts.second,
      euclideanDiv(otherParts.remainderUnits * kUnitsPerDay, OtherTime::kUnitsPerDay)
    };
    // Convert back to units.
    m_units = Impl::partsToUnits(parts);
  }
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay>::Time(Time&& t_other) noexcept :
  m_units(t_other.m_units)
{
  using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
  t_other.m_units = Impl::kInvalid;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay> Time<TStorageType, KUnitsPerDay>::Epoch() noexcept
{
  Time time;
  time.m_units = 0;
  return time;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay> Time<TStorageType, KUnitsPerDay>::FromUnits(StorageType t_units) noexcept
{
  Time time;
  time.m_units = t_units;
  return time;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
Time<TStorageType, KUnitsPerDay> Time<TStorageType, KUnitsPerDay>::Now() noexcept
{
  // @todo.
  return {};
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr bool Time<TStorageType, KUnitsPerDay>::IsValid() const noexcept
{
  using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
  return m_units != Impl::kInvalid;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr typename Time<TStorageType, KUnitsPerDay>::StorageType Time<TStorageType, KUnitsPerDay>::GetYear() const noexcept
{
  using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
  return Impl::unitsToParts(m_units).year;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr typename Time<TStorageType, KUnitsPerDay>::StorageType Time<TStorageType, KUnitsPerDay>::GetMonth() const noexcept
{
  using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
  return Impl::unitsToParts(m_units).month;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr typename Time<TStorageType, KUnitsPerDay>::StorageType Time<TStorageType, KUnitsPerDay>::GetDay() const noexcept
{
  using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
  return Impl::unitsToParts(m_units).day;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr typename Time<TStorageType, KUnitsPerDay>::StorageType Time<TStorageType, KUnitsPerDay>::GetHour() const noexcept
{
  using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
  return Impl::unitsToParts(m_units).hour;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr typename Time<TStorageType, KUnitsPerDay>::StorageType Time<TStorageType, KUnitsPerDay>::GetMinute() const noexcept
{
  using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
  return Impl::unitsToParts(m_units).minute;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr typename Time<TStorageType, KUnitsPerDay>::StorageType Time<TStorageType, KUnitsPerDay>::GetSecond() const noexcept
{
  using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
  return Impl::unitsToParts(m_units).second;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr typename Time<TStorageType, KUnitsPerDay>::StorageType Time<TStorageType, KUnitsPerDay>::GetRemainderUnits() const noexcept
{
  using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
  return Impl::unitsToParts(m_units).remainderUnits;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr typename Time<TStorageType, KUnitsPerDay>::StorageType Time<TStorageType, KUnitsPerDay>::GetUnits() const noexcept
{
  return m_units;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr void Time<TStorageType, KUnitsPerDay>::GetParts(StorageType& t_year, StorageType& t_month, StorageType& t_day, StorageType& t_hour, StorageType& t_minute, StorageType& t_second, StorageType& t_remainderUnits) const noexcept
{
  using Impl = detail_Time::Impl<StorageType, kUnitsPerDay>;
  const typename Impl::Parts parts = Impl::unitsToParts(m_units);
  t_year = parts.year;
  t_month = parts.month;
  t_day = parts.day;
  t_hour = parts.hour;
  t_minute = parts.minute;
  t_day = parts.day;
  t_remainderUnits = parts.remainderUnits;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr void Time<TStorageType, KUnitsPerDay>::Swap(Time& t_other) noexcept
{
  using std::swap;
  swap(m_units, t_other.m_units);
}

template<typename TStorageType, TStorageType KUnitsPerDay>
std::size_t Time<TStorageType, KUnitsPerDay>::GetHash() const noexcept
{
  return hash::fnv1a<std::size_t>(hash::kObject, m_units);
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay>& Time<TStorageType, KUnitsPerDay>::operator=(Time t_other) noexcept
{
  m_units = t_other.m_units;
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay> operator+(Time<TStorageType, KUnitsPerDay> t_left, Time<TStorageType, KUnitsPerDay> t_right) noexcept
{
  return Time<TStorageType, KUnitsPerDay>::FromUnits(t_left.m_units + t_right.m_units);
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr Time<TStorageType, KUnitsPerDay> operator-(Time<TStorageType, KUnitsPerDay> t_left, Time<TStorageType, KUnitsPerDay> t_right) noexcept
{
  return Time<TStorageType, KUnitsPerDay>::FromUnits(t_left.m_units - t_right.m_units);
}

template<typename TStorageType, TStorageType KUnitsPerDay>
constexpr void swap(Time<TStorageType, KUnitsPerDay>& t_left, Time<TStorageType, KUnitsPerDay>& t_right) noexcept
{
  t_left.Swap(t_right);
}
}
