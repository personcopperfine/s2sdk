//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The physics app system (vphysics2.dll): worlds, shapes, hull and mesh cooking, collision
//			attributes and surface properties
//
//=============================================================================//

#ifndef IVPHYSICS2_H
#define IVPHYSICS2_H

#ifdef _WIN32
#pragma once
#endif

#include <span>

#include "appframework/iappsystem.h"
#include "tier0/utlstring.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlvector.h"

class CPhysSurfaceProperties;
class IVPhysics2World;

struct CollisionDetailLayerInfo_t;
struct RnCollisionAttr_t;
struct RnQueryShapeAttr_t;

//-----------------------------------------------------------------------------
// The values of a surface property the simulation uses
//-----------------------------------------------------------------------------
struct PhysicsSurfaceMaterial_t
{
	float m_flDensity;		// in kg per cubic inch
	float m_flFriction;
	float m_flElasticity;
	float m_flThickness;	// the shape is hollow when greater than 0
	float m_flSoftContactFrequency;
	float m_flSoftContactDampingRatio;
	float m_flWheelDrag;
	float m_flWheelFrictionScale;
	// AMNOTE: Not written by IPhysSurfacePropertyController
	uint32 m_unk101;
	uint32 m_nNameHash;
	const CPhysSurfaceProperties *m_pSurfaceProperties;
};

//-----------------------------------------------------------------------------
// The surface properties loaded from surfaceproperties/surfaceproperties.vsurf. The physics interface owns them
//-----------------------------------------------------------------------------
abstract_class IPhysSurfacePropertyController
{
public:
	virtual ~IPhysSurfacePropertyController() {}

	// The property with the name's token; when there is none, *pFound (when not NULL) is false and the default
	// property is returned
	virtual CPhysSurfaceProperties *GetSurfaceProperty( CUtlStringToken nameHash, bool *pFound = NULL ) = 0;
	// 0 when the file is not loaded
	virtual int GetSurfacePropertyCount() = 0;
	// NULL outside [0, GetSurfacePropertyCount())
	virtual CPhysSurfaceProperties *GetSurfacePropertyByIndex( int nIndex ) = 0;
	// Appends the names, and the descriptions when pDescriptions is not NULL, in list order; the caller owns both
	// vectors. Hidden properties only with bIncludeHidden. Logs "Surface properties are not loaded." and appends
	// nothing when the file is not loaded
	virtual void GetSurfacePropertyNames( CUtlVector< CUtlString > *pNames, CUtlVector< CUtlString > *pDescriptions, bool bIncludeHidden ) = 0;
	// The property named "default"
	virtual CPhysSurfaceProperties *GetDefaultSurfaceProperty() = 0;

	// AMNOTE: Incremented every time the file is loaded again
	virtual int unk101() = 0;
	// Uses the default property when pProperty is NULL
	virtual void GetSurfaceMaterial( const CPhysSurfaceProperties *pProperty, PhysicsSurfaceMaterial_t *pMaterial ) = 0;
};

//-----------------------------------------------------------------------------
// Names registered for the bits of a mask (interaction layers, detail layers) or for small numbers (collision
// groups). Name lists are separated by whitespace, ',', ';' or '|'
//-----------------------------------------------------------------------------
abstract_class IPhysNameIndex
{
public:
	// The index of the name, registered when it is new
	virtual int AcquireName( const CUtlStringToken &nameHash, const char *pName ) = 0;
	// The mask of a list of names, registering the new ones
	virtual uint64 AcquireNames( const char *pNames ) = 0;
	// Registers a name at a fixed index
	virtual bool AcquirePreindexedName( const CUtlStringToken &nameHash, const char *pName, int nIndex ) = 0;

	virtual int GetCapacity() = 0;
	// The mask of every registered name
	virtual uint64 GetRegisteredMask() = 0;

	// -1 when the name is not registered
	virtual int FindIndex( CUtlStringToken nameHash ) = 0;

	// These skip names that are not registered. The list also never includes the first name
	virtual uint64 GetMaskFromNames( const char *pNames ) = 0;
	virtual uint64 GetMaskFromTokens( std::span< const CUtlStringToken > nameHashes ) = 0;
	virtual uint64 GetMaskFromToken( CUtlStringToken nameHash ) = 0;

	// 0 when nothing is registered at nIndex
	virtual CUtlStringToken GetNameHash( int nIndex ) = 0;
	// NULL when nothing is registered at nIndex
	virtual const char *GetName( int nIndex ) = 0;

	virtual bool IsMaskRegistered( uint64 nMask ) = 0;
	virtual bool IsIndexRegistered( int nIndex ) = 0;

	// What the names are for, like "Interaction Layers"
	virtual const char *GetDescription() = 0;

	virtual ~IPhysNameIndex() {}
};

