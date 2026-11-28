//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's barn light manipulator, the bind target that drags the handles of a barn light helper
//
//===========================================================================//

#ifndef BARNLIGHTMANIPULATOR_H
#define BARNLIGHTMANIPULATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemanipulator.h"
#include "mathlib/vector.h"
#include "tier0/platform.h"

class CBarnLightHelper;

// AMNOTE: The manipulator of a barn light helper (a CBarnLightHelper): its Drag command moves the handle under the
// pointer, and the helper writes the light's size, shear, range and skirts from it
class CBarnLightManipulator : public CBaseManipulator
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: pTarget is a CBarnLightHelper
	virtual bool unk111( IManipulatorTarget *pTarget ) override;
	// AMNOTE: Keeps pTarget as a CBarnLightHelper in m_unk021; a new helper also forgets the handle (m_unk024 = -1)
	virtual void unk112( IManipulatorTarget *pTarget, int nPart ) override;
	// AMNOTE: "BarnLightManipulator"
	virtual const char *unk113() override;
	// AMNOTE: NULL without a handle, else an open hand, a closed hand while dragging
	virtual QCursor *unk114() override;
	// AMNOTE: While no drag runs: nPart becomes the handle (m_unk024), given to the helper as its hovered handle
	virtual void unk115( CMapView *pView, const Vector2D &vecPos, int nPart ) override;

public:
	// AMNOTE: The helper being edited, NULL for none
	CBarnLightHelper *m_unk021;
	// AMNOTE: The Drag command's press ran on a handle (it opened the undo operation)
	bool m_unk022;
	// AMNOTE: Where the handle was when the drag began
	Vector m_unk023;
	// AMNOTE: The handle under the pointer or being dragged, -1 for none
	int m_unk024;
};

#endif // BARNLIGHTMANIPULATOR_H
