//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: Navigation mesh generation system.
//
//===========================================================================//

#ifndef INAVSYSTEM_H
#define INAVSYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"

class CNavGenInput;
class CNavGenOutput;
class IVPhysics2World;

abstract_class INavSystem : public IAppSystem
{
public:
	// AMNOTE: Likely runs a nav generation pass: it makes sure the nav settings are loaded first, then builds
	// the nav data from the generation input and the physics world, and fills the generation output (the last
	// argument), which is also written out as the nav node/connection data. The bool arguments are switches
	// of that pass.
	virtual void unk001( void *, const CNavGenInput &, const IVPhysics2World &, void *, bool, bool, bool, CNavGenOutput * ) = 0;

	// AMNOTE: Loads the "NavSystem" settings block (tile/cell size, region sizes, edge limits, agent hulls
	// and the "NavHullsPreset" from scripts/nav_hulls_presets.vdata) from the game's keyvalues; after one
	// successful load, later calls do not load it again.
	virtual void unk002() = 0;
};

#endif // INAVSYSTEM_H
