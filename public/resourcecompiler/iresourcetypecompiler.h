#ifndef IRESOURCETYPECOMPILER_H
#define IRESOURCETYPECOMPILER_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "tier0/platform.h"

class CBufferString;
class CUtlBuffer;
class KeyValues;
class KeyValues3;
class IResourceCompilerContext;

// AMNOTE: Passed to a resource type compiler to calculate the fingerprint of a special dependency,
// a named value like "KV3 Compiler Version" that the compiler compares by name
abstract_class IResourceCalculateSpecialDependencyFingerprintContext
{
public:
	// AMNOTE: Name of the special dependency
	virtual const char *unk001() = 0;
	// AMNOTE: The dependency's user data
	virtual int unk002() = 0;
	// AMNOTE: gameinfo.gi of the mod being compiled, loaded on first use; may be NULL
	virtual KeyValues *unk003() = 0;
};

// AMNOTE: Passed to a resource type compiler to calculate the fingerprint of a special input dependency,
// a named value like "Mesh Compiler Shader Input Signature" taken from an input file
abstract_class IResourceCalculateSpecialInputDependencyFingerprintContext
{
public:
	// AMNOTE: Name of the special input dependency
	virtual const char *unk001() = 0;
	// AMNOTE: The input file the dependency is on
	virtual const char *unk002() = 0;
	// AMNOTE: Data stored with the dependency; NULL when only a description is asked for
	virtual KeyValues3 *unk003() = 0;
};

// AMNOTE: Implementations are static objects, the interface has no virtual destructor
abstract_class IResourceTypeCompiler
{
public:
	// AMNOTE: Compiles the source file named by the context
	virtual bool CompileResource( IResourceCompilerContext *pContext ) = 0;
	// AMNOTE: Compiles from input data already in memory instead of the source file
	virtual bool CompileResource( CUtlBuffer *pInput, IResourceCompilerContext *pContext ) = 0;

	// AMNOTE: Default returns 1; a few compilers return 2 for some of their special dependency names
	virtual int unk101( IResourceCalculateSpecialDependencyFingerprintContext *pContext ) = 0;
	// AMNOTE: Returns the current fingerprint of a special dependency (such as a compiler version),
	// compared against the stored value to decide whether to recompile
	virtual uint32 CalculateSpecialDependencyFingerprint( IResourceCalculateSpecialDependencyFingerprintContext *pContext ) = 0;

	// AMNOTE: Writes a readable description of a special dependency to pOut; default copies its name
	virtual void unk201( IResourceCalculateSpecialDependencyFingerprintContext *pContext, CBufferString *pOut ) = 0;
	// AMNOTE: Size in bytes reserved for the main output data stream, 0 means the default (512 MB)
	virtual int unk202() = 0;
	// AMNOTE: Checked once per compile unless the SuppressVNotifyMessages argument is set, the result is passed on to VNotify
	virtual bool unk203() = 0;
	// AMNOTE: Validates the size of the output file without its streaming data; returning false fails the compile
	virtual bool unk204( IResourceCompilerContext *pContext, uint32 nNonStreamingDataSize ) = 0;
	// AMNOTE: Returns the current fingerprint of a special input dependency, compared against the stored value
	virtual uint32 CalculateSpecialInputDependencyFingerprint( IResourceCalculateSpecialInputDependencyFingerprintContext *pContext ) = 0;

	// AMNOTE: Writes a readable description of a special input dependency to pOut; default copies its name
	virtual void unk301( IResourceCalculateSpecialInputDependencyFingerprintContext *pContext, CBufferString *pOut ) = 0;
};

// AMNOTE: For compilers that are only fed in-memory data, these implement only the CUtlBuffer overload of CompileResource
abstract_class IResourceTypeCompiler_InMemory : public IResourceTypeCompiler
{
};

#endif // IRESOURCETYPECOMPILER_H
