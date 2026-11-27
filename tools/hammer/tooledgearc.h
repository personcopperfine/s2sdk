//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's edge arc tool, which subdivides the selected open edges and bends each into an arc with a live
// preview
//
//===========================================================================//

#ifndef TOOLEDGEARC_H
#define TOOLEDGEARC_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/selectionset.h"
#include "mathlib/vector2d.h"
#include "tier0/platform.h"

class CToolEdgeArc;

// AMNOTE: The undoable state of a CToolEdgeArc besides its slider value: the step count
class CToolEdgeArcState : public CBaseUndoable
{
public:
	// AMNOTE: unk001 and unk002 are the class's own; the others and the destructor keep CBaseUndoable's bodies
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
	// AMNOTE: The tool the state belongs to, NULL in a snapshot; restoring a snapshot into it sets the steps and arcs the
	// previews again
	CToolEdgeArc *m_pTool;
	// AMNOTE: The steps each edge is split into, 2 to 128, 16 at first; kept when the tool is left
	int m_unk121;
};

// AMNOTE: Incomplete class, the event bindings, the panel and the work entries are not declared in detail. The edge arc
// tool: the edge selection tool starts it on the selected open edges; it arcs a preview copy of each mesh, the slider
// (m_unk021's value: x the width, y the height, both 0 when the tool is enabled), the arc point drag, the step commands
// and the panel change the parameters, and Finish or Apply arcs the meshes themselves
class CToolEdgeArc : public CBaseToolSlider
{
public:
	virtual ~CToolEdgeArc();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Attaches the tool to the session's document, keeps its edge selection set in m_unk036 and creates the panel
	// m_unk037
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Destroys the panel
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: False, with a message, unless every selected edge is open (one side without a face)
	virtual bool unk014() override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Sets the slider value to 0, refreshes the panel, builds one work entry per mesh of the edge selection and
	// listens to the document
	virtual void unk0113() override;
	// AMNOTE: Stops listening, frees the work entries and their previews and redraws
	virtual void unk0115() override;
	// AMNOTE: Opens the undo operation "Apply edge arc", arcs the meshes themselves, selects the new edges and switches to
	// the tool manager's return tool
	virtual void unk0126() override;
	// AMNOTE: The cursor: a closed hand while the arc point is dragged, a horizontal or a vertical resize cursor over or
	// while dragging a slider bar, an open hand over an arc point, else NULL
	virtual QCursor *unk0143( CMapView *pView ) override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;
	// AMNOTE: The slider value changed: arcs every preview again with the steps, the height and the width, redraws and
	// writes the values into the panel
	virtual void unk021( const Vector2D &vecValue ) override;

	// AMNOTE: Opens the undo operation pName and records the slider state m_unk021 and m_unk032
	virtual void unk031( const char *pName );
	// AMNOTE: The LockToAxis modifier is held
	virtual bool unk032();

	// IToolRenderCallbacks
	// AMNOTE: Draws the slider and the previews
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolEdgeArc >, the tool's event bindings
	uint64 m_unk031[6];
	// AMNOTE: The live state, the one undo records together with the slider state
	CToolEdgeArcState m_unk032;
	// AMNOTE: The arc point under the pointer or dragged: a 24-byte edge reference (the mesh, the edge handle), then an int,
	// which end of the edge's arc the point is at (0 the start, 1 the end)
	uint64 m_unk033[4];
	// AMNOTE: What the running drag changes: 0 nothing, 1 the slider, 2 the arc point
	int m_unk034;
	// AMNOTE: A CUtlVector of 96-byte work entries, one per mesh: the mesh, the handles of an unmodified copy and of the
	// preview node, the edges, the preview's vertices and the edges the arc made
	uint64 m_unk035[3];
	// AMNOTE: The document's edge selection set
	ISelectionSet *m_unk036;
	// AMNOTE: The panel, a CQToolEdgeArcUI
	QWidget *m_unk037;
};

#endif // TOOLEDGEARC_H
