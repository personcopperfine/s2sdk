//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The static overlay node of a Hammer map document
//
//===========================================================================//

#ifndef MAPSTATICOVERLAY_H
#define MAPSTATICOVERLAY_H
#ifdef _WIN32
#pragma once
#endif

#include "mapdoclib/mapmesh.h"
#include "hammer/mapviewmgr.h"
#include "tier0/platform.h"

// AMNOTE: Incomplete class. A mesh that is projected onto the surfaces behind it; adds no virtual to CMapMesh.
// CMapMesh's members end at +0x3C38, so the listener base sits there and the members start at +0x3C40
class CMapStaticOverlay : public CMapMesh, public IBoundingBoxChangeListener
{
public:
	// AMNOTE: Holds the projection settings, the render order (an int at +0x14) and the material adjustment
	// struct (at +0x20)
	uint8 m_unk001[144];
};

#endif // MAPSTATICOVERLAY_H
