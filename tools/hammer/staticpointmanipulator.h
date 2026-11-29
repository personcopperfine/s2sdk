//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's static point manipulator, the bind target that forwards clicks and the wheel to a static point
//
//===========================================================================//

#ifndef STATICPOINTMANIPULATOR_H
#define STATICPOINTMANIPULATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemanipulator.h"
#include "tier0/platform.h"

class IStaticPoint;

// AMNOTE: The manipulator of an IStaticPoint (the RTTI name of the interface; no table of its own is in the binary):
// its commands forward to the owner. The interface's slots as this class calls them: 0 the cursor, 1 hovered (bool,
// part), 2 Click, 3 MouseWheelUp, 4 MouseWheelDown
class CStaticPointManipulator : public CBaseManipulator
{
public:
	// AMNOTE: 1, and 2 when the pointer is over the point in a 3D view (m_unk022): the wheel commands need bit 2
	virtual int unk104() override { return m_unk022 ? 2 : 1; }
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: pTarget is a IStaticPoint
	virtual bool unk111( IManipulatorTarget *pTarget ) override;
	// AMNOTE: Keeps pTarget in m_unk021; the old one gets slot 1 with false, the new one with true
	virtual void unk112( IManipulatorTarget *pTarget, int nPart ) override;
	// AMNOTE: "staticPointManipulator"
	virtual const char *unk113() override;
	// AMNOTE: The point's cursor (its slot 0) in a 3D view, else a default one
	virtual QCursor *unk114() override;
	// AMNOTE: m_unk022 = pView is a 3D view (CMapView +0x84, the view type, above 2)
	virtual void unk115( CMapView *pView, const Vector2D &vecPos, int nPart ) override;

public:
	// AMNOTE: The point being edited, NULL for none
	IStaticPoint *m_unk021;
	// AMNOTE: The pointer is over it in a 3D view
	bool m_unk022;
};

#endif // STATICPOINTMANIPULATOR_H
