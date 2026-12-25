#ifndef ILAUNCHABLEDLL_H
#define ILAUNCHABLEDLL_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "tier0/platform.h"

#define LAUNCHABLE_DLL_INTERFACE_VERSION "launchable_dll_1"

// AMNOTE: Exported by tool DLLs that a small executable launches: the executable loads the DLL,
// gets this interface through CreateInterface and returns the result of unk001 as its exit code
abstract_class ILaunchableDLL
{
public:
	// AMNOTE: Runs the tool's main with the process command line and returns the exit code. The resource compiler adds
	// -consoleapp to the command line when bConsoleApp is set, unless the tool runs as a game
	virtual int unk001( int argc, char **argv, bool bConsoleApp ) = 0;
};

#endif // ILAUNCHABLEDLL_H
