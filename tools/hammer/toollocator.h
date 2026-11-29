//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's locator tool, which places locators on the mesh face or the path under the cursor
//
//===========================================================================//

#ifndef TOOLLOCATOR_H
#define TOOLLOCATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapnode.h"
#include "mathlib/vector.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: Placeholder name; where the locator tool's preview is drawn
struct ALIGN16 LocatorPoseUnk_t
{
	// AMNOTE: The hover position: the hit point on a mesh, snapped to the nearest vertex of the face when snapping is
	// on, or the closest point on a path
	Vector m_unk001;
	// AMNOTE: 1 when the hover is on a path; the place command does not read it
	float m_unk002;
	// AMNOTE: The orientation as a quaternion, x, y, z and w, from the face's frame or the path's tangent
	float m_unk003[4];
} ALIGN16_POST;

// AMNOTE: The locator tool. The hover keeps the first hit that is a mesh or a path and the point on it; the place
// command creates a locator there as a child of that node
class CToolLocator : public CBaseTool
{
public:
	virtual ~CToolLocator();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Also creates the render object of the preview model
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Also releases the render object of the preview model
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: Replaces the selection with a list holding only NULL, hides the document's selection overlay and fills the
	// hover from the active view
	virtual void unk0113() override;
	// AMNOTE: Clears the hover and the placed locators and shows the selection overlay again
	virtual void unk0115() override;
	// AMNOTE: Returns true
	virtual bool unk0129() override;
	// AMNOTE: Writes 0xFF20E080 to pColor and returns true
	virtual bool unk0130( Color *pColor ) override;
	// AMNOTE: Fills the hover from pHits
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the preview model at the hover position and highlights the hovered mesh face
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolLocator >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The hit of the hovered node. Its dword at byte 8 is the face id on a mesh, from which the place command
	// builds the face handle; on a path the hover replaces it with the parameter of the closest point, a float
	PickContextHitUnk_t m_unk022;
	LocatorPoseUnk_t m_unk023;
	// AMNOTE: The hovered CMapMesh or CMapPath, NULL when there is none; the place command does nothing without one
	CMapNode *m_unk024;
	// AMNOTE: The render object of the preview model
	void *m_unk025;
	// AMNOTE: The locators placed since the tool became the active one; the finish command selects them
	CUtlVector< CMapNode * > m_unk026;
};

#endif // TOOLLOCATOR_H
