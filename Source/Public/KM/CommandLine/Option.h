//!
//! @file   KM/CommandLine/Option.h
//! @author KanjiMachine
//! @brief  Command line option.
//!

#pragma once

// C++
#include <memory>
#include <string_view>

namespace km::command_line
{
template<typename TParameters>
class Parser;
}

namespace km::command_line
{
template<typename TParameters>
class Option
{
  friend class Parser<TParameters>;

public:
  using Parser = Parser<TParameters>;
  using OptionInfo = typename Parser::OptionInfo;

public:
  Option& WithDescription(std::string_view t_description) &;
  Option WithDescription(std::string_view t_description) &&;

  Option& WithShortOption(char t_shortOption) &;
  Option WithShortOption(char t_shortOption) &&;

  Option& WithLongOption(std::string_view t_longOption) &;
  Option WithLongOption(std::string_view t_longOption) &&;

private:
  explicit Option(Parser& t_parser, std::size_t t_optionInfoIndex);

  void SetDescription(std::string_view t_description);
  void SetShortOption(char t_shortOption);
  void SetLongOption(std::string_view t_longOption);

private:
  Parser&     m_parser;
  std::size_t m_optionInfoIndex;
};
}

#include "Option.inl"
