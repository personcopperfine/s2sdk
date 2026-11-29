//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's path point manipulator, the bind target that slides a path position helper along its path
//
//===========================================================================//

#ifndef PATHPOINTMANIPULATOR_H
#define PATHPOINTMANIPULATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemanipulator.h"
#include "tier0/platform.h"

class CPathPositionHelper;

// AMNOTE: The manipulator of a path position helper (a CPathPositionHelper): its Drag command moves the helper's
// position along its path to the point nearest the pointer and writes it to the helper's keyvalues
class CPathPointManipulator : public CBaseManipulator
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: pTarget is a CPathPositionHelper
	virtual bool unk111( IManipulatorTarget *pTarget ) override;
	// AMNOTE: Keeps pTarget in m_unk021; the old helper is no longer hovered
	virtual void unk112( IManipulatorTarget *pTarget, int nPart ) override;
	// AMNOTE: "PathPointManipulator"
	virtual const char *unk113() override;
	// AMNOTE: An open hand, a closed hand while dragging
	virtual QCursor *unk114() override;
	// AMNOTE: While no drag runs the helper is hovered
	virtual void unk115( CMapView *pView, const Vector2D &vecPos, int nPart ) override;

public:
	// AMNOTE: The helper being edited, NULL for none
	CPathPositionHelper *m_unk021;
	// AMNOTE: The Drag command's press ran (it opened the undo operation)
	bool m_unk022;
};

#endif // PATHPOINTMANIPULATOR_H
