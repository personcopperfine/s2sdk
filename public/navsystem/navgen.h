//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: Input and output of the navigation mesh generation.
//
//===========================================================================//

#ifndef NAVGEN_H
#define NAVGEN_H
#ifdef _WIN32
#pragma once
#endif

#include "mathlib/aabb.h"
#include "mathlib/mathlib.h"
#include "mathlib/vector.h"
#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

class CKV3Arena;
class CNavMesh;
class CNavSpace;
class IVPhysics2World;

// The generator works on double precision vertices
class VecDouble3
{
public:
	double x, y, z;
};

//-----------------------------------------------------------------------------
// The generation settings, taken from the "NavSystem" block of gameinfo.gi or from the map's nav settings
//-----------------------------------------------------------------------------
class CNavGenParams
{
public:
	// One hull the mesh is generated for. AMNOTE: Holds the values of the schema class CNavHullVData in another order
	struct HullParams_t
	{
		bool m_bAgentEnabled;
		float m_flAgentRadius;
		int m_nAgentBorderErosion;
		float m_flAgentHeight;
		bool m_bAgentShortHeightEnabled;
		float m_flAgentShortHeight;
		bool m_bAgentCrawlEnabled;
		float m_flAgentCrawlHeight;
		float m_flAgentMaxClimb;
		int m_nAgentMaxSlope;
		float m_flAgentMaxJumpDownDist;
		float m_flAgentMaxJumpHorizDistBase;
		float m_flAgentMaxJumpUpDist;
		bool m_bFlowMapGenerationEnabled;
		float m_flFlowMapNodeMaxRadius;
		// AMNOTE: Likely the name of the hull
		CUtlString m_unk101;
	};

	// The project's defaults are used instead of the values below
	bool m_bUseProjectDefaults;
	float m_flTileSize;
	float m_flCellSize;
	float m_flCellHeight;
	int m_nRegionMinSize;
	int m_nRegionMergeSize;
	float m_flDetailSampleDistance;
	float m_flDetailSampleMaxError;
	int m_nEdgeMaxLen;
	float m_flEdgeMaxError;
	int m_nVertsPerPoly;
	float m_flSmallAreaOnEdgeRemovalSize;
	// Entry of scripts/nav_hulls_presets.vdata. AMNOTE: When it is not empty, only the hulls, both strings and both bools
	// at the end are taken from these settings, the other values from the project's defaults
	CUtlString m_AgentHullPreset;
	// Hulls file used instead of scripts/nav_hulls.vdata and the preset. AMNOTE: Ignored with the project's defaults
	CUtlString m_AgentHullsVDataOverride;
	CUtlVector< HullParams_t > m_HullParams;
	// AMNOTE: Islands and small areas on edges are kept when it is set, the resource compiler always clears it
	bool m_unk101;
	bool m_unk102;
};

// Name and value of a property a markup volume refers to
struct NavGenMarkupProperty_t
{
	char m_szName[64];		// "NavGen"
	// "NONAV", "NONAVNONSOLID", "NONAVSPACE", "AVOID", "WALKABLESEED" and "NAV_GEN_PROJ" are the ones the generator
	// compares with
	char m_szValue[64];
};

// Volume the generator treats specially, an oriented box
struct NavGenMarkup_t
{
	AABB_t m_LocalBounds;
	matrix3x4_t m_Transform;
	int m_nProperty;		// index into the input's properties, -1 for none
	// Only markups that have it cleared are kept in the mesh and its file
	bool m_bGenerationOnly;
};

struct NavGenLadder_t
{
	Vector m_vTop;
	Vector m_vBottom;
	Vector m_vNormal;
	float m_flWidth;
};

