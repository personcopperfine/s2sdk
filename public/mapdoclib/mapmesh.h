//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Meshes of a Hammer map document
//
//===========================================================================//

#ifndef MAPMESH_H
#define MAPMESH_H
#ifdef _WIN32
#pragma once
#endif

#include "mapdoclib/mapnode.h"
#include "tier0/platform.h"

abstract_class IHammerMeshChangeListener
{
public:
	virtual void unk001() = 0;
	virtual void unk002( void * ) = 0;
	virtual void unk003() = 0;
};

// AMNOTE: The polygon mesh's edit scope: a stack object a caller wraps around a direct call of a polygon mesh
// function (the CMapMesh functions open their own). Init(scope, name, keepOriginalFaces, trackChanges), BeginEdit(poly,
// scope), the call, EndEdit(poly, scope), Destroy(scope); EndEdit rebuilds the render data and tells the mesh's change
// listener what changed
struct CMeshEditScope
{
	// AMNOTE: The name, copied by Init; it only labels the edit
	char m_unk001[64];
	// AMNOTE: trackChanges: BeginEdit snapshots the element counters and EndEdit compares them
	bool m_unk002;
	// AMNOTE: The change flags EndEdit sets (+0x44), the counters (+0x48) and three tables Destroy frees (+0x68, +0x88, +0xA8)
	uint8 m_unk003[127];
	// AMNOTE: keepOriginalFaces: the first change of a face stores its original data in the record at +0xC8
	bool m_unk004;
	uint8 m_unk005[7];
	void *m_unk006;
	// AMNOTE: The mode (2 for the preview-style edits)
	int m_unk007;
	uint8 m_unk008[4];
};

// AMNOTE: Incomplete class. Holds the polygon mesh by value
class CMapMeshBase : public CMapNode
{
public:
	virtual void unk041( bool ) = 0;
	virtual bool unk042() = 0;
	virtual bool unk043() = 0;
	virtual MapNodeUnk8_t unk044() = 0;
	virtual int unk045() = 0;

public:
	uint8 m_unk041[14088];
};

// AMNOTE: Aligned to 16 bytes: an object takes 0x3C40 bytes while the members end at +0x3C38, which is where a
// derived class places its next base (CMapStaticOverlay)
class ALIGN16 CMapMesh : public CMapMeshBase, public IHammerMeshChangeListener
{
public:
	virtual void unk051( void *, bool, void *, void *, void *, void *, void * ) = 0;
	virtual int unk052() = 0;
	virtual bool unk053( void *, int, bool ) = 0;
	virtual void unk054( void *, bool, int ) = 0;
	virtual void unk055( void * ) = 0;
	virtual void unk056() = 0;

public:
	uint8 m_unk051[144];
} ALIGN16_POST;

#endif // MAPMESH_H
