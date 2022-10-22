//!
//! @file   CommandLine/Parser.inl
//! @author KanjiMachine
//! @brief  Helper for parsing command line arguments.
//!

#pragma once

#include "Parser.h"

#include "Option.h"
#include "../ConstexprUtils.h"
#include "../SpanUtils.h"

// C++
#include <deque>
#include <functional>
#include <iomanip>
#include <vector>

namespace km::command_line
{
template<typename TParameters>
class Parser<TParameters>::FlagVariableHandler : public Parser<TParameters>::IArgumentHandler
{
public:
  FlagVariableHandler(PFlagVariable t_pArgumentVariable) :
    m_pArgumentVariable(t_pArgumentVariable)
  {
  }

  virtual bool Handle(std::ostream& t_errorStream, TParameters& t_out, std::string_view /*t_argument*/) override
  {
    if (m_pArgumentVariable == nullptr)
    {
      t_errorStream << "Internal error: Argument variable is invalid." << std::endl;
      return false;
    }

    (t_out.*m_pArgumentVariable) = true;
    return true;
  }

private:
  PFlagVariable m_pArgumentVariable;
};

template<typename TParameters>
class Parser<TParameters>::MultiFlagVariableHandler : public Parser<TParameters>::IArgumentHandler
{
public:
  MultiFlagVariableHandler(PMultiFlagVariable t_pArgumentVariable) :
    m_pArgumentVariable(t_pArgumentVariable)
  {
  }

  virtual bool Handle(std::ostream& t_errorStream, TParameters& t_out, std::string_view /*t_argument*/) override
  {
    if (m_pArgumentVariable == nullptr)
    {
      t_errorStream << "Internal error: Argument variable is invalid." << std::endl;
      return false;
    }

    ++(t_out.*m_pArgumentVariable);
    return true;
  }

private:
  PMultiFlagVariable m_pArgumentVariable;
};

template<typename TParameters>
class Parser<TParameters>::FlagSetterHandler : public Parser<TParameters>::IArgumentHandler
{
public:
  FlagSetterHandler(FnFlagSetter t_fnArgumentSetter) :
    m_fnArgumentSetter(t_fnArgumentSetter)
  {
  }

  virtual bool Handle(std::ostream& t_errorStream, TParameters& t_out, std::string_view /*t_argument*/) override
  {
    if (m_fnArgumentSetter == nullptr)
    {
      t_errorStream << "Internal error: Argument setter is invalid." << std::endl;
      return false;
    }

    (t_out.*m_fnArgumentSetter)(t_errorStream);
    return true;
  }

private:
  FnFlagSetter m_fnArgumentSetter;
};

template<typename TParameters>
class Parser<TParameters>::ArgumentVariableHandler : public Parser<TParameters>::IArgumentHandler
{
public:
  ArgumentVariableHandler(PArgumentVariable t_pArgumentVariable) :
    m_pArgumentVariable(t_pArgumentVariable)
  {
  }

  virtual bool Handle(std::ostream& t_errorStream, TParameters& t_out, std::string_view t_argument) override
  {
    if (m_pArgumentVariable == nullptr)
    {
      t_errorStream << "Internal error: Argument variable is invalid." << std::endl;
      return false;
    }

    (t_out.*m_pArgumentVariable) = t_argument;
    return true;
  }

private:
  PArgumentVariable m_pArgumentVariable;
};

template<typename TParameters>
class Parser<TParameters>::MultiArgumentVariableHandler : public Parser<TParameters>::IArgumentHandler
{
public:
  MultiArgumentVariableHandler(PMultiArgumentVariable t_pArgumentVariable) :
    m_pArgumentVariable(t_pArgumentVariable)
  {
  }

  virtual bool Handle(std::ostream& t_errorStream, TParameters& t_out, std::string_view t_argument) override
  {
    if (m_pArgumentVariable == nullptr)
    {
      t_errorStream << "Internal error: Argument variable is invalid." << std::endl;
      return false;
    }

    (t_out.*m_pArgumentVariable).push_back(t_argument);
    return true;
  }

private:
  PMultiArgumentVariable m_pArgumentVariable;
};

template<typename TParameters>
class Parser<TParameters>::ArgumentSetterHandler : public Parser<TParameters>::IArgumentHandler
{
public:
  ArgumentSetterHandler(FnArgumentSetter t_fnArgumentSetter) :
    m_fnArgumentSetter(t_fnArgumentSetter)
  {
  }

