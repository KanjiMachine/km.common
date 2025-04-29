//!
//! \file    km/platform.h
//! \author  KanjiMachine
//! \brief   Platform detection header.
//! \details This header helps detecting various pieces of information about the target system (OS),
//!          target architecture, compiler used and available language features. It should be included
//!          as early as possible in order to provide the relevant macros that can be used to do e.g.
//!          conditional header inclusions based on the target system.
//!

#pragma once

#include "platform/architecture.h"
#include "platform/compiler.h"
#include "platform/features.h"
#include "platform/target.h"
