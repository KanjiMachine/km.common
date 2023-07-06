//!
//! @file   km/command_line/parser.inl
//! @author KanjiMachine
//! @brief  Helper for parsing command line arguments.
//!

#pragma once

#include "parser.h"

#include "option.h"
#include "../constexpr_utils.h"
#include "../span_utils.h"

// C++
#include <deque>
#include <functional>
#include <iomanip>
#include <vector>

namespace km::command_line
{
template<typename TParameters>
struct Parser<TParameters>::IArgumentHandler
{
  virtual ~IArgumentHandler() {}
  virtual bool Handle(HandlerContext& t_context, ConstStringView t_value) = 0;
};

//! @brief Data structure passed to IArgumentHandler::Handle().
template<typename TParameters>
struct Parser<TParameters>::HandlerContext
{
  //! @brief The output parameters.
  TParameters& out;
  //! @brief The stream where to output error messages.
  std::ostream& errorStream;
  //! @brief Whether the help screen has been requested or not.
  //! The help handler sets this flag to true when invoked.
  bool helpRequested = false;
};

template<typename TParameters>
class Parser<TParameters>::FlagVariableHandler : public Parser<TParameters>::IArgumentHandler
{
public:
  FlagVariableHandler(PFlagVariable t_pArgumentVariable) :
    m_pArgumentVariable(t_pArgumentVariable)
  {
  }

