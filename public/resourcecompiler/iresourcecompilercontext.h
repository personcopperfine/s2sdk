#ifndef IRESOURCECOMPILERCONTEXT_H
#define IRESOURCECOMPILERCONTEXT_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "resourcefile/resourcetype.h"
#include "tier0/keyvalues3.h"
#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include <functional>

class CBufferString;
class CResourceStream;
class CUtlBuffer;
class FloatBitMap_t;
class KeyValues;

// AMNOTE: A context set up to compile one resource. The caller fills the named compile arguments, then runs the compile
abstract_class IResourceCompilerContextChild
{
public:
	// AMNOTE: Same as unk009 with the name "___OverrideInputData___"
	virtual void unk001( const CUtlBuffer *pData, int nHash ) = 0;
	// AMNOTE: Sets the compile mode to 1 when it is still 0
	virtual void unk002() = 0;
	// AMNOTE: Runs the compile, returns success
	virtual bool unk003() = 0;
	// AMNOTE: Checks the existing output file, then marks the context as done
	virtual bool unk004() = 0;

	// AMNOTE: unk005 to unk0011 store a named compile argument, read back through IResourceCompilerContext.
	// nHash is stored next to the value; -1 derives it from the value, except for unk0011
	virtual void unk005( const char *pName, bool bValue, int nHash ) = 0;
	virtual void unk006( const char *pName, int nValue, int nHash ) = 0;
	virtual void unk007( const char *pName, float flValue, int nHash ) = 0;
	// AMNOTE: The string is copied
	virtual void unk008( const char *pName, const char *pValue, int nHash ) = 0;
	// AMNOTE: The buffer is copied
	virtual void unk009( const char *pName, const CUtlBuffer *pData, int nHash ) = 0;
	// AMNOTE: The bitmap is copied
	virtual void unk0010( const char *pName, const FloatBitMap_t *pBitmap, int nHash ) = 0;
	// AMNOTE: The pointer is stored as is
	virtual void unk0011( const char *pName, void *pValue, int nHash ) = 0;

	virtual void unk0012( bool bValue ) = 0;
	virtual void unk0013( bool bValue ) = 0;
	// AMNOTE: Enables the verbose compile log
	virtual void unk0014( bool bValue ) = 0;
	// AMNOTE: The object receives the compiled output (name, buffer, success) through its first virtual; NULL writes the output file instead
	virtual void unk0015( void *pOutputHandler ) = 0;
	// AMNOTE: Compile mode; 4 only checks dependencies
	virtual void unk0016( int nMode ) = 0;
	// AMNOTE: Sets the game root directory; NULL or "" uses the "GAMEROOT" search path
	virtual void unk0017( const char *pPath ) = 0;
	// AMNOTE: Sets the full path of the file to compile and splits it into ContentRoot, ModName and RelativePath
	virtual void unk0018( const char *pFullPath ) = 0;
	// AMNOTE: Sets the output resource name; it must be a valid resource name
	virtual void unk0019( const char *pResourceName ) = 0;
	// AMNOTE: Compile state: 0 not compiled, 1 failed, 2 done
	virtual int unk0020() = 0;
};

// AMNOTE: A context for another file, handed out by IResourceCompilerContext
abstract_class IResourceCompilerContextAssociate
{
public:
	// AMNOTE: Runs the compile, returns success; same as IResourceCompilerContextChild::unk003
	virtual bool unk001() = 0;
	// AMNOTE: Full path of the file being compiled; same as IResourceCompilerContext::unk211
	virtual const char *unk002() = 0;

	virtual const char *GetResourceName() = 0;
	virtual const char *GetModName() = 0;
};

abstract_class IRegisterResourceReference
{
public:
	// AMNOTE: Logs an error and ignores an empty name
	virtual void RegisterResourceReference( const CResourceName &resourceName ) = 0;
	// AMNOTE: Logs an error and ignores an empty name
	virtual void RegisterResourceWeakReference( const CResourceName &resourceName ) = 0;

	// AMNOTE: Adds pszName once to a list kept per pszType, e.g. ( "soundevent", pszSoundEventName )
	virtual void unk101( const char *pszType, const char *pszName ) = 0;
	// AMNOTE: Adds nCount to a counter kept per pszType and pszName, e.g. ( "soundevent", pszSoundEventName, 1 )
	virtual void unk102( const char *pszType, const char *pszName, int nCount ) = 0;
};

