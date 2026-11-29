//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's work plane tool, which sets the document's work plane from a surface, an object or its gizmo
//
//===========================================================================//

#ifndef TOOLWORKPLANE_H
#define TOOLWORKPLANE_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "hammer/hammereditorsession.h"
#include "color.h"
#include "tier0/platform.h"

// AMNOTE: The work plane tool. It edits the work plane of the session's CMapDocSession (CMapDocSession::m_unk106): a
// click on a surface or an object puts the plane there, the gizmo moves or turns it, and a marker node can keep it. The
// plane is not part of the undo history
class CToolWorkPlane : public CGizmoBasedTool< CBaseTool >
{
public:
	virtual ~CToolWorkPlane();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Also loads the tool's cursor into m_unk045 and listens for changes of the work plane, after which it puts
	// the gizmo on the plane again while the tool is the active one and the gizmo is not being dragged
	virtual void unk011( CHammerEditorSession *pSession ) override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Shows the gizmo in rotation mode on the work plane, hides the document's selection overlay and shows the
	// workplane markers
	virtual void unk0113() override;
	// AMNOTE: Hides the workplane markers and the gizmo and shows the selection overlay again
	virtual void unk0115() override;
	// AMNOTE: Returns true
	virtual bool unk0129() override;
	// AMNOTE: Writes a color of the editor options to pColor and returns true
	virtual bool unk0130( Color *pColor ) override;
	// AMNOTE: Returns m_unk045
	virtual QCursor *unk0143( CMapView *pView ) override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;

	// IGizmoListener
	// AMNOTE: Copies the work plane to m_unk043; nFlags is not read
	virtual void unk001( uint32 nFlags ) override;
	// AMNOTE: Sets the work plane to m_unk043 moved by pTransform, as a drag step
	virtual void unk002( GizmoTransformUnk_t *pTransform ) override;
	// AMNOTE: Sets the work plane to m_unk043 moved by pTransform even when it did not change, and puts the gizmo on it
	// again in its mode
	virtual void unk003( GizmoTransformUnk_t *pTransform ) override;

	// IGizmoSnapRules
	// AMNOTE: Return unk0146, and unk003 that and the rotation snap option
	virtual bool unk002() override;
	virtual bool unk003() override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolWorkPlane >, the tool's event bindings
	uint64 m_unk041[6];
	// AMNOTE: Set to 2 by the constructor; no function of the tool reads it
	int m_unk042;
	// AMNOTE: The work plane when the running gizmo drag began
	WorkPlaneUnk_t m_unk043;
	// AMNOTE: The tool's panel, a CQToolWorkplaneUI, whose buttons run the tool's commands
	QWidget *m_unk044;
	// AMNOTE: QCursor, the tool's cursor
	void *m_unk045;
};

#endif // TOOLWORKPLANE_H
