//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's point-on-line manipulator, the bind target that slides a point along a line
//
//===========================================================================//

#ifndef POINTONLINEMANIPULATOR_H
#define POINTONLINEMANIPULATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemanipulator.h"
#include "tier0/platform.h"

class IPointOnLine;

// AMNOTE: The manipulator of an IPointOnLine (the RTTI name of the interface; no table of its own is in the binary):
// its Drag command projects the pointer onto the line and hands the result to the owner. The interface's slots as this
// class calls them: 0 the line's two ends, 1 the current fraction, 2 sets the fraction (a float), 3 hovered (bool), 4
// dragging (bool), 5 the drag begins
class CPointOnLineManipulator : public CBaseManipulator
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: pTarget is a IPointOnLine
	virtual bool unk111( IManipulatorTarget *pTarget ) override;
	// AMNOTE: Keeps pTarget in m_unk022; the old one gets slot 3 with false, the new one with true
	virtual void unk112( IManipulatorTarget *pTarget, int nPart ) override;
	// AMNOTE: "pointOnLineManipulator"
	virtual const char *unk113() override;
	// AMNOTE: An open hand, a closed hand while dragging
	virtual QCursor *unk114() override;

public:
	// AMNOTE: The Drag command's press ran
	bool m_unk021;
	// AMNOTE: The line being edited, NULL for none
	IPointOnLine *m_unk022;
};

#endif // POINTONLINEMANIPULATOR_H
