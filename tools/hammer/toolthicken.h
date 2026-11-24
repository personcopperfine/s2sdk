//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's thicken tool, which extrudes the selected faces into a closed shell
//
//===========================================================================//

#ifndef TOOLTHICKEN_H
#define TOOLTHICKEN_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "toolutils2/undohistory.h"
#include "mathlib/vector2d.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapMesh;
class CMapView;
class CToolThicken;

// AMNOTE: What a drag of the thicken tool adjusts
enum ThickenAdjustMode_t
{
	THICKEN_ADJUST_MODE_NONE = 0,
	// AMNOTE: The thickness, the command AdjustThickness
	THICKEN_ADJUST_MODE_THICKNESS,
};

// AMNOTE: The undoable state of a CToolThicken: the thickness and the faces it thickens
class CToolThickenState : public CBaseUndoable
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
	virtual ~CToolThickenState();

public:
	// AMNOTE: The tool the state belongs to, NULL in a snapshot; restoring a snapshot into it thickens the previews again
	// and refreshes the panel
	CToolThicken *m_pTool;
	// AMNOTE: The thickness; the grid size (or 1) when the tool becomes active with snapping on, else 0.25
	float m_unk121;
	// AMNOTE: The shell grows both ways from the faces by half the thickness; the panel's "From Center" check box
	bool m_unk122;
	// AMNOTE: The meshes of the face selection, taken when the tool is enabled while this is empty, emptied when the tool
	// becomes active and when it is left
	CUtlVector< CMapMesh * > m_unk123;
	// AMNOTE: A CUtlVector with one entry per mesh of m_unk123, a CUtlVector of its selected faces (16-byte items)
	uint64 m_unk124[3];
};

// AMNOTE: The thicken tool: it hides each mesh of the face selection behind two preview copies, thickens the copy that
// holds the selected faces whenever the thickness changes, and applies the thickness to the meshes when it is left
class CToolThicken : public CBaseTool
{
public:
	virtual ~CToolThicken();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Attaches the tool to pSession and builds the panel, a CQToolThickenUI, into m_unk023
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Destroys the panel
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: True only with a face selection that is not empty; else logs "Thicken: No face selected, one or more face
	// must be selected to thicken."
	virtual bool unk014() override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Refreshes the panel, builds the previews of the face selection and listens for grid and snapping changes
	virtual void unk0113() override;
	// AMNOTE: Unless forced, opens the undo operation "Activate Thicken Tool", records the tool manager's state, empties
	// the faces of m_unk022 and sets the starting thickness
	virtual void unk0114( int nUnk ) override;
	// AMNOTE: Stops listening and drops the previews, showing the meshes unchanged
	virtual void unk0115() override;
	// AMNOTE: Unless forced, opens the undo operation "Drop Thicken Tool", records the tool manager's state and m_unk022,
	// applies the thickness to the meshes and empties the faces of m_unk022
	virtual void unk0116( int nUnk ) override;
	// AMNOTE: Returns to the tool the tool manager keeps to return to, as the command Finish does
	virtual void unk0126() override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;

	// IToolRenderCallbacks
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolThicken >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The live state, the one undo records
	CToolThickenState m_unk022;
	// AMNOTE: The tool's panel, a CQToolThickenUI: the thickness line edit and slider and the "From Center" check box
	// write m_unk022
	QWidget *m_unk023;
	// AMNOTE: One work object of 0x6AD0 bytes per mesh of m_unk022: the mesh (hidden while the tool runs), the copy of
	// its selected faces that is thickened, the copy of the rest, snapshots of the mesh and of the first copy, the faces
	// to thicken, the faces the thicken made and the scale of a drag
	CUtlVector< void * > m_unk024;
	// AMNOTE: The view of the running AdjustThickness drag
	CMapView *m_unk025;
	ThickenAdjustMode_t m_unk026;
	// AMNOTE: The pointer where the drag began, in the view widget's pixels; each step of the drag puts the pointer back
	// there
	Vector2D m_unk027;
	// AMNOTE: Zeroed by the constructor
	uint8 m_unk028[16];
	// AMNOTE: The thickness of the drag in steps of the first work object's scale, before snapping
	float m_unk029;
};

#endif // TOOLTHICKEN_H
