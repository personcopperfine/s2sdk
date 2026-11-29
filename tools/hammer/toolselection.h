//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's object selection tool, which selects objects and moves, rotates and scales them with its gizmo
//
//===========================================================================//

#ifndef TOOLSELECTION_H
#define TOOLSELECTION_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "hammer/hammercommand.h"
#include "hammer/hammereditorsession.h"
#include "mapdoclib/mapnode.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/keyvalues3.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CToolSelection;

// AMNOTE: Enumerator names follow the bind commands NudgeUp, NudgeDown, NudgeLeft and NudgeRight; the prefix is in no
// binary
enum NudgeDirection_t
{
	NUDGE_UP = 0,
	NUDGE_DOWN,
	NUDGE_LEFT,
	NUDGE_RIGHT,
};

// AMNOTE: Enumerator names follow the bind commands that pass them; the prefix is in no binary
enum AlignObjectsMode_t
{
	// AMNOTE: Origin and angles
	ALIGN_OBJECTS = 0,
	// AMNOTE: Angles only
	ALIGN_OBJECTS_ROTATION,
	// AMNOTE: The origin only, the contents stay in place
	ALIGN_ORIGIN_TO_OBJECT,
};

// AMNOTE: Enumerator names follow the bind commands that pass them; the prefix is in no binary. A node supports a
// change when its configuration mask has the change's bit: 0x1, 0x2, 0x4, 0x8 (both variation changes) and 0x10
enum MapNodeConfigurationChange_t
{
	MAP_NODE_CONFIGURATION_CHANGE_RESET = 0,
	// AMNOTE: The one change that opens no undo operation
	MAP_NODE_CONFIGURATION_CHANGE_REEVALUATE,
	MAP_NODE_CONFIGURATION_CHANGE_RANDOMIZE,
	MAP_NODE_CONFIGURATION_CHANGE_NEXT_VARIATION,
	MAP_NODE_CONFIGURATION_CHANGE_PREVIOUS_VARIATION,
	MAP_NODE_CONFIGURATION_CHANGE_HIDE_ELEMENT,
};

// AMNOTE: Placeholder name; the merge key an undo operation is opened with besides its label, the fourth argument of
// the map document history's operation opener
struct UndoMergeKeyUnk_t
{
	// AMNOTE: The key text ("CToolSelection:nudge vert", "CBaseSelectionTool:grow/shrink selection", ...)
	CUtlString m_unk001;
	KeyValues3 m_unk002;
	// AMNOTE: A std::function
	uint64 m_unk003[8];
};

// AMNOTE: Placeholder name; a saved transform of an object and the object it restores into
struct TransformBaselineUnk_t
{
	// AMNOTE: Made by ITransformable::unk003 of m_unk002; released through its second virtual
	ITransformationBaseline *m_unk001;
	ITransformable *m_unk002;
};

// AMNOTE: A gizmo drag of the selection tool kept in the session's command history; repeating it applies the same
// transform to the current selection, under an undo operation with the drag's label
class CObjectSelectionGizmoCommand : public IHammerGizmoCommand
{
public:
	virtual ~CObjectSelectionGizmoCommand();
	virtual void unk101() override;
	virtual const char *unk102() override;
	virtual bool unk103() override { return false; }
	virtual IHammerGizmoCommand *unk104() override { return this; }
	virtual void *unk011() override { return m_unk021; }

public:
	// AMNOTE: The tool that made the command; nothing is done without it
	CToolSelection *m_pTool;
	// AMNOTE: The gizmo transform of the drag, as IGizmoListener::unk003 received it
	uint8 m_unk021[272];
	// AMNOTE: The drag cloned the selection, so a repeat clones it first
	bool m_unk022;
	// AMNOTE: The label of the drag's undo operation, which unk102 returns and a repeat opens
	CUtlString m_unk023;
};

