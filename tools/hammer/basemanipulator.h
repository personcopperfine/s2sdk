//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The base of Hammer's manipulators, the bind targets that drag the handles of a helper in a map view, and
// the session's manipulator manager that picks one for the helper under the pointer
//
//===========================================================================//

#ifndef BASEMANIPULATOR_H
#define BASEMANIPULATOR_H
#ifdef _WIN32
#pragma once
#endif

#include "toolutils2/ibindtarget.h"
#include "mapdoclib/mapnode.h"
#include "mathlib/vector2d.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CHammerEditorSession;
class CMapView;
class QCursor;

// AMNOTE: A manipulator: the bind target whose commands drag the handles of one kind of helper. The manipulator
// manager makes it current for the helper under the pointer and hands it that helper with unk112
class CBaseManipulator : public IBindTarget
{
public:
	virtual ~CBaseManipulator();
	// AMNOTE: pTarget is a helper of the manipulator's kind
	virtual bool unk111( IManipulatorTarget *pTarget ) = 0;
	// AMNOTE: Makes pTarget (NULL for none) the helper the manipulator edits; nPart is the part of it under the pointer
	virtual void unk112( IManipulatorTarget *pTarget, int nPart ) = 0;
	// AMNOTE: The manipulator's name, the one IManipulatorTarget::unk001 of a helper returns ("gizmo", "BoxManipulator")
	virtual const char *unk113() = 0;
	// AMNOTE: The cursor over the helper, NULL for the view's own
	virtual QCursor *unk114() { return nullptr; }
	// AMNOTE: The pointer moved to vecPos in pView over part nPart of the helper
	virtual void unk115( CMapView *pView, const Vector2D &vecPos, int nPart ) {}

public:
	// AMNOTE: The session; set when the manipulator manager creates the manipulator
	CHammerEditorSession *m_unk011;
};

// AMNOTE: Incomplete class, only the manipulators and the current one are known. The session's manipulator manager.
// It creates one manipulator of each kind, and on every pointer move over a helper in a map view it makes current the
// one whose name is the helper's IManipulatorTarget::unk001 and that accepts it (CBaseManipulator::unk111)
class CManipulatorManager
{
public:
	// AMNOTE: CToolEventMapRegistrationHelper< CManipulatorManager >; it listens to EventHelperRemovedFromDocument_t,
	// which drops the current target when its helper leaves the document
	uint64 m_unk001[6];
	// AMNOTE: The current manipulator, NULL for none
	CBaseManipulator *m_unk002;
	// AMNOTE: The helper the current manipulator edits
	IManipulatorTarget *m_unk003;
	// AMNOTE: CSphereManipulator, CEditBoxManipulator, CRectangleManipulator, CGizmoManipulator, CPointManipulator,
	// CPointOnLineManipulator, CStaticPointManipulator, CBarnLightManipulator, CAxisRotatorManipulator and
	// CPathPointManipulator, in this order
	CUtlVector< CBaseManipulator * > m_unk004;
};

#endif // BASEMANIPULATOR_H
