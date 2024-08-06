//!
//! \file   km/time.inl
//! \author KanjiMachine
//! \brief  Class that represents a point in time.
//!

#pragma once

#include "time.h"

// C++
#include <utility>

#include "constexpr_utils.h"
#include "math_utils.h"

namespace km
{

namespace detail_time
{

// The code here is inspired by the following source: http://howardhinnant.github.io/date_algorithms.html#civil_from_days.
// The calendar can be divided into fixed periods called "eras". The calendar repeats itself exactly every era.
// In order to take into account the additional day for leap years, we change the first month of the year to be March;
// the reason is that the additional day would happen at the end of the year, after the last month (February), which makes the math easier.
// Due to this shift, we need to make some adjustment to the data at the beginning and the end of the computation.

//! \brief Implementation details for km::time.
//! \param StorageType The underlying type used by km::time.
//! \param UnitsPerDay The units-per-day value used by km::time.
template<typename StorageType, StorageType UnitsPerDay>
struct impl
{
	using time_type = time<StorageType, UnitsPerDay>;
	using storage_type = typename time_type::storage_type;

	//! \brief Value that identifies an invalid date object.
	static constexpr storage_type invalid = std::numeric_limits<storage_type>::min();

	//! \brief Compute the sum of the last t_count elements of t_array.
	//! \param t_array The array.
	//! \param t_count How many elements to sum.
	//! \return The sum of the last t_count elements of t_array.
	template<std::size_t Size>
	static constexpr storage_type sum_array_last(storage_type const(&t_array)[Size], std::size_t t_count) noexcept
	{
		storage_type total = 0;
		for (std::size_t i = 0; i < t_count; ++i)
		{
			total += t_array[Size - 1 - i];
		}
		return total;
	}

