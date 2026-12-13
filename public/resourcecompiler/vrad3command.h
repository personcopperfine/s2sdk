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
// the virtual table pointer: its constructor stores no other member.
abstract_class CVrad3Command
{
public:
	// AMNOTE: Registers this object under the script command name (the first word of a script
	// line) in the interpreter's name table. A name that is already registered is left
	// as it is: the new object is then not entered and is never run. This is engine
	// code in vrad3.dll and is not exported, so it cannot be called from outside the
	// DLL: a command class derived outside the DLL cannot register itself.
	CVrad3Command( const char *pszCommandName );

	// AMNOTE: Runs the command for one script line. argv[0] is the command name as written in the
	// script, argv[1..argc-1] are the arguments after variable ($name) expansion and removal of
	// surrounding quotes, so argc counts the command name too. A command may print a usage line
	// and exit the process when a required argument is missing. The interpreter does not use a result.
	virtual void Run( int argc, const char **argv ) = 0;
};

#endif // VRAD3_COMMAND_H
