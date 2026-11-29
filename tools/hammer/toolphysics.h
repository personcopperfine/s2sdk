//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's physics tool, which simulates the selected objects in the editor and pins them in place
//
//===========================================================================//

#ifndef TOOLPHYSICS_H
#define TOOLPHYSICS_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "hammer/toolpath.h"
#include "mapdoclib/mapnode.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: Incomplete class, the event bindings, the panel and the physics objects are not declared. The physics tool:
// enabling it creates the document's physics world and keeps only the selected objects that can be simulated, a command
// starts and stops the simulation of the selection, a drag on a selected body pulls it with a joint while the
// simulation runs, and a click places a CMapPhysicsPin on the body under the cursor; the selected pins get a gizmo
class CToolPhysics : public CBaseSelectionTool, public IGizmoListener, public IGizmoSnapRules
{
public:
	virtual ~CToolPhysics();

	// AMNOTE: The context mask bits: 0x2 the hovered object is selected, 0x4 it is not or there is none, 0x8 with either,
	// 0x10 a pin is being placed (m_unk032 is 2, alone), none while a body is grabbed, 0x20 added during a box or lasso
	// drag
	virtual int unk104() override;
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Also creates the gizmo helper, with the tool as its listener and its snap rules, and registers the event
	// handlers
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Also deletes the document's physics simulation and the gizmo helper
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: Creates the panel, a CQToolPhysicsUI ("Physics Simulation"), in pParent
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Forgets the panel when pWidget is its parent; the panel is not deleted
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Creates the document's physics world into m_unk0313, activates the document's pins, sets the select mode to
	// objects, drops from the selection every object that cannot be simulated (with a message naming the reason) and
	// rebuilds the pin gizmo
	virtual void unk0113() override;
	// AMNOTE: Stops the simulation, deactivates the pins, deletes the document's physics simulation, replaces the
	// selected pins by the bodies they hold and clears the hover, the lasso and the selection set
	virtual void unk0115() override;
	// AMNOTE: The base's body; while a body is grabbed it also scales the velocity of the grabbed body by 0.98
	virtual void unk0121() override;
	// AMNOTE: The document simulates
	virtual bool unk0131() override;
	// AMNOTE: The base's body; unless a body is grabbed, also takes the first object under vecPos that can be simulated
	// as the hovered object and, when it is not a pin, traces the ray under vecPos through the physics world for the body
	// of that object that it hits (m_unk036 to m_unk0310)
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;
	// AMNOTE: Ignores pView: Qt::ClosedHandCursor while a body is grabbed, Qt::CrossCursor while a pin is placed, the tool
	// manager's cursor for the held selection modifiers, Qt::OpenHandCursor over a selected body, else Qt::ArrowCursor
	virtual QCursor *unk0143( CMapView *pView ) override;
	virtual void *unk0149() override { return m_unk0317; }
	virtual void *unk0150() override;
	virtual bool unk021() override { return false; }
	// AMNOTE: True when pNode can be simulated
	virtual bool unk022( CMapNode *pNode ) override;

	// IHitTestable
	// AMNOTE: Tests the gizmo, then the base's hit test
	virtual void unk001( PickContextUnk_t *pContext ) override;

	// IGizmoListener
	// AMNOTE: unk001 to unk003 move the selected pins: a drag opens the undo operation "Move Pin", records the pins and
	// the bodies they hold and simulates those bodies while it runs; its end stops the simulation unless one was running
	// when it began. The class also has its own unk005, which resets the pivot of m_unk0315; it is not declared, since a
	// declaration would also override IHitTestable::unk005
	virtual void unk001( uint32 nFlags ) override;
	virtual void unk002( GizmoTransformUnk_t *pTransform ) override;
	virtual void unk003( GizmoTransformUnk_t *pTransform ) override;

	// IGizmoSnapRules
	// AMNOTE: The path tool's functions
	virtual float unk001() override;
	virtual bool unk002() override;
	virtual bool unk003() override;
	virtual float unk004( float flSize ) override;
	virtual int unk005( Vector *pPosition, void *pUnk ) override;
	virtual void unk006( Vector *pResult, const Vector &vecPosition ) override;
	virtual float unk007( float flAngle ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolPhysics >, the tool's event bindings
	uint64 m_unk031[6];
	// AMNOTE: 0 idle, 1 a body is grabbed (the Grab drag), 2 a pin is being placed (BeginPinPlacement)
	int m_unk032;
	// AMNOTE: The manipulation mode of the pin gizmo, 1 (translate) from the constructor; 2 builds the rotate gizmo
	int m_unk033;
	// AMNOTE: The document simulated when the running gizmo drag began
	bool m_unk034;
	// AMNOTE: Gravity points against the work plane's normal instead of down; true from the constructor, written by the
	// panel's check box and read when a simulation starts
	bool m_unk035;
	// AMNOTE: The point of the hovered body under the cursor, in world space; a grab creates its body there
	Vector m_unk036;
	// AMNOTE: The same point in the frame of the hovered body; the grab joint and a new pin hold the body there
	Vector m_unk037;
	// AMNOTE: The hovered object, NULL when the cursor is over none that can be simulated
	CMapNode *m_unk038;
	// AMNOTE: The hovered object's entry in the document's physics simulation, which holds its bodies
	void *m_unk039;
	// AMNOTE: The body of the hovered object under the cursor
	void *m_unk0310;
	// AMNOTE: The kinematic body "Mouse" a grab creates at the cursor and moves with it
	void *m_unk0311;
	// AMNOTE: The joint that ties the grabbed body to m_unk0311
	void *m_unk0312;
	// AMNOTE: The document's physics world, created when the tool is enabled and cleared when it is disabled
	void *m_unk0313;
	// AMNOTE: The tool's panel, a CQToolPhysicsUI, NULL until unk016 created it and after unk017
	QWidget *m_unk0314;
	// AMNOTE: A CObjectSelectionSet, the selected pins, which the gizmo moves
	uint64 m_unk0315[31];
	// AMNOTE: Filled from m_unk0315 when a gizmo drag begins
	CUtlVector< PathGizmoEntryUnk_t > m_unk0316;
	// AMNOTE: The gizmo helper, a CGizmoHelper; returned by unk0149, its gizmo by unk0150
	void *m_unk0317;
};

#endif // TOOLPHYSICS_H
