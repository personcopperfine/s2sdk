//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The event dispatchers the workshop tools post their document and session events on
//
//===========================================================================//

#ifndef TOOLEVENTS_H
#define TOOLEVENTS_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlvector.h"

struct ToolEventDispatcher_t;

// AMNOTE: Told when a dispatcher it is registered with is destroyed
abstract_class IToolEventDispatcherLifetimeListener
{
public:
	virtual void unk001( ToolEventDispatcher_t *pDispatcher ) = 0;
};

// AMNOTE: Placeholder name; identifies an event by the name of its struct, such as "SubrectEditorEvent_ModeChanged_t".
// Dispatchers compare the token
struct ToolEventId_t
{
	const char *m_pszName;
	CUtlStringToken m_nToken;
};

// AMNOTE: Placeholder name; pEvent is the event struct
typedef void (*ToolEventCallback_t)( void *pObject, const void *pEvent );

// AMNOTE: Placeholder name; a handler of an event
struct ToolEventDelegate_t
{
	void *m_pObject;
	ToolEventCallback_t m_pfnCallback;
};

// AMNOTE: Placeholder name; the handlers of one event
struct ToolEventListeners_t
{
	ToolEventId_t m_Id;
	CUtlVector< ToolEventDelegate_t > m_Delegates;
	// AMNOTE: Set while the event is being posted
	bool m_unk101;
};

// AMNOTE: Placeholder name; a posted event goes to its handlers here, then to the forward dispatchers
struct ToolEventDispatcher_t
{
	// AMNOTE: One entry per event, added by the first registration or post of it
	CUtlVector< ToolEventListeners_t * > m_Events;
	CUtlVector< ToolEventDispatcher_t * > m_ForwardDispatchers;
	CUtlVector< IToolEventDispatcherLifetimeListener * > m_LifetimeListeners;
};

// AMNOTE: Placeholder name; where a document, a session or the application posts its events: m_Dispatcher, then the
// dispatcher of m_pRoot
struct ToolEventTarget_t
{
	// AMNOTE: The application's target, shared by its sessions and documents; the application's own points to itself
	ToolEventTarget_t *m_pRoot;
	ToolEventDispatcher_t m_Dispatcher;
	// AMNOTE: No event is posted while it is above 0
	int m_unk101;
};

// AMNOTE: The event bindings of an object; the object's destructor unregisters from m_pDispatchers
template < class T >
class CToolEventMapRegistrationHelper : public IToolEventDispatcherLifetimeListener
{
public:
	virtual void unk001( ToolEventDispatcher_t *pDispatcher ) override
	{
		for ( ToolEventDispatcher_t *&pRegistered : m_pDispatchers )
		{
			if ( pRegistered == pDispatcher )
			{
				pRegistered = NULL;
				return;
			}
		}
	}

public:
	// AMNOTE: The object whose handlers are registered, NULL until the first registration
	T *m_pObject;
	// AMNOTE: The dispatchers the handlers are registered with, one per source of events
	ToolEventDispatcher_t *m_pDispatchers[4];
};

#endif // TOOLEVENTS_H