//-----------------------------------------------------------------------------
// The interaction layers, detail layers and collision groups by name
//-----------------------------------------------------------------------------
abstract_class IPhysIntersectionDictionary
{
public:
	virtual IPhysNameIndex *GetInteractionLayers() = 0;
	virtual const IPhysNameIndex *GetInteractionLayers() const = 0;
	virtual IPhysNameIndex *GetDetailLayers() = 0;
	virtual const IPhysNameIndex *GetDetailLayers() const = 0;

	virtual bool HasDetailLayerInfos() = 0;
	// NULL when there is none
	virtual const CollisionDetailLayerInfo_t *GetDetailLayerInfo( CUtlStringToken nameHash ) = 0;
	// Replaces the vector's content; sorted by friendly name
	virtual void GetDetailLayerInfos( CUtlVector< const CollisionDetailLayerInfo_t * > *pInfos ) = 0;

	// Sets the detail layer mask and mask type
	virtual void SetDetailLayers( std::span< const char * const > includedNames, std::span< const char * const > excludedNames, RnCollisionAttr_t *pAttr ) = 0;

	virtual IPhysNameIndex *GetCollisionGroups() = 0;
	virtual const IPhysNameIndex *GetCollisionGroups() const = 0;

	// Sets the default collision group, and the default mask as both what the shape is and what it interacts with
	virtual void SetDefaultInteraction( RnCollisionAttr_t *pAttr ) = 0;
	virtual uint64 GetDefaultInteractionMask() = 0;

	// AMNOTE: Adds nMask to a member
	virtual void unk101( uint64 nMask ) = 0;
	// AMNOTE: Sets the member after it, 8 bytes
	virtual void unk102( uint64 nUnk ) = 0;

	// 0 for the interaction layers, 1 for the detail layers, anything else for the collision groups
	virtual IPhysNameIndex *GetNameIndex( int nType ) = 0;
	virtual const IPhysNameIndex *GetNameIndex( int nType ) const = 0;

	// Interaction masks with a name of their own, like "CONTENTS_SOLID"; -1 when there is none
	virtual int FindNamedMask( CUtlStringToken nameHash ) = 0;
	// Neither checks nIndex
	virtual uint64 GetNamedMask( int nIndex ) = 0;
	virtual void SetNamedMask( int nIndex, uint64 nMask ) = 0;
	// Sets the mask when the name exists; returns its index
	virtual int AddNamedMask( const CUtlStringToken &nameHash, std::span< const CUtlStringToken > layerNameHashes ) = 0;

	// Prints the used and all names of the three lists
	virtual void PrintNames() = 0;

	virtual ~IPhysIntersectionDictionary() {}
};

//-----------------------------------------------------------------------------
// What happens between each two of the 64 collision groups, as CollisionFunctionMask_t bits; the order of the
// two groups does not matter
//-----------------------------------------------------------------------------
abstract_class IPhysIntersectionController
{
public:
	virtual void SetGroupFlags( int nGroup1, int nGroup2, uint16 nFlags ) = 0;
	virtual void AddGroupFlags( int nGroup1, int nGroup2, uint16 nFlags ) = 0;
	virtual void RemoveGroupFlags( int nGroup1, int nGroup2, uint16 nFlags ) = 0;
	// Gives nGroup the flags nSourceGroup has with every group
	virtual void CopyGroupFlags( int nGroup, int nSourceGroup ) = 0;

	// AMNOTE: The flags for two shapes
	virtual uint16 unk101( const RnCollisionAttr_t &attr1, const RnCollisionAttr_t &attr2 ) = 0;
	// AMNOTE: Whether a query hits a shape of the world
	virtual bool unk102( const RnQueryShapeAttr_t &queryAttr, const RnCollisionAttr_t &attr, IVPhysics2World *pWorld ) = 0;

	virtual uint16 GetGroupFlags( int nGroup1, int nGroup2 ) = 0;

	// AMNOTE: Empty, arguments unknown
	virtual void unk201() = 0;

	virtual ~IPhysIntersectionController() {}
};

