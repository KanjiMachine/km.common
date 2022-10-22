//!
//! @file   CommandLine/Parser.h
//! @author KanjiMachine
//! @brief  Helper for parsing command line arguments.
//!

#pragma once

#include "../Span.h"

// C++
#include <memory>
#include <optional>
#include <ostream>
#include <string_view>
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
  using FnFlagSetter = void (TParameters::*)(std::ostream&);
  //! @brief Pointer type to a member variable that handles a (maybe optional) single argument.
  using PArgumentVariable = std::string_view (TParameters::*);
  //! @brief Pointer type to a member variable that handles a (maybe optional) multi-argument (either a list of positional arguments or an optional argument that can be specified multiple times).
  using PMultiArgumentVariable = std::vector<std::string_view> (TParameters::*);
  //! @brief Pointer type to a member function that handles a (maybe optional) argument.
  using FnArgumentSetter = void (TParameters::*)(std::ostream&, std::string_view);

private:
  struct IArgumentHandler
  {
    virtual ~IArgumentHandler() {}
    virtual bool Handle(std::ostream& t_errorStream, TParameters& t_out, std::string_view t_value) = 0;
  };

  struct OptionInfo
  {
    bool hasArgument = false;
    std::unique_ptr<IArgumentHandler> pHandler;
  };

  struct PositionalArgumentInfo
  {
    bool isMultiArgument = false;
    std::unique_ptr<IArgumentHandler> pHandler;
  };

  class FlagVariableHandler;
  class MultiFlagVariableHandler;
  class FlagSetterHandler;
  class ArgumentVariableHandler;
  class MultiArgumentVariableHandler;
  class ArgumentSetterHandler;

public:
  //! @brief Construct a command line parser.
  //! @param t_errorStream The stream used to output error messages.
  Parser(std::ostream& t_errorStream);

  std::optional<TParameters> Parse(km::Span<std::string_view const> t_commandLineArguments) const;
  std::optional<TParameters> Parse(char const* const* t_argv) const;

  Option AddOptionalFlag(PFlagVariable t_pOptionVariable);
  Option AddOptionalFlag(PMultiFlagVariable t_pOptionVariable);
  Option AddOptionalFlag(FnFlagSetter t_fnOptionSetter);
  Option AddOptionalArgument(PArgumentVariable t_pOptionVariable);
  Option AddOptionalArgument(PMultiArgumentVariable t_pOptionVariable);
  Option AddOptionalArgument(FnArgumentSetter t_fnOptionSetter);
  void AddPositionalArgument(PArgumentVariable t_pArgumentVariable);
  void AddPositionalArgument(PMultiArgumentVariable t_pArgumentVariable);
  void AddPositionalArgument(FnArgumentSetter t_fnArgumentSetter, bool t_isMultiArgument = false);

private:
  bool CanAddPositionalArgument() const;

private:
  std::ostream&                                                     m_errorStream;
  std::vector<PositionalArgumentInfo>                               m_positionalArguments;
  std::unordered_map<char, std::shared_ptr<OptionInfo>>             m_shortOptions;
  std::unordered_map<std::string_view, std::shared_ptr<OptionInfo>> m_longOptions;
};
}

#include "Parser.inl"
