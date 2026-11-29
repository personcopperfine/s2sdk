//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's sphere manipulator, the bind target that drags the radius of a sphere helper
//
//===========================================================================//

#ifndef SPHEREMANIPULATOR_H
#define SPHEREMANIPULATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemanipulator.h"
#include "tier0/platform.h"

class CSphereHelper;

// AMNOTE: The manipulator of a sphere helper (a CSphereHelper): its Drag command sets the sphere's radius to the
// distance from the centre to the pointer, in a 2D view only (CMapView +0x84, the view type, 0 to 2)
class CSphereManipulator : public CBaseManipulator
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: pTarget is a CSphereHelper
	virtual bool unk111( IManipulatorTarget *pTarget ) override;
	// AMNOTE: Keeps pTarget as a CSphereHelper in m_unk021
	virtual void unk112( IManipulatorTarget *pTarget, int nPart ) override;
	// AMNOTE: "sphereManipulator"
	virtual const char *unk113() override;
	// AMNOTE: A vertical resize cursor over parts 1 and 2, a horizontal one over parts 3 and 4
	virtual QCursor *unk114() override;
	// AMNOTE: Keeps nPart in m_unk023
	virtual void unk115( CMapView *pView, const Vector2D &vecPos, int nPart ) override;

public:
	// AMNOTE: The sphere helper being edited, NULL for none
	CSphereHelper *m_unk021;
	// AMNOTE: The Drag command's press ran (it opened the undo operation)
	bool m_unk022;
	// AMNOTE: The part of the sphere under the pointer
	int m_unk023;
};

#endif // SPHEREMANIPULATOR_H
