//!
//! @file   CommandLine/Option.inl
//! @author KanjiMachine
//! @brief  Command line option.
//!

#pragma once

#include "Option.h"

#include "Parser.h"

namespace km::command_line
{
template<typename TParameters>
Option<TParameters>::Option(Parser& t_parser, std::shared_ptr<OptionInfo> t_pOptionInfo) :
  m_parser(t_parser),
  m_pOptionInfo(std::move(t_pOptionInfo))
{
}

template<typename TParameters>
Option<TParameters>& Option<TParameters>::WithShortOption(char t_shortOption) &
{
  SetShortOption(t_shortOption);
  return *this;
}

template<typename TParameters>
Option<TParameters> Option<TParameters>::WithShortOption(char t_shortOption) &&
{
  SetShortOption(t_shortOption);
  return std::move(*this);
}

template<typename TParameters>
Option<TParameters>& Option<TParameters>::WithLongOption(std::string_view t_longOption) &
{
  SetLongOption(t_longOption);
  return *this;
}

template<typename TParameters>
Option<TParameters> Option<TParameters>::WithLongOption(std::string_view t_longOption) &&
{
  SetLongOption(t_longOption);
  return std::move(*this);
}

template<typename TParameters>
void Option<TParameters>::SetShortOption(char t_shortOption)
{
  // The character '-' is not allowed as a short option because it would conflict with '--'.
  if ((t_shortOption != '\0') && (t_shortOption != '-'))
  {
    auto const [it, isSuccessful] = m_parser.m_shortOptions.try_emplace(t_shortOption, m_pOptionInfo);
    if (!isSuccessful)
    {
      m_parser.m_errorStream << "Internal error: Short option '-" << t_shortOption << "' has been already registered." << std::endl;
    }
  }
  else
  {
    m_parser.m_errorStream << "Internal error: '-" << t_shortOption << "' is not a valid short option." << std::endl;
  }
}

template<typename TParameters>
void Option<TParameters>::SetLongOption(std::string_view t_longOption)
{
  // The character '=' is not allowed in a long option name because it has a special meaning.
  if (!t_longOption.empty() && (t_longOption.find_first_of('=') == std::string_view::npos))
  {
    auto const [it, isSuccessful] = m_parser.m_longOptions.try_emplace(t_longOption, m_pOptionInfo);
    if (!isSuccessful)
    {
      m_parser.m_errorStream << "Internal error: Long option '--" << t_longOption << "' has been already registered." << std::endl;
    }
  }
  else
  {
    m_parser.m_errorStream << "Internal error: '--" << t_longOption << "' is not a valid long option." << std::endl;
  }
}
}
