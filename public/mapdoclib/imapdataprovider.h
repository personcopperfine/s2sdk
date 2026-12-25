//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: The map as a map builder sees it: the node tree, the meshes and the entities of the map being compiled
//
//===========================================================================//

#ifndef IMAPDATAPROVIDER_H
#define IMAPDATAPROVIDER_H
#ifdef _WIN32
#pragma once
#endif

#include "color.h"
#include "mathlib/aabb.h"
#include "mathlib/mathlib.h"
#include "mathlib/transform.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/keyvalues3.h"
#include "tier0/utlbuffer.h"
#include "tier0/utlhashtable.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

class CMesh;
class IMapNodeDataProvider;
struct AuxiliaryFileDesc_t;
struct FgdClass_t;

enum HammerMeshPhysicsType_t : int
{
	HAMMER_MESH_PHYSICS_TYPE_NONE = 0,
	// Depends on the context, resolved to one of the following values before a builder gets it
	HAMMER_MESH_PHYSICS_TYPE_DEFAULT,
	// One hull around the entire mesh
	HAMMER_MESH_PHYSICS_TYPE_CONVEX_SINGLE,
	// One hull for each connected group of faces
	HAMMER_MESH_PHYSICS_TYPE_CONVEX_MULTI,
	// A physics mesh
	HAMMER_MESH_PHYSICS_TYPE_MESH,
};

enum DisableShadows_t : uint8
{
	DISABLE_SHADOWS_NONE = 0,
	DISABLE_SHADOWS_ALL,
	// Casts only realtime shadows
	DISABLE_SHADOWS_BAKED,
	// Casts only baked shadows
	DISABLE_SHADOWS_REALTIME,
};

// AMNOTE: The path of ids that identifies a node through the instances it is in; the ids after the first six are in m_unk003
struct MapNodeIdPath_t
{
	// AMNOTE: The number of ids in m_unk002
	int m_unk001;
	int m_unk002[6];
	CUtlVector< int > m_unk003;
};

//-----------------------------------------------------------------------------
// A mesh of a map node, filled by IMapNodeDataProvider::GetMeshes
//-----------------------------------------------------------------------------
struct HammerMeshData_t
{
	// AMNOTE: Ready made meshes, only terrain has one. The caller takes them over and deletes them
	CUtlVector< CMesh * > m_Meshes;
	// AMNOTE: A CDmeMesh serialized with the encoding "binary" and the format "dmx"; empty when there is none.
	// The collision settings below are also attributes of its root
	CUtlBuffer m_MeshBuffer;

	// AMNOTE: -1 when not set
	int m_unk101;
	float m_flFadeMinDist;
	float m_flFadeMaxDist;
	int m_unk201;
	DisableShadows_t m_nDisableShadows;
	bool m_unk301;
	bool m_bVisExclude;
	bool m_unk401;
	bool m_bRenderWithDynamic;
	bool m_bRenderToCubemaps;
	bool m_bEmissiveLightingEnabled;
	int m_unk501;
	int m_unk502;
	float m_flEmissiveLightingBoost;
	bool m_bBakeLighting;
	// AMNOTE: Set for terrain
	bool m_unk601;
	bool m_bLightingDummy;
	bool m_bBakeLightDoubleSided;
	bool m_bKeepVertices;
	bool m_unk701[3];
	float m_unk702;
	// AMNOTE: -1 when not set
	int m_unk703;

	HammerMeshPhysicsType_t m_PhysicsType;
	// Squared; 0 leaves the mesh as it is
	float m_flPhysicsSimplificationError;
	// AMNOTE: The "surface_properties" key of a path, empty for other nodes
	CUtlString m_SurfaceProperties;
	CUtlString m_PhysicsCollisionProperty;
	CUtlString m_PhysicsGroup;
	CUtlString m_PhysicsInteractsAs;
	CUtlString m_PhysicsInteractsWith;
	CUtlVector< CUtlString > m_PhysicsIncludedDetailLayers;
	CUtlVector< CUtlString > m_PhysicsMissingDetailLayers;
};

