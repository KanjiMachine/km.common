//!
//! @file   km/command_line/parser.h
//! @author KanjiMachine
//! @brief  Helper for parsing command line arguments.
//!

#pragma once

#include "../bit_mask.h"
#include "../span.h"
#include "../string_view.h"

// C++
#include <memory>
#include <ostream>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace km::command_line
{
template<typename TParameters>
class Option;
}

namespace km::command_line
{
//! @brief Settings that determine the behaviour of the help option.
enum class EHelpOptionSetting
{
  //! @brief No special settings.
  None = 0,
  //! @brief Use the default short and long options (-h and --help).
  UseDefaultShortLongOption = bit(0),
  //! @brief The default value used by Parser::AddHelpOption().
  Default = UseDefaultShortLongOption
};
KM_DEFINE_BITMASK_TYPE(HelpOptionSettings, EHelpOptionSetting)

//! @brief Return value of Parser::Parse().
enum class EParseResult
{
  Failure, //!< @brief An error occurred while parsing the command line arguments; the content of the output parameters is unspecified and should not be used.
  Success, //!< @brief The command line has been parsed successfully; the content of the output parameters can be used.
  Help     //!< @brief Same as Success, and in addition the help command has been processed and the help text has been displayed; this can happen only if EHelpOptionSettings::Exit is not used.
};

template<typename TParameters>
class Parser
{
  static_assert(std::is_default_constructible_v<TParameters>, "TParameters must be default constructible.");

  friend class Option<TParameters>;

public:
  using Option = Option<TParameters>;
  //! @brief Pointer type to a member variable that will store a single flag.
  using PFlagVariable = bool (TParameters::*);
  //! @brief Pointer type to a member variable that will store a multi-flag (a flag that can be specified more than once in the command line, yielding different effects).
  using PMultiFlagVariable = unsigned int (TParameters::*);
  //! @brief Pointer type to a member function that handles a flag.
  using FnFlagSetter = bool (TParameters::*)(std::ostream&);
  //! @brief Pointer type to a member variable that handles a (maybe optional) single argument.
  using PArgumentVariable = ConstStringView (TParameters::*);
  //! @brief Pointer type to a member variable that handles a (maybe optional) multi-argument (either a list of positional arguments or an optional argument that can be specified multiple times).
  using PMultiArgumentVariable = std::vector<ConstStringView> (TParameters::*);
  //! @brief Pointer type to a member function that handles a (maybe optional) argument.
  using FnArgumentSetter = bool (TParameters::*)(std::ostream&, ConstStringView);

private:
  struct IArgumentHandler;
  struct HandlerContext;

  struct OptionInfo
  {
    std::vector<char> shortOptions;
    std::vector<std::string> longOptions;
    std::string description;
    std::string argumentName;
    std::unique_ptr<IArgumentHandler> pHandler;
    bool hasArgument = false;
  };

  struct PositionalArgumentInfo
  {
    std::string description;
    std::string argumentName;
    std::unique_ptr<IArgumentHandler> pHandler;
    bool isMultiArgument = false;
  };

  class FlagVariableHandler;
  class MultiFlagVariableHandler;
  class FlagSetterHandler;
  class ArgumentVariableHandler;
  class MultiArgumentVariableHandler;
  class ArgumentSetterHandler;
  class HelpHandler;

public:
  //! @brief Construct a command line parser.
  //! @param t_errorStream The stream used to output error messages.
  Parser(ConstStringView t_programName, std::ostream& t_errorStream);

  void SetProgramTitle(ConstStringView t_programTitle);
  void SetProgramDescription(ConstStringView t_programDescription);
  void SetProgramFootNotes(ConstStringView t_programFootNotes);

  void SetHelpOutputStream(std::ostream& t_outputStream);
  void ShowHelpOnParseFailure(bool t_show = true);

  EParseResult Parse(TParameters& t_outParameters, km::Span<ConstStringView const> t_commandLineArguments) const;
  EParseResult Parse(TParameters& t_outParameters, char const* const* t_argv) const;

  Option AddHelpOption(HelpOptionSettings t_settings = EHelpOptionSetting::Default);

  Option AddOptionalFlag(PFlagVariable t_pOptionVariable);
  Option AddOptionalFlag(PMultiFlagVariable t_pOptionVariable);
  Option AddOptionalFlag(FnFlagSetter t_fnOptionSetter);

  Option AddOptionalArgument(PArgumentVariable t_pOptionVariable, ConstStringView t_argumentName);
  Option AddOptionalArgument(PMultiArgumentVariable t_pOptionVariable, ConstStringView t_argumentName);
  Option AddOptionalArgument(FnArgumentSetter t_fnOptionSetter, ConstStringView t_argumentName);

  void AddPositionalArgument(PArgumentVariable t_pArgumentVariable, ConstStringView t_argumentName);
  void AddPositionalArgument(PMultiArgumentVariable t_pArgumentVariable, ConstStringView t_argumentName);
  void AddPositionalArgument(FnArgumentSetter t_fnArgumentSetter, ConstStringView t_argumentName, bool t_isMultiArgument = false);

  //! @brief Print the help message.
  //! @param t_outputStream The output stream where the help message will be displayed.
  void PrintHelp(std::ostream& t_outputStream) const;

private:
  bool         CanAddPositionalArgument() const;
  EParseResult ParseInternal(TParameters& t_outParameters, km::Span<ConstStringView const> t_commandLineArguments) const;

private:
  std::ostream&                                    m_errorStream;
  std::ostream*                                    m_pHelpOutputStream;
  bool                                             m_showHelpOnParseFailure;
  std::string                                      m_programName;
  std::string                                      m_programTitle;
  std::string                                      m_programDescription;
  std::string                                      m_programFootNotes;
  std::vector<PositionalArgumentInfo>              m_positionalArguments;
  std::vector<OptionInfo>                          m_optionalArguments;
  std::unordered_map<char, std::size_t>            m_optionalArgumentsByShortOption;
  std::unordered_map<ConstStringView, std::size_t> m_optionalArgumentsByLongOption;
};
}

#include "parser.inl"