//-----------------------------------------------------------------------------
// How CreateHull simplifies a hull
//-----------------------------------------------------------------------------
enum PhysicsHullSimplificationAlgorithm_t
{
	PHYSICS_HULL_SIMPLIFICATION_QEM = 0,	// quadric error metric
	PHYSICS_HULL_SIMPLIFICATION_IVR,		// incremental vertex reduction
	PHYSICS_HULL_SIMPLIFICATION_IFR,		// incremental face reduction
};

//-----------------------------------------------------------------------------
// The defaults are the ones CreateHull uses without parameters
//-----------------------------------------------------------------------------
struct PhysicsHullBuildParams_t
{
	float m_flFaceMergeAngle = 5.0f;	// in degrees
	// AMNOTE: Vertex weld distance or shortest edge
	float m_flTolerance = 0.0f;
	int m_nMaxFaces = 256;
	int m_nMaxHalfEdges = 256;
	int m_nMaxVertices = 256;
	// AMNOTE: Additional simplification passes
	int m_unk101 = 0;
	PhysicsHullSimplificationAlgorithm_t m_eSimplificationAlgorithm = PHYSICS_HULL_SIMPLIFICATION_QEM;
	// AMNOTE: Runs another pass over the hull, then applies the limits of 256
	bool m_unk102 = true;
	bool m_bRelativeTolerance = true;	// m_flTolerance is relative to the size of the hull
	bool m_bWarnOnFailure = false;		// when the simplification fails
};

//-----------------------------------------------------------------------------
// The defaults are the ones CreateMesh uses without parameters
//-----------------------------------------------------------------------------
struct PhysicsMeshBuildParams_t
{
	bool m_bWeldVertices = true;
	float m_flWeldTolerance = -1.0f;	// 1/32 when negative
	float m_flSimplifyError = 0.0f;		// simplifies when greater than 0
	// AMNOTE: Target of the simplification, which 0 turns off
	int m_nSimplifyTarget = -1;
};

//-----------------------------------------------------------------------------
// A triangle list over vertices of any layout that starts with the position
//-----------------------------------------------------------------------------
struct PhysicsMeshSource_t
{
	const float *m_pVertices;
	// AMNOTE: Not read by CreateHull and CreateMesh
	void *m_unk101;
	const int *m_pIndices;
	int m_nVertexCount;
	int m_nVertexStride;	// in floats
	// AMNOTE: Not read by CreateHull and CreateMesh
	int m_unk201;
	int m_nIndexCount;
};

// AMNOTE: Incomplete class: the declarations stop at the surface property controller
abstract_class IVPhysics2 : public IAppSystem
{
public:
	virtual ~IVPhysics2() {}

	// AMNOTE: Creates a physics world and adds it to the interface's list
	virtual void *unk001( uint32 nUnk ) = 0;
	// AMNOTE: Removes a world from the list
	virtual void unk002( void *pWorld ) = 0;
	// AMNOTE: The number of worlds in the list
	virtual int unk003() = 0;
	// AMNOTE: The world at nIndex
	virtual void *unk004( int nIndex ) = 0;
	// AMNOTE: Arguments not read
	virtual void unk005() = 0;
	// AMNOTE: Arguments not read
	virtual void unk006() = 0;
	// AMNOTE: Arguments not read
	virtual void unk007() = 0;
	// AMNOTE: unk008 and unk010 read, unk009 and unk011 write one of two global flags
	virtual bool unk008() = 0;
	virtual void unk009( bool bValue ) = 0;
	virtual bool unk010() = 0;
	virtual void unk011( bool bValue ) = 0;

	// The surface properties, loaded by Init
	virtual IPhysSurfacePropertyController *GetSurfacePropertyController() = 0;
};

#endif // IVPHYSICS2_H