	//! \brief The amount of days per month.
	//! \details Months go from March (0) to February (11), so that the leap day happens on the last month.
	static constexpr storage_type days_per_month[] = {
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

	//! \brief The amount of months per year.
	static constexpr storage_type months_per_year = storage_type{ array_size(days_per_month) };

	//! \brief The difference between our first month of the year (March) and the normal first month of the year (January).
	static constexpr storage_type month_shift = 2;

	//! \brief The reverse of month_shift.
	static constexpr storage_type reverse_month_shift = months_per_year - month_shift;

	//! \brief The amount of days in a normal year (not a leap one).
	static constexpr storage_type days_per_year = array_sum(days_per_month);

	//! \brief The amount of days we need to add/subtract due to the month shift and epoch difference.
	//! \details Our epoch is 0001/01/01, while the algorithm uses 0000/03/01 (1 b.C. or -1 year) as the reference date.
	static constexpr storage_type days_month_shift_correction_factor = sum_array_last(days_per_month, month_shift) - days_per_year;

	//! \brief Frequency of leap years.
	static constexpr storage_type leap_year_cycle = 4;

	//! \brief The amount of years in a century.
	static constexpr storage_type years_per_century = 100;

	//! \brief The amount of centuries in an era.
	static constexpr storage_type centuries_per_era = 4;

	//! \brief The amount of days in a cycle that includes 1 leap year.
	//! \details We must add 1 day for the leap year (the last one in the cycle).
	static constexpr storage_type days_per_leap_year_cycle = (days_per_year * leap_year_cycle) + 1;

	//! \brief The amount of days in a century that is not the last of an era.
	//! \details The last year of a century is not a leap year, so we must subtract 1.
	static constexpr storage_type days_per_century = (days_per_leap_year_cycle * (years_per_century / leap_year_cycle)) - 1;

	//! \brief The amount of years per era.
	static constexpr storage_type years_per_era = centuries_per_era * years_per_century;

	//! \brief The amount of days in an era.
	//! \details The last year of the era is a leap year, so we must add 1 day since it's also the last year of a century (which is normally not a leap year).
	static constexpr storage_type days_per_era = centuries_per_era * days_per_century + 1;

	//! \brief The amount of seconds in a minute.
	static constexpr storage_type seconds_per_minute = time_type::seconds_per_minute;

	//! \brief The amount of seconds in an hour.
	static constexpr storage_type seconds_per_hour = seconds_per_minute * time_type::minutes_per_hour;

	//! \brief The amount of seconds in a day.
	static constexpr storage_type seconds_per_day = seconds_per_hour * time_type::hours_per_day;

	//! \param t_month The month.
	//! \return The day of year (doy) for the first day of t_month.
	static constexpr storage_type month_to_doy(storage_type t_month) noexcept
	{
		// The idea is to express the conversion as a linear function in the form:
		//   ax + b
		// However there's no pair of integers that gives the correct result for every valid value of t_month.
		// So we try to express it as:
		//   (ax + b) / c
		// And for a=306, b=4 and c=10 it works (306 is the sum of the days of the first 10 months).
		return ((t_month * 153) + 2) / 5;
	}

	//! \param t_doy The day of year.
	//! \return The month of t_doy.
	static constexpr storage_type doy_to_month(storage_type t_doy) noexcept
	{
		// Due to rounding, just reversing the formula in month_to_doy() doesn't give the correct value.
		// We need to adjust the value of b until it gives correct results (in this case we use b=2 instead of the expected b=-2).
		return ((t_doy * 5) + 2) / 153;
	}

#if !KM_COMMON_DISABLE_COMPILE_TIME_TESTS

	//! \brief Perform a test of the month_to_doy() and doy_to_month() functions, in order to make sure that it gives the correct results for every valid input.
	//! \details This function throws upon failure, which makes compilation fail if it's constant evaluated (e.g. in a static_assert).
	static constexpr bool test_month_doy_conversion()
	{
		storage_type first_day_of_month = 0;
		for (storage_type i = 0; i < months_per_year; ++i)
		{
			storage_type const last_day_of_month = first_day_of_month + days_per_month[i] - 1;
			// Check that the month is mapped to its first day.
			if (month_to_doy(i) != first_day_of_month)
			{
				throw "month_to_doy() failed.";
			}
			// Check that the first and last day of a month map to the month itself.
			// There's no need to test in-between values as doy_to_month() is a linear function.
			if (doy_to_month(first_day_of_month) != i)
			{
				throw "doy_to_month() failed.";
			}
			if (doy_to_month(last_day_of_month) != i)
			{
				throw "doy_to_month() failed.";
			}
			first_day_of_month = last_day_of_month + 1;
		}
		return true;
	}
	static_assert(test_month_doy_conversion(), "DayOfYear <=> Month conversion is broken.");

#endif

	//! \brief Data structure that represents a time point split into its parts.
	struct parts
	{
		storage_type year;
		storage_type month;
		storage_type day;
		storage_type hour;
		storage_type minute;
		storage_type second;
		storage_type remainder_units;
	};

	//! \brief Compute the era that contains the given year.
	//! \details Era 0 is [0,years_per_era), era 1 is [years_per_era,2*years_per_era), era 2 is [2*years_per_era,3*years_per_era), era -1 is [-years_per_era,0) and so on.
	//! \param t_year The year (0-based).
	//! \return The era that contains t_year.
	static constexpr storage_type year_to_era(storage_type t_year)
	{
		return euclidean_div(t_year, years_per_era);
	}

	//! \brief Compute the year-of-era (yoe) in range [0,years_per_era).
	//! \param t_year The year (0-based).
	//! \return The year-of-era for t_year.
	static constexpr storage_type year_to_yoe(storage_type t_year)
	{
		return euclidean_mod(t_year, years_per_era);
	}

	//! \brief Compute the day-of-era (doe) in range [0,days_per_era).
	//! \param t_doy The day-of-year.
	//! \param t_yoe The year-of-era.
	//! \return The day-of-era.
	static constexpr storage_type doy_and_yoe_to_doe(storage_type t_doy, storage_type t_yoe)
	{
		// We proceed in the following way:
		// - Add days_per_year for each year in era (t_yoe * days_per_year).
		// - Add 1 day per leap year (t_yoe / leap_year_cycle).
		// - Subtract 1 day per century, as the last year of a century is not a leap year (t_yoe / years_per_century).
		// - No need to consider the leap day of the last year because it's the last day of the era (it's already in t_doy).
		return (t_yoe * days_per_year) + (t_yoe / leap_year_cycle) - (t_yoe / years_per_century) + t_doy;
	}

	//! \brief Compute the amount of days since epoch.
	//! \param t_doe The day-of-era.
	//! \param t_era The era.
	//! \return The amount of days since epoch.
	static constexpr storage_type doe_and_era_to_days_since_epoch(storage_type t_doe, storage_type t_era)
	{
		return (t_era * days_per_era) + t_doe;
	}

	//! \brief Convert a time point's parts into time units.
	//! \param t_parts The time point's parts.
	//! \return The amount of time units since the "epoch".
	static constexpr storage_type parts_to_units(parts const& t_parts) noexcept
	{
		// Map day to a 0-based value in range [0,days_per_month[i]). The range's end depends on the month.
		storage_type const day = t_parts.day - 1;
		// Map month to a 0-based value in range [0,months_per_year), adjusted by month_shift since we use a different month as the first one.
		storage_type const month = (t_parts.month - 1 + reverse_month_shift) % months_per_year;
		// Map year to a 1-based value, subtracting 1 if necessary to accomodate the month shift;
		// t_ymd.month starts from 1, so we test with <= instead of <.
		storage_type const year = t_parts.year - ((t_parts.month <= month_shift) ? 1 : 0);
		// Compute the era.
		storage_type const era = year_to_era(year);
		// Compute the year-of-era (yoe).
		storage_type const yoe = year_to_yoe(year);
		// Compute the day-of-year (doy).
		storage_type const doy = month_to_doy(month) + day;
		// Compute the day-of-era (doe).
		storage_type const doe = doy_and_yoe_to_doe(doy, yoe);
		// Compute the amount of days since epoch and reverse the effect of the month shift.
		// The entire computation was made relative to 0000/03/01 (1 b.C.); our epoch is 0001/01/01,
		// so we subtract the difference between those 2 dates.
		storage_type const days_as_units = doe_and_era_to_days_since_epoch(doe, era) + days_month_shift_correction_factor;

		if constexpr (UnitsPerDay > 1)
		{
			// Compute the total amount of seconds in the day.
			storage_type const seconds = (t_parts.hour * seconds_per_hour) + (t_parts.minute * seconds_per_minute) + t_parts.second;
			// Convert the seconds to time units.
			storage_type const sub_day_units = euclidean_div(UnitsPerDay * seconds, seconds_per_day);
			// Combine the two parts with the remainder units.
			return days_as_units * UnitsPerDay + sub_day_units + t_parts.remainder_units;
		}
		else
		{
			return days_as_units;
		}
	}

	//! \brief Compute the era from the given amount of days since epoch.
	//! \param t_days The amount of days since epoch.
	//! \return The era.
	static constexpr storage_type days_since_epoch_to_era(storage_type t_days)
	{
		return euclidean_div(t_days, days_per_era);
	}

	//! \brief Compute the day-of-era (doe) from the given amount of days since epoch.
	//! \param t_days The amount of days since epoch.
	//! \return The day-of-era.
	static constexpr storage_type days_since_epoch_to_doe(storage_type t_days)
	{
		return euclidean_mod(t_days, days_per_era);
	}

	//! \brief Compute the year-of-era (yoe) from the day-of-era (doe).
	//! \param t_doe The day-of-era.
	//! \return The year-of-era.
	static constexpr storage_type doe_to_yoe(storage_type t_doe)
	{
		// We proceed in the following way:
		// - Every cycle of leap_year_cycle we have 1 leap year, so we subtract 1 day for that year (t_doe / (days_per_leap_year_cycle - 1)).
		// - The last year of every century is not a leap year, so we re-add 1 day back (t_doe / days_per_century).
		// - The last year of the era is the last year of a century, but it's a leap year, so we subtract 1 day (t_doe / (days_per_era - 1)).
		return (t_doe - (t_doe / (days_per_leap_year_cycle - 1)) + (t_doe / days_per_century) - (t_doe / (days_per_era - 1))) / days_per_year;
	}

	//! \brief Convert time units into parts.
	//! \param t_units The amount of time units.
	//! \return The parts that correspond to t_units.
	static constexpr parts units_to_parts(storage_type t_units) noexcept
	{
		parts parts{};
		if constexpr (UnitsPerDay > 1)
		{
			// Extract the time units for the part of the day.
			storage_type const sub_day_units = euclidean_mod(t_units, UnitsPerDay);
			// Compute the total amount of seconds.
			storage_type const seconds_per_sub_day_units = sub_day_units * seconds_per_day;
			storage_type seconds = euclidean_div(seconds_per_sub_day_units, UnitsPerDay);
			// Compute the amount of hours.
			parts.hour = euclidean_div(seconds, seconds_per_hour);
			seconds = euclidean_mod(seconds, seconds_per_hour);
			// Compute the amount of minutes.
			parts.minute = euclidean_div(seconds, seconds_per_minute);
			// Compute the amount of seconds.
			parts.second = euclidean_mod(seconds, seconds_per_minute);
			// Compute the remainder units. We need to divide by seconds_per_day, as we multiplied by it before.
			parts.remainder_units = euclidean_div(euclidean_mod(seconds_per_sub_day_units, UnitsPerDay), seconds_per_day);
			// Compute the actual amount of days.
			t_units = euclidean_div(t_units, UnitsPerDay);
		}
		// Apply the correction factor due to the month shift and the difference between our epoch and the reference date used by this algorithm (0000/03/01).
		t_units += -days_month_shift_correction_factor;
		// Compute the era.
		storage_type const era = days_since_epoch_to_era(t_units);
		// Compute the day-of-era (doe).
		storage_type const doe = days_since_epoch_to_doe(t_units);
		// Compute the year-of-era (yoe).
		storage_type const yoe = doe_to_yoe(doe);
		// Compute the day of the year (doy).
		storage_type const doy = doe - doy_and_yoe_to_doe(0, yoe);
		// Compute the month.
		storage_type const month = doy_to_month(doy);
		// Map the day into a 1-based value.
		parts.day = doy - month_to_doy(month) + 1;
		// Map the month into a 1-based value, and reverse the effect of the months shift.
		parts.month = ((month + month_shift) % months_per_year) + 1;
		// Map the year into a 1-based value, and reverse the effect of the month shift by adding back 1 year if necessary.
		parts.year = (era * years_per_era) + yoe + ((month >= reverse_month_shift) ? 1 : 0);
		return parts;
	}
};

}

template<typename StorageType, StorageType UnitsPerDay>
constexpr time<StorageType, UnitsPerDay>::time() noexcept :
	m_units(detail_time::impl<storage_type, units_per_day>::invalid)
{
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr time<StorageType, UnitsPerDay>::time(storage_type t_year, storage_type t_month, storage_type t_day, storage_type t_hour, storage_type t_minute, storage_type t_second, storage_type t_remainder_units) noexcept :
	m_units(detail_time::impl<storage_type, units_per_day>::parts_to_units({ t_year, t_month, t_day, t_hour, t_minute, t_second, t_remainder_units }))
{
}

template<typename StorageType, StorageType UnitsPerDay>
template<StorageType OtherUnitsPerDay>
constexpr time<StorageType, UnitsPerDay>::time(time<storage_type, OtherUnitsPerDay> t_other) noexcept :
	time()
{
	using other_time = decltype(t_other);

	// If one of the precision values is a multiple of the other then we can use a more efficient algorithm.
	if constexpr ((other_time::units_per_day % units_per_day) == 0)
	{
		// other_time::units_per_day is a multiple of units_per_day
		constexpr storage_type factor = other_time::units_per_day / units_per_day;
		// This time type has less precision, so we might lose some information.
		m_units = euclidean_div(t_other.m_units, factor);
	}
	else if constexpr ((units_per_day % other_time::units_per_day) == 0)
	{
		// units_per_day is a multiple of other_time::units_per_day
		constexpr storage_type factor = units_per_day / other_time::units_per_day;
		// This time type has more precision, so no information will be lost.
		m_units = t_other.m_units * factor;
	}
	else
	{
		// We need to convert to parts first, then back to units. The entire process might cause loss of information.
		using impl = detail_time::impl<storage_type, units_per_day>;
		using other_impl = detail_time::impl<storage_type, other_time::units_per_day>;
		// Perform a conversion to parts.
		typename other_impl::parts const other_parts = other_impl::units_to_parts(t_other.m_units);
		// Convert the parts from one format to the other.
		typename impl::parts const parts{
			other_parts.year,
			other_parts.month,
			other_parts.day,
			other_parts.hour,
			other_parts.minute,
			other_parts.second,
			euclidean_div(other_parts.remainder_units * units_per_day, other_time::units_per_day)
		};
		// Convert back to units.
		m_units = impl::parts_to_units(parts);
	}
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr time<StorageType, UnitsPerDay>::time(time&& t_other) noexcept :
	m_units(t_other.m_units)
{
	using impl = detail_time::impl<storage_type, units_per_day>;
	t_other.m_units = impl::invalid;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr time<StorageType, UnitsPerDay> time<StorageType, UnitsPerDay>::epoch() noexcept
{
	time time;
	time.m_units = 0;
	return time;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr time<StorageType, UnitsPerDay> time<StorageType, UnitsPerDay>::from_units(storage_type t_units) noexcept
{
	time value;
	value.m_units = t_units;
	return value;
}

template<typename StorageType, StorageType UnitsPerDay>
time<StorageType, UnitsPerDay> time<StorageType, UnitsPerDay>::now() noexcept
{
	// \todo.
	return {};
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr bool time<StorageType, UnitsPerDay>::is_valid() const noexcept
{
	using impl = detail_time::impl<storage_type, units_per_day>;
	return m_units != impl::invalid;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr typename time<StorageType, UnitsPerDay>::storage_type time<StorageType, UnitsPerDay>::get_year() const noexcept
{
	using impl = detail_time::impl<storage_type, units_per_day>;
	return impl::units_to_parts(m_units).year;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr typename time<StorageType, UnitsPerDay>::storage_type time<StorageType, UnitsPerDay>::get_month() const noexcept
{
	using impl = detail_time::impl<storage_type, units_per_day>;
	return impl::units_to_parts(m_units).month;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr typename time<StorageType, UnitsPerDay>::storage_type time<StorageType, UnitsPerDay>::get_day() const noexcept
{
	using impl = detail_time::impl<storage_type, units_per_day>;
	return impl::units_to_parts(m_units).day;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr typename time<StorageType, UnitsPerDay>::storage_type time<StorageType, UnitsPerDay>::get_hour() const noexcept
{
	using impl = detail_time::impl<storage_type, units_per_day>;
	return impl::units_to_parts(m_units).hour;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr typename time<StorageType, UnitsPerDay>::storage_type time<StorageType, UnitsPerDay>::get_minute() const noexcept
{
	using impl = detail_time::impl<storage_type, units_per_day>;
	return impl::units_to_parts(m_units).minute;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr typename time<StorageType, UnitsPerDay>::storage_type time<StorageType, UnitsPerDay>::get_second() const noexcept
{
	using impl = detail_time::impl<storage_type, units_per_day>;
	return impl::units_to_parts(m_units).second;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr typename time<StorageType, UnitsPerDay>::storage_type time<StorageType, UnitsPerDay>::get_remainder_units() const noexcept
{
	using impl = detail_time::impl<storage_type, units_per_day>;
	return impl::units_to_parts(m_units).remainder_units;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr typename time<StorageType, UnitsPerDay>::storage_type time<StorageType, UnitsPerDay>::get_units() const noexcept
{
	return m_units;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr void time<StorageType, UnitsPerDay>::get_parts(storage_type& t_year, storage_type& t_month, storage_type& t_day, storage_type& t_hour, storage_type& t_minute, storage_type& t_second, storage_type& t_remainder_units) const noexcept
{
	using impl = detail_time::impl<storage_type, units_per_day>;
	const typename impl::parts parts = impl::units_to_parts(m_units);
	t_year = parts.year;
	t_month = parts.month;
	t_day = parts.day;
	t_hour = parts.hour;
	t_minute = parts.minute;
	t_day = parts.day;
	t_remainder_units = parts.remainder_units;
}

template<typename StorageType, StorageType UnitsPerDay>
void time<StorageType, UnitsPerDay>::swap(time& t_other) noexcept
{
	using std::swap;
	swap(m_units, t_other.m_units);
}

template<typename StorageType, StorageType UnitsPerDay>
template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>*>
constexpr void time<StorageType, UnitsPerDay>::hash(Hash& t_hash) const noexcept
{
	hashing::process(t_hash, hashing::object, m_units);
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr time<StorageType, UnitsPerDay>& time<StorageType, UnitsPerDay>::operator=(time t_other) noexcept
{
	m_units = t_other.m_units;
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr time<StorageType, UnitsPerDay> operator+(time<StorageType, UnitsPerDay> t_left, time<StorageType, UnitsPerDay> t_right) noexcept
{
	return time<StorageType, UnitsPerDay>::from_units(t_left.m_units + t_right.m_units);
}

template<typename StorageType, StorageType UnitsPerDay>
constexpr time<StorageType, UnitsPerDay> operator-(time<StorageType, UnitsPerDay> t_left, time<StorageType, UnitsPerDay> t_right) noexcept
{
	return time<StorageType, UnitsPerDay>::from_units(t_left.m_units - t_right.m_units);
}

template<typename StorageType, StorageType UnitsPerDay>
void swap(time<StorageType, UnitsPerDay>& t_left, time<StorageType, UnitsPerDay>& t_right) noexcept
{
	t_left.swap(t_right);
}

}
