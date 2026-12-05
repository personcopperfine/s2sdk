//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: A view the Workshop Tools render a scene into
//
//===========================================================================//

#ifndef ITOOLRENDERABLEVIEWHOST_H
#define ITOOLRENDERABLEVIEWHOST_H
#ifdef _WIN32
#pragma once
#endif

#include "mathlib/camera.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

struct PickContextHitUnk_t;

// AMNOTE: Placeholder name; the camera of a view. Its position is the one of m_Frustum; changing an angle, the base
// orientation, the viewport size or the zoom recomputes m_Frustum
struct ToolCameraUnk_t
{
	// AMNOTE: The yaw in degrees, kept in [0, 360)
	float m_unk001;
	// AMNOTE: The pitch in degrees, clamped to [-90, 90]
	float m_unk002;
	// AMNOTE: The roll in degrees, kept in [0, 360)
	float m_unk003;
	// AMNOTE: The orientation the angles are applied in, identity by default; the frustum's angles are this matrix
	// times the rotation of m_unk001 to m_unk003
	matrix3x4_t m_unk004;
	// AMNOTE: The viewport width and height in pixels
	float m_unk005;
	float m_unk006;
	// AMNOTE: The zoom of an orthographic camera, 1 by default: its frustum is the viewport size divided by it
	float m_unk007;
	CFrustum m_Frustum;
};

// AMNOTE: Placeholder for an 8-byte value returned by IToolRenderableViewHost::unk104: two floats, x then y
struct ToolRenderableViewHostUnk8_t
{
	uint64 m_unk001;
};

abstract_class IToolRenderableViewHost
{
public:
	virtual void *unk001() = 0;
	// AMNOTE: Returns the same as unk001
	virtual void *unk002() = 0;
	virtual int unk003() = 0;
	virtual bool unk004() = 0;
	virtual bool unk005() = 0;
	// AMNOTE: Returns the same as GetCamera
	virtual ToolCameraUnk_t *unk006() = 0;
	virtual ToolCameraUnk_t *GetCamera() = 0;
	// AMNOTE: Projects a world position to the view: writes x and y in the view widget's pixels (from the top left,
	// scaled by the camera's viewport size) to the first argument from the Vector the second points at; true when the
	// point's depth is within the near and far planes
	virtual bool unk101( float *, void * ) = 0;
	virtual void unk102() = 0;
	// AMNOTE: Writes the viewport rectangle
	virtual void unk103( int * ) = 0;
	// AMNOTE: The pointer position in the view widget's pixels: the input bind manager's position
	// (CQInputBindManager::m_unk002, m_unk003) mapped through the view's window; zeros without a window
	virtual ToolRenderableViewHostUnk8_t unk104() = 0;
	virtual void unk105( void *, void * ) = 0;
	virtual void unk106( void *, void * ) = 0;
	// AMNOTE: Picks under pPos into pHits, sorted, the first hit first; returns the hit count
	virtual int unk107( float *pPos, CUtlVector< PickContextHitUnk_t > *pHits, int nUnk, int nUnk2, int *pUnk ) { return 0; }
	// AMNOTE: unk107 with the same arguments, copies the first hit to pHit; returns the hit count
	virtual int unk108( float *pPos, PickContextHitUnk_t *pHit, int nUnk, int nUnk2, int *pUnk ) { return 0; }
	// AMNOTE: nTag is an 8-character tag ("tagvis", "viewport")
	virtual bool unk109( uint64 nTag, void *pOut ) { return false; }
	virtual int unk1010() { return 0; }
	virtual void *unk1011() { return NULL; }
};

#endif // ITOOLRENDERABLEVIEWHOST_H
