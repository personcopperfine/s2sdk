//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: The game's own part of navigation mesh generation.
//
//===========================================================================//

#ifndef ICUSTOMNAVGEN_H
#define ICUSTOMNAVGEN_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"

class CNavMesh;
class CNavGenInput;
class CNavGenOutput;
class IVPhysics2World;
class IMapWorldQuery;

#define CUSTOMNAVSYSTEM_INTERFACE_VERSION "customnavsystem001"

// AMNOTE: Lives in the module that gameinfo.gi's "CustomNavBuild" names (server in CS2).
// The resource compiler loads it once before it generates a map's navigation mesh
abstract_class ICustomNavGen : public IAppSystem
{
public:
	// Creates the game's mesh class, the one INavSystem::GenerateNavMesh then fills through CNavGenOutput
	virtual CNavMesh *CreateNavMesh() = 0;

	// Called after INavSystem::GenerateNavMesh with the same input, world and output.
	// AMNOTE: In CS2 it replaces the mesh's physics interface with its own and computes the game's data for the mesh
	virtual void unk101( const CNavGenInput &input, const IVPhysics2World &world, IMapWorldQuery *pMapWorldQuery, CNavGenOutput *pOutput ) = 0;

	virtual CNavMesh *CreateAndLoadNavMeshFromVPK( const IVPhysics2World *pWorld, const char * ) = 0;
};

#endif // ICUSTOMNAVGEN_H
