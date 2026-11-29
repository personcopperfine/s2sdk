//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The camera of a tools view, the target of the Camera input bindings
//
//===========================================================================//

#ifndef BINDABLECAMERA_H
#define BINDABLECAMERA_H
#ifdef _WIN32
#pragma once
#endif

#include "toolutils2/ibindtarget.h"
#include "toolutils2/ibindablecamerascene.h"
#include "toolutils2/itoolrenderableviewhost.h"
#include "mathlib/camera.h"
#include "mathlib/vector2d.h"
#include "tier0/platform.h"

// AMNOTE: The camera of a view and the target of the Camera input bindings. The view's frame step calls it once
// per frame: it integrates the held movement commands, which have no handler of their own, and has the scene redraw
// when m_unk117 is set
class CBindableCamera : public IBindTarget
{
public:
	virtual ~CBindableCamera();
	// AMNOTE: The Camera command contexts: 1 for an orthographic camera, 2 for a perspective one, 8 added for the zoom
	// commands; a perspective camera that moves by the keyboard or a held mouse mode gives 4 (the speed commands)
	// instead of 8
	virtual int unk104() override;
	virtual CBaseBindTargetDescriptor *unk105() override;

public:
	// AMNOTE: Set whenever the camera moves
	bool m_unk011;
	uint8 m_unk012;
	// AMNOTE: Set while a held mouse camera mode has the mouse, cleared when it ends
	bool m_unk013;
	// AMNOTE: The pan factor in world units per pixel, at most 8 per axis: a held mouse mode measures it at its start
	// at the depth under the cursor, else the scene's pan speed; both 2 until then
	Vector2D m_unk014;
	// AMNOTE: While set the mouse rotates the camera through its base orientation and keeps the roll; clearing it
	// sets the roll to 0
	bool m_unk015;
	// AMNOTE: The move speed scale was changed from its default
	bool m_unk016;
	// AMNOTE: The move speed scale, 1 by default, in [0.001, 10]
	float m_unk017;
	// AMNOTE: The move speed scale the speed message shows, -1 while none is shown
	float m_unk018;
	// AMNOTE: Set while a held movement command moved the camera in the last frame step
	bool m_unk019;
	uint8 m_unk0110;
	// AMNOTE: The 3D mouse control is toggled on (fly mode)
	bool m_unk0111;
	// AMNOTE: The tool framework's answer the cursor flags of the three 3D mouse modes were last set from
	bool m_unk0112;
	uint8 m_unk0113[20];
	CFrustum m_unk0114;
	CFrustum m_unk0115;
	int m_unk0116;
	int m_unk0117;
	int m_unk0118;
	uint8 m_unk0119[36];
	// AMNOTE: The camera the view renders with; a field of view of -1 in its frustum makes it orthographic
	ToolCameraUnk_t m_unk0120;
	// AMNOTE: The view the camera moves through
	IBindableCameraScene *m_pScene;
	// AMNOTE: The time of the last frame step in milliseconds
	int m_unk111;
	// AMNOTE: The movement velocity along the camera's forward, right and up axes
	Vector m_unk112;
	// AMNOTE: The top speeds along the three axes: the scene's forward speed, and three quarters of it for the other two
	Vector m_unk113;
	// AMNOTE: The accelerations along the three axes: each top speed over the scene's time to top speed
	Vector m_unk114;
	// AMNOTE: The distance to the point a perspective camera orbits and zooms toward, in [-100000, 100000]
	float m_unk115;
	// AMNOTE: The distance to the framed point when the camera was last framed; scales a zoom step
	float m_unk116;
	// AMNOTE: The scene has to update the view: the next frame step tells it and clears this
	bool m_unk117;
	uint8 m_unk118[36];
	// AMNOTE: Lock camera height: a held mouse mode keeps the camera's height
	bool m_unk119;
	// AMNOTE: The scene's mouse wheel zoom sensitivity
	int m_unk1110;
	int m_unk1111;
	// AMNOTE: The scene's default distance to the point the camera orbits; framing bounds of no size keeps this distance
	int m_unk1112;
	// AMNOTE: The smallest zoom of an orthographic camera is the smaller viewport side over this
	float m_unk1113;
	// AMNOTE: The largest zoom of an orthographic camera, 256 by default
	float m_unk1114;
	// AMNOTE: The ids of the messages the view shows for fly mode, the height lock and the move speed, 0 while none
	int m_unk1115;
	int m_unk1116;
	int m_unk1117;
};

#endif // BINDABLECAMERA_H
