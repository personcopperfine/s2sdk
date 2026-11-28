//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The light rig of a tool scene widget, the target of the LightingControl input bindings
//
//===========================================================================//

#ifndef LIGHTINGCONTROLRIG_H
#define LIGHTINGCONTROLRIG_H
#ifdef _WIN32
#pragma once
#endif

#include "toolutils2/ibindtarget.h"
#include "toolscenenodes/toolscene.h"
#include "tier0/utlstring.h"
#include "tier0/platform.h"

// AMNOTE: Incomplete class. The lights of a tool scene: a rig of toolscenelightrigs.vdata, built as scene nodes under
// m_unk016 and turned by the mouse
class CLightingControlRig : public IBindTarget
{
public:
	virtual ~CLightingControlRig();
	virtual CBaseBindTargetDescriptor *unk105() override;

public:
	// AMNOTE: The rig list of toolscenelightrigs.vdata the rig is chosen from, given to the constructor
	int m_unk011;
	// AMNOTE: When m_unk014 is NULL, the object at +0xE90 of this one gives the bounds
	void *m_unk012;
	// AMNOTE: The scene the rig's nodes are created in; without one no node is built
	void *m_unk013;
	// AMNOTE: The object whose bounds the rig is centred on
	void *m_unk014;
	// AMNOTE: The parent of m_unk019
	CToolSceneNode *m_unk015;
	// AMNOTE: The rig's root node: its visibility switches the lights, its transform turns them
	CToolSceneNode *m_unk016;
	// AMNOTE: A child of m_unk016, hidden when built, shown while the lights are turned
	CToolSceneNode *m_unk017;
	// AMNOTE: A child of m_unk016
	CToolSceneNode *m_unk018;
	// AMNOTE: A child of m_unk015
	CToolSceneNode *m_unk019;
	CUtlString m_unk0110;
	uint8 m_unk0111[6288];
	void *m_unk0112;
	// AMNOTE: The rig's roll, pitch and yaw in radians; turning the lights adds a hundredth of the mouse movement to the
	// pitch and the yaw
	float m_unk0113[3];
	// AMNOTE: The index of the rig in its list, kept below the list's count
	int m_unk0114;
	bool m_unk0115;
	bool m_unk0116;
	int m_unk0117;
	int m_unk0118;
	bool m_unk0119;
	uint8 m_unk0120[27];
};

#endif // LIGHTINGCONTROLRIG_H
