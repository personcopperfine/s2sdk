//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: IRenderHardwareConfig, the hardware and render system settings of the renderer
//
//===========================================================================//

#ifndef IRENDERHARDWARECONFIG_H
#define IRENDERHARDWARECONFIG_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"

abstract_class IRenderHardwareConfig
{
public:
	// Returns a 32-bit value stored in the object.
	virtual uint32 unk001() = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk002() = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk003() = 0;

	// Returns a 64-bit value stored in the object.
	virtual uint64 unk004() = 0;

	// Returns a 32-bit value stored in the object; unk0037 compares it with 120.
	virtual int unk005() = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk006() = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk007() = 0;

	// Returns a flag stored in the object.
	virtual bool unk008() = 0;

	// Returns a flag stored in the object.
	virtual bool unk009() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0010() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0011() = 0;

	// Returns a string stored in the object; likely the name of the graphics device.
	virtual const char *unk0012() = 0;

	// Returns a 32-bit value stored in the object; likely the render system (unk0015 compares it with 5, the value unk0016 names "Vulkan").
	virtual uint32 unk0013() = 0;

	// Returns a second 32-bit value stored in the object when it is not 0, otherwise what unk0013 returns.
	virtual uint32 unk0014() = 0;

	// Returns 0 or 2. Returns 0 when unk0013 returns 5; otherwise the result depends on the OS type, command line parameters and state held by the DLL.
	virtual int unk0015() = 0;

	// Returns a short name for a render system value: 0 "None", 2 "DX11", 4 "Empty", 5 "Vulkan".
	// AMNOTE: Any other value gives "Invalid rendersystem %d" in a static buffer of 100 characters shared by all callers.
	virtual const char *unk0016( int nRenderSystem ) = 0;

	// Returns a display name for a render system value: 0 "None", 2 "Direct3D 11", 4 "Empty", 5 "Vulkan".
	// AMNOTE: Any other value gives "Invalid rendersystem %d" in a static buffer of 100 characters shared by all callers.
	virtual const char *unk0017( int nRenderSystem ) = 0;

	// Returns the command line switch for a render system value: 0 "<none>", 2 "-dx11", 4 "-empty", 5 "-vulkan".
	// AMNOTE: Any other value gives "<invalid %d>" in a static buffer of 100 characters shared by all callers.
	virtual const char *unk0018( int nRenderSystem ) = 0;

	// Appends two entries to the list pvecEntries points to, each a display name, a command line switch and a render system value: "Direct3D 11", "-dx11", 2 and "Vulkan", "-vulkan", 5.
	// Returns what unk0022 returns for the value unk0013 returns on that list.
	virtual int unk0019( void *pvecEntries ) = 0;

	// Returns the index of the entry in the list pvecEntries points to whose first string equals pszName (case insensitive; a missing string is likely compared as an empty one), or -1.
	virtual int unk0020( const void *pvecEntries, const char *pszName ) = 0;

	// Returns the index of the entry in the list pvecEntries points to whose second string equals pszSwitch (case insensitive; a missing string is likely compared as an empty one), or -1.
	virtual int unk0021( const void *pvecEntries, const char *pszSwitch ) = 0;

	// Returns the index of the first entry whose int equals nRenderSystem, or -1.
	virtual int unk0022( const void *pvecEntries, int nRenderSystem ) = 0;

	// Returns one of two flags stored in the object; bFlag selects which.
	virtual bool unk0023( bool bFlag ) = 0;

	// Likely forwards both arguments to a virtual method of the render device interface and returns its result.
	virtual bool unk0024( uint32 nValue, uint8 nOption ) = 0;

	// Looks nOption up in a table of six bytes held by the DLL (the first entry when it is not found). Steps toward the front of the table while unk0024( nValue, entry ) returns false
	// and returns the entry it stops at; the first entry is returned without a check.
	virtual uint8 unk0025( uint32 nValue, uint8 nOption ) = 0;

	// Returns a flag stored in the object.
	virtual bool unk0026() = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk0027() = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk0028() = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk0029() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0030() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0031() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0032() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0033() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0034() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0035() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0036() = 0;

	// Returns true when a flag stored in the object is set and unk005 returns at least 120.
	virtual bool unk0037() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0038() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0039() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0040() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0041() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0042() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0043() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0044() = 0;

	// Returns a 16-bit value stored in the object.
	virtual uint16 unk0045() = 0;

	// Returns a 16-bit value stored in the object.
	virtual uint16 unk0046() = 0;

	// Returns 0 when unk0034 returns false. Otherwise returns 1 when a 32-bit value stored in the object is 4318, 2 when it is 4098 or 4130, and 0 for anything else.
	// Likely the values are PCI vendor ids (4318 = 0x10DE, 4098 = 0x1002, 4130 = 0x1022).
	virtual int unk0047() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0048() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0049() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0050() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0051() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0052() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0053() = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk0054() = 0;

	// Copies three 32-bit values stored in the object to pOut and returns pOut.
	virtual uint32 *unk0055( uint32 *pOut ) = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk0056() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0057() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0058() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0059() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0060() = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk0061() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0062() = 0;

	// Writes two 32-bit values stored in the object to the arguments; a null argument is skipped.
	virtual void unk0063( uint32 *pFirst, uint32 *pSecond ) = 0;

	// Returns a 32-bit value stored in the object.
	virtual uint32 unk0064() = 0;

	// Writes two 32-bit values stored in the object to the arguments; a null argument is skipped.
	virtual void unk0065( uint32 *pFirst, uint32 *pSecond ) = 0;

	// Writes two 32-bit values stored in the object to the arguments; a null argument is skipped.
	virtual void unk0066( uint32 *pFirst, uint32 *pSecond ) = 0;

	// Returns a flag stored in the object.
	virtual bool unk0067() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0068() = 0;

	// Returns a flag stored in the object.
	virtual bool unk0069() = 0;

};

#endif // IRENDERHARDWARECONFIG_H
