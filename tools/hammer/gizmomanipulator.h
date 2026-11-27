//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's gizmo manipulator, the bind target that drags a tool's transform gizmo in a map view
//
//===========================================================================//

#ifndef GIZMOMANIPULATOR_H
#define GIZMOMANIPULATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemanipulator.h"
#include "mathlib/vector2d.h"
#include "tier0/platform.h"

class CGizmoHelper;

// AMNOTE: The manipulator of a tool's gizmo helper (a CGizmoHelper, whose CGizmo is 0xD8 bytes in): its Drag command
// drives the gizmo with the pointer of the active view, its modifiers set the gizmo's modifier state, and its
// GizmoApplyValue ends a running drag and applies the gizmo's typed value
class CGizmoManipulator : public CBaseManipulator
{
public:
	// AMNOTE: Bit 0 while a gizmo drag runs (m_unk024): AbortDrag and StampClone need it
	virtual int unk104() override { return m_unk024 ? 1 : 0; }
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: pTarget is a CGizmoHelper
	virtual bool unk111( IManipulatorTarget *pTarget ) override;
	// AMNOTE: Clears the modifier state of the old gizmo, keeps pTarget as a CGizmoHelper in m_unk021 and gives its gizmo
	// the held LockedManipulation, AlternateManipulation and ToggleSnapping modifiers
	virtual void unk112( IManipulatorTarget *pTarget, int nPart ) override;
	// AMNOTE: "gizmo"
	virtual const char *unk113() override;
	// AMNOTE: The gizmo's hover (IGizmo::unk004)
	virtual void unk115( CMapView *pView, const Vector2D &vecPos, int nPart ) override;

public:
	// AMNOTE: The gizmo helper being edited, NULL for none
	CGizmoHelper *m_unk021;
	// AMNOTE: Where the drag began, in the view widget's pixels: the pointer, or the gizmo's pivot projected to the view
	// in GIZMO_MODE_TRANSLATE
	Vector2D m_unk022;
	// AMNOTE: The Drag command's press ran on a view
	bool m_unk023;
	// AMNOTE: The gizmo drag began (the first move after the press)
	bool m_unk024;
};

#endif // GIZMOMANIPULATOR_H
