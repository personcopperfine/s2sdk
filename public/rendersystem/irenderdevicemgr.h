//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: IRenderDeviceMgr, the render device manager of the render system
//
//===========================================================================//

#ifndef IRENDERDEVICEMGR_H
#define IRENDERDEVICEMGR_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "tier0/platform.h"

class KeyValues;
class CMiniDumpComment;

abstract_class IRenderDeviceMgr : public IAppSystem
{
public:
	// A value; 1 when the rendersystemdx11 manager is not in use.
	virtual int unk001() = 0;

	// likely the number of graphics adapters; the minidump comment of unk0024 prints it as the adapters available.
	virtual int unk002() = 0;

	// Copies the 552 byte record of graphics adapter nAdapter into pRecord.
	virtual void unk003( int nAdapter, void *pRecord ) = 0;

	// The graphics adapter whose monitors show the largest part of the given rectangle, -1 when none does;
	// 0 when the rendersystemdx11 manager is not in use, -1 when it is in use but missing.
	virtual int unk004( int nX, int nY, int nWidth, int nHeight ) = 0;

	// Returns the number of entries an SDL query gives for monitor nMonitor (likely its fullscreen
	// display modes).
	virtual int unk005( int nValue, int nMonitor ) = 0;

	// AMNOTE: pMode receives a 28 byte display mode record: seven 32 bit values, of which the
	// second and third are likely the width and height of the mode and the fifth the rounded
	// refresh rate. The record is zeroed first except for its last bytes (a value of 1 at
	// byte 20); when the query or the index gives nothing it stays that way.
	// Writes the mode nMode of the same SDL query as unk005 for monitor nMonitor.
	virtual void unk006( void *pMode, int nValue, int nMonitor, int nMode ) = 0;

	// Writes the current display mode of monitor nMonitor into pMode, a record as unk006 writes.
	// When SDL gives none, the record keeps its start values and
	// 'Error from SDL_GetCurrentDisplayMode( %d ) = %s' is logged with nValue.
	virtual void unk007( void *pMode, int nValue, int nMonitor ) = 0;

	// Creates the render device for graphics adapter nAdapter and logs
	// 'Creating render device for graphics adapter %d ...'. Calls unk0011 first (likely
	// releasing the current render device). Returns a non-null pointer when the device was
	// created, else null. When the rendersystemdx11 manager is in use and creation fails, the call
	// is passed on to that manager.
	virtual void *unk008( int nAdapter, uint32 nValue1, uint32 nValue2 ) = 0;

	// Adds a function to the list that unk0018 calls.
	virtual void unk009( void ( *pfnCallback )() ) = 0;

	// Removes a function from the list that unk0018 calls.
	virtual void unk0010( void ( *pfnCallback )() ) = 0;

	// Calls a method of the current render device, if there is one, and clears the pointer to it
	// (likely a release).
	virtual void unk0011() = 0;

	// Stores a value in the manager.
	virtual void unk0012( void *pValue ) = 0;

	// Adds an object to the list whose virtual method unk0018 calls (the object's interface is
	// not shown).
	virtual void unk0013( void *pObject ) = 0;

	// Removes an object from the list whose virtual method unk0018 calls.
	virtual void unk0014( void *pObject ) = 0;

	// Returns the video settings KeyValues (named 'video.cfg').
	virtual KeyValues *unk0015() = 0;

	// Returns the KeyValues of the video settings backup file (the settings file name with
	// '.bak' appended), loading it on the first call. Returns null if it can't be loaded.
	virtual KeyValues *unk0016() = 0;

	// Returns the monitor index: the value of a command line parameter when given (returned
	// unchecked), else the 'setting.monitor_index' key of the video settings (0 when missing or
	// negative). That second value is replaced by 0 when SDL is loaded and it is at least the
	// monitor count.
	virtual int unk0017() = 0;

	// Calls every function added with unk009, then calls a virtual method of every
	// object added with unk0013 with pValue.
	virtual void unk0018( void *pValue ) = 0;

	// Writes the video settings KeyValues to the video settings file under 'cfg' and logs
	// "Saved video settings config to '%s'" or "Failed to save video settings config to '%s'".
	// Does nothing when a command line flag is set or the flag that unk0020 sets is not set.
	virtual void unk0019() = 0;

	// Replaces the video settings KeyValues with 'cfg\videodefaults.txt'. When that file can't
	// be loaded the 'setting.*' keys are set to built-in values. Then calls unk0019.
	virtual void unk0020() = 0;

	// AMNOTE: pModes is a CUtlVector of the 28 byte display mode records described at unk006.
	// Fills it with the likely fullscreen display modes of monitor nMonitor (sized with unk005,
	// each entry written with unk006). When bAddDefaults is set, entries likely from a built-in list
	// of resolutions are added too.
	virtual void unk0021( void *pModes, int nValue, int nMonitor, bool bAddDefaults ) = 0;

	// A value; 1024 when the rendersystemdx11 manager is not in use, 0 when it is in use but missing.
	virtual int unk0022() = 0;

	// Three 64 bit values of graphics adapter nAdapter, each written when its pointer is not null.
	// *pnValue1 and *pnValue2 are likely the budget and the use that unk103 reports (in that
	// order); *pnValue3 is another value.
	virtual void unk0023( int nAdapter, uint64 *pnValue1, uint64 *pnValue2, uint64 *pnValue3 ) = 0;

	// Appends the display mode, render system and graphics adapter details to a minidump
	// comment. Bit 4 of nFlags appends further output (likely more sections); nFlags is
	// also passed on to another function.
	virtual void unk0024( CMiniDumpComment *pComment, uint32 nFlags ) = 0;

	// Returns 120 when 'RenderSystem/VulkanRequireSM6' or 'RenderSystem/VulkanRequestSM6' is set
	// in the game info, a command line flag is present, or the full GPU ray tracing check
	// applies; otherwise 110.
	virtual int unk0025() = 0;

	// AMNOTE: The destructor and unk101 to unk104 are likely declared by the shared implementation
	// base rather than the interface; both shipped managers (Vulkan and Dx11) have them at these
	// positions.
	virtual ~IRenderDeviceMgr() {}

	// Returns the path 'cfg\moddefaults.txt'.
	virtual const char *unk101() = 0;

	// Walks the entries of pDefaults, each keyed by 'VendorID', 'MinDeviceID' and 'MaxDeviceID'.
	// An entry matches the graphics adapter record pAdapterRecord (the one unk003 fills) when its
	// vendor id equals the record's and the record's device id is from MinDeviceID to MaxDeviceID.
	// A matching entry sets each of its 'setting.*' keys in pSettings when pSettings lacks it or
	// the entry's value is lower; an entry that has a 'makemelast' key only adds the missing keys.
	// Returns true when a matching entry without 'makemelast' applied.
	virtual bool unk102( KeyValues *pDefaults, void *pAdapterRecord, KeyValues *pSettings ) = 0;

	// Sets *pnUse and *pnBudget (both zeroed first) to sums of the usage and budget of the
	// memory heaps of graphics adapter nAdapter that have flag bit 1 (likely the device local
	// heaps of the Vulkan physical device); when a value of the adapter's record is 1, heaps
	// without that flag whose memory types have flags 2 and 4 are added too. Returns false at
	// once when the adapter's record has its enable byte at 0; otherwise true when either sum is
	// not 0.
	virtual bool unk103( int nAdapter, uint64 *pnUse, uint64 *pnBudget ) = 0;

	// Returns a 64 bit value of the record of graphics adapter nAdapter.
	virtual uint64 unk104( int nAdapter ) = 0;
};

#endif // IRENDERDEVICEMGR_H
