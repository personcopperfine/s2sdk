//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: Map builder interfaces (visibility, physics, ...): a manager that hands out builders
//
//===========================================================================//

#ifndef IMAPBUILDER_H
#define IMAPBUILDER_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"

//-----------------------------------------------------------------------------
// A single map build step (e.g. visibility, physics). Created by IMapBuilderMgr.
//-----------------------------------------------------------------------------
abstract_class IMapBuilder
{
public:
	virtual ~IMapBuilder() {}

	// AMNOTE: Runs the build step. The argument is the object that supplies the map and receives
	// the outputs; its type is not known. Returns true on success.
	virtual bool Build( void * ) = 0;
};

//-----------------------------------------------------------------------------
// App system that creates and destroys map builders. Implemented by the visibility
// and physics builder libraries.
//-----------------------------------------------------------------------------
abstract_class IMapBuilderMgr : public IAppSystem
{
public:
	// AMNOTE: Allocates a new builder and returns it, or NULL if the allocation failed.
	virtual IMapBuilder *CreateBuilder() = 0;

	// AMNOTE: Destroys a builder returned by CreateBuilder. NULL is ignored.
	virtual void DestroyBuilder( IMapBuilder *pBuilder ) = 0;
};

#endif // IMAPBUILDER_H
