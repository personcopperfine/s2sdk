//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's pivot picker, the tool that is active while the pivot key is held and places the selection's
// pivot on the surface under the cursor
//
//===========================================================================//

#ifndef TOOLPIVOTPICKER_H
#define TOOLPIVOTPICKER_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/platform.h"

// AMNOTE: The pivot picker. Hovering puts a candidate pivot on the surface under the cursor, or on the plane through
// the last candidate facing the camera, snapped to the grid; its command PlacePivot makes the candidate the pivot of
// the active selection set (ISelectionSet::unk0168)
class CToolPivotPicker : public CBaseTool
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Starts the immediate-mode drawing of m_unk115 for the active view
	virtual void unk0113() override;
	// AMNOTE: Stops the immediate-mode drawing of m_unk115
	virtual void unk0115() override;
	// AMNOTE: Only in the active view: the first hit's position, or the cursor ray on the plane through m_unk021 facing
	// the camera, goes through the grid snap and becomes m_unk021
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;
	// AMNOTE: The document's grid snap, inverted while the ToggleSnapping modifier is held
	virtual bool unk0146() override;
	virtual bool unk0147() override { return true; }

public:
	// AMNOTE: The candidate pivot; it is kept between uses
	Vector m_unk021;
};

#endif // TOOLPIVOTPICKER_H