// Vertex data painted onto a draw call of a prop's model
struct MapPropVertexData_t
{
	struct Stream_t
	{
		CUtlString m_Name;
		// AMNOTE: The element type is not known
		CUtlVector< uint32 > m_unk101;
	};

	int m_unk001;
	int m_unk002;
	CUtlString m_MaterialName;
	CUtlVector< Stream_t > m_Streams;
};

// The material a draw call of a prop's model uses instead of its own
struct MapPropMaterialOverride_t
{
	// AMNOTE: Likely the indices of the mesh and of its draw call
	int m_unk001;
	int m_unk002;
	CUtlString m_MaterialName;
	// AMNOTE: Set to 1 1 1, likely a tint
	Vector m_unk101;
};

// The pose of a prop with a posable skeleton
struct MapPropPose_t
{
	struct Bone_t
	{
		// The scale is in the fourth component of the position
		CTransform m_Transform;
		CUtlString m_Name;
	};

	// Bone name hash to index into m_Bones
	CUtlHashtable< uint32, int > m_BoneIndices;
	CUtlVector< Bone_t > m_Bones;
};

// The lattice that deforms the nodes under a deformer node
// AMNOTE: Has no effect unless all components of m_vecSize are non-zero and those of m_nDivisions positive
struct MapLattice_t
{
	CTransform m_Transform;
	Vector m_vecSize;
	int m_nDivisions[3];
	int m_unk101;
	CUtlVector< Vector > m_unk102;
	CUtlVector< Vector > m_unk103;
	bool m_unk104;
};

//-----------------------------------------------------------------------------
// An entity or a prop of a smart prop, filled by IMapNodeDataProvider::GetProps
//-----------------------------------------------------------------------------
struct MapPropData_t
{
	// The index in the vector it was added to
	int m_nIndex;
	char m_szClassname[260];
	// Empty when the entity has no model
	char m_szModelName[260];
	// World space
	Vector m_Origin;
	QAngle m_Angles;
	Vector m_Scales;
	// AMNOTE: The mesh groups the "model_state" key selects, 0 without that key
	uint64 m_nMeshGroupMask;
	CUtlVector< MapPropVertexData_t > m_VertexData;
	CUtlVector< MapPropMaterialOverride_t > m_MaterialOverrides;
	MapPropPose_t m_Pose;
	// The entity's key values
	KeyValues3 m_KeyValues;
	MapLattice_t m_Lattice;
};

// What a name is compared with in IMapNodeDataProvider::MatchesName and IMapDataProvider::FindEntities
enum MapEntityNameMatch_t : int
{
	MAP_ENTITY_NAME_MATCH_TARGETNAME = ( 1 << 0 ),
	MAP_ENTITY_NAME_MATCH_CLASSNAME = ( 1 << 1 ),
	// The FGD class and its base classes
	MAP_ENTITY_NAME_MATCH_BASE_CLASS = ( 1 << 2 ),
};

