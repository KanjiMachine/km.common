//!
//! @file   KM/CommandLine/Option.inl
//! @author KanjiMachine
//! @brief  Command line option.
//!

#pragma once

#include "Option.h"

#include "Parser.h"

namespace km::command_line
{
template<typename TParameters>
Option<TParameters>::Option(Parser& t_parser, std::size_t t_optionInfoIndex) :
  m_parser(t_parser),
  m_optionInfoIndex(t_optionInfoIndex)
{
}

template<typename TParameters>
Option<TParameters>& Option<TParameters>::WithDescription(std::string_view t_description) &
{
  SetDescription(t_description);
  return *this;
}

template<typename TParameters>
Option<TParameters> Option<TParameters>::WithDescription(std::string_view t_description) &&
{
  SetDescription(t_description);
  return std::move(*this);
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
void Option<TParameters>::SetDescription(std::string_view t_description)
{
  if (m_optionInfoIndex >= m_parser.m_optionalArguments.size())
  {
    m_parser.m_errorStream << "Internal error: Option info index is out of range." << std::endl;
    return;
  }
  OptionInfo& info = m_parser.m_optionalArguments[m_optionInfoIndex];

  info.description = t_description;
}

template<typename TParameters>
void Option<TParameters>::SetShortOption(char t_shortOption)
{
  if (m_optionInfoIndex >= m_parser.m_optionalArguments.size())
  {
    m_parser.m_errorStream << "Internal error: Option info index is out of range." << std::endl;
    return;
  }
  OptionInfo& info = m_parser.m_optionalArguments[m_optionInfoIndex];

  // The character '-' is not allowed as a short option because it would conflict with '--'.
  if ((t_shortOption == '\0') || (t_shortOption == '-'))
  {
    m_parser.m_errorStream << "Internal error: '-" << t_shortOption << "' is not a valid short option." << std::endl;
    return;
  }

  info.shortOptions.emplace_back(t_shortOption);
  auto const [it, isSuccessful] = m_parser.m_optionalArgumentsByShortOption.try_emplace(info.shortOptions.back(), m_optionInfoIndex);
  if (!isSuccessful)
  {
    info.shortOptions.pop_back();
    m_parser.m_errorStream << "Internal error: Short option '-" << t_shortOption << "' has been already registered." << std::endl;
    return;
  }

}

template<typename TParameters>
void Option<TParameters>::SetLongOption(std::string_view t_longOption)
{
  if (m_optionInfoIndex >= m_parser.m_optionalArguments.size())
  {
    m_parser.m_errorStream << "Internal error: Option info index is out of range." << std::endl;
    return;
  }
  OptionInfo& info = m_parser.m_optionalArguments[m_optionInfoIndex];

  // The character '=' is not allowed in a long option name because it has a special meaning.
  if (t_longOption.empty() || (t_longOption.find_first_of('=') != std::string_view::npos))
  {
    m_parser.m_errorStream << "Internal error: '--" << t_longOption << "' is not a valid long option." << std::endl;
    return;
  }

  info.longOptions.emplace_back(t_longOption);
  auto const [it, isSuccessful] = m_parser.m_optionalArgumentsByLongOption.try_emplace(info.longOptions.back(), m_optionInfoIndex);
  if (!isSuccessful)
  {
    info.longOptions.pop_back();
    m_parser.m_errorStream << "Internal error: Long option '--" << t_longOption << "' has been already registered." << std::endl;
    return;
  }
}
}
