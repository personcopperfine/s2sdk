//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The Pulse system ("IPulseSystem_001"): the graph definitions and graph instances of a process
//
//===========================================================================//

#ifndef IPULSESYSTEM_H
#define IPULSESYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

// AMNOTE: The code that runs graphs is linked into every module that uses Pulse, and calls most of this interface itself.
// The types of its cursors, values, symbols and load and save contexts are not declared, they are void * here

class CBasePulseGraphInstance;

// Weak handle to a graph definition's resource binding.
// AMNOTE: The name follows the other weak handles. A class, not a pointer: it is returned through memory on Windows
class HPulseGraphDefWeak
{
public:
	const void *m_pBinding;
};

// The number of a graph instance. AMNOTE: The name is not known
class PulseGraphInstanceID_t
{
public:
	PulseGraphInstanceID_t() : m_nID( 0 ) {}

	uint32 m_nID;
};

//-----------------------------------------------------------------------------
// The Pulse system ("IPulseSystem_001")
//-----------------------------------------------------------------------------
abstract_class IPulseSystem : public IAppSystem
{
public:
	// AMNOTE: Objects unk701 and unk702 go through
	virtual void unk001( void *pListener ) = 0;
	virtual void unk002( void *pListener ) = 0;
	// AMNOTE: Sets the object that hears of an instance: the old one is told that it is let go, the new one that it is set
	virtual void unk003( CBasePulseGraphInstance *pInstance, void *pListener ) = 0;

	// NULL when there is none
	virtual CBasePulseGraphInstance *FindGraphInstance( PulseGraphInstanceID_t nID ) = 0;
	virtual PulseGraphInstanceID_t AllocateGraphInstanceID() = 0;

	// AMNOTE: Cursors that wake by themselves after a time: add, the time it wakes, remove
	virtual void unk101( void *pCursor, float flDelay ) = 0;
	virtual bool unk102( void *pCursor, float *pflWakeTime ) = 0;
	virtual void unk103( void *pCursor ) = 0;
	// AMNOTE: Runs the events that are waiting, over again while they make new ones, 50 times at most; returns their number
	virtual int unk104( const void *pUnk ) = 0;
	// AMNOTE: The number of the cursors above with this key
	virtual int unk105( const void *pUnk ) = 0;

	// AMNOTE: Queue an event: a yielded cursor resumes, a cursor has a result, the source of an observable variable changed,
	// and a listener of an observable variable is to be told
	virtual void unk201( void *pCursor, const void *pUnk ) = 0;
	virtual void unk202( int nUnk1, void *pCursor, int nUnk2, const void *pUnk ) = 0;
	virtual void unk203( const void *pSymbol, void *pInstance, uint32 nVariable, const void *pOldValue, const void *pNewValue ) = 0;
	virtual void unk204( const void *pSymbol1, const void *pSymbol2, void *pInstance, int nUnk, const void *pOldValue, const void *pNewValue ) = 0;

	// AMNOTE: Two objects every module takes its bindings from: the types and functions, and the domains of graphs
	virtual void *unk301() = 0;
	virtual void *unk302() = 0;

	// AMNOTE: Calls a std::function, of a type that is not known, for every loaded graph
	virtual void unk401( const void *pFunction ) = 0;

	// AMNOTE: Look something up in a loaded graph, given by its resource; nothing or NULL when it is not loaded
	virtual void *unk402( const void *pGraph, const void *pUnk ) = 0;
	virtual void *unk403( const void *pGraph, const void *pUnk ) = 0;
	virtual void *unk404( const void *pGraph, const void *pUnk1, const void *pUnk2 ) = 0;
	// AMNOTE: bCreate is likely
	virtual void *unk405( const void *pGraph, const void *pUnk, bool bCreate ) = 0;
	// AMNOTE: Empties the vector first
	virtual void *unk406( const void *pGraph, const uint32 *pUnk, CUtlVector< void * > *pOut ) = 0;
	virtual void *unk407( const void *pGraph, const void *pUnk ) = 0;

	// AMNOTE: Objects that take part in saving and loading instances, under a name of theirs in "listeners", and hear of
	// instances that end
	virtual void unk501( void *pListener ) = 0;
	virtual void unk502( void *pListener ) = 0;

	// AMNOTE: The debug state of the instances: of all; of the one with this number, or those with the text in their name; of one; and it itself
	virtual void unk503() = 0;
	virtual void unk504( const char *pszInstance ) = 0;
	virtual void unk505( PulseGraphInstanceID_t nID ) = 0;
	virtual void *unk506( PulseGraphInstanceID_t nID ) = 0;
	// AMNOTE: The same kind as unk402
	virtual void *unk507( const void *pGraph, const void *pUnk ) = 0;
	virtual void *unk508( const void *pGraph ) = 0;

	// The cursor that runs on this thread
	virtual void *GetExecutingCursor() = 0;
	// Gives the one that ran before, for the call that ends it. False when 64 run inside each other
	virtual bool BeginExecutingCursor( void *pCursor, void **ppPrevious ) = 0;
	virtual void EndExecutingCursor( void *pCursor, void *pPrevious ) = 0;

	// AMNOTE: Keeps a cursor's position for flDuration seconds, a negative one removes it
	virtual void unk509( const void *pUnk, float flDuration ) = 0;
	// AMNOTE: Sets a flag
	virtual void unk510() = 0;

	// AMNOTE: The next ones are for tests: a graph resource "__test_graph_%d.vpulse" of a definition, and instances for the domains
	// "TurtleGraphics" and "TestDomain"
	virtual HPulseGraphDefWeak unk601( void *pDefinition ) = 0;
	virtual void *unk602() = 0;
	virtual int unk603() = 0;
	virtual void unk604( int nUnk, bool bUnk ) = 0;
	virtual void *unk605() = 0;
	virtual void *unk606() = 0;
	virtual void *unk607( const void *pGraph, void *pUnk ) = 0;
	virtual void *unk608( const void *pGraph, void *pUnk1, void *pUnk2 ) = 0;
	virtual void unk609( double flUnk ) = 0;

	// AMNOTE: Blackboards by a symbol: adds one, finds one, removes all, and saves and loads them again
	virtual void unk610( const void *pSymbol, void *pBlackboard ) = 0;
	virtual void *unk611( const void *pSymbol ) = 0;
	virtual void unk612() = 0;
	virtual void unk613() = 0;

	// Loads graph definitions without a part of what is in them, "graphs may be incomplete"
	virtual void EnableMinimalDefinitionLoading() = 0;
	virtual bool IsMinimalDefinitionLoadingEnabled() = 0;

	// AMNOTE: Hands a value on to the instances of all the graphs that answer to pSymbol1
	virtual void unk614( const void *pSymbol1, const void *pSymbol2, const void *pUnk ) = 0;

	// The instance calls them itself
	virtual void Internal_InstanceCreated( CBasePulseGraphInstance *pInstance ) = 0;
	virtual void Internal_InstanceDestroyed( CBasePulseGraphInstance *pInstance ) = 0;
	// AMNOTE: Sets up an instance with a new number; false without a graph
	virtual bool unk615( CBasePulseGraphInstance *pInstance, const void *pGraph, const void *pUnk ) = 0;

	// AMNOTE: The part of an instance that is kept here, in the KeyValues3 of the instance: "pending_events" and "scheduled_hooks"
	virtual void unk616( CBasePulseGraphInstance *pInstance, void *pLoadContext ) = 0;
	virtual void unk617( CBasePulseGraphInstance *pInstance, void *pSaveContext ) = 0;

	// AMNOTE: Of the domain with this name in unk302 or unk301: true when there is none or its number is nUnk; and a value of it
	virtual bool unk618( const char *pszDomain, int nUnk ) = 0;
	virtual void *unk619( const char *pszDomain, const void *pUnk ) = 0;

	// AMNOTE: A cursor ends: drops its events and its time to wake
	virtual void unk620( void *pCursor ) = 0;
	// AMNOTE: Tells the debug state of the instance where the cursor is
	virtual void unk621( void *pCursor, uint16 nChunk, int nInstruction, const void *pUnk ) = 0;
	// AMNOTE: The part of a cursor that is kept here: "listeners", "pending_events", "bInAutoWakeList" and "flWakeTime"
	virtual void unk622( void *pCursor, void *pLoadContext ) = 0;
	virtual void unk623( void *pCursor, void *pSaveContext ) = 0;

	// AMNOTE: To every object of unk001, and whether one of them says yes
	virtual void unk701( const void *pUnk1, const void *pUnk2 ) = 0;
	virtual bool unk702() = 0;
};

#endif // IPULSESYSTEM_H
