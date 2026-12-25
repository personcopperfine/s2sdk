//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: What a game changes in the tools ("Source2ModTools001"). It is implemented by the game's modtools module, and the resource
// compiler can run without one
//
//===========================================================================//

#ifndef ISOURCE2MODTOOLS_H
#define ISOURCE2MODTOOLS_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

class CRenderAttributes;
class IRenderContext;
class IResourceCompilerContext;
class KeyValues3;

// AMNOTE: The name of the struct is not known
struct VDataStripRule_t
{
	// The file, may have wildcards
	const char *m_pszFileName;
	// AMNOTE: Rules with 1 and with 2 are applied by two different functions. With 2 the text is "member::name;name", the names that are taken out of
	// that member of the file
	int m_nType;
	// AMNOTE: With m_nType 1 one name
	const char *m_pszMembers;
};

// AMNOTE: The name of the struct is not known
struct VDataStripRules_t
{
	const VDataStripRule_t *m_pRules;
	int64 m_nCount;
};

// Changes a map node while the map is compiled, or runs after the map is built.
// AMNOTE: The arguments of unk001 are not known
abstract_class IMapNodeCompileModifier
{
public:
	virtual ~IMapNodeCompileModifier() {}

	virtual void unk001() = 0;
	// AMNOTE: For a map node whose "compile_modifiers" has the modifier: the map's context, the node, the name of its resource, and the list
	// of resources the node adds to
	virtual void unk002( void *pMapContext, void *pMapNode, const CUtlString *pName, bool bUnk, void *pResources ) = 0;
	// AMNOTE: The step after the map is built, named in gameinfo's "ResourceCompiler/GameSpecificPostMapBuildSteps"
	virtual void unk003( const void *pContext, void *pResources ) = 0;

	// AMNOTE: What unk003's context has to have: 1 for the map's collision, made with unk005's flags, and 2 for its navigation mesh
	virtual uint32 unk004() = 0;
	virtual uint32 unk005() = 0;
};

//-----------------------------------------------------------------------------
// The game's part of the tools ("Source2ModTools001")
//-----------------------------------------------------------------------------
abstract_class ISource2ModTools : public IAppSystem
{
public:
	// AMNOTE: Sets the game's shader constants for a view, from the view's attributes
	virtual void unk001( IRenderContext *pRenderContext, const CRenderAttributes *pAttributes ) = 0;

	// Of the type with the "name" in pData; NULL when there is none. The caller destroys it
	virtual IMapNodeCompileModifier *CreateMapNodeCompileModifier( const KeyValues3 *pData ) = 0;

	// AMNOTE: Returns an object that is one pointer, empty here; its type is not known
	virtual CUtlString unk002() = 0;

	// How the path to a member of a .vdata file is named in localization tokens. False leaves it as it is; then a path through an array is an error.
	// AMNOTE: The elements of the path are 16 bytes, a name and the KeyValues3; pAdjustedPath gets the names
	virtual bool BVDataLocAdjustNamedPath( IResourceCompilerContext *pContext, const KeyValues3 *pData, const void *pPath, CUtlVector< CUtlString > *pAdjustedPath ) = 0;

	// AMNOTE: Appends functions that are called for every object of a map; nothing here
	virtual void unk003( CUtlVector< void * > *pFunctions ) = 0;

	// The members that are left out of compiled .vdata files. A hash of all the rules is the "VData ModTools Stripping Version" of the resource
	virtual VDataStripRules_t GetVDataStripRules() = 0;
};

#endif // ISOURCE2MODTOOLS_H
