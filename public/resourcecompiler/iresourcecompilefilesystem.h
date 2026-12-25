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
// IResourceCompilerSystem::InstallTestFilesystem swaps it for another implementation, an in-memory file system
// whose search paths are "GAMEROOT" and "CONTENTROOT"
abstract_class IResourceCompileFileSystemInterface
{
public:
	// AMNOTE: False in the standard implementation, true in the in-memory test implementation;
	// when true, callers go through RCFS_SplitFullPath instead of resolving the path themselves
	// and the resource system skips the workshop lookup of "ugc:" resource names
	virtual bool unk001() = 0;

	// Creates the directories of pFileName first
	virtual bool RCFS_EnsureDirAndWriteFile( const char *pFileName, const char *pPathID, CUtlBuffer &buf ) = 0;
	virtual bool ReadFile( const char *pFileName, const char *pPathID, CUtlBuffer &buf, int nMaxBytes, int nStartingByte ) = 0;
	virtual bool FileExists( const char *pFileName, const char *pPathID ) = 0;

	// AMNOTE: Writes the CRC32 of the file to pCRC and returns true on success, the standard implementation caches results by file name
	virtual bool RCFS_GetAbsoluteFileCRC( const char *pAbsolutePath, uint32 *pCRC ) = 0;
	// AMNOTE: Finds the first search path of pPathID that contains pFullPath. Writes that search path, the first directory
	// below it (two for a "*_addons" directory) and the rest of the path, each optional; returns false when none contains it
	virtual bool RCFS_SplitFullPath( const char *pFullPath, const char *pPathID, CBufferString *pSearchPath, CBufferString *pFirstDir, CBufferString *pRelativePath ) = 0;
	// AMNOTE: Appends the search paths of pPathID, pack files excluded, to paths
	virtual void RCFS_GetSearchPath( CUtlVector<CUtlString> &paths, const char *pPathID ) = 0;

	// AMNOTE: Adds to the head of pPathID
	virtual void RCFS_AddPrioritySearchPath( const char *pPath, const char *pPathID ) = 0;
	virtual bool RCFS_RemoveSearchPath( const char *pPath, const char *pPathID ) = 0;
	virtual SearchPathStateHandle_t *SaveSearchPathState( const char *pszName ) = 0;
	virtual void RCFS_RestoreAndDestroySearchPathState( SearchPathStateHandle_t *pState ) = 0;

	// AMNOTE: False in the standard implementation. True when this file system holds the compiled resource pFileName itself
	// (the test implementation: names ending in ".vtest_c" or ".vtestdep_c"); the asset system then loads its header from here
	// and the resource system reads the whole file with ReadFile( pFileName, "GAME", buf, 0, 0 )
	virtual bool unk101( const char *pFileName ) = 0;

	virtual const char *RelativePathToFullPath( const char *pFileName, const char *pPathID, CBufferString &pLocalPath ) = 0;
	virtual bool FullPathToRelativePath( const char *pFullpath, const char *pPathID, CBufferString &pRelative ) = 0;
	virtual bool IsFileInReadOnlySearchPath( const char *pFileName, const char *pPathID ) = 0;
};

#endif // IRESOURCECOMPILEFILESYSTEM_H
