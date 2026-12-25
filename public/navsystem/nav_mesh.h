//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: The navigation mesh as the generator sees it.
//
//===========================================================================//

#ifndef NAV_MESH_H
#define NAV_MESH_H
#ifdef _WIN32
#pragma once
#endif

#include "navsystem/inavphysicsinterface.h"
#include "navsystem/navgen.h"
#include "tier0/platform.h"
#include "tier0/utlvector.h"

class CNavArea;
class CNavLadder;
class CUtlBuffer;
class KeyValues3;

// AMNOTE: Incomplete class: the members end after the physics interface
abstract_class CNavMesh
{
public:
	virtual ~CNavMesh() = 0;

	// AMNOTE: Told how many areas are about to be created
	virtual void unk001( int nAreaCount ) = 0;
	virtual void unk002() = 0;

	// AMNOTE: Adds the area it is given, or a new one when it is null, and initializes it with the index of its polygon
	virtual CNavArea *CreateArea( int nPoly, CNavArea *pArea ) = 0;
	// AMNOTE: Removes and deletes the area
	virtual void unk101( CNavArea *pArea ) = 0;
	// AMNOTE: Removes and deletes the ladder
	virtual void unk102( CNavLadder *pLadder ) = 0;
	// AMNOTE: Likely validates the areas and the grid
	virtual void unk103() = 0;
	// AMNOTE: Removes every area and ladder
	virtual void unk104() = 0;
	// AMNOTE: Likely called when the mesh becomes the active one
	virtual void unk105() = 0;
	// AMNOTE: Likely called when the mesh is no longer the active one
	virtual void unk106() = 0;

	virtual void Update() = 0;

	// Returns 0 on success
	virtual int LoadNavMesh( const char *pszName, const void *pData, uint32 nSize ) = 0;
	// AMNOTE: Finishes loading a file of the version, or the generation
	virtual int unk201( uint32 nVersion ) = 0;
	virtual void unk202() = 0;
	virtual uint32 GetSubVersionNumber() const = 0;

	// AMNOTE: The custom data of derived meshes in the file, saving and loading: first behind the areas, then in front of them
	virtual void unk301( CUtlBuffer &buffer ) const = 0;
	virtual void unk302( CUtlBuffer &buffer ) = 0;
	virtual void unk303( CUtlBuffer &buffer ) const = 0;
	virtual void unk304( CUtlBuffer &buffer ) = 0;

	// Replaces the mesh with one area per polygon, in the same order. There is one ladder connection per ladder of the input.
	virtual void BuildFromGeneratedPolys( const NavGenVertexData_t &vertices, const CUtlVector< CNavGenPoly > &polys, const CUtlVector< NavGenMovableMesh_t > &movableMeshes, const CUtlVector< NavGenLadderConnections_t > &ladders, const CNavGenInput &input ) = 0;

	virtual void unk401() = 0;
	virtual void unk402() = 0;

	virtual void AddNavArea( CNavArea *pArea, uint32 nMovableMesh, bool bUnk ) = 0;
	virtual void AddNavArea( CNavArea *pArea, bool bUnk ) = 0;
	// AMNOTE: Takes the areas out of the grid and the lookups
	virtual void unk501( int nCount, CNavArea **ppAreas ) = 0;
	virtual void unk502() = 0;
	virtual void SetAreaMeshIndex( CNavArea *pArea, int nIndex ) = 0;

	// AMNOTE: Save and load the "movable_mesh_gravity_follows_rotation" settings
	virtual void unk601( KeyValues3 *pKV, const CUtlVector< NavGenMovableMesh_t > &movableMeshes ) const = 0;
	virtual void unk602( const KeyValues3 *pKV, CUtlVector< bool > &gravityFollowsRotation ) = 0;
	// AMNOTE: Save and load data of derived meshes
	virtual void unk603( KeyValues3 *pKV ) const = 0;
	virtual void unk604( const KeyValues3 *pKV ) = 0;
	// AMNOTE: Save and load the generation settings, they call the last two methods
	virtual void unk605( KeyValues3 *pKV ) const = 0;
	virtual void unk606( const KeyValues3 *pKV ) = 0;
	// AMNOTE: Called with the input once the areas are built
	virtual void unk607( const CNavGenInput &input ) = 0;
	// AMNOTE: Load and save the hulls of the generation settings
	virtual void unk608( const KeyValues3 *pKV ) = 0;
	virtual void unk609( KeyValues3 *pKV ) const = 0;

public:
	CUtlVector< CNavArea * > m_NavAreas;
	void *m_unk001;
	void *m_unk002;
	void *m_unk003;
	void *m_unk004;
	void *m_unk005;
	void *m_unk006;
	// Set by the generator before it builds the mesh, deleted by the mesh
	INavPhysicsInterface *m_pPhysicsInterface;
};

#endif // NAV_MESH_H