// AMNOTE: Passed to IResourceTypeCompiler::CompileResource
abstract_class IResourceCompilerContext : public IRegisterResourceReference
{
public:
	// AMNOTE: Adds a file dependency. nFlags 2 marks a compiled resource, which must be of a type listed in CompileDependsOnResourceTypes
	virtual bool unk011( const char *pszFileName, uint32 nFlags, int nUnk ) = 0;
	virtual void unk012( const char *pszFileName ) = 0;
	virtual void unk013( const char *pszFileName ) = 0;
	virtual void unk014( const char *pszUnk, int nUnk1, int nUnk2 ) = 0;
	virtual void unk015( const char *pszAbsolutePath, const char *pszUnk, const KeyValues3 *pUnk, uint32 nUnk ) = 0;
	virtual void unk016( uint16 nUnk ) = 0;

	// AMNOTE: unk017 to unk0113 get a compile argument by name; a non-zero nUnk records the value as an input dependency
	virtual bool unk017( const char *pszName, bool bDefault, int nUnk ) = 0;
	virtual int unk018( const char *pszName, int nDefault, int nUnk ) = 0;
	virtual float unk019( const char *pszName, float flDefault, int nUnk ) = 0;
	virtual const char *unk0110( const char *pszName, const char *pszDefault, int nUnk ) = 0;
	virtual CUtlBuffer *unk0111( const char *pszName, int nUnk ) = 0;
	// AMNOTE: The second argument is unused
	virtual FloatBitMap_t *unk0112( const char *pszName, int nUnused, int nUnk ) = 0;
	virtual void *unk0113( const char *pszName, int nUnk ) = 0;

	// AMNOTE: unk0114 to unk113 write to and read from the searchable data of the resource
	virtual void unk0114( const char *pszKey, float flValue ) = 0;
	virtual void unk0115( const char *pszKey, int nValue ) = 0;
	virtual void AddSearchableData_Str( const char *pszKey, const char *pszValue ) = 0;

	virtual bool unk111( const char *pszKey, CUtlString *pValue ) = 0;
	virtual bool unk112( const char *pszKey, float *pValue ) = 0;
	virtual bool unk113( const char *pszKey, int *pValue ) = 0;

	// AMNOTE: The main output data stream
	virtual CResourceStream *unk114() = 0;
	// AMNOTE: A second output data stream
	virtual CResourceStream *unk115() = 0;
	virtual void unk116() = 0;

	// AMNOTE: Adds a data block, nBlockType is a FourCC like 'CTRL' or 'STAT'. Returns the block index, or -1 unless unk116 was called
	virtual int unk117( uint32 nBlockType, const void *pData, int nSize, int nUnk ) = 0;
	// AMNOTE: Same for a KV3 block; returns -1 when the KV3 cannot be serialized
	virtual int unk118( uint32 nBlockType, const KeyValues3 *pKV, const KV3ID_t &format, const KV3ID_t &encoding ) = 0;
	virtual void unk119( int nBlockIndex, const void **ppData, int *pSize ) = 0;

	// AMNOTE: unk1110 to unk1112 return a new or existing context for another file
	virtual IResourceCompilerContextAssociate *unk1110( const char *pszFileName ) = 0;
	virtual IResourceCompilerContextChild *unk1111( const char *pszFileName ) = 0;
	virtual IResourceCompilerContextChild *unk1112( const char *pszFileName ) = 0;

	virtual bool unk1113() = 0;

	// AMNOTE: When set, output files go through the source control changelist instead of a plain file write
	virtual bool unk1114() = 0;
	virtual void unk1115( bool bValue ) = 0;
	virtual bool unk1116() = 0;
	virtual void unk1117( bool bValue ) = 0;
	// AMNOTE: Gates most of the per-file status logging, likely a verbose flag
	virtual bool unk1118() = 0;
	virtual bool unk1119() = 0;
	// AMNOTE: Compile mode; 4 only checks dependencies
	virtual int unk1120() = 0;
	// AMNOTE: Output root, defaults to the GAMEROOT search path; output files go to <this>/<mod name>/<file>
	virtual const char *unk1121() = 0;
	virtual const char *unk1122() = 0;
	virtual const char *GetContentRoot() = 0;
	virtual KeyValues *GetGameInfo() = 0;

	// AMNOTE: Full path of the file being compiled
	virtual const char *unk211() = 0;
	virtual const char *GetRelativePath() = 0;
	virtual const char *GetResourceName() = 0;
	virtual const char *GetModName() = 0;

	// AMNOTE: Full path of the output resource
	virtual const char *unk311() = 0;
	virtual bool IsChildResource() = 0;

	// AMNOTE: Resolves pFileName (relative to the compiled file, absolute, or on the CONTENT search path) into a full lowercase path
	virtual bool unk411( const char *pFileName, CBufferString &outPath ) = 0;
	// AMNOTE: Same as above, then made relative to CONTENTROOT
	virtual bool unk412( const char *pFileName, CBufferString &outPath ) = 0;
	// AMNOTE: Runs the callback over the files of the vpk being written; returns false when no vpk is being written
	virtual bool unk413( const std::function<bool( const char * )> &callback ) = 0;
	// AMNOTE: Writes buf to <output root>/<mod name>/pFileName and adds it to the vpk being written
	virtual bool unk414( const char *pFileName, CUtlBuffer &buf ) = 0;
	// AMNOTE: Writes buf to <output root>/<mod name>/pFileName only
	virtual bool unk415( const char *pFileName, CUtlBuffer &buf ) = 0;
	// AMNOTE: Resets and starts VProf
	virtual void unk416() = 0;
	// AMNOTE: Marks the VProf frame and stops it
	virtual void unk417() = 0;
	// AMNOTE: Prints the VProf report and total time ("Compile stats")
	virtual void unk418() = 0;
	virtual const char *unk419() = 0;
	// AMNOTE: Changelist passed to the source control interface
	virtual const char *unk4110() = 0;
	virtual void unk4111( bool bValue ) = 0;
	virtual void unk4112( void *pValue ) = 0;
	// AMNOTE: True when the file's extension is in the -skiptype list
	virtual bool unk4113( const char *pFileName ) = 0;
	virtual bool unk4114() = 0;
	virtual void unk4115( int nValue ) = 0;
};

#endif // IRESOURCECOMPILERCONTEXT_H
