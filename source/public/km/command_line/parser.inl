//!
//! \file   km/command_line/parser.inl
//! \author KanjiMachine
//! \brief  helper for parsing command line arguments.
//!

#pragma once

#include "parser.h"

// C++
#include <deque>
#include <functional>
#include <iomanip>
#include <limits>
#include <vector>

#include "option.h"
#include "positional_argument.h"
#include "../constexpr_utils.h"
#include "../span_utils.h"

namespace km::command_line
{

namespace detail_parser
{

//! \brief Data structure passed to argument_handler::handle().
//! \tparam State The parser's state type.
template<typename State>
struct argument_handler_context
{
	//! \brief The output parameters.
	State& out;

	//! \brief The stream where to output error messages.
	std::ostream& error_stream;

	//! \brief Whether the help screen has been requested or not.
	//! \details The help handler sets this flag to true when invoked.
	bool help_requested = false;
};

//! \brief Interface for argument handlers.
//! \tparam State The parser's state type.
template<typename State>
class argument_handler
{
public:
	virtual ~argument_handler() {}
	virtual bool handle(argument_handler_context<State>& t_context, const_string_view t_value) = 0;
};

template<typename State>
class flag_pointer_handler : public argument_handler<State>
{
public:
	using handler_type = typename parser<State>::flag_pointer;

public:
	flag_pointer_handler(handler_type t_variable) :
		m_variable{ t_variable }
	{
	}

	virtual bool handle(argument_handler_context<State>& t_context, const_string_view /*t_argument*/) override
	{
		if (m_variable == nullptr)
		{
			t_context.error_stream << "Internal error: Argument variable is invalid." << std::endl;
			return false;
		}

		(t_context.out.*m_variable) = true;
		return true;
	}

private:
	handler_type m_variable;
};

template<typename State>
class multi_flag_pointer_handler : public argument_handler<State>
{
public:
	using handler_type = typename parser<State>::multi_flag_pointer;

public:
	multi_flag_pointer_handler(handler_type t_variable) :
		m_variable{ t_variable }
	{
	}

	virtual bool handle(argument_handler_context<State>& t_context, const_string_view /*t_argument*/) override
	{
		if (m_variable == nullptr)
		{
			t_context.error_stream << "Internal error: Argument variable is invalid." << std::endl;
			return false;
		}

		++(t_context.out.*m_variable);
		return true;
	}

private:
	handler_type m_variable;
};

template<typename State>
class flag_setter_handler : public argument_handler<State>
{
public:
	using handler_type = typename parser<State>::flag_setter;

public:
	flag_setter_handler(handler_type t_setter) :
		m_setter{ t_setter }
	{
	}

	virtual bool handle(argument_handler_context<State>& t_context, const_string_view /*t_argument*/) override
	{
		if (m_setter == nullptr)
		{
			t_context.error_stream << "Internal error: Argument setter is invalid." << std::endl;
			return false;
		}

		return (t_context.out.*m_setter)(t_context.error_stream);
	}

private:
	handler_type m_setter;
};

template<typename State>
class argument_pointer_handler : public argument_handler<State>
{
public:
	using handler_type = typename parser<State>::argument_pointer;

public:
	argument_pointer_handler(handler_type t_variable) :
		m_variable{ t_variable }
	{
	}

	virtual bool handle(argument_handler_context<State>& t_context, const_string_view t_argument) override
	{
		if (m_variable == nullptr)
		{
			t_context.error_stream << "Internal error: Argument variable is invalid." << std::endl;
			return false;
		}

		(t_context.out.*m_variable) = t_argument;
		return true;
	}

private:
	handler_type m_variable;
};

template<typename State>
class multi_argument_pointer_handler : public argument_handler<State>
{
public:
	using handler_type = typename parser<State>::multi_argument_pointer;

public:
	multi_argument_pointer_handler(handler_type t_variable) :
		m_variable{ t_variable }
	{
	}

	virtual bool handle(argument_handler_context<State>& t_context, const_string_view t_argument) override
	{
		if (m_variable == nullptr)
		{
			t_context.error_stream << "Internal error: Argument variable is invalid." << std::endl;
			return false;
		}

		(t_context.out.*m_variable).push_back(t_argument);
		return true;
	}

private:
	handler_type m_variable;
};

template<typename State>
class argument_setter_handler : public argument_handler<State>
{
public:
	using handler_type = typename parser<State>::argument_setter;

public:
	argument_setter_handler(handler_type t_setter) :
		m_setter{ t_setter }
	{
	}