  virtual bool Handle(HandlerContext& t_context, ConstStringView /*t_argument*/) override
  {
    if (m_pArgumentVariable == nullptr)
    {
      t_context.errorStream << "Internal error: Argument variable is invalid." << std::endl;
      return false;
    }

    (t_context.out.*m_pArgumentVariable) = true;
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

  virtual bool Handle(HandlerContext& t_context, ConstStringView /*t_argument*/) override
  {
    if (m_pArgumentVariable == nullptr)
    {
      t_context.errorStream << "Internal error: Argument variable is invalid." << std::endl;
      return false;
    }

    ++(t_context.out.*m_pArgumentVariable);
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

  virtual bool Handle(HandlerContext& t_context, ConstStringView /*t_argument*/) override
  {
    if (m_fnArgumentSetter == nullptr)
    {
      t_context.errorStream << "Internal error: Argument setter is invalid." << std::endl;
      return false;
    }

    return (t_context.out.*m_fnArgumentSetter)(t_context.errorStream);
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

  virtual bool Handle(HandlerContext& t_context, ConstStringView t_argument) override
  {
    if (m_pArgumentVariable == nullptr)
    {
      t_context.errorStream << "Internal error: Argument variable is invalid." << std::endl;
      return false;
    }

    (t_context.out.*m_pArgumentVariable) = t_argument;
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

  virtual bool Handle(HandlerContext& t_context, ConstStringView t_argument) override
  {
    if (m_pArgumentVariable == nullptr)
    {
      t_context.errorStream << "Internal error: Argument variable is invalid." << std::endl;
      return false;
    }

    (t_context.out.*m_pArgumentVariable).push_back(t_argument);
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

  virtual bool Handle(HandlerContext& t_context, ConstStringView t_argument) override
  {
    if (m_fnArgumentSetter == nullptr)
    {
      t_context.errorStream << "Internal error: Argument setter is invalid." << std::endl;
      return false;
    }

    return (t_context.out.*m_fnArgumentSetter)(t_context.errorStream, t_argument);
  }

private:
  FnArgumentSetter m_fnArgumentSetter;
};

template<typename TParameters>
class Parser<TParameters>::HelpHandler : public Parser<TParameters>::IArgumentHandler
{
public:
  virtual bool Handle(HandlerContext& t_context, ConstStringView /*t_argument*/) override
  {
    t_context.helpRequested = true;
    return true;
  }
};

template<typename TParameters>
Parser<TParameters>::Parser(ConstStringView t_programName, std::ostream& t_errorStream) :
  m_errorStream(t_errorStream),
  m_pHelpOutputStream(&t_errorStream),
  m_showHelpOnParseFailure(false),
  m_programName(toStdString(t_programName)),
  m_positionalArguments(),
  m_optionalArguments(),
  m_optionalArgumentsByShortOption(),
  m_optionalArgumentsByLongOption()
{
}

template<typename TParameters>
void Parser<TParameters>::SetProgramTitle(ConstStringView t_programTitle)
{
  m_programTitle = toStdString(t_programTitle);
}

template<typename TParameters>
void Parser<TParameters>::SetProgramDescription(ConstStringView t_programDescription)
{
  m_programDescription = toStdString(t_programDescription);
}

template<typename TParameters>
void Parser<TParameters>::SetProgramFootNotes(ConstStringView t_programFootNotes)
{
  m_programFootNotes = toStdString(t_programFootNotes);
}

template<typename TParameters>
void Parser<TParameters>::SetHelpOutputStream(std::ostream& t_outputStream)
{
  m_pHelpOutputStream = &t_outputStream;
}

template<typename TParameters>
void Parser<TParameters>::ShowHelpOnParseFailure(bool t_show)
{
  m_showHelpOnParseFailure = t_show;
}

template<typename TParameters>
EParseResult Parser<TParameters>::Parse(TParameters& t_outParameters, km::Span<ConstStringView const> t_commandLineArguments) const
{
  EParseResult const result = ParseInternal(t_outParameters, t_commandLineArguments);

  // Print the help screen if explicitly requested or in case of failure (if enabled).
  if (m_pHelpOutputStream && ((result == EParseResult::Help) || ((result == EParseResult::Failure) && m_showHelpOnParseFailure)))
  {
    PrintHelp(*m_pHelpOutputStream);
  }

  return result;
}

template<typename TParameters>
EParseResult Parser<TParameters>::Parse(TParameters& t_outParameters, char const* const* t_argv) const
{
  // Convert the command line arguments in argv format to a span of string view.
  std::size_t count = 0;
  for (char const* const* pszCommandLineArgument = t_argv; *pszCommandLineArgument != nullptr; ++pszCommandLineArgument)
  {
    ++count;
  }

  std::vector<ConstStringView> commandLineArguments;
  commandLineArguments.reserve(count);

  for (char const* const* pszCommandLineArgument = t_argv; *pszCommandLineArgument != nullptr; ++pszCommandLineArgument)
  {
    commandLineArguments.emplace_back(*pszCommandLineArgument, km::strlen(*pszCommandLineArgument));
  }

  return Parse(t_outParameters, toSpan(commandLineArguments));
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddHelpOption(HelpOptionSettings t_settings)
{
  OptionInfo info;
  info.pHandler = std::make_unique<HelpHandler>();
  m_optionalArguments.push_back(std::move(info));

  Option option{ *this, m_optionalArguments.size() - 1 };
  option.WithDescription("Show this help message."_sv);
  if (t_settings & EHelpOptionSetting::UseDefaultShortLongOption)
  {
    // Add the default short and long options for the help message.
    option
      .WithShortOption('h')
      .WithLongOption("help"_sv);
  }

  return option;
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalFlag(PFlagVariable t_pOptionVariable)
{
  OptionInfo info;
  info.pHandler = std::make_unique<FlagVariableHandler>(t_pOptionVariable);
  m_optionalArguments.push_back(std::move(info));
  return Option{ *this, m_optionalArguments.size() - 1 };
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalFlag(PMultiFlagVariable t_pOptionVariable)
{
  OptionInfo info;
  info.pHandler = std::make_unique<MultiFlagVariableHandler>(t_pOptionVariable);
  m_optionalArguments.push_back(std::move(info));
  return Option{ *this, m_optionalArguments.size() - 1 };
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalFlag(FnFlagSetter t_fnOptionSetter)
{
  OptionInfo info;
  info.pHandler = std::make_unique<FlagSetterHandler>(t_fnOptionSetter);
  m_optionalArguments.push_back(std::move(info));
  return Option{ *this, m_optionalArguments.size() - 1 };
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalArgument(PArgumentVariable t_pOptionVariable, ConstStringView t_argumentName)
{
  OptionInfo info;
  info.hasArgument = true;
  info.argumentName = toStdString(t_argumentName);
  info.pHandler = std::make_unique<ArgumentVariableHandler>(t_pOptionVariable);
  m_optionalArguments.push_back(std::move(info));
  return Option{ *this, m_optionalArguments.size() - 1 };
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalArgument(PMultiArgumentVariable t_pOptionVariable, ConstStringView t_argumentName)
{
  OptionInfo info;
  info.hasArgument = true;
  info.argumentName = toStdString(t_argumentName);
  info.pHandler = std::make_unique<MultiArgumentVariableHandler>(t_pOptionVariable);
  m_optionalArguments.push_back(std::move(info));
  return Option{ *this, m_optionalArguments.size() - 1 };
}

template<typename TParameters>
Option<TParameters> Parser<TParameters>::AddOptionalArgument(FnArgumentSetter t_fnOptionSetter, ConstStringView t_argumentName)
{
  OptionInfo info;
  info.hasArgument = true;
  info.argumentName = toStdString(t_argumentName);
  info.pHandler = std::make_unique<ArgumentSetterHandler>(t_fnOptionSetter);
  m_optionalArguments.push_back(std::move(info));
  return Option{ *this, m_optionalArguments.size() - 1 };
}

template<typename TParameters>
void Parser<TParameters>::AddPositionalArgument(PArgumentVariable t_pArgumentVariable, ConstStringView t_argumentName)
{
  if (!CanAddPositionalArgument())
  {
    m_errorStream << "Internal error: Cannot add any more positional arguments." << std::endl;
    return;
  }

  PositionalArgumentInfo info;
  info.argumentName = toStdString(t_argumentName);
  info.pHandler = std::make_unique<ArgumentVariableHandler>(t_pArgumentVariable);
  m_positionalArguments.push_back(std::move(info));
}

template<typename TParameters>
void Parser<TParameters>::AddPositionalArgument(PMultiArgumentVariable t_pArgumentVariable, ConstStringView t_argumentName)
{
  if (!CanAddPositionalArgument())
  {
    m_errorStream << "Internal error: Cannot add any more positional arguments." << std::endl;
    return;
  }

  PositionalArgumentInfo info;
  info.argumentName = toStdString(t_argumentName);
  info.isMultiArgument = true;
  info.pHandler = std::make_unique<MultiArgumentVariableHandler>(t_pArgumentVariable);
  m_positionalArguments.push_back(std::move(info));
}

template<typename TParameters>
void Parser<TParameters>::AddPositionalArgument(FnArgumentSetter t_fnArgumentSetter, ConstStringView t_argumentName, bool t_isMultiArgument)
{
  if (!CanAddPositionalArgument())
  {
    m_errorStream << "Internal error: Cannot add any more positional arguments." << std::endl;
    return;
  }

  PositionalArgumentInfo info;
  info.argumentName = toStdString(t_argumentName);
  info.isMultiArgument = t_isMultiArgument;
  info.pHandler = std::make_unique<ArgumentSetterHandler>(t_fnArgumentSetter);
  m_positionalArguments.push_back(std::move(info));
}

namespace detail_Parser
{
inline std::string Replace(std::string const& t_string, ConstStringView t_what, ConstStringView t_with)
{
  std::string result{ t_string };

  if (!t_what.IsEmpty())
  {
    for (std::string::size_type pos{}; (pos = result.find(t_what.GetData(), pos, t_what.GetLength())) != std::string::npos; pos += t_with.GetLength())
    {
      result.replace(pos, t_what.GetLength(), t_with.GetData(), t_with.GetLength());
    }
  }

  return result;
}
}

template<typename TParameters>
void Parser<TParameters>::PrintHelp(std::ostream& t_outputStream) const
{
  constexpr std::size_t kOptionalArgumentsCountUsageThreshold = 12;

  // Categorize the available options and positional arguments.
  std::vector<std::reference_wrapper<OptionInfo const>> options, shortFlags, longFlags, shortArguments, longArguments;
  std::vector<std::reference_wrapper<PositionalArgumentInfo const>> positionalArguments;

  for (OptionInfo const& info : m_optionalArguments)
  {
    // Options without at least one short or long option cannot be really used, so there's no point in documenting them in the help screen.
    // Options without a description are treated as 'private', thus not documented in the help screen.
    if ((!info.shortOptions.empty() || !info.longOptions.empty()) && !info.description.empty())
    {
      options.emplace_back(info);

      if (info.hasArgument)
      {
        // Argument.
        if (info.shortOptions.empty())
        {
          // Long option only.
          longArguments.emplace_back(info);
        }
        else
        {
          // Prefer short option.
          shortArguments.emplace_back(info);
        }
      }
      else
      {
        // Flag.
        if (info.shortOptions.empty())
        {
          // Long option only.
          longFlags.emplace_back(info);
        }
        else
        {
          // Prefer short option.
          shortFlags.emplace_back(info);
        }
      }
    }
  }

  for (PositionalArgumentInfo const& info : m_positionalArguments)
  {
    // Positional arguments without a valid argument name or description will be still mentioned in the usage section, but they won't be documented in the arguments section.
    if (!info.argumentName.empty() && !info.description.empty())
    {
      positionalArguments.emplace_back(info);
    }
  }

  // Print the help text.

  if (!m_programTitle.empty())
  {
    // Print the program title followed by description (if available).
    t_outputStream << m_programTitle << "\n\n";

    if (!m_programDescription.empty())
    {
      t_outputStream << m_programDescription << "\n\n";
    }
  }

  // Print usage text.
  t_outputStream << "Usage: " << m_programName;

  if (options.size() >= kOptionalArgumentsCountUsageThreshold)
  {
    // Too many options would end up cluttering the output.
    t_outputStream << " [<options>...]";
  }
  else
  {
    // Print all the short flags together first.
    if (!shortFlags.empty())
    {
      t_outputStream << " [-";
      for (OptionInfo const& info : shortFlags)
      {
        // Print only the first option, ignoring aliases.
        t_outputStream << info.shortOptions.front();
      }
      t_outputStream << "]";
    }

    // Print the short optional arguments.
    if (!shortArguments.empty())
    {
      for (OptionInfo const& info : shortArguments)
      {
        // Print only the first option, ignoring aliases.
        t_outputStream << " [-" << info.shortOptions.front() << " <";

        if (info.argumentName.empty())
        {
          t_outputStream << "arg";
        }
        else
        {
          t_outputStream << info.argumentName;
        }

        t_outputStream << ">]";
      }
    }

    // Print the long-only flags.
    if (!longFlags.empty())
    {
      for (OptionInfo const& info : longFlags)
      {
        // Print only the first option, ignoring aliases.
        t_outputStream << " [--" << info.longOptions.front() << "]";
      }
    }

    // Print the long optional arguments.
    if (!longArguments.empty())
    {
      for (OptionInfo const& info : longArguments)
      {
        // Print only the first option, ignoring aliases.
        t_outputStream << " [--" << info.longOptions.front() << "=<";

        if (info.argumentName.empty())
        {
          t_outputStream << "arg";
        }
        else
        {
          t_outputStream << info.argumentName;
        }

        t_outputStream << ">]";
      }
    }
  }

  // Print all the positional arguments regardless of whether they have a description or not.
  for (PositionalArgumentInfo const& info : m_positionalArguments)
  {
    t_outputStream << " <";

    if (info.argumentName.empty())
    {
      t_outputStream << "arg";
    }
    else
    {
      t_outputStream << info.argumentName;
    }

    t_outputStream << ">";

    if (info.isMultiArgument)
    {
      t_outputStream << "...";
    }
  }

  t_outputStream << "\n\n";

  // If we don't have a program title, then print the description (if available) after the usage section, which acts as a title.
  if (m_programTitle.empty() && !m_programDescription.empty())
  {
    t_outputStream << m_programDescription << "\n\n";
  }

  // Print the arguments section (it includes only the documented arguments).
  if (!positionalArguments.empty())
  {
    t_outputStream << "Arguments:\n\n";
    for (PositionalArgumentInfo const& info : positionalArguments)
    {
      // Description needs to be properly indented.
      t_outputStream << "  <" << info.argumentName << ">:\n    " << detail_Parser::Replace(info.description, "\n"_sv, "\n    "_sv) << "\n\n";
    }
  }

  // Print the options section (it includes only the documented options).
  if (!options.empty())
  {
    t_outputStream << "Options:\n\n";
    for (OptionInfo const& info : options)
    {
      t_outputStream << "  ";

      // Print all the aliases for the option.
      bool addSeparator = false;
      for (char shortOption : info.shortOptions)
      {
        if (addSeparator)
        {
          t_outputStream << " | ";
        }

        t_outputStream << "-" << shortOption;
        addSeparator = true;
      }

      for (std::string const& longOption : info.longOptions)
      {
        if (addSeparator)
        {
          t_outputStream << " | ";
        }

        t_outputStream << "--" << longOption;
        addSeparator = true;
      }

      // Print the argument name if the option has an argument.
      if (info.hasArgument)
      {
        t_outputStream << " <";
        if (info.argumentName.empty())
        {
          t_outputStream << "arg";
        }
        else
        {
          t_outputStream << info.argumentName;
        }
        t_outputStream << ">";
      }

      // Description needs to be properly indented.
      t_outputStream << ":\n    " << detail_Parser::Replace(info.description, "\n"_sv, "\n    "_sv) << "\n\n";
    }
  }

  // Print the foot notes if available.
  if (!m_programFootNotes.empty())
  {
    t_outputStream << m_programFootNotes << "\n\n";
  }

  // Flush the output.
  t_outputStream.flush();
}

template<typename TParameters>
bool Parser<TParameters>::CanAddPositionalArgument() const
{
  // Cannot add any more arguments if the last one is multi-argument.
  return m_positionalArguments.empty() || !m_positionalArguments.back().isMultiArgument;
}

template<typename TParameters>
EParseResult Parser<TParameters>::ParseInternal(TParameters& t_outParameters, km::Span<ConstStringView const> t_commandLineArguments) const
{
  enum class EState
  {
    ParseAny,
    ParseOptionalArgument,
    ParsePositionalArgument,
    ParseOnlyPositionalArguments
  } state = EState::ParseAny;

  HandlerContext context{ t_outParameters, m_errorStream, false };

  std::deque<std::reference_wrapper<IArgumentHandler>> optionalArguments;
  std::size_t currentPositionalArgumentIndex = 0;
  bool currentPositionalArgumentIsMultiArgument = false;

  for (std::size_t i = 0, count = t_commandLineArguments.GetSize(); i < count; ++i)
  {
    ConstStringView const argument = t_commandLineArguments[i];
    switch (state)
    {
    case EState::ParseAny:
      if (argument == "--"_sv)
      {
        // End of optional arguments.
        state = EState::ParseOnlyPositionalArguments;
      }
      else if ((argument.GetLength() >= 2) && (argument[0] == '-'))
      {
        // Option.
        if ((argument.GetLength() >= 3) && (argument[1] == '-'))
        {
          // Long option.
          std::size_t const longOptionNameEndOffset = argument.FindFirstOf('=', 2);
          ConstStringView const longOption = argument.SubString(2, longOptionNameEndOffset - 2);
          auto const it = m_optionalArgumentsByLongOption.find(longOption);
          if (it == m_optionalArgumentsByLongOption.cend())
          {
            // Stop command line processing.
            m_errorStream << "Error: Unknown option '--" << longOption << "'." << std::endl;
            return EParseResult::Failure;
          }

          std::size_t const optionInfoIndex = it->second;
          if (optionInfoIndex >= m_optionalArguments.size())
          {
            m_errorStream << "Internal error: Option info index is out of range." << std::endl;
            return EParseResult::Failure;
          }

          OptionInfo const& optionInfo = m_optionalArguments[optionInfoIndex];
          if (optionInfo.pHandler == nullptr)
          {
            // Invalid option info.
            m_errorStream << "Internal error: Invalid option info for '--" << longOption << "'." << std::endl;
            return EParseResult::Failure;
          }

          if (optionInfo.hasArgument)
          {
            // Long options might have the value specified after '='.
            if (longOptionNameEndOffset != ConstStringView::npos)
            {
              ConstStringView const longOptionValue = argument.SubString(longOptionNameEndOffset + 1);
              if (!optionInfo.pHandler->Handle(context, longOptionValue))
              {
                // The handler encountered an error.
                return EParseResult::Failure;
              }
            }
            else
            {
              // We need to parse an argument for this option.
              optionalArguments.emplace_back(*optionInfo.pHandler);
              state = EState::ParseOptionalArgument;
            }
          }
          else
          {
            // No argument required.
            if (!optionInfo.pHandler->Handle(context, {}))
            {
              // The handler encountered an error.
              return EParseResult::Failure;
            }
          }
        }
        else
        {
          // Short option.
          // Parse each char in the rest of the string as separate sub-options.
          // If the parsed options require arguments, then the next tokens will be considered as arguments.
          for (char shortOption : argument.SubString(1))
          {
            auto const it = m_optionalArgumentsByShortOption.find(shortOption);
            if (it == m_optionalArgumentsByShortOption.cend())
            {
              // Stop command line processing.
              m_errorStream << "Error: Unknown option '-" << shortOption << "'." << std::endl;
              return EParseResult::Failure;
            }

            std::size_t const optionInfoIndex = it->second;
            if (optionInfoIndex >= m_optionalArguments.size())
            {
              m_errorStream << "Internal error: Option info index is out of range." << std::endl;
              return EParseResult::Failure;
            }

            OptionInfo const& optionInfo = m_optionalArguments[optionInfoIndex];
            if (optionInfo.pHandler == nullptr)
            {
              // Invalid option info.
              m_errorStream << "Internal error: Invalid option info for '-" << shortOption << "'." << std::endl;
              return EParseResult::Failure;
            }

            if (optionInfo.hasArgument)
            {
              // We need to parse an argument for this option.
              optionalArguments.emplace_back(*optionInfo.pHandler);
              state = EState::ParseOptionalArgument;
            }
            else
            {
              // No argument required.
              if (!optionInfo.pHandler->Handle(context, {}))
              {
                // The handler encountered an error.
                return EParseResult::Failure;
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
        return EParseResult::Failure;
      }

      // Call the first handler in the list.
      IArgumentHandler& handler = optionalArguments.front();
      optionalArguments.pop_front();
      if (!handler.Handle(context, argument))
      {
        // The handler encountered an error.
        return EParseResult::Failure;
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
        return EParseResult::Failure;
      }

      PositionalArgumentInfo const& info = m_positionalArguments[currentPositionalArgumentIndex];
      if (info.pHandler == nullptr)
      {
        m_errorStream << "Internal error: Invalid handler for positional argument #" << (currentPositionalArgumentIndex + 1) << "." << std::endl;
        return EParseResult::Failure;
      }

      if (!info.pHandler->Handle(context, argument))
      {
        // The handler encountered an error.
        return EParseResult::Failure;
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
      return EParseResult::Failure;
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
    return EParseResult::Failure;

  default:
    // Not a valid final state.
    m_errorStream << "Internal error: Unexpected final parser state." << std::endl;
    return EParseResult::Failure;
  }

  if (currentPositionalArgumentIndex < m_positionalArguments.size())
  {
    // We didn't get all the required positional arguments.
    m_errorStream << "Error: Not enough arguments." << std::endl;
    return EParseResult::Failure;
  }

  // Command line arguments parsed successfully.
  return context.helpRequested ? EParseResult::Help : EParseResult::Success;
}
}
