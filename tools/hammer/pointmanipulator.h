//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's point manipulator, the bind target that picks a point of a point gizmo helper
//
//===========================================================================//

#ifndef POINTMANIPULATOR_H
#define POINTMANIPULATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemanipulator.h"
#include "tier0/platform.h"

class CBasePointGizmoHelper;

// AMNOTE: The manipulator of a point gizmo helper (a CBasePointGizmoHelper): its SelectPoint command selects the point
// under the pointer; the helper's gizmo then moves it
class CPointManipulator : public CBaseManipulator
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: pTarget is a CBasePointGizmoHelper
	virtual bool unk111( IManipulatorTarget *pTarget ) override;
	// AMNOTE: Keeps pTarget in m_unk021, gives it the session and creates its CGizmoHelper the first time
	virtual void unk112( IManipulatorTarget *pTarget, int nPart ) override;
	// AMNOTE: "pointManipulator"
	virtual const char *unk113() override;
	// AMNOTE: Keeps nPart in m_unk022 and gives the helper the point under the pointer, -1 when nPart is not a point
	virtual void unk115( CMapView *pView, const Vector2D &vecPos, int nPart ) override;

public:
	// AMNOTE: The helper being edited, NULL for none
	CBasePointGizmoHelper *m_unk021;
	// AMNOTE: The point under the pointer
	int m_unk022;
};

#endif // POINTMANIPULATOR_H
