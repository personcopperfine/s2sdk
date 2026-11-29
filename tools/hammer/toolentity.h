//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's entity tool, which places point entities of the class its panel shows
//
//===========================================================================//

#ifndef TOOLENTITY_H
#define TOOLENTITY_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/platform.h"

// AMNOTE: The entity tool. A click in a 3D view creates an entity of the panel's class at the point under the cursor;
// a click or a drag in a 2D view places a point that the tool holds until Enter creates the entity there
class CToolEntity : public CBaseTool3D
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Also creates the panel, a CQToolEntityUI
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Also deletes the panel
	virtual void unk012( CHammerEditorSession *pSession ) override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: The cross cursor
	virtual QCursor *unk0143( CMapView *pView ) override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;
	// AMNOTE: 1 when the tool holds a point and vecPos is within 8 pixels of where pView shows it
	virtual int unk021( CMapView *pView, const Vector2D &vecPos, int nUnk ) override;
	// AMNOTE: Sets the drag offset of m_unk031 to vecOrigin; with snapping on, the offset is snapped so that the moved
	// point is on the grid. False when it did not change
	virtual bool unk022( const Vector &vecOrigin ) override;
	// AMNOTE: Ends the drag; with bCommit moves m_unk031 by the drag offset and marks the tool as holding it
	virtual void unk024( bool bCommit ) override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the held point, moved by the drag offset while a drag runs
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: The point a click or a drag in a 2D view placed, where the create command makes the entity; it is held
	// while CBaseTool::m_unk114 is clear
	Vector m_unk031;
	// AMNOTE: The tool's panel, a CQToolEntityUI. The entity class and the random yaw option are read from its widgets
	QWidget *m_unk032;
};

#endif // TOOLENTITY_H
