//!
//! @file   km/command_line/positional_argument.h
//! @author KanjiMachine
//! @brief  Command line positional argument.
//!

#pragma once

// C++
#include <cstddef>

#include "../string_view.h"

namespace km::command_line
{
template<typename State>
class parser;
}

namespace km::command_line
{

template<typename State>
class positional_argument
{
	friend class parser<State>;

public:
	using parser = parser<State>;

public:
	positional_argument& with_description(const_string_view t_description) &;
	positional_argument with_description(const_string_view t_description) &&;

private:
	explicit positional_argument(parser& t_parser, std::size_t t_info_index);

	void set_description(const_string_view t_description);

private:
	parser& m_parser;
	std::size_t m_info_index;
};

}

#include "positional_argument.inl"
