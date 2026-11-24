//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The shared base of Hammer's face, edge and vertex selection tools
//
//===========================================================================//

#ifndef BASEMESHSELECTIONTOOL_H
#define BASEMESHSELECTIONTOOL_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapmesh.h"
#include "mapdoclib/selectionset.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapView;

// AMNOTE: Incomplete class, the lasso, the selection bounds renderable and the drag state are not declared, nor its
// overrides. The component selection tools of mesh nodes: the derived tool plugs in the document's selection set of its
// component type and picks the components; this class selects by click, paint, marquee and lasso, moves the selection
// with the gizmo and nudges it with the keyboard. Of its overrides, unk104 returns bit 0 while the tool manager's
// manipulation mode is 4 (the pivot) and bit 1 while m_unk0412 holds a lasso; unk011 attaches the render proxies and the
// selection bounds to the session's document and creates the gizmo helper; unk0124 keeps nOldMode in m_unk0418; unk0131
// returns m_unk044; unk0138 clears the hover in a 3D view; unk0146 is the document's grid snap state inverted while the
// snapping toggle modifier is held. Its IToolRenderCallbacks::unk003 draws the lasso.
// Its IGizmoListener::unk001 opens the undo operation of a drag: "Move pivot position" in manipulation mode 4, "Extrude %s"
// with the Extrude modifier held, else m_unk0423 or "Transform %s" with the merge key m_unk0424, none during a repeated
// nudge; then it calls unk1413 and sets m_unk044 and m_unk045. IGizmoListener::unk002 applies the transform to the
// selection set (with the Constrain modifier held it first opens "Constrain %s" and builds m_unk0422), and unk003 applies
// the last one, ends the drag and adds a CMeshSelectionGizmoCommand to the session's command history. IGizmoSnapRules
// unk002 returns unk0146, unk003 that and the rotation snap option, unk004 flSize raised to 0
class CBaseMeshSelectionTool : public CGizmoBasedTool< CBaseTool >
{
public:
	// AMNOTE: The element a RemoveFromSelection command drops
	enum RemoveFromSelection_t
	{
		// AMNOTE: The first element of the selection set, the one selected first
		REMOVE_FROM_SELECTION_OLDEST = 0,
		// AMNOTE: The last element, the one selected last
		REMOVE_FROM_SELECTION_NEWEST,
	};

	// AMNOTE: The distance a merge of the vertex tool takes, the vertex panel's "Range:" combo box
	enum MergeRange_t
	{
		// AMNOTE: "Infinite": no distance limit, the merge passes -1
		MERGE_RANGE_UNK0 = 0,
		// AMNOTE: "Grid": the document's grid size
		MERGE_RANGE_UNK1,
		// AMNOTE: "Fixed": the vertex tool's own distance
		MERGE_RANGE_UNK2,
	};

	virtual ~CBaseMeshSelectionTool();

