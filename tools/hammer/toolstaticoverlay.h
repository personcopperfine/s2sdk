//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's static overlay tool, which stamps, deletes and edits projected overlays on the map's surfaces
//
//===========================================================================//

#ifndef TOOLSTATICOVERLAY_H
#define TOOLSTATICOVERLAY_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "toolutils2/itoolsresourcelistener.h"
#include "mapdoclib/mapnode.h"
#include "mathlib/mathlib.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/platform.h"

// AMNOTE: The overlay node the tool creates and edits, a CMapMesh. Not declared further: its render order is the int at
// +0x3C54 and its material adjustment parameters are the struct at +0x3C60 (the parameters at +0x3C70 to +0x3C90)
class CMapStaticOverlay;

// AMNOTE: Incomplete class, the event bindings and the panel are not declared. The static overlay tool: the session's
// active material, which must be an overlay material, is a preview overlay (m_unk0214) that follows the surface under
// the cursor; the brush commands change its rotation, offset, size, aspect and depth, a click stamps a copy into the
// map (m_unk0228 0), deletes the overlay under the cursor (1) or takes it as the overlay the commands edit (2)
class CToolStaticOverlay : public CBaseTool, public IToolsResourceListener
{
public:
	virtual ~CToolStaticOverlay();

	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: True when the session's active material is an overlay material; otherwise logs "Active Material must be of
	// type overlay!!!"
	virtual bool unk014() override;
	// AMNOTE: Creates the panel, a CQToolStaticOverlayUI, in pParent
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Forgets the panel when pWidget is its parent; the panel is not deleted
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Registers the event handlers, resets the brush, sets m_unk0228 to 0 and the select mode to objects, clears
	// the selection, sizes the brush from the active material, loads its hotspots and creates the preview overlay
	virtual void unk0113() override;
	// AMNOTE: Unregisters the event handlers, deletes the preview overlay and clears m_unk0215, the panel and m_unk0224
	virtual void unk0115() override;
	// AMNOTE: Calls unk0139; with m_unk0228 0 traces the surface under vecPos into m_unk022, m_unk023 and m_unk0213 and
	// moves the preview there, with another mode takes the overlay under vecPos (m_unk0225)
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;
	// AMNOTE: Calls slot 1 of the IBindTarget of the session's first active view
	virtual void unk0140() override;
	// AMNOTE: Ignores pView: Qt::CrossCursor
	virtual QCursor *unk0143( CMapView *pView ) override;

	// IToolRenderCallbacks
	// AMNOTE: In the context's pass 5 only: draws the box of the brush frame (m_unk0219 to m_unk0221, its colour by the
	// mode) when m_unk0213 and m_unk0225 are set and, with m_unk0228 0, draws the preview m_unk0214 through slots 1 to 3
	// of its IToolRenderCallbacks
	virtual void unk003( CToolRenderContext *pContext ) override;

	// IToolsResourceListener
	// AMNOTE: Returns 0
	virtual int unk001() override;
	// AMNOTE: While the tool is active (CBaseTool::m_unk113), the first resource of pResources of type vmat with state 2
	// updates the panel for that material
	virtual void unk002( const void *pResources ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolStaticOverlay >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The point of the surface under the cursor, in world space
	Vector m_unk022;
	// AMNOTE: The normal of that surface; (0, 0, 1) from the constructor
	Vector m_unk023;
	// AMNOTE: The brush rotation in degrees about m_unk023
	float m_unk024;
	// AMNOTE: The brush offset from the surface point
	float m_unk025;
	// AMNOTE: The brush half-width
	float m_unk026;
	// AMNOTE: The width over the height of the material or of its hotspot rectangle
	float m_unk027;
	// AMNOTE: The horizontal aspect scale
	float m_unk028;
	// AMNOTE: The vertical aspect scale
	float m_unk029;
	// AMNOTE: The projection depth
	float m_unk0210;
	// AMNOTE: Written 0 by the constructor; no handler reads it
	float m_unk0211;
	// AMNOTE: The tool's panel, a CQToolStaticOverlayUI, NULL until unk016 created it
	QWidget *m_unk0212;
	// AMNOTE: The hover found a surface (mode 0) or an overlay (modes 1 and 2)
	bool m_unk0213;
	// AMNOTE: The preview overlay, the brush, created by unk0113 and deleted by unk0115
	CMapStaticOverlay *m_unk0214;
	// AMNOTE: The overlay a click in mode 2 took, which the brush commands then edit; cleared when it leaves the document
	CMapStaticOverlay *m_unk0215;
	// AMNOTE: m_unk026, m_unk028 and m_unk029 when the brush transform was applied last; the next one scales by the ratio
	float m_unk0216;
	float m_unk0217;
	float m_unk0218;
	// AMNOTE: The brush frame: its translation, its rotation (one column the surface normal) and its scale
	matrix3x4_t m_unk0219;
	matrix3x4_t m_unk0220;
	matrix3x4_t m_unk0221;
	// AMNOTE: The axis the frame's rotation starts from, picked from the view's camera
	Vector m_unk0222;
	// AMNOTE: The material's hotspots: its name (a CUtlString), a count at +8 and 32-byte UV rectangles from +16
	void *m_unk0223;
	// AMNOTE: The hotspot rectangle in use
	int m_unk0224;
	// AMNOTE: The hover or the preview is drawn; set when the hover found an overlay, cleared after a delete
	bool m_unk0225;
	// AMNOTE: The active material is not an overlay material; a click does nothing
	bool m_unk0226;
	// AMNOTE: The aspect commands change m_unk028 when set, else m_unk029
	bool m_unk0227;
	// AMNOTE: The mode: 0 create, 1 delete, 2 edit an existing overlay
	int m_unk0228;
};

#endif // TOOLSTATICOVERLAY_H
