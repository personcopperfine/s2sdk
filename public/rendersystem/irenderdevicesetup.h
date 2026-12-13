//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: Render device setup interface implemented by the application framework
//
//===========================================================================//

#ifndef IRENDERDEVICESETUP_H
#define IRENDERDEVICESETUP_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"

abstract_class IRenderDeviceSetup
{
public:
	// AMNOTE: Likely picks the display adapter (honoring the command line adapter number, falling back
	// to the software rasterizer when no adapter exists), creates the render device and registers it
	// as "RenderDevice003" and "RenderHardwareConfig002" with the application's systems.
	// Returns false when the requested adapter number is too high or the video mode could not be set.
	virtual bool unk001() = 0;
};

#endif // IRENDERDEVICESETUP_H
