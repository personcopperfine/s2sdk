//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's bevel tool, which bevels the selected edges of mesh nodes with a live preview
//
//===========================================================================//

#ifndef TOOLBEVEL_H
#define TOOLBEVEL_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapmesh.h"
#include "mathlib/vector2d.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapView;
class CToolBevel;

// AMNOTE: Enumerator names follow the bind commands that pass them; the prefix is in no binary
enum BevelAdjustMode_t
{
	// AMNOTE: No drag is running
	BEVEL_ADJUST_NONE = 0,
	BEVEL_ADJUST_STEPS,
	BEVEL_ADJUST_WIDTH,
	BEVEL_ADJUST_SHAPE,
};

// AMNOTE: The undoable state of a CToolBevel: the bevel parameters and the edges they apply to
class CToolBevelState : public CBaseUndoable
{
public:
	// AMNOTE: unk001, unk002 and the destructor are the class's own; the others keep CBaseUndoable's default bodies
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
	virtual ~CToolBevelState();

public:
	// AMNOTE: The tool the state belongs to, NULL in a snapshot; restoring a snapshot into it restores each preview mesh
	// and bevels it again with the restored parameters
	CToolBevel *m_pTool;
	// AMNOTE: The width, at least 0.0625; the tool sets it to the grid size when it is not above 0 as it is activated
	float m_unk121;
	// AMNOTE: The shape of the profile, 0 to 1, 1 at first
	float m_unk122;
	// AMNOTE: The steps, 0 to 16, 1 at first; the bevel has twice as many segments, at least one
	int m_unk123;
	// AMNOTE: The panel's "Smooth Normals": the interior edges the bevel makes are given smooth normals
	bool m_unk124;
	// AMNOTE: The meshes with selected edges, taken from the edge selection set when the tool is enabled
	CUtlVector< CMapMesh * > m_unk125;
	// AMNOTE: A CUtlVector with one entry per mesh of m_unk125: a CUtlVector of its selected edges, 16 bytes each
	uint64 m_unk126[3];
};

// AMNOTE: Incomplete class, the event bindings, the panel and the per-mesh work objects are not declared in detail. The
// bevel tool: the edge selection tool starts it on the selected edges; it bevels a preview copy of the changed faces of
// each mesh, the drag commands and the panel change the parameters, and the switch back to the previous tool bevels the
// meshes themselves
class CToolBevel : public CBaseTool
{
public:
	virtual ~CToolBevel();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Attaches the tool to the session's document and creates the panel m_unk023
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Destroys the panel
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: False, with a message, when the active selection set is not the edge set, is empty or holds only open edges
	virtual bool unk014() override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Refreshes the panel, takes the selected closed edges and builds the previews, empties the edge selection set
	// and listens to the grid size and the snapping
	virtual void unk0113() override;
	// AMNOTE: Unless forced: opens the undo operation "Activate Bevel Tool" and records the tool manager's state. Empties
	// m_unk022's mesh and edge lists and sets the width to the grid size when it is not above 0
	virtual void unk0114( int nUnk ) override;
	// AMNOTE: Stops listening and drops the previews, showing the meshes again
	virtual void unk0115() override;
	// AMNOTE: Unless forced: opens the undo operation "Drop Bevel Tool", records the tool manager's state and m_unk022,
	// and bevels the meshes themselves
	virtual void unk0116( int nUnk ) override;
	// AMNOTE: Switches to the tool manager's return tool
	virtual void unk0126() override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the previews, and the slider of a running drag in its view
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolBevel >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The live state, the one undo records
	CToolBevelState m_unk022;
	// AMNOTE: The panel, a CQToolBevelUI
	QWidget *m_unk023;
	// AMNOTE: One 27360-byte work object per mesh: the mesh, the preview copies of its changed and unchanged faces, two
	// polygon mesh snapshots, the edges to bevel and the faces and edges the bevel made
	CUtlVector< void * > m_unk024;
	// AMNOTE: The view of the running drag
	CMapView *m_unk025;
	// AMNOTE: What the running drag changes
	BevelAdjustMode_t m_unk026;
	// AMNOTE: The pointer in the view widget's pixels when the drag began, after it was moved onto the slider
	Vector2D m_unk027;
	// AMNOTE: m_unk028 and m_unk029 are the pointer x of the slider's ends: the value is 0 to 1 between them
	float m_unk028;
	float m_unk029;
	// AMNOTE: m_unk0210 and m_unk0211 are the lowest and the highest value of the drag; nothing reads them
	float m_unk0210;
	float m_unk0211;
};

#endif // TOOLBEVEL_H
