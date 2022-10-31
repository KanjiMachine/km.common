//!
//! @file   KM/Date.inl
//! @author KanjiMachine
//! @brief  Class that represents dates.
//!

#pragma once

#include "ConstexprUtils.h"

namespace km
{
namespace detail_Date
{
// The code here is inspired by the following source: http://howardhinnant.github.io/date_algorithms.html#civil_from_days.
// The calendar can be divided into fixed periods called "eras". The calendar repeats itself exactly every era.
// In order to take into account the additional day for leap years, we change the first month of the year to be March;
// the reason is that the additional day would happen at the end of the year, after the last month (February), which makes the math easier.
// Due to this shift, we need to make some adjustment to the data at the beginning and the end of the computation.

//! Namespace struct that contains template-type-dependent constants, helper types and functions.
//! @param StorageType The underlying type used by km::Date.
template<typename StorageType>
struct Impl
{
  //! Value that identifies an invalid date object.
  static constexpr StorageType kInvalid = std::numeric_limits<StorageType>::min();

  //! Compute the sum of the last t_count elements of t_array.
  //! @param t_array The array.
  //! @param t_count How many elements to sum.
  //! @return The sum of the last t_count elements of t_array.
  template<size_t N>
  static constexpr StorageType sumArrayLast(const StorageType(&t_array)[N], size_t t_count) noexcept
  {
    StorageType total = 0;
    for (size_t i = 0; i < t_count; ++i)
    {
      total += t_array[N - 1 - i];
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
  static constexpr StorageType kMonthsPerYear = StorageType(arraySize(kDaysPerMonth));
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
      const StorageType lastDayOfMonth = firstDayOfMonth + kDaysPerMonth[i] - 1;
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

  //! Data structure that represents a year/month/day triplet.
  struct Ymd
  {
    StorageType year;
    StorageType month;
    StorageType day;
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

  //! Compute the amount of days since epoch that correspond to the given year/month/day triplet.
  //! @param t_year The year.
  //! @param t_month The month of the year.
  //! @param t_day The day of the month.
  //! @return The amount of days since epoch.
  static constexpr StorageType ymdToDaysSinceEpoch(const Ymd& t_ymd) noexcept
  {
    // Map day to a 0-based value in range [0,kDaysPerMonth[i]). The range's end depends on the month.
    const StorageType day = t_ymd.day - 1;
    // Map month to a 0-based value in range [0,kMonthsPerYear), adjusted by kMonthShift since we use a different month as the first one.
    const StorageType month = (t_ymd.month - 1 + kReverseMonthShift) % kMonthsPerYear;
    // Map year to a 1-based value, subtracting 1 if necessary to accomodate the month shift;
    // t_ymd.month starts from 1, so we test with <= instead of <.
    const StorageType year = t_ymd.year - ((t_ymd.month <= kMonthShift) ? 1 : 0);
    // Compute the era.
    const StorageType era = yearToEra(year);
    // Compute the year-of-era (yoe).
    const StorageType yoe = yearToYoe(year);
    // Compute the day-of-year (doy).
    const StorageType doy = monthToDoy(month) + day;
    // Compute the day-of-era (doe).
    const StorageType doe = doyAndYoeToDoe(doy, yoe);
    // Compute the amount of days since epoch and reverse the effect of the month shift.
    // The entire computation was made relative to 0000/03/01 (1 b.C.); our epoch is 0001/01/01,
    // so we subtract the difference between those 2 dates.
    return doeAndEraToDaysSinceEpoch(doe, era) + kDaysMonthShiftCorrectionFactor;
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

  //! Converts the given amount of days into a year/month/day triplet.
  //! @param t_days The amount of days since epoch.
  //! @return The corresponding year/month/day triplet.
  static constexpr Ymd daysSinceEpochToYmd(StorageType t_days) noexcept
  {
    // Apply the correction factor due to the month shift and the difference between our epoch and the reference date used by this algorithm (0000/03/01).
    t_days += -kDaysMonthShiftCorrectionFactor;
    // Compute the era.
    const StorageType era = daysSinceEpochToEra(t_days);
    // Compute the day-of-era (doe).
    const StorageType doe = daysSinceEpochToDoe(t_days);
    // Compute the year-of-era (yoe).
    const StorageType yoe = doeToYoe(doe);
    // Compute the day of the year (doy).
    const StorageType doy = doe - doyAndYoeToDoe(0, yoe);
    // Compute the month.
    const StorageType month = doyToMonth(doy);
    // Compute the year/month/day triplet.
    return {
      // Map the year into a 1-based value, and reverse the effect of the month shift by adding back 1 year if necessary.
      (era * kYearsPerEra) + yoe + ((month >= kReverseMonthShift) ? 1 : 0),
      // Map the month into a 1-based value, and reverse the effect of the months shift.
      ((month + kMonthShift) % kMonthsPerYear) + 1,
      // Map the day into a 1-based value.
      doy - monthToDoy(month) + 1
    };
  }
};
}

template<typename T>
inline constexpr Date<T>::Date() noexcept :
  m_days(detail_Date::Impl<T>::kInvalid)
{
}

template<typename T>
inline constexpr Date<T>::Date(StorageType t_year, StorageType t_month, StorageType t_day) noexcept :
  m_days(detail_Date::Impl<T>::ymdToDaysSinceEpoch({ t_year, t_month, t_day }))
{
}

template<typename T>
inline constexpr Date<T>::Date(Date&& t_other) noexcept :
  m_days(t_other.m_days)
{
  t_other.m_days = detail_Date::Impl<T>::kInvalid;
}

template<typename T>
inline constexpr Date<T> Date<T>::Epoch() noexcept
{
  Date date;
  date.m_days = 0;
  return date;
}

template<typename T>
inline constexpr Date<T> Date<T>::FromDaysSinceEpoch(StorageType t_daysSinceEpoch) noexcept
{
  Date date;
  date.m_days = t_daysSinceEpoch;
  return date;
}

template<typename T>
static Date<T> Date<T>::Today() noexcept
{
  // @todo.
  return Date();
}

template<typename T>
inline constexpr bool Date<T>::IsValid() const noexcept
{
  return m_days != detail_Date::Impl<T>::kInvalid;
}

template<typename T>
inline constexpr typename Date<T>::StorageType Date<T>::GetYear() const noexcept
{
  if (IsValid())
  {
    return detail_Date::Impl<T>::daysSinceEpochToYmd(m_days).year;
  }

  return 0;
}

template<typename T>
inline constexpr typename Date<T>::StorageType Date<T>::GetMonth() const noexcept
{
  if (IsValid())
  {
    return detail_Date::Impl<T>::daysSinceEpochToYmd(m_days).month;
  }

  return 0;
}

template<typename T>
inline constexpr typename Date<T>::StorageType Date<T>::GetDay() const noexcept
{
  if (IsValid())
  {
    return detail_Date::Impl<T>::daysSinceEpochToYmd(m_days).day;
  }

  return 0;
}

template<typename T>
inline constexpr typename Date<T>::StorageType Date<T>::GetDaysSinceEpoch() const noexcept
{
  return m_days;
}

template<typename T>
inline Date<T>& Date<T>::operator=(Date&& t_other) noexcept
{
  m_days = t_other.m_days;
  t_other.m_days = detail_Date::Impl<T>::kInvalid;
}
}
