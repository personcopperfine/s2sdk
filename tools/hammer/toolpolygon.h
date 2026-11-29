//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's polygon tool, which draws a flat polygon point by point and builds it as a new mesh
//
//===========================================================================//

#ifndef TOOLPOLYGON_H
#define TOOLPOLYGON_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "toolutils2/undohistory.h"
#include "mathlib/vector.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CToolPolygon;

// AMNOTE: The undoable state of a CToolPolygon: the points and their triangulation
class CUndoablePolygonData : public IUndoable
{
public:
	// AMNOTE: unk001, unk002 and unk003 are the class's own; the others have the bodies CBaseUndoable gives them
	virtual IUndoable *unk001() override;
	virtual void unk002( IUndoable *pSource ) override;
	virtual void unk003() override;
	virtual void unk004() override;
	virtual void unk005() override;
	virtual void unk006( bool bUnk ) override;
	virtual void unk007() override;
	virtual bool unk008() override;
	virtual void *unk009() override;
	virtual void unk0010( void *pUnk ) override;
	virtual int unk0011() override;
	virtual void unk0012() override;

public:
	// AMNOTE: The points in the order they were added, in world space
	CUtlVector< Vector > m_unk111;
	// AMNOTE: The number of points the triangulation m_unk113 was made for; the mesh is built from that many points
	int m_unk112;
	// AMNOTE: Three point indices per triangle, empty while the points do not triangulate
	CUtlVector< int > m_unk113;
	// AMNOTE: The triangulation used the flipped normal, so the mesh's face takes the points in reverse order
	bool m_unk114;
	// AMNOTE: The tool the state belongs to; a snapshot keeps it, and a restore redraws it
	CToolPolygon *m_pTool;
};

// AMNOTE: The polygon tool: each click adds a point, the first one on a surface in a 3D view aligns the document's
// work plane to it; committing builds the triangulated outline as a one-face mesh with the active material
class CToolPolygon : public CBaseTool
{
public:
	virtual ~CToolPolygon();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Redraws while the tool holds points
	virtual void unk0121() override;
	// AMNOTE: Builds the mesh and stays in the tool
	virtual void unk0126() override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the triangulation, the outline and the point the next click would add
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: The live state, the one undo records
	CUndoablePolygonData m_unk021;
	// AMNOTE: The first point aligned the document's work plane to the surface under it; building the mesh or dropping
	// the points restores the work plane saved before
	bool m_unk022;
};

#endif // TOOLPOLYGON_H