//-----------------------------------------------------------------------------
// Volume whose polygons are generated for a gravity other than straight down. The input owns them and deletes them.
//-----------------------------------------------------------------------------
abstract_class CNavGenNonZUpVolume
{
public:
	virtual bool Contains( const Vector &vPosition ) const
	{
		return vPosition.x >= m_WorldBounds.m_vMinBounds.x && vPosition.x <= m_WorldBounds.m_vMaxBounds.x &&
			vPosition.y >= m_WorldBounds.m_vMinBounds.y && vPosition.y <= m_WorldBounds.m_vMaxBounds.y &&
			vPosition.z >= m_WorldBounds.m_vMinBounds.z && vPosition.z <= m_WorldBounds.m_vMaxBounds.z;
	}

	// The direction gravity has at the position
	virtual Vector GetDownDirection( const Vector &vPosition ) const = 0;
	virtual ~CNavGenNonZUpVolume() {}

public:
	AABB_t m_LocalBounds;
	matrix3x4_t m_Transform;
	int m_unk001;
	AABB_t m_WorldBounds;
};

// Where the space for flying agents is generated, nothing is when there are no seeds
struct NavGenSpaceInput_t
{
	CUtlVector< Vector > m_Seeds;
	CUtlVector< Vector > m_AirNodes;
	CUtlVector< Vector > m_Hints;
	float m_flHullHalfSize;		// 15 by default
};

class CNavGenInput
{
public:
	// AMNOTE: Bounds the oriented mesh generation is clipped to for debugging, inverted when unused
	AABB_t m_OrientedDebugGenClip;
	// AMNOTE: Bounds the oriented mesh debug drawing is clipped to, inverted when unused
	AABB_t m_OrientedDebugRenderClip;
	CUtlVector< NavGenMarkupProperty_t > m_MarkupProperties;
	// AMNOTE: Never filled by the resource compiler, the type of its elements is unknown
	CUtlVector< uint8 > m_unk101;
	CUtlVector< NavGenLadder_t > m_Ladders;
	// Positions that keep the polygons connected to them from being removed as islands
	CUtlVector< Vector > m_WalkableSeeds;
	CUtlVector< NavGenMarkup_t > m_Markups;
	CUtlVector< CNavGenNonZUpVolume * > m_NonZUpVolumes;
	CUtlVector< AABB_t > m_LinkAreas;
	NavGenSpaceInput_t m_Space;
	bool m_bOrientedMesh;
	CNavGenParams m_Params;
	// AMNOTE: Index of the hull being generated, written during the generation although the input is passed as const
	uint8 m_nCurrentHull;
	// Only geometry inside is used, all of it when the bounds are inverted
	AABB_t m_Bounds;
};

// A part of the map that moves, with physics of its own
struct NavGenMovableMesh_t
{
	// AMNOTE: Both lists together identify the movable mesh
	CUtlVectorFixed< int, 7 > m_unk001;
	CUtlVector< int > m_unk002;
	matrix3x4_t m_Transform;
	bool m_bGravityFollowsRotation;
};

struct NavGenMovableMeshInput_t
{
	const IVPhysics2World *m_pWorld;
	NavGenMovableMesh_t m_Mesh;
};

//-----------------------------------------------------------------------------
// The polygons the generator hands to CNavMesh
//-----------------------------------------------------------------------------

struct NavGenVertexAttribute_t
{
	Vector m_vDown;			// only valid when gravity is not straight down
	bool m_bDefaultGravity;
};

struct NavGenVertexData_t
{
	CUtlVector< VecDouble3 > m_Positions;
	// Empty when gravity is straight down for every vertex, otherwise one per position
	CUtlVector< NavGenVertexAttribute_t > m_Attributes;
};

// Two polygons whose edges overlap, stored by each of the two with itself first
struct NavGenConnection_t
{
	struct Overlap_t
	{
		double m_flWidth;
		double m_flStart;	// distance from the edge's first vertex
		VecDouble3 m_vCenter;
	};

	int m_nPoly;
	int m_nEdge;
	int m_nOtherPoly;
	int m_nOtherEdge;
	Overlap_t m_Overlap;
	Overlap_t m_OtherOverlap;
	// One can only get from the other polygon to this one, set on the way back of a one-way jump
	bool m_bIncomingOnly;
};

