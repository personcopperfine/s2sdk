//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's box manipulator, the bind target that drags the faces of a box helper
//
//===========================================================================//

#ifndef EDITBOXMANIPULATOR_H
#define EDITBOXMANIPULATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemanipulator.h"
#include "mathlib/vector.h"
#include "tier0/platform.h"

class CEditBoxHelper;

// AMNOTE: The manipulator of a box helper (a CEditBoxHelper): its Drag command moves the face under the pointer along
// its normal, and ToggleEditEdgeFades switches the box between editing its size and its edge fades
class CEditBoxManipulator : public CBaseManipulator
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: pTarget is a CEditBoxHelper
	virtual bool unk111( IManipulatorTarget *pTarget ) override;
	// AMNOTE: Keeps pTarget as a CEditBoxHelper in m_unk021; a new helper also forgets the handle (m_unk024 = -1); it
	// gives the helper the session and the held ToggleEditEdgeFades state
	virtual void unk112( IManipulatorTarget *pTarget, int nPart ) override;
	// AMNOTE: "BoxManipulator"
	virtual const char *unk113() override;
	// AMNOTE: NULL without a handle, else an open hand, a closed hand while dragging
	virtual QCursor *unk114() override;
	// AMNOTE: While no drag runs: nPart becomes the handle (m_unk024), given to the helper as its hovered face
	virtual void unk115( CMapView *pView, const Vector2D &vecPos, int nPart ) override;

public:
	// AMNOTE: The helper being edited, NULL for none
	CEditBoxHelper *m_unk021;
	// AMNOTE: The Drag command's press ran on a handle (it opened the undo operation)
	bool m_unk022;
	// AMNOTE: Where the handle was when the drag began
	Vector m_unk023;
	// AMNOTE: The handle under the pointer or being dragged, -1 for none (0 to 5)
	int m_unk024;
};

#endif // EDITBOXMANIPULATOR_H
