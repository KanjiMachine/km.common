//!
//! \file   km/command_line/parser.h
//! \author KanjiMachine
//! \brief  helper for parsing command line arguments.
//!

#pragma once

// C++
#include <memory>
#include <ostream>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

#include "../bit_mask.h"
#include "../span.h"
#include "../string_view.h"

namespace km::command_line
{
template<typename State>
class option;
template<typename State>
class positional_argument;
}

namespace km::command_line::detail_parser
{
template<typename State>
class argument_handler;
}

namespace km::command_line
{

//! \brief Settings that determine the behaviour of the help option.
enum class help_option_setting
{
	//! \brief No special settings.
	none = 0,
	//! \brief Use the default short and long options (-h and --help).
	use_default_short_long_option = bit(0),
};
KM_DEFINE_BIT_MASK_TYPE(help_option_settings, (help_option_setting))

//! \brief Return value of parser::parse().
enum class parse_result
{
	//! \brief An error occurred while parsing the command line arguments; the content of the output parameters is unspecified and should not be used.
	failure,
	//! \brief The command line has been parsed successfully; the content of the output parameters can be used.
	success,
	//! \brief Same as success, and in addition the help command has been processed and the help text has been displayed.
	help
};

//! \brief Command line parser.
template<typename State>
class parser
{
	static_assert(std::is_class_v<State>, "State must be of class type.");

	friend class option<State>;
	friend class positional_argument<State>;

public:
	//! \brief The option type associated to this parser type.
	using option = option<State>;

	//! \brief The positional argument type associated to this parser type.
	using positional_argument = positional_argument<State>;

	//! \brief Pointer type to a member variable that will store a single flag.
	using flag_pointer = bool (State::*);

	//! \brief Pointer type to a member variable that will store a multi-flag (a flag that can be specified more than once in the command line, yielding different effects).
	using multi_flag_pointer = unsigned int (State::*);

	//! \brief Pointer type to a member function that handles a flag.
	using flag_setter = bool (State::*)(std::ostream&);

	//! \brief Pointer type to a member variable that handles a (maybe optional) single argument.
	using argument_pointer = const_string_view (State::*);

	//! \brief Pointer type to a member variable that handles a (maybe optional) multi-argument (either a list of positional arguments or an optional argument that can be specified multiple times).
	using multi_argument_pointer = std::vector<const_string_view> (State::*);

	//! \brief Pointer type to a member function that handles a (maybe optional) argument.
	using argument_setter = bool (State::*)(std::ostream&, const_string_view);

private:
	struct option_info
	{
		std::vector<char> short_options;
		std::vector<std::string> long_options;
		std::string description;
		std::string argument_name;
		std::unique_ptr<detail_parser::argument_handler<State>> handler;
		bool has_argument = false;
	};

	struct positional_argument_info
	{
		std::string description;
		std::string argument_name;
		std::unique_ptr<detail_parser::argument_handler<State>> handler;
		bool is_multi_argument = false;
	};

public:
	//! \brief Construct a command line parser.
	//! \param t_program_name The program name.
	//! \param t_error_stream The stream used to output error messages.
	parser(const_string_view t_program_name, std::ostream& t_error_stream);

	void set_program_title(const_string_view t_program_title);
	void set_program_description(const_string_view t_program_description);
	void set_program_foot_notes(const_string_view t_program_foot_notes);

	void set_help_output_stream(std::ostream& t_output_stream);
	void show_help_on_parse_failure(bool t_show = true);

	parse_result parse(State& t_parser_state, span<const_string_view const> t_command_line_arguments) const;
	parse_result parse(State& t_parser_state, char const* const* t_argv) const;

	option add_help_option(help_option_settings t_settings = help_option_setting::use_default_short_long_option);

	option add_optional_flag(flag_pointer t_variable);
	option add_optional_flag(multi_flag_pointer t_variable);
	option add_optional_flag(flag_setter t_setter);

	option add_optional_argument(argument_pointer t_variable, const_string_view t_argument_name);
	option add_optional_argument(multi_argument_pointer t_variable, const_string_view t_argument_name);
	option add_optional_argument(argument_setter t_setter, const_string_view t_argument_name);

	positional_argument add_positional_argument(argument_pointer t_variable, const_string_view t_argument_name);
	positional_argument add_positional_argument(multi_argument_pointer t_variable, const_string_view t_argument_name);
	positional_argument add_positional_argument(argument_setter t_setter, const_string_view t_argument_name, bool t_is_multi_argument = false);

	//! \brief Print the help message on the configured help output stream.
	//! \details If no help output stream has been set, then nothing happens.
	void print_help() const;

	//! \brief Print the help message.
	//! \param t_output_stream The output stream where the help message will be displayed.
	void print_help(std::ostream& t_output_stream) const;

private:
	bool can_add_positional_argument() const;
	parse_result _parse(State& t_parser_state, span<const_string_view const> t_command_line_arguments) const;

private:
	std::ostream& m_error_stream;
	std::ostream* m_help_output_stream;
	bool m_show_help_on_parse_failure;
	std::string m_program_name;
	std::string m_program_title;
	std::string m_program_description;
	std::string m_program_foot_notes;
	std::vector<positional_argument_info> m_positional_arguments;
	std::vector<option_info> m_optional_arguments;
	std::unordered_map<char, std::size_t> m_optional_arguments_by_short_option;
	std::unordered_map<std::string, std::size_t> m_optional_arguments_by_long_option;
};

}

#include "parser.inl"
