//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: Navigation mesh generation system.
//
//===========================================================================//

#ifndef INAVSYSTEM_H
#define INAVSYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "navsystem/navgen.h"

class IVPhysics2World;

typedef void ( *NavGenProgressFn )( const char *pszStage, int nStage, int nStageCount );

abstract_class INavSystem : public IAppSystem
{
public:
	// Loads the settings, builds pOutput's mesh from the shapes of the physics worlds, then the nav space unless it is
	// skipped, then the flow maps of the hulls that ask for them. The space and the flow maps stay empty when the input
	// asks for none.
	// AMNOTE: The progress function may be null, the generator only stores it and never calls it
	virtual void GenerateNavMesh( NavGenProgressFn pfnProgress, const CNavGenInput &input, const IVPhysics2World &world, const CUtlVector< NavGenMovableMeshInput_t > &movableMeshes, bool bCollectDebugStages, bool bCollectRecastDebugStages, bool bSkipNavSpace, CNavGenOutput *pOutput ) = 0;

	// Loads the project's default generation settings from the "NavSystem" block of gameinfo.gi and the hulls of its
	// "NavHullsPreset" from scripts/nav_hulls_presets.vdata and scripts/nav_hulls.vdata. Does nothing once they are loaded.
	virtual void LoadNavSettings() = 0;
};

#endif // INAVSYSTEM_H
