//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: A Hammer viewport
//
//===========================================================================//

#ifndef MAPVIEW_H
#define MAPVIEW_H
#ifdef _WIN32
#pragma once
#endif

#include "toolutils2/itoolrenderableviewhost.h"
#include "toolutils2/ibindablecamerascene.h"
#include "toolutils2/ibindtarget.h"
#include "toolutils2/bindablecamera.h"
#include "mapdoclib/mapnode.h"
#include "hammer/toolmanager.h"
#include "mathlib/camera.h"
#include "mathlib/vector2d.h"
#include "tier0/platform.h"

class CMapViewDropTarget;
class CMapViewMgr;
class CRtxSampledRenderer;
class IViewAttachTarget;
class QWidget;

// AMNOTE: The widget a map view draws into
abstract_class IMapViewWindow
{
public:
	// AMNOTE: The widget's native window id
	virtual uint64 unk001() = 0;
	virtual QWidget *unk002() = 0;
	// AMNOTE: Gives the keyboard focus to the widget's pane
	virtual void unk003() = 0;
	// AMNOTE: Builds and shows the view's context menu with the active tool's entries
	virtual void unk004() = 0;
	// AMNOTE: Maps vecPos in the view to global screen coordinates
	virtual void unk005( Vector2D *pOut, const Vector2D &vecPos ) = 0;
	// AMNOTE: Maps vecPos in global screen coordinates to the view
	virtual void unk006( Vector2D *pOut, const Vector2D &vecPos ) = 0;
	// AMNOTE: Updates the widget's cursor
	virtual void unk007() = 0;
	// AMNOTE: Shows the view's attachment to pTarget, NULL when it is detached, in the widget's pane
	virtual void unk008( IViewAttachTarget *pTarget, float flUnk, bool bUnk, bool bFollowHierarchy ) = 0;
	// AMNOTE: Updates the controls of the widget's pane from the view's state
	virtual void unk009() = 0;
};

// AMNOTE: Incomplete class, only the managers, the window, the type, the attachment, the display toggles, the context menu request, the camera and the raytracer are known.
// One class for the 2D and the 3D views; its virtuals are its three bases'
class CMapView : public IToolRenderableViewHost, public IBindTarget, public IBindableCameraScene
{
public:
	// AMNOTE: CToolEventMapRegistrationHelper< CMapView >, the view's event bindings
	uint64 m_unk011[6];
	CToolManager *m_pToolManager;
	CMapViewMgr *m_pViewMgr;
	// AMNOTE: NULL for a view without a widget
	IMapViewWindow *m_pWindow;
	uint8 m_unk111[24];
	// AMNOTE: Non-zero for the active view
	int m_unk112;
	// AMNOTE: -1 until set; 0 top, 1 front, 2 side, 3 3D, 4 the engine's view
	int m_nViewType;
	int m_nRenderMode;
	uint8 m_unk211[4];
	// AMNOTE: The path trace mode of render mode 9: 0 path tracing, 1 visualization, 2 preview lighting
	int m_unk212;
	uint8 m_unk213[4];
	// AMNOTE: The object the view's camera follows, NULL while the view is attached to a target (m_unk311)
	CMapNode *m_pAttachedObject;
	// AMNOTE: The object whose view attach helper the view is attached to; 2D views are never attached
	CMapNode *m_unk311;
	float m_unk312;
	bool m_unk313;
	// AMNOTE: Follow hierarchy
	bool m_unk314;
	uint8 m_unk315[14];
	// AMNOTE: The pane's display toggles, each flipped by a PaneContainer command. The wireframe overlay cycles 0, 1, 2
	int m_unk316;
	// AMNOTE: SSAO
	bool m_unk317;
	// AMNOTE: Lighting only
	bool m_unk318;
	// AMNOTE: Fog of war preview
	bool m_unk319;
	// AMNOTE: Water flow map preview
	bool m_unk3110;
	// AMNOTE: Fog flow map preview
	bool m_unk3111;
	// AMNOTE: Worklight
	bool m_unk3112;
	// AMNOTE: Resolution gate
	bool m_unk3113;
	// AMNOTE: Grid of thirds
	bool m_unk3114;
	// AMNOTE: Shadows
	bool m_unk3115;
	// AMNOTE: Particles
	bool m_unk3116;
	// AMNOTE: Fog
	bool m_unk3117;
	// AMNOTE: Skybox
	bool m_unk3118;
	// AMNOTE: 3D skybox
	bool m_unk3119;
	// AMNOTE: Reflections
	bool m_unk3120;
	// AMNOTE: Highlight deprecated
	bool m_unk3121;
	uint8 m_unk3122[2];
	// AMNOTE: Mesh edges
	bool m_unk3123;
	// AMNOTE: Hair
	bool m_unk3124;
	// AMNOTE: Shadow atlas
	bool m_unk3125;
	// AMNOTE: Cached fog atlas
	bool m_unk3126;
	// AMNOTE: A RenderDoc capture was asked for; cleared after the view's next render
	bool m_unk3127;
	// AMNOTE: A context menu was asked for; the frame that renders the view clears it and has the window build the menu
	bool m_unk3128;
	uint8 m_unk3129[1065];
	CBindableCamera m_Camera;
	CFrustum m_unk411;
	uint8 m_unk412[248];
	// AMNOTE: The view's drop target; while the byte at its +0xE8 is set (a drag and drop is in progress) the session's
	// manipulation mode keys do nothing
	CMapViewDropTarget *m_unk413;
	uint8 m_unk414[752];
	// AMNOTE: The path tracer of render mode 9, created by the first raytraced mode and kept until the view is destroyed; NULL before
	CRtxSampledRenderer *m_unk415;
	uint8 m_unk416[8];
};

#endif // MAPVIEW_H
