//!
//! @file   CommandLine/Option.h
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
public:
  using Parser = Parser<TParameters>;
  using OptionInfo = typename Parser::OptionInfo;

public:
  explicit Option(Parser& t_parser, std::shared_ptr<OptionInfo> t_pOptionInfo);

  Option& WithShortOption(char t_shortOption) &;
  Option WithShortOption(char t_shortOption) &&;

  Option& WithLongOption(std::string_view t_longOption) &;
  Option WithLongOption(std::string_view t_longOption) &&;

private:
  void SetShortOption(char t_shortOption);
  void SetLongOption(std::string_view t_longOption);

private:
  Parser&                     m_parser;
  std::shared_ptr<OptionInfo> m_pOptionInfo;
};
}

#include "Option.inl"
