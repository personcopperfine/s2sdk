//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: Base class of the vrad3 script commands (println, timer_start, lpv_init, ...)
//
//===========================================================================//

#ifndef VRAD3_COMMAND_H
#define VRAD3_COMMAND_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"

// AMNOTE: Every vrad3 script command is a global object of a class named
// CVrad3Command_<name> (for example CVrad3Command_println) derived from CVrad3Command.
// There are 104 of them; none is declared here. The CVrad3Command part holds nothing but
// the virtual table pointer. Its constructor takes the script command name (the first word
// of a script line) and registers the object under it in the interpreter's name table; a
// name that is already registered is left as it is, and the new object is then never run.
// The constructor is engine code inside vrad3.dll and is not exported, so it is not
// declared here; a class derived outside the DLL would not be registered.
abstract_class CVrad3Command
{
public:
	// AMNOTE: Runs the command for one script line. argv[0] is the command name as written in the
	// script, argv[1..argc-1] are the arguments after variable ($name) expansion and removal of
	// surrounding quotes, so argc counts the command name too. A command may print a usage line
	// and exit the process when a required argument is missing.
	virtual void Run( int argc, const char **argv ) = 0;
};

#endif // VRAD3_COMMAND_H
