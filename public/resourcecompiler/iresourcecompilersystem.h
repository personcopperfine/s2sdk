//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The resource compiler: compiles a content file into the resource the game loads
//
//===========================================================================//

#ifndef IRESOURCECOMPILERSYSTEM_H
#define IRESOURCECOMPILERSYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "resourcecompiler/iresourcecompilercontext.h"
#include "tier0/buffer_string.h"
#include "tier0/keyvalues.h"
#include "tier0/keyvalues3.h"
#include "tier0/utlbuffer.h"
#include "tier0/utlvector.h"

class IResourceCompileFileSystemInterface;

//-----------------------------------------------------------------------------
// What IResourceCompilerSystem::GenerateResourceFile compiles a file with
//-----------------------------------------------------------------------------
struct GenerateResourceFileParams_t
{
	// AMNOTE: The resource compiler sets FORCE_PARENTS for -fshallow, 2 for -fshallow2, 3 for -f and 4 for -dependency_check_only;
	// for .vmap files 0 and FORCE_PARENTS unpack the existing vpk first and keep its files, the other modes pack this compile's outputs only
	ResourceCompileMode_t m_unk001;
	// AMNOTE: When set, the input files are added to source control in the changelist m_unk102
	bool m_unk002;
	// AMNOTE: When set, output files are checked out or added in source control in the changelist m_unk103;
	// for .vmap files the vpk is checked out or added before it is rewritten
	bool m_unk003;
	// Each subkey becomes a compile argument
	KeyValues *m_pCompilerArgs;
	// Compiled instead of the file's content when set
	const CUtlBuffer *m_pOverrideInputData;
	// Replaces the resource name derived from the file name when set
	const char *m_pResourceName;
	// AMNOTE: Output root directory, NULL uses the "GAMEROOT" search path.
	// For .vmap files the output goes to a temporary directory and is packed into
	// <this or GAMEROOT>/<mod name>/<content relative path without extension>.vpk
	const char *m_unk101;
	// AMNOTE: Source control changelist for the input files, NULL keeps the default
	const char *m_unk102;
	// AMNOTE: Source control changelist for the output files, NULL keeps the default ("Tools Auto-Checkout")
	const char *m_unk103;
	// AMNOTE: Passed to IResourceCompilerContext::unk8112 of each compile of the file when set
	void *m_unk104;
	// AMNOTE: When set, points to three counters: compiled, skipped and failed; one of them is incremented per compiled resource
	int *m_unk105;
};

// AMNOTE: Name and layout not known: a value and whether it is set, 8 bytes
struct ResourceCompilerUnk8_t
{
	uint32 m_unk001;
	bool m_unk002;
};

// AMNOTE: Name not known: a module's name and the member of its metadata IResourceCompilerSystem::unk401 asked for
struct ResourceCompilerUnk16_t
{
	const char *m_unk001;
	KeyValues3 *m_unk002;
};

//-----------------------------------------------------------------------------
// The resource compiler system ("ResourceCompilerSystem001")
//-----------------------------------------------------------------------------
abstract_class IResourceCompilerSystem : public IAppSystem
{
public:
	// Compiles one file in process; returns true when it compiled or was up to date
	virtual bool GenerateResourceFile( const char *pFileName, const GenerateResourceFileParams_t *pParams ) = 0;

	// AMNOTE: Compiles pInputData in place of the file's content with the compile mode FORCE_PARENTS; pListener receives the
	// output when set, otherwise it is written to disk
	virtual bool unk101( const char *pFileName, const CUtlBuffer *pInputData, IInMemoryCompileResultsListener *pListener, KeyValues *pCompilerArgs ) = 0;

	// AMNOTE: The special dependency queries: each looks the compiler up by its identifier and asks it.
	// When no such compiler exists, a returned value is 0 or unset and pOut is set to the dependency's name

	// AMNOTE: IResourceTypeCompiler::unk101 of the compiler
	virtual int unk102( const char *pModName, const char *pCompilerIdentifier, const char *pSpecialDependency, int nUserData ) = 0;
	virtual ResourceCompilerUnk8_t CalculateSpecialDependencyFingerprint( const char *pModName, const char *pCompilerIdentifier, const char *pSpecialDependency, int nUserData ) = 0;
	// AMNOTE: Writes the name shown for the special dependency
	virtual void unk201( const char *pModName, const char *pCompilerIdentifier, const char *pSpecialDependency, int nUserData, CBufferString *pOut ) = 0;
	virtual ResourceCompilerUnk8_t CalculateSpecialInputDependencyFingerprint( const char *pModName, const char *pCompilerIdentifier, const char *pInputFileName, const char *pSpecialInputDependency, KeyValues3 *pUserData ) = 0;
	// AMNOTE: Writes the name shown for the special input dependency
	virtual void unk301( const char *pModName, const char *pCompilerIdentifier, const char *pInputFileName, const char *pSpecialInputDependency, CBufferString *pOut ) = 0;

	// Makes the compiles use pTestFS as their file system until it is uninstalled
	virtual void InstallTestFilesystem( IResourceCompileFileSystemInterface *pTestFS ) = 0;
	virtual void UninstallTestFilesystem( IResourceCompileFileSystemInterface *pTestFS ) = 0;

	// AMNOTE: Appends the given member of each module metadata block ("vmmd/*.vmmd") the system holds; the values stay owned by the system
	virtual void unk401( const CKV3MemberName &name, CUtlVector<ResourceCompilerUnk16_t> *pOut ) = 0;
};

#endif // IRESOURCECOMPILERSYSTEM_H