//-----------------------------------------------------------------------------
// A node of the map. Implemented by the map document library, one for each CMapNode.
// AMNOTE: The entity functions return false or the default value for a node that is no entity
//-----------------------------------------------------------------------------
abstract_class IMapNodeDataProvider
{
public:
	virtual int GetNodeID() = 0;
	virtual const MapNodeIdPath_t *GetNodeIDPath() = 0;
	virtual int GetChildCount() = 0;
	// NULL for a child that is left out of the compile
	virtual IMapNodeDataProvider *GetChild( int nIndex ) = 0;
	virtual IMapNodeDataProvider *GetParent() = 0;

	// AMNOTE: The origin, angles and scales of the node, each returned and as an out argument
	virtual Vector unk101() = 0;
	virtual void unk102( Vector &vecOrigin ) = 0;
	virtual QAngle unk103() = 0;
	virtual void unk104( QAngle &angAngles ) = 0;
	virtual Vector unk105() = 0;
	virtual void unk106( Vector &vecScales ) = 0;

	virtual matrix3x4_t GetWorldTransform() = 0;
	// The origin of the entity GetLightingOriginName names, in the node's space when bLocal is set; FLT_MAX without one
	virtual Vector GetLightingOrigin( bool bLocal ) = 0;
	virtual const char *GetLightingOriginName() = 0;
	virtual Color GetTintColor() = 0;
	// The lattice of the deformer the node is under, or NULL
	virtual const MapLattice_t *GetLattice() = 0;
	virtual const char *GetName() = 0;

	// The entity's FGD class, or NULL
	virtual FgdClass_t *unk201() = 0;
	// NULL for a node that is no entity
	virtual const char *GetClassname() = 0;
	// With NULL: whether the entity has an FGD class at all
	virtual bool IsClass( const char *pszClassname ) = 0;
	// The pattern may have wildcards
	virtual bool MatchesName( const char *pszPattern, MapEntityNameMatch_t nMatch ) = 0;
	virtual bool MatchesClassname( const char *pszPattern ) = 0;
	virtual bool MatchesBaseClass( const char *pszPattern ) = 0;
	virtual bool MatchesTargetname( const char *pszPattern ) = 0;

	// AMNOTE: The bool, vector and color functions return their default only for a node that is no entity; for a missing key
	// they return false, zero or white
	virtual const char *GetKeyValueString( const char *pszKey, const char *pszDefault ) = 0;
	virtual int GetKeyValueInt( const char *pszKey, int nDefault ) = 0;
	virtual bool GetKeyValueBool( const char *pszKey, bool bDefault ) = 0;
	virtual float GetKeyValueFloat( const char *pszKey, float flDefault ) = 0;
	virtual Vector2D GetKeyValueVector2D( const char *pszKey, const Vector2D &vecDefault ) = 0;
	virtual Vector GetKeyValueVector( const char *pszKey, const Vector &vecDefault ) = 0;
	// Converts a color key to a vector
	virtual Vector GetKeyValueColorVector( const char *pszKey, const Vector &vecDefault ) = 0;
	virtual Color GetKeyValueColor( const char *pszKey, const Color &colorDefault ) = 0;
	// AMNOTE: The same code as GetKeyValueVector, so the return type may be Vector as well
	virtual QAngle GetKeyValueQAngle( const char *pszKey, const QAngle &angDefault ) = 0;
	virtual int GetSpawnFlags() = 0;
	// pszName is the flag's name in the FGD class
	virtual bool HasSpawnFlag( const char *pszName ) = 0;

	// AMNOTE: Fills the light description at pLight from a light entity, returns false when the entity is no light
	virtual bool unk301( void *pLight, const void *pUnk ) = 0;

	// The name of an entry of scripts/collision_properties.txt; it and the following are "" when not set
	virtual const char *GetPhysicsCollisionProperty() = 0;
	// The collision group and the interaction layers to use instead of or in addition to those of the material
	virtual const char *GetPhysicsGroup() = 0;
	virtual const char *GetPhysicsInteractsAs() = 0;
	virtual const char *GetPhysicsInteractsWith() = 0;
	virtual const char *GetPhysicsInteractsExclude() = 0;
	// Both are left as they are when the node sets neither
	virtual void GetPhysicsDetailLayers( CUtlVector< CUtlString > *pIncluded, CUtlVector< CUtlString > *pMissing ) = 0;
	// Squared; 0 leaves the mesh as it is
	virtual float GetPhysicsSimplificationError() = 0;
	virtual HammerMeshPhysicsType_t GetPhysicsType() = 0;

	// AMNOTE: 1 for an entity of a solid class or with a mesh tied to it, 2 when only the physics of its solid class belongs to
	// the entity (the FGD key render_as_world_but_physics_as_entity), 0 for every other node
	virtual int unk401() = 0;
	// AMNOTE: Appends the node's own meshes, returns false without any. nMode 1 gets the meshes for the physics;
	// 0 and 2 likely get
	// render meshes. nSpace 0 transforms the vertices to world space, any other value leaves them in the node's space
	virtual bool GetMeshes( int nMode, int nSpace, CUtlVector< HammerMeshData_t > *pMeshes ) = 0;
	// AMNOTE: Appends the world space meshes of the nodes below this one, as a struct made from HammerMeshData_t
	virtual void unk501( int nMode, void *pMeshes ) = 0;
	virtual bool unk502( void * ) = 0;
	// Appends the node's entity, whether it has a model or not, or the props of a smart prop. The caller deletes them
	virtual void GetProps( CUtlVector< MapPropData_t * > *pProps ) = 0;
	// AMNOTE: Replaces the contents with the detail props of the map, elements of 56 bytes; only the map world does it
	virtual void unk601( void *pDetailProps ) = 0;
	// AMNOTE: Fills the description an entity lump entry is made from (class, key values, connections); false when its FGD class is
	// editor_only
	virtual bool unk602( void *pEntity ) = 0;
	virtual void unk603( void * ) = 0;
	virtual void unk604( CUtlVector< CUtlString > * ) = 0;
	// AMNOTE: Replaces the contents with the names of the materials of a mesh, likely
	virtual void unk605( CUtlVector< CUtlString > * ) = 0;
	// AMNOTE: The entity lump the node's entities go into (create_entity_template_lumps of its FGD class), when it has its own
	virtual bool unk606( CUtlString *pName ) = 0;
	// AMNOTE: Always false and an empty name in the node classes known
	virtual bool unk607( CUtlString *pName ) = 0;
	// AMNOTE: Always false in the node classes known
	virtual bool unk608() = 0;
	// AMNOTE: Sets a flag of the map document; the world builder sets it before it walks the nodes and clears it afterwards
	virtual void unk609( bool ) = 0;
	// Appends the files the node hands to the build, a particle snapshot for example; bSkip appends nothing
	virtual void SerializeAuxiliaryDataFiles( const CUtlString *pMapPath, CUtlVector< AuxiliaryFileDesc_t > *pFiles, bool bSkip ) = 0;
	virtual bool unk701( void * ) = 0;
	virtual bool unk702( void * ) = 0;
	// AMNOTE: Collects what is inside bounds: the node and those below it
	virtual void unk703( const AABB_t *pBounds, uint32 nFlags, void *, void *, void *, void * ) = 0;
	virtual AABB_t GetBounds() = 0;
	// AMNOTE: Always true
	virtual bool unk801() = 0;
};

