//!
//! @file   km/command_line/positional_argument.inl
//! @author KanjiMachine
//! @brief  Command line positional argument.
//!

#pragma once

#include "positional_argument.h"

// C++
#include <limits>

#include "parser.h"
#include "../string_view_utils.h"

namespace km::command_line
{

template<typename State>
positional_argument<State>::positional_argument(parser& t_parser, std::size_t t_info_index) :
	m_parser{ t_parser },
	m_info_index{ t_info_index }
{
}

template<typename State>
positional_argument<State>& positional_argument<State>::with_description(const_string_view t_description) &
{
	set_description(t_description);
	return *this;
}

template<typename State>
positional_argument<State> positional_argument<State>::with_description(const_string_view t_description) &&
{
	return std::move(with_description(t_description));
}

template<typename State>
void positional_argument<State>::set_description(const_string_view t_description)
{
	using positional_argument_info = typename parser::positional_argument_info;

	if (m_info_index == std::numeric_limits<std::size_t>::max())
	{
		// Invalid index on purpose. An error already occurred at the parser level.
		return;
	}

	if (m_info_index >= m_parser.m_positional_arguments.size())
	{
		m_parser.m_error_stream << "Internal error: Positional argument info index is out of range." << std::endl;
		return;
	}

	positional_argument_info& info = m_parser.m_positional_arguments[m_info_index];

	info.description = to_std_string(t_description);
}

}