struct NavGenPolyConnections_t
{
	typedef CUtlVectorFixedGrowable< int, 8 > IndexList_t;

	CUtlVectorFixedGrowable< NavGenConnection_t, 8 > m_Connections;
	// Indices into the connections: first those that belong to no edge (edge -1), then those of each edge
	IndexList_t m_EdgeConnections[6];
};

class CNavGenPoly
{
public:
	enum
	{
		MAX_VERTICES = 5,
	};

	int m_nVertexCount;
	int m_nMovableMesh;		// -1 for the static world
	// AMNOTE: Mark the processing stages use
	bool m_unk101;
	double m_unk102[6];
	// The height of the hull that fits: 0 for full, 1 for short, 2 for crawl
	uint8 m_nHeightType;
	// AMNOTE: (1 << 3) is set for polygons generated by a gravity projection, (1 << 4) is unknown
	uint32 m_nFlags;
	VecDouble3 m_vNormal;
	uint16 m_nMaxVertices;		// MAX_VERTICES
	uint8 m_nHull;
	// AMNOTE: Index of the markup it was projected by, or the number of markups plus the index of the volume; -1 for none
	int m_nProjection;
	int m_Vertices[MAX_VERTICES];
	// Allocated and owned by the generator
	NavGenPolyConnections_t *m_pConnections;
};

// Indices of the polygons a ladder leads to, -1 for none
struct NavGenLadderConnections_t
{
	int m_TopPolys[4];
	int m_BottomPolys[3];
};

//-----------------------------------------------------------------------------
// The result
//-----------------------------------------------------------------------------

// The polygons after a stage of the generation
struct NavGenRecastDebugStage_t
{
	struct Poly_t
	{
		int m_nVertexCount;	// 0 when the polygon had more than four
		int m_Vertices[4];
		VecDouble3 m_vNormal;
		bool m_bMovable;
		uint8 m_nHeightType;
	};

	CUtlString m_sName;
	CUtlVector< VecDouble3 > m_Vertices;
	CUtlVector< Poly_t > m_Polys;
};

// AMNOTE: The names of the block and the cell are not known. All their memory comes from g_pMemAlloc, the cells are deleted by the nav space

// A convex part of the space that is free to move in
struct NavGenSpaceBlock_t
{
	AABB_t m_Bounds;
	Vector *m_pVertices;
	int m_nVertices;
};

struct NavGenSpaceCell_t
{
	int m_nBlocks;
	// AMNOTE: The nodes of a tree the cell is split by, likely true for one that is split
	CUtlVector< bool > m_unk001;
	// The mean of the vertices of each block
	CUtlVector< Vector > m_BlockCenters;
	CUtlVector< NavGenSpaceBlock_t > m_Blocks;
};

// The space for flying agents, a grid of cells. Saved as the map's .navspace file
struct Space_t
{
	AABB_t m_Bounds;
	float m_flCellSize;
	int m_nCellsX;
	int m_nCellsY;
	int m_nCellsZ;
	// One for each cell of the grid: x, then y, then z
	CUtlVector< NavGenSpaceCell_t * > m_Cells;
};

class CNavGenOutput
{
public:
	// Created by the caller; the generator fills it
	CNavMesh *m_pNavMesh;
	// Filled when debug data is asked for, allocated by the caller
	CUtlVector< NavGenRecastDebugStage_t > *m_pDebugStages;
	CUtlVector< NavGenRecastDebugStage_t > *m_pRecastDebugStages;
	// AMNOTE: Allocated by the caller, empty with a cell size of -1; the generator fills it. Owned by the nav space below once that exists.
	Space_t *m_pSpace;
	// Allocated by the generator, null when no space was generated
	CNavSpace *m_pNavSpace;
	// The flow maps are written into its root, allocated by the caller
	CKV3Arena *m_pFlowMaps;
};

#endif // NAVGEN_H
