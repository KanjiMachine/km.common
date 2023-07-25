//!
//! @file   km/command_line/option.inl
//! @author KanjiMachine
//! @brief  Command line option.
//!

#pragma once

#include "option.h"

#include "parser.h"
#include "../string_view_utils.h"

namespace km::command_line
{

template<typename State>
option<State>::option(parser& t_parser, std::size_t t_info_index) :
	m_parser{ t_parser },
	m_info_index{ t_info_index }
{
}

template<typename State>
option<State>& option<State>::with_description(const_string_view t_description) &
{
	set_description(t_description);
	return *this;
}

template<typename State>
option<State> option<State>::with_description(const_string_view t_description) &&
{
	return std::move(with_description(t_description));
}

template<typename State>
option<State>& option<State>::with_short_option(char t_short_option) &
{
	set_short_option(t_short_option);
	return *this;
}

template<typename State>
option<State> option<State>::with_short_option(char t_short_option) &&
{
	return std::move(with_short_option(t_short_option));
}

template<typename State>
option<State>& option<State>::with_long_option(const_string_view t_long_option) &
{
	set_long_option(t_long_option);
	return *this;
}

template<typename State>
option<State> option<State>::with_long_option(const_string_view t_long_option) &&
{
	return std::move(with_long_option(t_long_option));
}

template<typename State>
void option<State>::set_description(const_string_view t_description)
{
	using option_info = typename parser::option_info;

	if (m_info_index >= m_parser.m_optional_arguments.size())
	{
		m_parser.m_error_stream << "Internal error: Option info index is out of range." << std::endl;
		return;
	}

	option_info& info = m_parser.m_optional_arguments[m_info_index];

	info.description = to_std_string(t_description);
}

template<typename State>
void option<State>::set_short_option(char t_short_option)
{
	using option_info = typename parser::option_info;

	if (m_info_index >= m_parser.m_optional_arguments.size())
	{
		m_parser.m_error_stream << "Internal error: Option info index is out of range." << std::endl;
		return;
	}
	option_info& info = m_parser.m_optional_arguments[m_info_index];

	// The character '-' is not allowed as a short option because it would conflict with '--'.
	if ((t_short_option == '\0') || (t_short_option == '-'))
	{
		m_parser.m_error_stream << "Internal error: '-" << t_short_option << "' is not a valid short option." << std::endl;
		return;
	}

	info.short_options.emplace_back(t_short_option);
	auto const [it, successful] = m_parser.m_optional_arguments_by_short_option.try_emplace(info.short_options.back(), m_info_index);
	if (!successful)
	{
		info.short_options.pop_back();
		m_parser.m_error_stream << "Internal error: Short option '-" << t_short_option << "' has been already registered." << std::endl;
	}
}

template<typename State>
void option<State>::set_long_option(const_string_view t_long_option)
{
	using option_info = typename parser::option_info;

	if (m_info_index >= m_parser.m_optional_arguments.size())
	{
		m_parser.m_error_stream << "Internal error: Option info index is out of range." << std::endl;
		return;
	}
	option_info& info = m_parser.m_optional_arguments[m_info_index];

	// The character '=' is not allowed in a long option name because it has a special meaning.
	if (t_long_option.is_empty() || (t_long_option.find_first_of('=') != const_string_view::npos))
	{
		m_parser.m_error_stream << "Internal error: '--" << t_long_option << "' is not a valid long option." << std::endl;
		return;
	}

	info.long_options.emplace_back(to_std_string(t_long_option));
	auto const [it, successful] = m_parser.m_optional_arguments_by_long_option.try_emplace(info.long_options.back(), m_info_index);
	if (!successful)
	{
		info.long_options.pop_back();
		m_parser.m_error_stream << "Internal error: Long option '--" << t_long_option << "' has been already registered." << std::endl;
	}
}

}
