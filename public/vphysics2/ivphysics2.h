//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The physics app system (vphysics2.dll), as far as the tools use it: the surface properties
//
//=============================================================================//

#ifndef IVPHYSICS2_H
#define IVPHYSICS2_H

#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "tier0/utlstring.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlvector.h"

class CPhysSurfaceProperties;

//-----------------------------------------------------------------------------
// The surface properties loaded from surfaceproperties/surfaceproperties.vsurf. The physics interface owns them
//-----------------------------------------------------------------------------
abstract_class IPhysSurfacePropertyController
{
public:
	virtual ~IPhysSurfacePropertyController() {}

	// The property with the name's token; when there is none, *pFound (when not NULL) is false and the default
	// property is returned
	virtual CPhysSurfaceProperties *GetSurfaceProperty( CUtlStringToken nameHash, bool *pFound = NULL ) = 0;
	// 0 when the file is not loaded
	virtual int GetSurfacePropertyCount() = 0;
	// NULL outside [0, GetSurfacePropertyCount())
	virtual CPhysSurfaceProperties *GetSurfacePropertyByIndex( int nIndex ) = 0;
	// Appends the names, and the descriptions when pDescriptions is not NULL, in list order; the caller owns both
	// vectors. Hidden properties only with bIncludeHidden. Logs "Surface properties are not loaded." and appends
	// nothing when the file is not loaded
	virtual void GetSurfacePropertyNames( CUtlVector< CUtlString > *pNames, CUtlVector< CUtlString > *pDescriptions, bool bIncludeHidden ) = 0;
	// The property named "default"
	virtual CPhysSurfaceProperties *GetDefaultSurfaceProperty() = 0;

	// AMNOTE: Incremented every time the file is loaded again
	virtual int unk101() = 0;
	// AMNOTE: Copies the physics and vehicle values of pProperty, the default when NULL, into a 48-byte structure
	virtual void unk102( const CPhysSurfaceProperties *pProperty, void *pOut ) = 0;
};

// AMNOTE: Incomplete class: the declarations stop at the surface property controller
abstract_class IVPhysics2 : public IAppSystem
{
public:
	virtual ~IVPhysics2() {}

	// AMNOTE: Creates a physics world and adds it to the interface's list
	virtual void *unk001( uint32 nUnk ) = 0;
	// AMNOTE: Removes a world from the list
	virtual void unk002( void *pWorld ) = 0;
	// AMNOTE: The number of worlds in the list
	virtual int unk003() = 0;
	// AMNOTE: The world at nIndex
	virtual void *unk004( int nIndex ) = 0;
	// AMNOTE: Arguments not read
	virtual void unk005() = 0;
	// AMNOTE: Arguments not read
	virtual void unk006() = 0;
	// AMNOTE: Arguments not read
	virtual void unk007() = 0;
	// AMNOTE: unk008 and unk010 read, unk009 and unk011 write one of two global flags
	virtual bool unk008() = 0;
	virtual void unk009( bool bValue ) = 0;
	virtual bool unk010() = 0;
	virtual void unk011( bool bValue ) = 0;

	// The surface properties, loaded by Init
	virtual IPhysSurfacePropertyController *GetSurfacePropertyController() = 0;
};

#endif // IVPHYSICS2_H
