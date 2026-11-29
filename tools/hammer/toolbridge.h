//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's interpolated bridge tool, which joins two edge loops or two face regions with a curved, subdivided
// bridge and a live preview
//
//===========================================================================//

#ifndef TOOLBRIDGE_H
#define TOOLBRIDGE_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapmesh.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapView;
class CToolBridge;

// AMNOTE: The undoable state of a CToolBridge: the bridge parameters and the edges or faces they join
class CToolBridgeState : public CBaseUndoable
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
	virtual ~CToolBridgeState();

public:
	// AMNOTE: The tool the state belongs to, NULL in a snapshot; restoring a snapshot into it rebuilds the preview with the
	// restored parameters
	CToolBridge *m_pTool;
	// AMNOTE: The panel's "Twist": the edge of the second loop paired with the first edge of the first, an offset taken
	// modulo the loop's count; 0 when the tool is activated
	int m_unk121;
	// AMNOTE: The steps, 1 to 128, 16 at first
	int m_unk122;
	// AMNOTE: m_unk123 and m_unk124 are the two control points of the bridge curve in world space, one on each side;
	// placed from the two loops when the tool takes a new selection
	Vector m_unk123;
	Vector m_unk124;
	// AMNOTE: The panel's "Texture Mapping": 0 automatic, 1 along U, 2 along V
	int m_unk125;
	// AMNOTE: m_unk126 and m_unk127 are the panel's "Repeats U" and "Repeats V", 1 at first
	float m_unk126;
	float m_unk127;
	// AMNOTE: The meshes with selected edges or faces, one or two, taken from the selection set when the tool is enabled
	CUtlVector< CMapMesh * > m_unk128;
	// AMNOTE: A CUtlVector with one entry per mesh of m_unk128: a CUtlVector of its selected faces, 16 bytes each; empty
	// for an edge selection
	uint64 m_unk129[3];
	// AMNOTE: A CUtlVector with one entry per mesh of m_unk128: a CUtlVector of its selected edges, 16 bytes each; empty
	// for a face selection
	uint64 m_unk1210[3];
};

// AMNOTE: Incomplete class, the event bindings, the panel and the work object are not declared in detail. The bridge
// tool: the edge and the face selection tools start it on two open edge loops or two face regions; it bridges a preview
// copy of the mesh, the drag command, the step commands and the panel change the parameters, and the switch back to
// the previous tool bridges the mesh itself
class CToolBridge : public CBaseTool
{
public:
	virtual ~CToolBridge();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Attaches the tool to the session's document and creates the panel m_unk0210
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Destroys the panel
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: False, with a message, unless the active selection set is the edge set with one connected set of open edges
	// on each of two meshes or two on one mesh, or the face set with two connected sets of faces in the same way, and both
	// have the same number of edges
	virtual bool unk014() override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Refreshes the panel, takes the selection and builds the preview, and listens to the document
	virtual void unk0113() override;
	// AMNOTE: Unless forced: opens the undo operation "Activate Bridge Tool" and records the tool manager's state. Empties
	// m_unk022's mesh, face and edge lists and sets the twist to 0
	virtual void unk0114( int nUnk ) override;
	// AMNOTE: Drops the work object and its preview, stops listening
	virtual void unk0115() override;
	// AMNOTE: Unless forced: opens the undo operation "Drop Bridge Tool", records the tool manager's state and m_unk022,
	// bridges the first mesh itself, removes the second, and selects the new faces and edges. Empties m_unk022's lists and
	// sets the twist to 0
	virtual void unk0116( int nUnk ) override;
	// AMNOTE: Switches to the tool manager's return tool
	virtual void unk0126() override;
	// AMNOTE: A closed hand while a control point is dragged, an open hand within 4 pixels of a control point, else NULL
	virtual QCursor *unk0143( CMapView *pView ) override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the preview, and the control points and the curve in a 3D view
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolBridge >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The live state, the one undo records
	CToolBridgeState m_unk022;
	// AMNOTE: The control point the running drag moves, 0 or 1; -1 for none
	int m_unk023;
	// AMNOTE: What the running drag changes: 0 nothing, 2 the steps, 3 a control point
	int m_unk024;
	// AMNOTE: m_unk025 and m_unk026 are set once the drag of a control point sees FreeDrag or LockPoints held, and
	// cleared when the drag begins and ends
	bool m_unk025;
	bool m_unk026;
	// AMNOTE: The pointer in the view widget's pixels when a steps drag began
	Vector2D m_unk027;
	// AMNOTE: The steps when a steps drag began
	int m_unk028;
	// AMNOTE: The 27360-byte work object: the first and the second mesh (NULL for one), two polygon mesh snapshots, the
	// preview node, the two edge loops and the edges the bridge made
	void *m_unk029;
	// AMNOTE: The panel, a CQToolBridgeUI
	QWidget *m_unk0210;
	// AMNOTE: m_unk0211 to m_unk0216 are the frame of the first control point and m_unk0217 to m_unk0222 the frame of the
	// second, both computed from the loops: an origin, the axis a control point moves along, the second axis, whether the
	// second axis and the plane are valid, and the plane (normal and distance) a free drag keeps the point in. The
	// parameters a rebuild passes are the control points in these frames, divided by the distance of the two origins
	Vector m_unk0211;
	Vector m_unk0212;
	Vector m_unk0213;
	bool m_unk0214;
	Vector m_unk0215;
	float m_unk0216;
	Vector m_unk0217;
	Vector m_unk0218;
	Vector m_unk0219;
	bool m_unk0220;
	Vector m_unk0221;
	float m_unk0222;
};

#endif // TOOLBRIDGE_H
