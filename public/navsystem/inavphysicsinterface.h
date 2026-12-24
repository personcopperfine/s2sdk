//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: Physics queries of the navigation mesh.
//
//===========================================================================//

#ifndef INAVPHYSICSINTERFACE_H
#define INAVPHYSICSINTERFACE_H
#ifdef _WIN32
#pragma once
#endif

#include "gametrace.h"
#include "mathlib/ray.h"
#include "mathlib/vector.h"
#include "tier0/platform.h"

class CEntityInstance;
class CNavArea;

// The navigation mesh owns the one it is given
abstract_class INavPhysicsInterface
{
public:
	virtual ~INavPhysicsInterface() {}

	virtual bool TraceLine( const Vector &vStart, const Vector &vEnd, CEntityInstance *pIgnore, uint64 nInteractsWith, uint8 nCollisionGroup, uint8 nObjectSetMask, trace_t *pTrace ) = 0;
	virtual bool TraceLine( const Vector &vStart, const Vector &vEnd, CTraceFilter *pFilter, trace_t *pTrace ) = 0;

	virtual bool TraceShape( const Ray_t &ray, const Vector &vStart, const Vector &vEnd, CEntityInstance *pIgnore, uint64 nInteractsWith, uint8 nCollisionGroup, uint8 nObjectSetMask, trace_t *pTrace ) = 0;
	virtual bool TraceShape( const Ray_t &ray, const Vector &vStart, const Vector &vEnd, CTraceFilter *pFilter, trace_t *pTrace ) = 0;

	virtual uint64 GetPointContents( const Vector &vPosition, uint64 nMask ) = 0;

	// AMNOTE: The tools always return false
	virtual bool IsAreaOverlappingEntity( const CNavArea &area, CEntityInstance *pEntity, bool bExtrudeHullHeight ) = 0;
	// AMNOTE: The tools do nothing
	virtual void GetEntityWorldBounds( CEntityInstance *pEntity, Vector *pMins, Vector *pMaxs ) = 0;

	// AMNOTE: Deletes a trace filter of the mesh, the tools do nothing
	virtual void DeleteTraceFilter( CTraceFilter *pFilter ) = 0;
};

#endif // INAVPHYSICSINTERFACE_H
