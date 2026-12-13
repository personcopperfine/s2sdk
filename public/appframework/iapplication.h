//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: The application interface of an app system group: the system
//          dictionary, the command line / path settings, and addon queries.
//
//===========================================================================//

#ifndef IAPPLICATION_H
#define IAPPLICATION_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "tier0/platform.h"
#include "tier0/buffer_string.h"
#include "tier0/utlstring.h"
#include "tier0/utlleanvector.h"

class KeyValues;

abstract_class IApplication : public IAppSystem
{
public:
	virtual ~IApplication() {}

	// AMNOTE: Likely registers a system under an interface name. When the name is already
	// registered with a different module and the registered system answers true to a check,
	// nMode decides what happens: 0 aborts, 1 warns, any other value stays silent. Returns
	// null on failure.
	virtual void *unk101( const void *pModule, const char *pszInterfaceName, uint32 nMode ) = 0;

	// AMNOTE: Takes three values whose meaning is not known; unk1023 calls it with 0 as the third.
	virtual uint64 unk102( uint64 nValue1, uint64 nValue2, int nValue3 ) = 0;

	// AMNOTE: Registers an already created system under an interface name. Returns the system,
	// or null when it is null or cannot be added. Aborts when the name is already registered
	// with a different pointer.
	virtual IAppSystem *unk103( IAppSystem *pSystem, const char *pszInterfaceName ) = 0;

	// AMNOTE: Likely removes a registered system: finds its entry, calls two virtual functions on it,
	// removes the entry and rebuilds the name lookup.
	virtual void unk104( IAppSystem *pSystem ) = 0;

	virtual void unk105( void ) = 0;

	// AMNOTE: Returns the system registered under the name; otherwise the first non-null result of
	// asking each registered system that has no flag set (a virtual function taking the name) and
	// then each function in a list (likely factory functions) with ( name, 0 ). Returns null when
	// nothing answers.
	virtual void *unk106( const char *pszInterfaceName ) = 0;

	// AMNOTE: Returns the KeyValues tree the application holds. The tree is read with
	// paths such as "ResourceCompiler/BakedLighting/LightmapGutterSize".
	virtual KeyValues *unk107( void ) = 0;

	// AMNOTE: Asks every registered system for one value (one virtual function of each system) and
	// returns it when all agree, 4 when they differ, or 5 when they differ and at least one answered 0.
	// With no systems registered it returns -1.
	virtual uint32 unk108( void ) = 0;

	// AMNOTE: Returns one of two stored strings, or null when it is empty. Passing 1 returns the
	// second string when it is not empty, any other value (or an empty second string) selects the first.
	virtual const char *unk109( int nWhich ) = 0;

	// AMNOTE: Same selection as unk109, over a different pair of stored strings.
	virtual const char *unk1010( int nWhich ) = 0;

	virtual bool unk1011( void ) = 0;
	virtual bool unk1012( void ) = 0;
	virtual uint64 unk1013( void ) = 0;
	virtual bool unk1014( void ) = 0;

	// AMNOTE: Returns a stored string; an empty string when none was set. Likely the location the
	// executable runs from.
	virtual const char *unk1015( void ) = 0;

	// AMNOTE: Returns a stored string, or null when it is empty.
	virtual const char *unk1016( void ) = 0;

	virtual uint64 unk1017( void ) = 0;
	virtual uint64 unk1018( void ) = 0;

	// AMNOTE: Returns a stored string, or null when it is empty.
	virtual const char *unk1019( void ) = 0;

	virtual void unk1020( void ) = 0;
	// AMNOTE: Likely returns an object by value through a hidden pointer; the declaration is an
	// ABI-equivalent placeholder, Windows only. The object's type is not known.
	virtual void *unk1021( void *pValue ) = 0;
	virtual void unk1022( void ) = 0;

	// AMNOTE: Calls unk102 with the two values and 0 as the third, with a counter raised for the duration
	// of the call, and returns what it returned.
	virtual uint64 unk1023( uint64 nValue1, uint64 nValue2 ) = 0;

	// AMNOTE: Returns 0, 1 or 2 from two stored flags.
	virtual int unk1024( void ) = 0;

	virtual void unk1025( const char *pszName ) = 0;
	virtual void unk1026( const char *pszName ) = 0;

	// AMNOTE: Writes up to nMax string pointers into ppOut (the names whose stored count is above 0)
	// and returns how many were written.
	virtual int unk1027( const char **ppOut, int nMax ) = 0;

	// AMNOTE: Appends the same set of names as unk1027 to the vector. The strings are copied.
	virtual void unk1028( CUtlLeanVector< CUtlString > *pOut ) = 0;

	// AMNOTE: Replaces pOut with the first entry of the "ADDONS" search path (entries are split
	// on ';'). Returns false and warns when that search path does not exist.
	virtual bool GetAddonsDirectory( CBufferString *pOut ) = 0;

	// AMNOTE: Replaces pOut with the first entry of the "CONTENTADDONS" search path (entries are split
	// on ';'). Returns false and warns when that search path does not exist.
	virtual bool GetAddonsContentDirectory( CBufferString *pOut ) = 0;

	virtual void unk301( void ) = 0;
	virtual void unk302( void ) = 0;

	// AMNOTE: Takes an object and a string; returns false when the object is null.
	virtual bool unk303( void *pValue, const char *pszName ) = 0;

	virtual bool unk304( void ) = 0;
	virtual bool unk305( void ) = 0;
	virtual bool unk306( void ) = 0;
	virtual void unk307( bool bValue ) = 0;
	virtual void unk308( int nValue ) = 0;
	virtual int unk309( void ) = 0;

	// AMNOTE: Returns a stored string (an empty string when none was set), or null when a stored flag is 0.
	virtual const char *unk3010( void ) = 0;

	// AMNOTE: Raises a counter when bAllow is true and lowers it otherwise. The engine aborts
	// when the counter drops below 0.
	virtual void SetAllowAddonChanges( bool bAllow ) = 0;

	virtual void unk401( uint64 nValue ) = 0;

	// AMNOTE: Formats the number as decimal text and returns the string produced from it by the same
	// conversion as unk404; an empty string when the number is 0.
	virtual CUtlString unk402( uint64 nNumber ) = 0;

	// AMNOTE: Parses a decimal 64-bit number from the string; 0 when it does not parse.
	virtual int64 unk403( const char *pszNumber ) = 0;

	virtual CUtlString unk404( const char *pszString ) = 0;

	// AMNOTE: Empties pOut, then likely fills it through a helper. Does nothing when pOut is null or
	// pszName is null.
	virtual void unk405( CUtlLeanVector< CUtlString > *pOut, const char *pszName, bool bFlag ) = 0;

	// AMNOTE: Likely loads a startup manifest group: hands the value to another interface together with
	// the name of this operation, then calls three more virtual functions of that interface and
	// keeps the object returned (when not null) in a list.
	virtual void LoadStartupManifestGroup( void *pValue ) = 0;

	// AMNOTE: Parses a decimal 64-bit number from the string. When it is not 0, returns the
	// "source_folder" value read from a "publish_data.txt" file (a KeyValues file named
	// "publish_data") that is looked up next to a path derived from the string;
	// otherwise returns an empty string.
	virtual CUtlString unk501( const char *pszString ) = 0;

	virtual void unk502( void ) = 0;

	// AMNOTE: Likely appends a callable object (64 bytes, with a pointer to its implementation
	// at offset 56) to a list; the passed object's contents are moved out of it.
	virtual void unk503( void *pCallback ) = 0;

	// AMNOTE: Returns the pointer to the object that most of these methods forward to.
	virtual void *unk504( void ) = 0;
};

#endif // IAPPLICATION_H