// AMNOTE: Incomplete class, the event bindings, the panel and the cursors are not declared. The object selection tool:
// a click, a box or a lasso selects objects, a drag on the selection or the gizmo of the manipulation mode moves,
// rotates or scales them, and its commands edit the selected objects
class CToolSelection : public CBaseSelectionTool, public IGizmoListener, public IGizmoSnapRules
{
public:
	virtual ~CToolSelection();
	// AMNOTE: Moves the selection's pivot back to its default (ISelectionSet::unk0169 of m_unk021)
	virtual void unk131();

	// AMNOTE: The context mask bits: 0x1 the cursor is not over a movable selection, 0x2 it is (and moving the selection
	// by a drag is enabled), 0x4 the active view is 2D or there is none, 0x8 it is 3D, 0x10 the manipulation mode is 4
	// (pivot), 0x20 a box or lasso drag is running
	virtual int unk104() override;
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: The first call attaches the tool to pSession, creates the gizmo helper and the panel and registers the
	// event handlers; later calls do nothing
	virtual void unk011( CHammerEditorSession *pSession ) override;
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: Passes pContext to the hit test of the objects the selected mesh locators point at; true when there is one
	virtual bool unk013( PickContextUnk_t *pContext ) override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	virtual void unk0113() override;
	// AMNOTE: Ends a running move of the selection, ends a gizmo drag, hides the gizmo and clears the hovered object and
	// the active selection set
	virtual void unk0115() override;
	// AMNOTE: Tells the helpers of the selected objects the manipulation mode
	virtual void unk0119() override;
	// AMNOTE: Keeps nOldMode in m_unk0315 for EndPivotManipulation, ends a running gizmo drag and rebuilds the gizmo
	virtual void unk0124( int nOldMode, int nNewMode ) override;
	// AMNOTE: Returns m_unk034
	virtual bool unk0131() override;
	// AMNOTE: Also makes the first CMapNode of pHits the hovered object, m_unk0319
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;
	virtual void unk0140() override;
	// AMNOTE: Rebuilds the gizmo
	virtual void unk0141( int nSpace ) override;
	// AMNOTE: In a 2D view in the manipulation mode 0 (select) the cursor of the bounds handle under the cursor, over a
	// movable selection the first of m_unk0324, else the tool manager's cursor for the held selection modifiers and the
	// select mode
	virtual QCursor *unk0143( CMapView *pView ) override;
	virtual void unk0145( CMapView *pView, void *pEntries ) override;
	// AMNOTE: Stores bVisible in m_unk033 and shows the gizmo when it is set and the selection is not empty
	virtual void unk0148( bool bVisible ) override;
	virtual void *unk0149() override { return m_unk0316; }
	virtual void *unk0150() override;

	// IHitTestable
	// AMNOTE: Adds the hits of the gizmo helper and, when it added none, those of the tool's render proxy
	virtual void unk001( PickContextUnk_t *pContext ) override;

	// IGizmoListener. The class also overrides IGizmoListener::unk004 (opens the undo operation "Stamp Objects" and leaves
	// a copy of the selection in place) and unk005 (calls unk131), and IGizmoSnapRules::unk002 and unk003. IHitTestable
	// has virtuals with the same names and arguments, so these overrides are not declared
	// AMNOTE: Opens the undo operation of the drag: "Clone objects" when the CloneSelection modifier is held, "Move pivot"
	// in the manipulation mode 4, else m_unk0317, or "Scale selection" (nFlags 0x10), "Rotate selection" (0x40) or
	// "Translate selection" with m_unk0318 as the merge key; none while m_unk037 is set
	virtual void unk001( uint32 nFlags ) override;
	// AMNOTE: Restores m_unk0322, clones the selection on the first update of a clone drag, and applies pTransform to the
	// selection
	virtual void unk002( GizmoTransformUnk_t *pTransform ) override;
	// AMNOTE: Ends the drag and, outside the manipulation mode 4, adds a CObjectSelectionGizmoCommand to the session's
	// command history; a clone drag that ended over m_unk0320 makes it the parent of the selection
	virtual void unk003( GizmoTransformUnk_t *pTransform ) override;
	// AMNOTE: Sets CBaseSelectionTool::m_unk023 to 4 unless nUnk is -1
	virtual void unk006( int nUnk ) override;
	// AMNOTE: Sets CBaseSelectionTool::m_unk023 back to 0
	virtual void unk007() override;

