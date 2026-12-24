#ifndef ISOURCE2HOST_H
#define ISOURCE2HOST_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "tier0/globalsymbol.h"

class CUtlString;

//-----------------------------------------------------------------------------
// The part of the host module that is shared with the engine and the tools
// ("Source2Host001")
//-----------------------------------------------------------------------------
abstract_class ISource2Host : public IAppSystem
{
public:
	// AMNOTE: Sends an event to every game system
	virtual void unk001() = 0;

	// AMNOTE: The version demos are recorded with, "valve_demo_2" by default, or the one forced on the command line.
	// pUUID gets the 16 bytes of its UUID
	virtual void unk002( CUtlString *pName, void *pUUID ) = 0;

	// AMNOTE: The registry of the animation scripts written in C++, sorted by the address of the name.
	// CreateAnimScript warns and returns NULL for a name that is not registered
	virtual int GetAnimScriptCount() = 0;
	virtual CGlobalSymbol GetAnimScriptName( int nIndex ) = 0;
	virtual void *CreateAnimScript( CGlobalSymbol name, void *pContext ) = 0;
};

#endif // ISOURCE2HOST_H
