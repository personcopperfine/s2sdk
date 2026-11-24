//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's asset spray tool, which scatters prop_static entities over the surface under the cursor
//
//===========================================================================//

#ifndef TOOLASSETSPRAY_H
#define TOOLASSETSPRAY_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/platform.h"

// AMNOTE: The asset spray tool. A left drag in a view sprays the elements of the active world's spray data around the
// surface under the cursor, an erase drag removes sprayed props around it, a middle drag sets the brush radius. The
// element list, the counts, the spacing, the radius and the per element scale and rotation ranges are in that spray
// data, which the panel edits; the tool holds the panel, the last hit and the radius drag
class CToolAssetSpray : public CBaseTool
{
public:
	virtual ~CToolAssetSpray();
	// AMNOTE: Unless a radius drag runs, hit-tests the view manager's view under its cursor to move the brush, without
	// spraying
	virtual void unk101() override;
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Puts the panel, a CQAssetSprayUI of the active world's spray data, into pParent in a QVBoxLayout
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Registers the tool's event bindings on the document, one of which rebuilds the panel and one updates the
	// spray data's instances, then updates the instances
	virtual void unk0113() override;
	// AMNOTE: Clears m_unk022
	virtual void unk0115() override;

	// IToolRenderCallbacks
	// AMNOTE: While m_unk023, m_unk024 or m_unk027 is set, draws the brush at m_unk025: a line along m_unk026 and two
	// circles a little wider than the spray data's radius, red while erasing, else green
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolAssetSpray >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The tool's panel, a CQAssetSprayUI, NULL while the tool is not the active one. The handlers reach the
	// spray data through it
	QWidget *m_unk022;
	// AMNOTE: The last hit test found a surface
	bool m_unk023;
	// AMNOTE: An erase stroke runs: the hit erases instead of spraying
	bool m_unk024;
	// AMNOTE: The position and the normal of the last hit; the spray and the erase use them. The constructor sets the
	// normal to (0, 0, 1)
	Vector m_unk025;
	Vector m_unk026;
	// AMNOTE: A radius drag runs
	bool m_unk027;
	// AMNOTE: The cursor position in the view and the brush radius when the radius drag began
	Vector2D m_unk028;
	float m_unk029;
	// AMNOTE: The widget unk016 was given and the QVBoxLayout it made in it; the panel is rebuilt into them
	QWidget *m_unk0210;
	void *m_unk0211;
};

#endif // TOOLASSETSPRAY_H
