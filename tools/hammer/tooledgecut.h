//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's edge cut tool, which cuts new edges into meshes along a path of clicked points or a loop across an
// edge ring
//
//===========================================================================//

#ifndef TOOLEDGECUT_H
#define TOOLEDGECUT_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapmesh.h"
#include "tier0/platform.h"

class CToolEdgeCut;

// AMNOTE: The undoable state of a CToolEdgeCut: the pending path and the mode flags
class CEdgeCutToolState : public IUndoable
{
public:
	// AMNOTE: unk001, unk002 and unk003 are the class's own; the others have the bodies CBaseUndoable gives them
	virtual IUndoable *unk001() override;
	// AMNOTE: Copies the path, the cut mode and the two uniform offset flags, not m_unk115, and refreshes the tool's panel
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
	// AMNOTE: The tool the state belongs to, NULL in a snapshot
	CToolEdgeCut *m_pTool;
	// AMNOTE: A CUtlVector of the pending path's 96-byte points, each laid out like CToolEdgeCut::m_unk024
	uint64 m_unk111[3];
	// AMNOTE: The cut mode: 0 a path of points, 1 a loop across the edge ring under the pointer
	int m_unk112;
	// AMNOTE: m_unk113 and m_unk114 are the loop cut's "Uniform Offset" and "Flip Uniform Offset"
	bool m_unk113;
	bool m_unk114;
	// AMNOTE: "Selection only": cuts are allowed only on selected faces
	bool m_unk115;
};

// AMNOTE: Incomplete class, the panel and the hover candidate are not declared in detail. The edge cut tool: the edge,
// face and vertex selection tools start it; moving the pointer computes the cut candidate, a click adds it to the path or
// places a loop cut, and PlaceCut, Finish, Apply or leaving the tool cut the path into the meshes
class CToolEdgeCut : public CBaseTool
{
public:
	virtual ~CToolEdgeCut();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Attaches the tool to the session's document and creates the panel m_unk022
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Destroys the panel
	virtual void unk012( CHammerEditorSession *pSession ) override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Drops the candidate and the path and refreshes the panel
	virtual void unk0113() override;
	// AMNOTE: Takes the highlight off m_unk023; in the point mode cuts the pending path; drops the candidate and the path
	virtual void unk0115() override;
	// AMNOTE: Cuts the pending path, if there is one, and switches to the tool manager's return tool
	virtual void unk0126() override;
	// AMNOTE: Computes the cut candidate under the pointer into m_unk024 (and m_unk025 for a loop) and highlights its mesh
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the path, the candidate and the loop
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: The pick radius in pixels around the pointer, 8
	int m_unk021;
	// AMNOTE: The panel, a CQToolEdgeCutUI
	QWidget *m_unk022;
	// AMNOTE: The mesh the candidate is on, highlighted
	CMapMesh *m_unk023;
	// AMNOTE: The cut candidate under the pointer, a 96-byte path point: an int that is -1 while there is none, three
	// Vectors (the third, at byte 28, the position), the mesh at byte 40 and three 16-byte element references
	uint64 m_unk024[12];
	// AMNOTE: A CUtlVector, the path of a loop cut through the candidate
	uint64 m_unk025[3];
	// AMNOTE: The live state, the one undo records
	CEdgeCutToolState m_unk026;
	// AMNOTE: Set when a click begins on a valid candidate, cleared when a point is added or the cut is dropped
	bool m_unk027;
};

#endif // TOOLEDGECUT_H
