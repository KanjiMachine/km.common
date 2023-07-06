//!
//! @file   km/command_line/option.h
//! @author KanjiMachine
//! @brief  Command line option.
//!

#pragma once

#include "../string_view.h"

// C++
#include <memory>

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
  Option& WithDescription(ConstStringView t_description) &;
  Option WithDescription(ConstStringView t_description) &&;

  Option& WithShortOption(char t_shortOption) &;
  Option WithShortOption(char t_shortOption) &&;

  Option& WithLongOption(ConstStringView t_longOption) &;
  Option WithLongOption(ConstStringView t_longOption) &&;

private:
  explicit Option(Parser& t_parser, std::size_t t_optionInfoIndex);

  void SetDescription(ConstStringView t_description);
  void SetShortOption(char t_shortOption);
  void SetLongOption(ConstStringView t_longOption);

private:
  Parser&     m_parser;
  std::size_t m_optionInfoIndex;
};
}

#include "option.inl"
