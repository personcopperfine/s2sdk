//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's path tool, which places the nodes of a path entity one click at a time
//
//===========================================================================//

#ifndef TOOLPATH_H
#define TOOLPATH_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapnode.h"
#include "mathlib/vector2d.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

enum PathAdjustMode_t
{
	PATH_ADJUST_NONE = 0,
	// AMNOTE: A drag scales the radius of the path's last node
	PATH_ADJUST_RADIUS_SCALE = 1,
};

// AMNOTE: Placeholder name; an entry the path tool's gizmo listener keeps for each node of its gizmo set
struct PathGizmoEntryUnk_t
{
	// AMNOTE: Told when the gizmo drag begins
	void *m_unk001;
	// AMNOTE: Told of m_unk001 at each step of the drag
	void *m_unk002;
};

// AMNOTE: The path tool: each click in a view adds a node to the current path, creating the path entity of the panel's
// class at the first click; a drag scales the radius of the last node
class CToolPath : public CBaseSelectionTool, public IGizmoListener, public IGizmoSnapRules
{
public:
	virtual ~CToolPath();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Also creates the gizmo helper, with the tool as its listener and its snap rules
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Also deletes the gizmo helper
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: Creates the panel, a CQToolPathUI, in pParent and sets its class from m_unk034
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Forgets the panel when pWidget is its parent; the panel is not deleted
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: The current path's text
	virtual void unk0112( CUtlString *pText ) override;
	// AMNOTE: Sets the select mode to objects, reselects the selected path nodes and forgets the current path
	virtual void unk0113() override;
	// AMNOTE: Forgets the current path
	virtual void unk0115() override;
	// AMNOTE: The base's body
	virtual void unk0121() override;
	// AMNOTE: Forgets the current path, so the next click starts a new one
	virtual void unk0126() override;
	// AMNOTE: The base's body
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;
	// AMNOTE: The cross cursor
	virtual QCursor *unk0143( CMapView *pView ) override;
	virtual void *unk0149() override;
	virtual void *unk0150() override;

	// IHitTestable
	// AMNOTE: Tests the gizmo, then the base's hit test
	virtual void unk001( PickContextUnk_t *pContext ) override;

	// IGizmoListener
	// AMNOTE: unk001 to unk003 move the nodes of m_unk035, a set nothing adds a node to: a drag opens the undo operation
	// "Move Pin" and records no node, and its end hides the gizmo. The class also has its own unk005, which resets the
	// set's pivot; it is not declared, since a declaration would also override IHitTestable::unk005
	virtual void unk001( uint32 nFlags ) override;
	virtual void unk002( GizmoTransformUnk_t *pTransform ) override;
	virtual void unk003( GizmoTransformUnk_t *pTransform ) override;

	// IGizmoSnapRules
	virtual float unk001() override;
	virtual bool unk002() override;
	virtual bool unk003() override;
	virtual float unk004( float flSize ) override;
	virtual int unk005( Vector *pPosition, void *pUnk ) override;
	virtual void unk006( Vector *pResult, const Vector &vecPosition ) override;
	virtual float unk007( float flAngle ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolPath >, the tool's event bindings
	uint64 m_unk031[6];
	// AMNOTE: The tool's panel, a CQToolPathUI, NULL until unk016 created it and after unk017. The class of a new path
	// is read from its combo box
	QWidget *m_unk032;
	// AMNOTE: The path the next click adds a node to, NULL to create a new path; cleared when it is removed from the
	// document
	CMapNode *m_unk033;
	// AMNOTE: The class name the panel's combo box was last set to
	CUtlString m_unk034;
	// AMNOTE: A CObjectSelectionSet, the nodes the gizmo moves; nothing adds a node to it
	uint64 m_unk035[31];
	// AMNOTE: Filled from m_unk035 when a gizmo drag begins
	CUtlVector< PathGizmoEntryUnk_t > m_unk036;
	// AMNOTE: 1 from the constructor; the gizmo is rebuilt in a second kind only when it is 2
	int m_unk037;
	// AMNOTE: The gizmo helper, a CGizmoHelper; returned by unk0149, its gizmo by unk0150
	void *m_unk038;
	// AMNOTE: The view of the running radius drag
	CMapView *m_unk039;
	// AMNOTE: The running drag, PATH_ADJUST_NONE between drags
	PathAdjustMode_t m_unk0310;
	// AMNOTE: The pointer where the drag began, in the view's pixels
	Vector2D m_unk0311;
	// AMNOTE: m_unk0312 and m_unk0313 are the horizontal pointer positions that map to the smallest and the largest
	// radius
	float m_unk0312;
	float m_unk0313;
	// AMNOTE: m_unk0314 and m_unk0315 are set to 0 and 1 when a drag records the node; nothing reads them
	float m_unk0314;
	float m_unk0315;
};

#endif // TOOLPATH_H