//-----------------------------------------------------------------------------
// The map being compiled. IMapBuilderContext::unk002 returns it
//-----------------------------------------------------------------------------
abstract_class IMapDataProvider
{
public:
	// The root of the node tree
	virtual IMapNodeDataProvider *GetWorldNode() = 0;
	// Appends the entities whose names match; nMatch is a combination of MapEntityNameMatch_t
	virtual void FindEntities( const char *pszPattern, CUtlVector< IMapNodeDataProvider * > *pEntities, int nMatch ) = 0;
	virtual void FindEntitiesByClassname( const char *pszPattern, CUtlVector< IMapNodeDataProvider * > *pEntities ) = 0;
	// With pszValue NULL: every entity that has the key
	virtual void FindEntitiesByKeyValue( CUtlVector< IMapNodeDataProvider * > *pEntities, const char *pszKey, const char *pszValue ) = 0;
	virtual AABB_t GetBounds() = 0;
	// AMNOTE: IMapNodeDataProvider::unk703 for the world node
	virtual void unk001( const AABB_t *pBounds, uint32 nFlags, void *, void *, void *, void * ) = 0;
	// Appends the nodes that touch the bounds
	virtual void FindNodesInBounds( const AABB_t *pBounds, CUtlVector< IMapNodeDataProvider * > *pNodes ) = 0;
	// AMNOTE: Traces a ray against the map; returns false without a hit. The out arguments may be NULL
	virtual bool unk101( const Vector *pStart, const Vector *pDirection, float flDistance, void *pUnk, Vector *pHit, Vector *pNormal, void **ppUnk ) = 0;
	// AMNOTE: Adds the map's lights to pOut, under "lights"
	virtual bool unk102( KeyValues3 *pOut ) = 0;
	// AMNOTE: Always true
	virtual bool unk103() = 0;
};

#endif // IMAPDATAPROVIDER_H