	// IGizmoSnapRules
	// AMNOTE: The document's grid spacing
	virtual float unk001() override;
	virtual float unk004( float flSize ) override;
	virtual int unk005( Vector *pPosition, void *pUnk ) override;
	virtual void unk006( Vector *pResult, const Vector &vecPosition ) override;
	virtual float unk007( float flAngle ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolSelection >, the tool's event bindings
	uint64 m_unk031[6];
	// AMNOTE: unk011 attached the tool to a session; unk012 clears it
	bool m_unk032;
	// AMNOTE: The gizmo is to be shown: set when the selection supports the manipulation mode, and by unk0148
	bool m_unk033;
	// AMNOTE: A gizmo drag is running, from IGizmoListener::unk001 to unk003
	bool m_unk034;
	// AMNOTE: The CloneSelection modifier was held when the gizmo drag began; the first update clones the selection
	bool m_unk035;
	// AMNOTE: The running gizmo drag cloned the selection
	bool m_unk036;
	// AMNOTE: A nudge is running: the nudge opened the undo operation, so IGizmoListener::unk001 opens none
	bool m_unk037;
	// AMNOTE: The translate gizmo aligns the selection to the surface under the cursor; copied from the editor option
	// Tools/TranslateToolAlignToSurface when the translate gizmo is built, and written by the panel's check box
	bool m_unk038;
	// AMNOTE: The gizmo drag is a drop from an asset list; written by the map view
	bool m_unk039;
	// AMNOTE: Alt is held during a drop; inverts m_unk039 for the surface alignment. Written by the map view
	bool m_unk0310;
	// AMNOTE: The start state of the panel's "Snap to BBox" check box; only the constructor writes it
	bool m_unk0311;
	// AMNOTE: SelectAndMove2D armed a click select at m_unk0313 that the first drag step runs
	bool m_unk0312;
	// AMNOTE: The cursor position of that click select, in the view widget's pixels
	Vector2D m_unk0313;
	// AMNOTE: The cursor position where a move of the selection by a drag began, in the view widget's pixels
	Vector2D m_unk0314;
	// AMNOTE: The manipulation mode before the last change, -1 until one; EndPivotManipulation returns to it
	int m_unk0315;
	// AMNOTE: The gizmo helper, created by unk011 with the IGizmoListener and IGizmoSnapRules bases
	void *m_unk0316;
	// AMNOTE: The label IGizmoListener::unk001 opens instead of the one of the drag kind, set by a nudge
	CUtlString m_unk0317;
	// AMNOTE: The merge key IGizmoListener::unk001 opens the operation with, set by a nudge
	UndoMergeKeyUnk_t m_unk0318;
	// AMNOTE: The hovered object, highlighted with the operation the held selection modifiers give
	CMapNode *m_unk0319;
	// AMNOTE: The node a clone drag is over, highlighted; it becomes the parent of the clones when the drag ends
	CMapNode *m_unk0320;
	// AMNOTE: The nodes a clone drag can be dropped on, collected when the drag begins
	CUtlVector< CMapNode * > m_unk0321;
	// AMNOTE: The transforms of the selection when the gizmo drag began; each update restores them before it applies the
	// gizmo's transform
	CUtlVector< TransformBaselineUnk_t > m_unk0322;
	// AMNOTE: An angle in degrees each gizmo update turns the selected objects by while it is not zero; zeroed when a drag
	// begins and ends
	float m_unk0323;
	// AMNOTE: QCursor[5]: Qt::SizeAllCursor over a movable selection, then the vertical, horizontal and the two diagonal
	// resize cursors of the gizmo's bounds handles
	void *m_unk0324[5];
	// AMNOTE: The tool's panel, a CQToolSelectionUI ("Object Editing"); it holds the CQToolTransformUI
	QWidget *m_unk0325;
};

#endif // TOOLSELECTION_H
