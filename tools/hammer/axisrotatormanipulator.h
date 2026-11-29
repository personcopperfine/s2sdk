//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's axis rotator manipulator, the bind target that turns an axis rotator helper
//
//===========================================================================//

#ifndef AXISROTATORMANIPULATOR_H
#define AXISROTATORMANIPULATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemanipulator.h"
#include "tier0/platform.h"

class CAxisRotatorHelper;

// AMNOTE: The manipulator of an axis rotator helper (a CAxisRotatorHelper): its Drag command turns the helper's angle
// about its axis and writes it to the helper's keyvalue; all drag state is in the helper
class CAxisRotatorManipulator : public CBaseManipulator
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: pTarget is a CAxisRotatorHelper
	virtual bool unk111( IManipulatorTarget *pTarget ) override;
	// AMNOTE: Keeps pTarget in m_unk021; the old helper forgets its hovered part
	virtual void unk112( IManipulatorTarget *pTarget, int nPart ) override;
	// AMNOTE: "AxisRotatorManipulator"
	virtual const char *unk113() override;
	// AMNOTE: The cursor of the helper's hovered part and drag state
	virtual QCursor *unk114() override;
	// AMNOTE: While the helper is not dragged: its hovered part (0 or 1, else -1) becomes nPart
	virtual void unk115( CMapView *pView, const Vector2D &vecPos, int nPart ) override;

public:
	// AMNOTE: The helper being edited, NULL for none
	CAxisRotatorHelper *m_unk021;
};

#endif // AXISROTATORMANIPULATOR_H
