#ifndef IRESOURCECOMPILEFILESYSTEM_H
#define IRESOURCECOMPILEFILESYSTEM_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

class CBufferString;
class CUtlBuffer;
struct SearchPathStateHandle_t;

// AMNOTE: File access used by the resource compiler, the standard implementation forwards to g_pFullFileSystem.
// IResourceCompilerSystem::InstallTestFilesystem swaps it for another implementation
abstract_class IResourceCompileFileSystemInterface
{
public:
	// AMNOTE: False in the standard implementation; when true, callers go through unk102 instead of resolving the path themselves
	virtual bool unk001() = 0;

	// AMNOTE: The standard implementation creates the directories of pFileName first
	virtual bool WriteFile( const char *pFileName, const char *pPathID, CUtlBuffer &buf ) = 0;
	virtual bool ReadFile( const char *pFileName, const char *pPathID, CUtlBuffer &buf, int nMaxBytes, int nStartingByte ) = 0;
	virtual bool FileExists( const char *pFileName, const char *pPathID ) = 0;

	// AMNOTE: Writes the CRC32 of the file to pCRC and returns true on success, results are cached by file name
	virtual bool unk101( const char *pFileName, uint32 *pCRC ) = 0;
	// AMNOTE: Finds the first search path of pPathID that contains pFullPath. Writes that search path, the first directory
	// below it (two for a "*_addons" directory) and the rest of the path, each optional; returns false when none contains it
	virtual bool unk102( const char *pFullPath, const char *pPathID, CBufferString *pSearchPath, CBufferString *pFirstDir, CBufferString *pRelativePath ) = 0;
	// AMNOTE: Appends the search paths of pPathID, pack files excluded, to paths
	virtual void unk103( CUtlVector<CUtlString> &paths, const char *pPathID ) = 0;

	// AMNOTE: Adds to the head of pPathID
	virtual void AddSearchPath( const char *pPath, const char *pPathID ) = 0;
	virtual bool RemoveSearchPath( const char *pPath, const char *pPathID ) = 0;
	virtual SearchPathStateHandle_t *SaveSearchPathState( const char *pszName ) = 0;

	// AMNOTE: Restores pState, then destroys it
	virtual void unk201( SearchPathStateHandle_t *pState ) = 0;
	// AMNOTE: Returns false in the standard implementation and is never called by the resource compiler, arguments unknown
	virtual bool unk202() = 0;

	virtual const char *RelativePathToFullPath( const char *pFileName, const char *pPathID, CBufferString &pLocalPath ) = 0;
	virtual bool FullPathToRelativePath( const char *pFullpath, const char *pPathID, CBufferString &pRelative ) = 0;
	virtual bool IsFileInReadOnlySearchPath( const char *pFileName, const char *pPathID ) = 0;
};

#endif // IRESOURCECOMPILEFILESYSTEM_H
