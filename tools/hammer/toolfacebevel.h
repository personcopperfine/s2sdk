//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's face bevel tool, which extrudes and insets the selected faces of mesh nodes with a live preview
//
//===========================================================================//

#ifndef TOOLFACEBEVEL_H
#define TOOLFACEBEVEL_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapmesh.h"
#include "mathlib/vector2d.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapView;
class CToolFaceBevel;

// AMNOTE: Enumerator names follow the bind commands that pass them; the prefix is in no binary
enum FaceBevelAdjustMode_t
{
	// AMNOTE: No drag is running
	FACE_BEVEL_ADJUST_NONE = 0,
	FACE_BEVEL_ADJUST_EXTRUDE,
	FACE_BEVEL_ADJUST_INSET,
};

// AMNOTE: The undoable state of a CToolFaceBevel: the extrude and inset distances and the faces they apply to
class CToolFaceBevelState : public CBaseUndoable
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
	virtual ~CToolFaceBevelState();

public:
	// AMNOTE: The tool the state belongs to, NULL in a snapshot; restoring a snapshot into it extrudes each preview mesh
	// again with the restored parameters
	CToolFaceBevel *m_pTool;
	// AMNOTE: The extrude distance, 0 when the tool is activated
	float m_unk121;
	// AMNOTE: The step of a drag and of a slider position: the grid size when the tool is activated and whenever the grid
	// size changes, 8 at first
	float m_unk122;
	// AMNOTE: The inset distance, 0 when the tool is activated
	float m_unk123;
	// AMNOTE: The panel's "Each Face": each face is extruded and inset on its own instead of the faces as one region
	bool m_unk124;
	// AMNOTE: The meshes with selected faces, taken from the face selection set when the tool is enabled
	CUtlVector< CMapMesh * > m_unk125;
	// AMNOTE: A CUtlVector with one entry per mesh of m_unk125: a CUtlVector of its selected faces, 16 bytes each
	uint64 m_unk126[3];
};

// AMNOTE: Incomplete class, the event bindings, the panel and the per-mesh work objects are not declared in detail. The
// face bevel tool: the face selection tool starts it on the selected faces; it extrudes and insets a preview copy of the
// changed faces of each mesh, the drag commands, ToggleEachFace and the panel change the parameters, and the switch back
// to the previous tool applies them to the meshes themselves
class CToolFaceBevel : public CBaseTool
{
public:
	virtual ~CToolFaceBevel();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Attaches the tool to the session's document and creates the panel m_unk023
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Destroys the panel
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: False, with a message, when the active selection set is not the face set or is empty
	virtual bool unk014() override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Takes the selected faces and builds the previews, refreshes the panel, empties the face selection set and
	// listens to the grid size and the snapping
	virtual void unk0113() override;
	// AMNOTE: Unless forced: opens the undo operation "Activate Bevel Tool" and records the tool manager's state. Empties
	// m_unk022's mesh and face lists, sets both distances to 0 and the step to the grid size
	virtual void unk0114( int nUnk ) override;
	// AMNOTE: Stops listening and drops the previews, showing the meshes again
	virtual void unk0115() override;
	// AMNOTE: Unless forced: opens the undo operation "Drop Bevel Tool", records the tool manager's state and m_unk022,
	// applies the parameters to the meshes themselves and selects the new faces
	virtual void unk0116( int nUnk ) override;
	// AMNOTE: Switches to the tool manager's return tool
	virtual void unk0126() override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the previews, and the slider of a running drag in its view
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolFaceBevel >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The live state, the one undo records
	CToolFaceBevelState m_unk022;
	// AMNOTE: The panel, a CQToolFaceBevelUI
	QWidget *m_unk023;
	// AMNOTE: One 27344-byte work object per mesh: the mesh, the preview copies of its changed and unchanged faces, two
	// polygon mesh snapshots, the faces to extrude and the faces the extrusion made
	CUtlVector< void * > m_unk024;
	// AMNOTE: The view of the running drag
	CMapView *m_unk025;
	// AMNOTE: What the running drag changes
	FaceBevelAdjustMode_t m_unk026;
	// AMNOTE: The pointer in the view widget's pixels when the drag began, after it was moved onto the slider
	Vector2D m_unk027;
	// AMNOTE: m_unk028 and m_unk029 are the pointer x of the slider's ends: the value runs from minus to plus the panel's
	// step count times m_unk022's step between them
	float m_unk028;
	float m_unk029;
	// AMNOTE: m_unk0210 and m_unk0211 are the lowest and the highest value of the drag; nothing reads them
	float m_unk0210;
	float m_unk0211;
};

#endif // TOOLFACEBEVEL_H
