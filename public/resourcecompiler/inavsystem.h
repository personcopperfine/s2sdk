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
	// argument), which is also written out as the nav node/connection data. In the resource compiler, another
	// object also receives the output after this call; the output is then written as the .nav file, as the
	// .navspace and .navflowmap files when those parts are present, and as .navdbg when the first bool is set.
	// In the resource compiler's call the first pointer is null; the fourth argument is a CUtlVector of
	// 120 byte entries, one per record (with a non-zero flag) of the container the physics world is taken
	// from, which the caller destroys afterwards without reading it; the first bool is its "navdbg" option
	// (likely: collect debug data), the second its "navrecastdbg" option and the third is false.
	virtual void unk001( void *, const CNavGenInput &, const IVPhysics2World &, void *, bool, bool, bool, CNavGenOutput * ) = 0;

	// AMNOTE: Loads the "NavSystem" settings block (tile/cell size, region sizes, edge limits, agent hulls
	// and the "NavHullsPreset" from scripts/nav_hulls_presets.vdata) from the game's keyvalues; after one
	// successful load, later calls do not load it again.
	virtual void unk002() = 0;
};

#endif // INAVSYSTEM_H