	virtual bool handle(argument_handler_context<State>& t_context, const_string_view t_argument) override
	{
		if (m_setter == nullptr)
		{
			t_context.error_stream << "Internal error: Argument setter is invalid." << std::endl;
			return false;
		}

		return (t_context.out.*m_setter)(t_context.error_stream, t_argument);
	}

private:
	handler_type m_setter;
};

template<typename State>
class help_handler : public argument_handler<State>
{
public:
	virtual bool handle(argument_handler_context<State>& t_context, const_string_view /*t_argument*/) override
	{
		t_context.help_requested = true;
		return true;
	}
};

}

template<typename State>
parser<State>::parser(const_string_view t_program_name, std::ostream& t_error_stream) :
	m_error_stream{ t_error_stream },
	m_help_output_stream{ &t_error_stream },
	m_show_help_on_parse_failure{ false },
	m_program_name{ to_std_string(t_program_name) },
	m_positional_arguments{},
	m_optional_arguments{},
	m_optional_arguments_by_short_option{},
	m_optional_arguments_by_long_option{}
{
}

template<typename State>
void parser<State>::set_program_title(const_string_view t_program_title)
{
	m_program_title = to_std_string(t_program_title);
}

template<typename State>
void parser<State>::set_program_description(const_string_view t_program_description)
{
	m_program_description = to_std_string(t_program_description);
}

template<typename State>
void parser<State>::set_program_foot_notes(const_string_view t_program_foot_notes)
{
	m_program_foot_notes = to_std_string(t_program_foot_notes);
}

template<typename State>
void parser<State>::set_help_output_stream(std::ostream& t_output_stream)
{
	m_help_output_stream = &t_output_stream;
}

template<typename State>
void parser<State>::show_help_on_parse_failure(bool t_show)
{
	m_show_help_on_parse_failure = t_show;
}

template<typename State>
parse_result parser<State>::parse(State& t_parser_state, span<const_string_view const> t_command_line_arguments) const
{
	parse_result const result = _parse(t_parser_state, t_command_line_arguments);

	// Print the help screen if explicitly requested or in case of failure (if enabled).
	if ((result == parse_result::help) || ((result == parse_result::failure) && m_show_help_on_parse_failure))
	{
		print_help();
	}

	return result;
}

template<typename State>
parse_result parser<State>::parse(State& t_parser_state, char const* const* t_argv) const
{
	// Convert the command line arguments in argv format to a span of string view.
	std::size_t count = 0;
	for (char const* const* argument = t_argv; *argument != nullptr; ++argument)
	{
		++count;
	}

	std::vector<const_string_view> arguments;
	arguments.reserve(count);

	for (char const* const* argument = t_argv; *argument != nullptr; ++argument)
	{
		arguments.emplace_back(*argument, strlen(*argument));
	}

	return parse(t_parser_state, to_span(arguments));
}

template<typename State>
typename parser<State>::option parser<State>::add_help_option(help_option_settings t_settings)
{
	option_info info;
	info.handler = std::make_unique<detail_parser::help_handler<State>>();
	m_optional_arguments.push_back(std::move(info));

	option option{ *this, m_optional_arguments.size() - 1 };
	option.with_description("Show this help message."_sv);
	if (t_settings & help_option_setting::use_default_short_long_option)
	{
		// Add the default short and long options for the help message.
		option
			.with_short_option('h')
			.with_long_option("help"_sv);
	}

	return option;
}

template<typename State>
typename parser<State>::option parser<State>::add_optional_flag(flag_pointer t_variable)
{
	option_info info;
	info.handler = std::make_unique<detail_parser::flag_pointer_handler<State>>(t_variable);
	m_optional_arguments.push_back(std::move(info));
	return option{ *this, m_optional_arguments.size() - 1 };
}

template<typename State>
typename parser<State>::option parser<State>::add_optional_flag(multi_flag_pointer t_variable)
{
	option_info info;
	info.handler = std::make_unique<detail_parser::multi_flag_pointer_handler<State>>(t_variable);
	m_optional_arguments.push_back(std::move(info));
	return option{ *this, m_optional_arguments.size() - 1 };
}

template<typename State>
typename parser<State>::option parser<State>::add_optional_flag(flag_setter t_setter)
{
	option_info info;
	info.handler = std::make_unique<detail_parser::flag_setter_handler<State>>(t_setter);
	m_optional_arguments.push_back(std::move(info));
	return option{ *this, m_optional_arguments.size() - 1 };
}

template<typename State>
typename parser<State>::option parser<State>::add_optional_argument(argument_pointer t_variable, const_string_view t_argument_name)
{
	option_info info;
	info.has_argument = true;
	info.argument_name = to_std_string(t_argument_name);
	info.handler = std::make_unique<detail_parser::argument_pointer_handler<State>>(t_variable);
	m_optional_arguments.push_back(std::move(info));
	return option{ *this, m_optional_arguments.size() - 1 };
}

template<typename State>
typename parser<State>::option parser<State>::add_optional_argument(multi_argument_pointer t_variable, const_string_view t_argument_name)
{
	option_info info;
	info.has_argument = true;
	info.argument_name = to_std_string(t_argument_name);
	info.handler = std::make_unique<detail_parser::multi_argument_pointer_handler<State>>(t_variable);
	m_optional_arguments.push_back(std::move(info));
	return option{ *this, m_optional_arguments.size() - 1 };
}

template<typename State>
typename parser<State>::option parser<State>::add_optional_argument(argument_setter t_setter, const_string_view t_argument_name)
{
	option_info info;
	info.has_argument = true;
	info.argument_name = to_std_string(t_argument_name);
	info.handler = std::make_unique<detail_parser::argument_setter_handler<State>>(t_setter);
	m_optional_arguments.push_back(std::move(info));
	return option{ *this, m_optional_arguments.size() - 1 };
}

template<typename State>
typename parser<State>::positional_argument parser<State>::add_positional_argument(argument_pointer t_variable, const_string_view t_argument_name)
{
	if (!can_add_positional_argument())
	{
		m_error_stream << "Internal error: Cannot add any more positional arguments." << std::endl;
		return positional_argument{ *this, std::numeric_limits<std::size_t>::max() };
	}

	positional_argument_info info;
	info.argument_name = to_std_string(t_argument_name);
	info.handler = std::make_unique<detail_parser::argument_pointer_handler<State>>(t_variable);
	m_positional_arguments.push_back(std::move(info));
	return positional_argument{ *this, m_positional_arguments.size() - 1 };
}

template<typename State>
typename parser<State>::positional_argument parser<State>::add_positional_argument(multi_argument_pointer t_variable, const_string_view t_argument_name)
{
	if (!can_add_positional_argument())
	{
		m_error_stream << "Internal error: Cannot add any more positional arguments." << std::endl;
		return positional_argument{ *this, std::numeric_limits<std::size_t>::max() };
	}

	positional_argument_info info;
	info.argument_name = to_std_string(t_argument_name);
	info.is_multi_argument = true;
	info.handler = std::make_unique<detail_parser::multi_argument_pointer_handler<State>>(t_variable);
	m_positional_arguments.push_back(std::move(info));
	return positional_argument{ *this, m_positional_arguments.size() - 1 };
}

template<typename State>
typename parser<State>::positional_argument parser<State>::add_positional_argument(argument_setter t_setter, const_string_view t_argument_name, bool t_is_multi_argument)
{
	if (!can_add_positional_argument())
	{
		m_error_stream << "Internal error: Cannot add any more positional arguments." << std::endl;
		return positional_argument{ *this, std::numeric_limits<std::size_t>::max() };
	}

	positional_argument_info info;
	info.argument_name = to_std_string(t_argument_name);
	info.is_multi_argument = t_is_multi_argument;
	info.handler = std::make_unique<detail_parser::argument_setter_handler<State>>(t_setter);
	m_positional_arguments.push_back(std::move(info));
	return positional_argument{ *this, m_positional_arguments.size() - 1 };
}

namespace detail_parser
{

inline std::string replace(std::string const& t_string, const_string_view t_what, const_string_view t_with)
{
	std::string result{ t_string };

	if (!t_what.is_empty())
	{
		for (std::string::size_type pos{}; (pos = result.find(t_what.get_data(), pos, t_what.get_length())) != std::string::npos; pos += t_with.get_length())
		{
			result.replace(pos, t_what.get_length(), t_with.get_data(), t_with.get_length());
		}
	}

	return result;
}

}

template<typename State>
void parser<State>::print_help() const
{
	if (m_help_output_stream)
	{
		print_help(*m_help_output_stream);
	}
}

template<typename State>
void parser<State>::print_help(std::ostream& t_output_stream) const
{
	constexpr std::size_t optional_arguments_count_usage_threshold = 12;

	// Categorize the available options and positional arguments.
	std::vector<std::reference_wrapper<option_info const>> options, short_flags, long_flags, short_arguments, long_arguments;
	std::vector<std::reference_wrapper<positional_argument_info const>> positional_arguments;

	for (option_info const& info : m_optional_arguments)
	{
		// options without at least one short or long option cannot be really used, so there's no point in documenting them in the help screen.
		// options without a description are treated as 'private', thus not documented in the help screen.
		if ((!info.short_options.empty() || !info.long_options.empty()) && !info.description.empty())
		{
			options.emplace_back(info);

			if (info.has_argument)
			{
				// Argument.
				if (info.short_options.empty())
				{
					// Long option only.
					long_arguments.emplace_back(info);
				}
				else
				{
					// Prefer short option.
					short_arguments.emplace_back(info);
				}
			}
			else
			{
				// Flag.
				if (info.short_options.empty())
				{
					// Long option only.
					long_flags.emplace_back(info);
				}
				else
				{
					// Prefer short option.
					short_flags.emplace_back(info);
				}
			}
		}
	}

	for (positional_argument_info const& info : m_positional_arguments)
	{
		// Positional arguments without a valid argument name or description will be still mentioned in the usage section, but they won't be documented in the arguments section.
		if (!info.argument_name.empty() && !info.description.empty())
		{
			positional_arguments.emplace_back(info);
		}
	}

	// Print the help text.
	if (!m_program_title.empty())
	{
		// Print the program title followed by description (if available).
		t_output_stream << m_program_title << "\n\n";

		if (!m_program_description.empty())
		{
			t_output_stream << m_program_description << "\n\n";
		}
	}

	// Print usage text.
	t_output_stream << "Usage: " << m_program_name;

	if (options.size() >= optional_arguments_count_usage_threshold)
	{
		// Too many options would end up cluttering the output.
		t_output_stream << " [<options>...]";
	}
	else
	{
		// Print all the short flags together first.
		if (!short_flags.empty())
		{
			t_output_stream << " [-";
			for (option_info const& info : short_flags)
			{
				// Print only the first option, ignoring aliases.
				t_output_stream << info.short_options.front();
			}
			t_output_stream << "]";
		}

		// Print the short optional arguments.
		if (!short_arguments.empty())
		{
			for (option_info const& info : short_arguments)
			{
				// Print only the first option, ignoring aliases.
				t_output_stream << " [-" << info.short_options.front() << " <";

				if (info.argument_name.empty())
				{
					t_output_stream << "arg";
				}
				else
				{
					t_output_stream << info.argument_name;
				}

				t_output_stream << ">]";
			}
		}

		// Print the long-only flags.
		if (!long_flags.empty())
		{
			for (option_info const& info : long_flags)
			{
				// Print only the first option, ignoring aliases.
				t_output_stream << " [--" << info.long_options.front() << "]";
			}
		}

		// Print the long optional arguments.
		if (!long_arguments.empty())
		{
			for (option_info const& info : long_arguments)
			{
				// Print only the first option, ignoring aliases.
				t_output_stream << " [--" << info.long_options.front() << "=<";

				if (info.argument_name.empty())
				{
					t_output_stream << "arg";
				}
				else
				{
					t_output_stream << info.argument_name;
				}

				t_output_stream << ">]";
			}
		}
	}

	// Print all the positional arguments regardless of whether they have a description or not.
	for (positional_argument_info const& info : m_positional_arguments)
	{
		t_output_stream << " <";

		if (info.argument_name.empty())
		{
			t_output_stream << "arg";
		}
		else
		{
			t_output_stream << info.argument_name;
		}

		t_output_stream << ">";

		if (info.is_multi_argument)
		{
			t_output_stream << "...";
		}
	}

	t_output_stream << "\n\n";

	// If we don't have a program title, then print the description (if available) after the usage section, which acts as a title.
	if (m_program_title.empty() && !m_program_description.empty())
	{
		t_output_stream << m_program_description << "\n\n";
	}

	// Print the arguments section (it includes only the documented arguments).
	if (!positional_arguments.empty())
	{
		t_output_stream << "Arguments:\n\n";
		for (positional_argument_info const& info : positional_arguments)
		{
			// Description needs to be properly indented.
			t_output_stream << "  <" << info.argument_name << ">:\n    " << detail_parser::replace(info.description, "\n"_sv, "\n    "_sv) << "\n\n";
		}
	}

	// Print the options section (it includes only the documented options).
	if (!options.empty())
	{
		t_output_stream << "Options:\n\n";
		for (option_info const& info : options)
		{
			t_output_stream << "  ";

			// Print all the aliases for the option.
			bool add_separator = false;
			for (char short_option : info.short_options)
			{
				if (add_separator)
				{
					t_output_stream << " | ";
				}

				t_output_stream << "-" << short_option;
				add_separator = true;
			}

			for (std::string const& long_option : info.long_options)
			{
				if (add_separator)
				{
					t_output_stream << " | ";
				}

				t_output_stream << "--" << long_option;
				add_separator = true;
			}

			// Print the argument name if the option has an argument.
			if (info.has_argument)
			{
				t_output_stream << " <";
				if (info.argument_name.empty())
				{
					t_output_stream << "arg";
				}
				else
				{
					t_output_stream << info.argument_name;
				}
				t_output_stream << ">";
			}

			// Description needs to be properly indented.
			t_output_stream << ":\n    " << detail_parser::replace(info.description, "\n"_sv, "\n    "_sv) << "\n\n";
		}
	}

	// Print the foot notes if available.
	if (!m_program_foot_notes.empty())
	{
		t_output_stream << m_program_foot_notes << "\n\n";
	}

	// Flush the output.
	t_output_stream.flush();
}

template<typename State>
bool parser<State>::can_add_positional_argument() const
{
	// Cannot add any more arguments if the last one is multi-argument.
	return m_positional_arguments.empty() || !m_positional_arguments.back().is_multi_argument;
}

template<typename State>
parse_result parser<State>::_parse(State& t_parser_state, span<const_string_view const> t_command_line_arguments) const
{
	enum class _state
	{
		parse_any,
		parse_optional_argument,
		parse_positional_argument,
		parse_only_positional_arguments
	} state = _state::parse_any;

	detail_parser::argument_handler_context<State> context{ t_parser_state, m_error_stream, false };

	std::deque<std::reference_wrapper<detail_parser::argument_handler<State>>> optional_arguments;
	std::size_t current_positional_argument_index = 0;
	bool current_positional_argument_is_multi_argument = false;

	for (std::size_t i = 0, count = t_command_line_arguments.get_size(); i < count; ++i)
	{
		const_string_view const argument = t_command_line_arguments[i];
		switch (state)
		{
		case _state::parse_any:
			if (argument == "--"_sv)
			{
				// End of optional arguments.
				state = _state::parse_only_positional_arguments;
			}
			else if ((argument.get_length() >= 2) && (argument[0] == '-'))
			{
				// option.
				if ((argument.get_length() >= 3) && (argument[1] == '-'))
				{
					// Long option.
					std::size_t const long_option_name_end_offset = argument.find_first_of('=', 2);
					std::string const long_option = to_std_string(argument.substring(2, long_option_name_end_offset - 2));
					auto const it = m_optional_arguments_by_long_option.find(long_option);
					if (it == m_optional_arguments_by_long_option.cend())
					{
						// Stop command line processing.
						m_error_stream << "Error: Unknown option '--" << long_option << "'." << std::endl;
						return parse_result::failure;
					}

					std::size_t const option_info_index = it->second;
					if (option_info_index >= m_optional_arguments.size())
					{
						m_error_stream << "Internal error: option info index is out of range." << std::endl;
						return parse_result::failure;
					}

					option_info const& option_info = m_optional_arguments[option_info_index];
					if (option_info.handler == nullptr)
					{
						// Invalid option info.
						m_error_stream << "Internal error: Invalid option info for '--" << long_option << "'." << std::endl;
						return parse_result::failure;
					}

					if (option_info.has_argument)
					{
						// Long options might have the value specified after '='.
						if (long_option_name_end_offset != const_string_view::npos)
						{
							const_string_view const long_option_value = argument.substring(long_option_name_end_offset + 1);
							if (!option_info.handler->handle(context, long_option_value))
							{
								// The handler encountered an error.
								return parse_result::failure;
							}
						}
						else
						{
							// We need to parse an argument for this option.
							optional_arguments.emplace_back(*option_info.handler);
							state = _state::parse_optional_argument;
						}
					}
					else
					{
						// No argument required.
						if (!option_info.handler->handle(context, {}))
						{
							// The handler encountered an error.
							return parse_result::failure;
						}
					}
				}
				else
				{
					// Short option.
					// parse each char in the rest of the string as separate sub-options.
					// If the parsed options require arguments, then the next tokens will be considered as arguments.
					for (char short_option : argument.substring(1))
					{
						auto const it = m_optional_arguments_by_short_option.find(short_option);
						if (it == m_optional_arguments_by_short_option.cend())
						{
							// Stop command line processing.
							m_error_stream << "Error: Unknown option '-" << short_option << "'." << std::endl;
							return parse_result::failure;
						}

						std::size_t const option_info_index = it->second;
						if (option_info_index >= m_optional_arguments.size())
						{
							m_error_stream << "Internal error: option info index is out of range." << std::endl;
							return parse_result::failure;
						}

						option_info const& option_info = m_optional_arguments[option_info_index];
						if (option_info.handler == nullptr)
						{
							// Invalid option info.
							m_error_stream << "Internal error: Invalid option info for '-" << short_option << "'." << std::endl;
							return parse_result::failure;
						}

						if (option_info.has_argument)
						{
							// We need to parse an argument for this option.
							optional_arguments.emplace_back(*option_info.handler);
							state = _state::parse_optional_argument;
						}
						else
						{
							// No argument required.
							if (!option_info.handler->handle(context, {}))
							{
								// The handler encountered an error.
								return parse_result::failure;
							}
						}
					}
				}
			}
			else
			{
				// Not an option. Re-parse the current token as a positional argument.
				state = _state::parse_positional_argument;
				--i;
			}
			break;

		case _state::parse_optional_argument:
		{
			// Safety check.
			if (optional_arguments.empty())
			{
				m_error_stream << "Internal error: parser is in an unexpected state." << std::endl;
				return parse_result::failure;
			}

			// Call the first handler in the list.
			detail_parser::argument_handler<State>& handler = optional_arguments.front();
			optional_arguments.pop_front();
			if (!handler.handle(context, argument))
			{
				// The handler encountered an error.
				return parse_result::failure;
			}

			if (optional_arguments.empty())
			{
				// Back to option parsing.
				state = _state::parse_any;
			}
			break;
		}

		case _state::parse_positional_argument:
		case _state::parse_only_positional_arguments:
		{
			if (current_positional_argument_is_multi_argument)
			{
				// Multi-arguments can be processed multiple times.
				--current_positional_argument_index;
			}

			if (current_positional_argument_index >= m_positional_arguments.size())
			{
				// Stop command line processing.
				m_error_stream << "Error: Too many arguments." << std::endl;
				return parse_result::failure;
			}

			positional_argument_info const& info = m_positional_arguments[current_positional_argument_index];
			if (info.handler == nullptr)
			{
				m_error_stream << "Internal error: Invalid handler for positional argument #" << (current_positional_argument_index + 1) << "." << std::endl;
				return parse_result::failure;
			}

			if (!info.handler->handle(context, argument))
			{
				// The handler encountered an error.
				return parse_result::failure;
			}
			++current_positional_argument_index;

			if (info.is_multi_argument)
			{
				// Additional arguments will be processed in the same way.
				current_positional_argument_is_multi_argument = true;
			}

			if (state == _state::parse_positional_argument)
			{
				// Back to option parsing.
				state = _state::parse_any;
			}
			break;
		}

		default:
			// Invalid state.
			m_error_stream << "Internal error: Invalid parser state (" << int(state) << ")." << std::endl;
			return parse_result::failure;
		}
	}

	// Check final state.
	switch (state)
	{
	case _state::parse_any:
	case _state::parse_only_positional_arguments:
		break;

	case _state::parse_optional_argument:
		// Not a valid final state.
		m_error_stream << "Error: Missing option argument." << std::endl;
		return parse_result::failure;

	default:
		// Not a valid final state.
		m_error_stream << "Internal error: Unexpected final parser state." << std::endl;
		return parse_result::failure;
	}

	if (current_positional_argument_index < m_positional_arguments.size())
	{
		// We didn't get all the required positional arguments.
		m_error_stream << "Error: Not enough arguments." << std::endl;
		return parse_result::failure;
	}

	// Command line arguments parsed successfully.
	return context.help_requested ? parse_result::help : parse_result::success;
}

}