	// AMNOTE: The selection bounds are shown; false unless the derived tool overrides it
	virtual bool unk141() { return false; }
	// AMNOTE: Clears the hovered component and the hovered mesh, then redraws
	virtual void unk142();
	// AMNOTE: Clears the hover when the hovered component is no longer valid
	virtual void unk143() = 0;
	// AMNOTE: Makes the component under pPos in pView the hovered one. nMode is m_unk042; nUnk is 0 in a 2D view, else 2
	// unless the editor option to select backfacing components is on
	virtual void unk144( int nMode, CMapView *pView, const Vector2D *pPos, int nUnk ) = 0;
	// AMNOTE: Changes the selection set with the component under pPos in pView: nMode 1 replaces the selection, 2 adds,
	// 3 removes, 4 is both modifiers held, 5 keeps a component that is already selected. bUnk selects even when no
	// component is under the point. Returns whether a component was hit
	virtual bool unk145( int nMode, CMapView *pView, const Vector2D *pPos, bool bUnk ) = 0;
	// AMNOTE: Changes the selection set with the components inside the closed marquee or lasso pLasso (m_unk0412). The
	// three flags come from the editor options: bUnk the lasso does not select through (3D views only), bUnk2 also
	// backfacing components are not selected, bUnk3 a component the outline crosses is selected
	virtual bool unk146( int nMode, void *pLasso, bool bUnk, bool bUnk2, bool bUnk3 ) = 0;
	// AMNOTE: A click and a lasso open an undo operation of their own; false unless the derived tool overrides it
	virtual bool unk147() { return false; }
	// AMNOTE: Appends the meshes the selection set touches to pMeshes
	virtual void unk148( CUtlVector< CMapMesh * > *pMeshes ) = 0;
	// AMNOTE: A Select press drags the hovered component instead of selecting
	virtual bool unk149() { return false; }
	// AMNOTE: Writes the position of the component under pPos in pView to pPosition
	virtual void unk1410( CMapView *pView, const Vector2D *pPos, Vector *pPosition ) {}
	// AMNOTE: The first move of a gizmo drag with the Extrude modifier held; the face tool extrudes the selected faces
	// by 0 so that the drag moves the copies
	virtual void unk1411() {}
	// AMNOTE: Called after each transform the gizmo applied
	virtual void unk1412() {}
	// AMNOTE: Called when a gizmo drag begins and when it ends
	virtual void unk1413() {}
	// AMNOTE: The plural name of the components in undo labels, "Components" unless the derived tool overrides it
	virtual const char *unk1414();
	// AMNOTE: Sets m_unk042 from the held SelectionAddModifier and SelectionRemoveModifier, and redraws when it changed
	virtual void unk1415();


public:
	// AMNOTE: CToolEventMapRegistrationHelper< CBaseMeshSelectionTool >, the tool's event bindings
	uint64 m_unk041[6];
	// AMNOTE: How a click changes the selection: 1 replace, 2 add, 3 remove, 4 both modifiers held; set by unk1415, 0
	// while the tool is not active
	int m_unk042;
	// AMNOTE: The repeat argument of the running nudge: a key repeat opens no undo operation of its own
	bool m_unk043;
	// AMNOTE: A gizmo drag is running; returned by unk0131
	bool m_unk044;
	// AMNOTE: The running gizmo drag has not applied a transform yet
	bool m_unk045;
	// AMNOTE: The running gizmo drag extruded first (unk1411)
	bool m_unk046;
	// AMNOTE: A Select press opened a change of the selection set that its release closes
	bool m_unk047;
	// AMNOTE: The Select press drags the hovered component (unk149), and the drag reached the gizmo
	bool m_unk048;
	bool m_unk049;
	// AMNOTE: The position unk1410 gave for the dragged component
	Vector m_unk0410;
	// AMNOTE: The pointer at the Select press, in the view widget's pixels
	Vector2D m_unk0411;
	// AMNOTE: The marquee of a Select drag in a 2D view and the lasso of LassoSelect; the context mask's bit 1 is set
	// while it holds one
	uint64 m_unk0412[22];
	// AMNOTE: A CUtlVector of 16-byte entries: the state of the selected components saved by the first transform of a
	// gizmo drag, from which every later step of the drag starts
	uint64 m_unk0413[3];
	// AMNOTE: The document's selection set of the tool's component type, set by the derived tool's unk011
	ISelectionSet *m_unk0414;
	// AMNOTE: The mesh under the pointer
	CMapMesh *m_unk0415;
	// AMNOTE: The meshes that draw the tool's component highlight: the meshes of the selection and the hovered mesh
	CUtlVector< CMapMesh * > m_unk0416;
	// AMNOTE: The highlight value given to each mesh of m_unk0416, 0x11 at first; the panels' display check boxes change
	// its bits
	int m_unk0417;
	// AMNOTE: The tool manager's manipulation mode before the last change, -1 at first; EndPivotManipulation restores it
	int m_unk0418;
	// AMNOTE: CSelectionBoundsRenderable, the selection bounds drawn in the views; its +0x10 is m_unk0414 and its +0x120
	// the render proxy unk141 shows
	uint64 m_unk0419[49];
	// AMNOTE: TranslateLasso is held: a LassoSelect drag moves the lasso from m_unk0421 instead of adding points
	bool m_unk0420;
	Vector2D m_unk0421;
	// AMNOTE: Two CUtlVectors, the second one of CUtlVectors: the meshes and their components a gizmo drag with the
	// Constrain modifier held slides along, built when the drag's first move sees the modifier
	uint64 m_unk0422[6];
	// AMNOTE: The undo label of the next gizmo drag, set by a nudge for its own drag
	CUtlString m_unk0423;
	// AMNOTE: m_unk0424 to m_unk0426 are the merge key of the next gizmo drag's undo operation, set by a nudge: the key, 16
	// bytes that are likely a KeyValues3, and a std::function
	CUtlString m_unk0424;
	uint8 m_unk0425[16];
	uint64 m_unk0426[8];
};

#endif // BASEMESHSELECTIONTOOL_H
