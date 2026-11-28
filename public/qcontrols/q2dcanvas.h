//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The camera of the tools' 2D canvas widgets, the target of the 2DCanvasCamera input bindings
//
//===========================================================================//

#ifndef Q2DCANVAS_H
#define Q2DCANVAS_H
#ifdef _WIN32
#pragma once
#endif

#include "toolutils2/ibindtarget.h"
#include "mathlib/vector2d.h"
#include "tier0/platform.h"

// AMNOTE: The canvas interface a 2D canvas widget implements and its camera calls: the canvas point of a widget
// pixel, the redraw, the widget's width and height in pixels and its device pixel ratio
class C2DCanvasBase;

// AMNOTE: The view of a 2D canvas: a canvas point is a widget pixel times m_unk013 plus m_unk012
class C2DCanvasCamera : public IBindTarget
{
public:
	virtual ~C2DCanvasCamera();
	virtual CBaseBindTargetDescriptor *unk105() override;

public:
	// AMNOTE: The canvas the camera belongs to, redrawn after every change
	C2DCanvasBase *m_unk011;
	// AMNOTE: The canvas point at the widget's top left pixel, 0, 0 by default
	Vector2D m_unk012;
	// AMNOTE: The zoom: canvas units per widget pixel, 1 by default, kept in [m_unk017, m_unk018]
	float m_unk013;
	// AMNOTE: The canvas is redrawn after a change only while this is 0 or less
	int m_unk014;
	// AMNOTE: The mouse drag in progress: 0 none, 1 pan, 2 zoom
	int m_unk015;
	// AMNOTE: The direction of the current zoom drag, set by its first movement: 1 for a positive, 2 for a negative one;
	// a movement the other way ends the drag's zoom
	int m_unk016;
	// AMNOTE: The smallest and the largest zoom, 0.2 and 7 by default
	float m_unk017;
	float m_unk018;
	// AMNOTE: A zoom step rounds the zoom to a multiple of this, 0.1 by default; 0 disables the zoom steps
	float m_unk019;
	// AMNOTE: The relative size of a zoom step, 0.1 by default
	float m_unk0110;
};

#endif // Q2DCANVAS_H