  virtual bool Handle(std::ostream& t_errorStream, TParameters& t_out, std::string_view t_argument) override
  {
    if (m_fnArgumentSetter == nullptr)
    {
      t_errorStream << "Internal error: Argument setter is invalid." << std::endl;
      return false;
    }

    (t_out.*m_fnArgumentSetter)(t_errorStream, t_argument);
    return true;
  }

private:
  FnArgumentSetter m_fnArgumentSetter;
};

template<typename TParameters>
Parser<TParameters>::Parser(std::ostream& t_errorStream) :
  m_errorStream(t_errorStream),
  m_positionalArguments(),
  m_shortOptions(),
  m_longOptions()
{
}

template<typename TParameters>
std::optional<TParameters> Parser<TParameters>::Parse(km::Span<std::string_view const> t_commandLineArguments) const
{
  using namespace std::string_view_literals;

  auto out = std::make_optional<TParameters>();
  
  enum class EState
  {
    ParseAny,
    ParseOptionalArgument,
    ParsePositionalArgument,
    ParseOnlyPositionalArguments
  } state = EState::ParseAny;

  std::deque<std::reference_wrapper<IArgumentHandler>> optionalArguments;
  std::size_t currentPositionalArgumentIndex = 0;
  bool currentPositionalArgumentIsMultiArgument = false;

  for (std::size_t i = 0, count = t_commandLineArguments.size(); i < count; ++i)
  {
    std::string_view const argument = t_commandLineArguments[i];
    switch (state)
    {
    case EState::ParseAny:
      if (argument == "--"sv)
      {
        // End of optional arguments.
        state = EState::ParseOnlyPositionalArguments;
      }
      else if ((argument.size() >= 2) && (argument[0] == '-'))
      {
        // Option.
        if ((argument.size() >= 3) && (argument[1] == '-'))
        {
          // Long option.
          std::size_t const longOptionNameEndOffset = argument.find_first_of('=', 2);
          std::string_view const longOption = argument.substr(2, longOptionNameEndOffset - 2);
          auto const it = m_longOptions.find(longOption);
          if (it == m_longOptions.cend())
          {
            // Stop command line processing.
            m_errorStream << "Error: Unknown option '--" << longOption << "'." << std::endl;
            return std::nullopt;
          }

          OptionInfo* const pOptionInfo = it->second.get();
          if ((pOptionInfo == nullptr) || (pOptionInfo->pHandler == nullptr))
          {
            // Invalid option info.
            m_errorStream << "Internal error: Invalid option info for '--" << longOption << "'." << std::endl;
            return std::nullopt;
          }

          if (pOptionInfo->hasArgument)
          {
            // Long options might have the value specified after '='.
            if (longOptionNameEndOffset != std::string_view::npos)
            {
              std::string_view const longOptionValue = argument.substr(longOptionNameEndOffset + 1);
              if (!pOptionInfo->pHandler->Handle(m_errorStream, out.value(), longOptionValue))
              {
                // The handler encountered an error.
                return std::nullopt;
              }
            }
            else
            {
              // We need to parse an argument for this option.
              optionalArguments.emplace_back(*pOptionInfo->pHandler);
              state = EState::ParseOptionalArgument;
            }
          }
          else
          {
            // No argument required.
            if (!pOptionInfo->pHandler->Handle(m_errorStream, out.value(), {}))
            {
              // The handler encountered an error.
              return std::nullopt;
            }
          }
        }
        else
        {
          // Short option.
          // Parse each char in the rest of the string as separate sub-options.
          // If the parsed options require arguments, then the next tokens will be considered as arguments.
          for (char shortOption : argument.substr(1))
          {
            auto const it = m_shortOptions.find(shortOption);
            if (it == m_shortOptions.cend())
            {
              // Stop command line processing.
              m_errorStream << "Error: Unknown option '-" << shortOption << "'." << std::endl;
              return std::nullopt;
            }

            OptionInfo* const pOptionInfo = it->second.get();
            if ((pOptionInfo == nullptr) || (pOptionInfo->pHandler == nullptr))
            {
              // Invalid option info.
              m_errorStream << "Internal error: Invalid option info for '-" << shortOption << "'." << std::endl;
              return std::nullopt;
            }

            if (pOptionInfo->hasArgument)
            {
              // We need to parse an argument for this option.
              optionalArguments.emplace_back(*pOptionInfo->pHandler);
              state = EState::ParseOptionalArgument;
            }
            else
            {
              // No argument required.
              if (!pOptionInfo->pHandler->Handle(m_errorStream, out.value(), {}))
              {
                // The handler encountered an error.
                return std::nullopt;
              }
            }
          }
        }
      }
      else
      {
        // Not an option. Re-parse the current token as a positional argument.
        state = EState::ParsePositionalArgument;
        --i;
      }
      break;

    case EState::ParseOptionalArgument:
    {
      // Safety check.
      if (optionalArguments.empty())
      {
        m_errorStream << "Internal error: Parser is in an unexpected state." << std::endl;
        return std::nullopt;
      }

      // Call the first handler in the list.
      IArgumentHandler& handler = optionalArguments.front();
      optionalArguments.pop_front();
      if (!handler.Handle(m_errorStream, out.value(), argument))
      {
        // The handler encountered an error.
        return std::nullopt;
      }

      if (optionalArguments.empty())
      {
        // Back to option parsing.
        state = EState::ParseAny;
      }
      break;
    }

    case EState::ParsePositionalArgument:
    case EState::ParseOnlyPositionalArguments:
    {
      if (currentPositionalArgumentIsMultiArgument)
      {
        // Multi-arguments can be processed multiple times.
        --currentPositionalArgumentIndex;
      }

      if (currentPositionalArgumentIndex >= m_positionalArguments.size())
      {
        // Stop command line processing.
        m_errorStream << "Error: Too many arguments." << std::endl;
        return std::nullopt;
      }

      PositionalArgumentInfo const& info = m_positionalArguments[currentPositionalArgumentIndex];
      if (info.pHandler == nullptr)
      {
        m_errorStream << "Internal error: Invalid handler for positional argument #" << (currentPositionalArgumentIndex + 1) << "." << std::endl;
        return std::nullopt;
      }

      if (!info.pHandler->Handle(m_errorStream, out.value(), argument))
      {
        // The handler encountered an error.
        return std::nullopt;
      }
      ++currentPositionalArgumentIndex;

      if (info.isMultiArgument)
      {
        // Additional arguments will be processed in the same way.
        currentPositionalArgumentIsMultiArgument = true;
      }

      if (state == EState::ParsePositionalArgument)
      {
        // Back to option parsing.
        state = EState::ParseAny;
      }
      break;
    }

    default:
      // Invalid state.
      m_errorStream << "Internal error: Invalid parser state (" << int(state) << ")." << std::endl;
      return std::nullopt;
    }
  }

  // Check final state.
  switch (state)
  {
  case EState::ParseAny:
  case EState::ParseOnlyPositionalArguments:
    break;

  case EState::ParseOptionalArgument:
    // Not a valid final state.
    m_errorStream << "Error: Missing option argument." << std::endl;
    return std::nullopt;

  default:
    // Not a valid final state.
    m_errorStream << "Internal error: Unexpected final parser state." << std::endl;
    return std::nullopt;
  }

  if (currentPositionalArgumentIndex < m_positionalArguments.size())
  {
    // We didn't get all the required positional arguments.
    m_errorStream << "Error: Not enough arguments." << std::endl;
    return std::nullopt;
  }

  // Command line arguments parsed successfully.
  return out;
}

template<typename TParameters>
std::optional<TParameters> Parser<TParameters>::Parse(char const* const* t_argv) const
{
  // Convert the command line arguments in argv format to a span of string view.
  std::size_t count = 0;
  for (char const* const* pszCommandLineArgument = t_argv; *pszCommandLineArgument != nullptr; ++pszCommandLineArgument)
  {
    ++count;
  }

  std::vector<std::string_view> commandLineArguments;
  commandLineArguments.reserve(count);

  for (char const* const* pszCommandLineArgument = t_argv; *pszCommandLineArgument != nullptr; ++pszCommandLineArgument)
  {
    commandLineArguments.emplace_back(*pszCommandLineArgument, km::strlen(*pszCommandLineArgument));
  }

  return Parse(ToSpan(commandLineArguments));
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalFlag(PFlagVariable t_pOptionVariable)
{
  auto pOption = std::make_shared<OptionInfo>();
  pOption->hasArgument = false;
  pOption->pHandler = std::make_unique<FlagVariableHandler>(t_pOptionVariable);
  return Option{ *this, std::move(pOption) };
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalFlag(PMultiFlagVariable t_pOptionVariable)
{
  auto pOption = std::make_shared<OptionInfo>();
  pOption->hasArgument = false;
  pOption->pHandler = std::make_unique<MultiFlagVariableHandler>(t_pOptionVariable);
  return Option{ *this, std::move(pOption) };
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalFlag(FnFlagSetter t_fnOptionSetter)
{
  auto pOption = std::make_shared<OptionInfo>();
  pOption->hasArgument = false;
  pOption->pHandler = std::make_unique<FlagSetterHandler>(t_fnOptionSetter);
  return Option{ *this, std::move(pOption) };
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalArgument(PArgumentVariable t_pOptionVariable)
{
  auto pOption = std::make_shared<OptionInfo>();
  pOption->hasArgument = true;
  pOption->pHandler = std::make_unique<ArgumentVariableHandler>(t_pOptionVariable);
  return Option{ *this, std::move(pOption) };
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalArgument(PMultiArgumentVariable t_pOptionVariable)
{
  auto pOption = std::make_shared<OptionInfo>();
  pOption->hasArgument = true;
  pOption->pHandler = std::make_unique<MultiArgumentVariableHandler>(t_pOptionVariable);
  return Option{ *this, std::move(pOption) };
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalArgument(FnArgumentSetter t_fnOptionSetter)
{
  auto pOption = std::make_shared<OptionInfo>();
  pOption->hasArgument = true;
  pOption->pHandler = std::make_unique<ArgumentSetterHandler>(t_fnOptionSetter);
  return Option{ *this, std::move(pOption) };
}

template<typename TParameters>
void Parser<TParameters>::AddPositionalArgument(PArgumentVariable t_pArgumentVariable)
{
  if (CanAddPositionalArgument())
  {
    m_positionalArguments.push_back({ false, std::make_unique<ArgumentVariableHandler>(t_pArgumentVariable) });
  }
  else
  {
    m_errorStream << "Internal error: Cannot add any more positional arguments." << std::endl;
  }
}

template<typename TParameters>
void Parser<TParameters>::AddPositionalArgument(PMultiArgumentVariable t_pArgumentVariable)
{
  if (CanAddPositionalArgument())
  {
    m_positionalArguments.push_back({ true, std::make_unique<MultiArgumentVariableHandler>(t_pArgumentVariable) });
  }
  else
  {
    m_errorStream << "Internal error: Cannot add any more positional arguments." << std::endl;
  }
}

template<typename TParameters>
void Parser<TParameters>::AddPositionalArgument(FnArgumentSetter t_fnArgumentSetter, bool t_isMultiArgument)
{
  if (CanAddPositionalArgument())
  {
    m_positionalArguments.push_back({ t_isMultiArgument, std::make_unique<ArgumentSetterHandler>(t_fnArgumentSetter) });
  }
  else
  {
    m_errorStream << "Internal error: Cannot add any more positional arguments." << std::endl;
  }
}

template<typename TParameters>
bool Parser<TParameters>::CanAddPositionalArgument() const
{
  // Cannot add any more arguments if the last one is multi-argument.
  return m_positionalArguments.empty() || !m_positionalArguments.back().isMultiArgument;
}
}
