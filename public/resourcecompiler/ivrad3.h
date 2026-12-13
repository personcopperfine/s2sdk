//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: Interface of the VRAD3 distributed lighting tool (vrad3.dll)
//
//===========================================================================//

#ifndef IVRAD3_H
#define IVRAD3_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "appframework/iappsystem.h"

class CUtlBuffer;

abstract_class IVrad3 : public IAppSystem
{
public:
	// AMNOTE: Splits a script line into a command name and its arguments, runs the command registered
	// under that name and exits the process with an error when no such command exists.
	virtual void ExecuteCommand( const char *pszCommandLine ) = 0;

	// AMNOTE: Returns the world used for ray tracing, creating it on first use.
	virtual void *GetRaytraceSceneWorld() = 0;

	// AMNOTE: When the ray tracing world exists, destroys it and releases the tool's other cached render
	// resources (buffers, materials, render state). Does nothing when no world was created.
	virtual void DestroyRaytraceSceneWorld() = 0;

	// AMNOTE: Looks up a key in a table of buffers; when it is missing a new empty buffer is created for it.
	// Returns true when the key already existed.
	virtual bool unk301( uint32 ) = 0;

	// AMNOTE: Deletes the buffer stored under a key and removes the key. Returns false when the key is unknown.
	virtual bool unk302( uint32 ) = 0;

	// AMNOTE: Returns the buffer stored under a key, or null when the key is unknown.
	virtual CUtlBuffer *unk303( uint32 ) = 0;

	// AMNOTE: Stores a callback (a std::function taking an argument count and an argument array) and
	// returns the id it was stored under.
	virtual uint32 AddCallback( void * ) = 0;

	// AMNOTE: Removes the callback with the given id.
	virtual int RemoveCallback( uint32 ) = 0;

	// AMNOTE: Splits a script line like ExecuteCommand does, then calls every stored callback with the
	// resulting argument count and argument array.
	virtual void InvokeCallbacks( const char *pszCommandLine ) = 0;
};

#endif // IVRAD3_H
