//!
//! @file   km/command_line/option.h
//! @author KanjiMachine
//! @brief  Command line option.
//!

#pragma once

// C++
#include <memory>

#include "../string_view.h"

namespace km::command_line
{
template<typename State>
class parser;
}

namespace km::command_line
{

template<typename State>
class option
{
	friend class parser<State>;

public:
	using parser = parser<State>;
	using option_info = typename parser::option_info;

public:
	option& with_description(const_string_view t_description) &;
	option with_description(const_string_view t_description) &&;

	option& with_short_option(char t_short_option) &;
	option with_short_option(char t_short_option) &&;

	option& with_long_option(const_string_view t_long_option) &;
	option with_long_option(const_string_view t_long_option) &&;

private:
	explicit option(parser& t_parser, std::size_t t_info_index);

	void set_description(const_string_view t_description);
	void set_short_option(char t_short_option);
	void set_long_option(const_string_view t_long_option);

private:
	parser& m_parser;
	std::size_t m_info_index;
};

}

#include "option.inl"
