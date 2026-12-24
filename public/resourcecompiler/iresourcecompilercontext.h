#ifndef IRESOURCECOMPILERCONTEXT_H
#define IRESOURCECOMPILERCONTEXT_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "resourcefile/resourcestream.h"
#include "resourcefile/resourcetype.h"
#include "tier0/errorlistener.h"
#include "tier0/keyvalues3.h"
#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include <functional>

class CBufferString;
class CUtlBuffer;
class FloatBitMap_t;
class KeyValues;

enum class ResourceCompileMode_t : int
{
	// AMNOTE: Compiles what is out of date
	UNK0 = 0,
	// AMNOTE: Always compiles the resource itself; its children and associates compile when out of date
	FORCE_PARENTS = 1,
	// AMNOTE: Always compiles the resource and its children; associates compile when out of date
	UNK2 = 2,
	// AMNOTE: Always compiles everything
	UNK3 = 3,
	// AMNOTE: Only checks whether the resource is out of date, nothing is written
	UNK4 = 4,
};

// AMNOTE: Receives the output of a compile that doesn't write its output file
abstract_class IInMemoryCompileResultsListener
{
public:
	// AMNOTE: Gets the compiled file instead of it being written. On a failed compile pData is empty and bSuccess is false
	virtual void unk001( const char *pszResourceName, CUtlBuffer *pData, bool bSuccess ) = 0;
};

// AMNOTE: A context set up to compile one resource. The caller fills the named compile arguments, then runs the compile
abstract_class IResourceCompilerContextChild
{
public:
	// AMNOTE: Same as SetBinaryBlobArg( "___OverrideInputData___", pData, nFingerprint ); the compile then reads its input from this buffer
	virtual void SetOverrideInputData( const CUtlBuffer *pData, int nFingerprint ) = 0;

	// AMNOTE: Sets the compile mode to FORCE_PARENTS when it is still 0
	virtual void unk101() = 0;
	// AMNOTE: Runs the compile, returns success
	virtual bool CompileImmediately() = 0;
	// AMNOTE: Loads the dependencies of the existing output file instead of compiling, then marks the context as up to date
	virtual bool unk201() = 0;

	// AMNOTE: SetBoolArg to SetCustomArg store a named compile argument, read back with the IResourceCompilerContext getter of the same type.
	// nFingerprint is stored next to the value and saved with the argument dependencies of the resource; -1 derives it from the value,
	// except for SetCustomArg. Bool and int arguments share one table
	virtual void SetBoolArg( const char *pName, bool bValue, int nFingerprint ) = 0;
	virtual void SetIntArg( const char *pName, int nValue, int nFingerprint ) = 0;
	virtual void SetFloatArg( const char *pName, float flValue, int nFingerprint ) = 0;
	// AMNOTE: The string is copied
	virtual void SetStringArg( const char *pName, const char *pValue, int nFingerprint ) = 0;
	// AMNOTE: The buffer is copied
	virtual void SetBinaryBlobArg( const char *pName, const CUtlBuffer *pData, int nFingerprint ) = 0;
	// AMNOTE: The bitmap is copied
	virtual void SetImageArg( const char *pName, const FloatBitMap_t *pBitmap, int nFingerprint ) = 0;
	// AMNOTE: The pointer is stored as is
	virtual void SetCustomArg( const char *pName, void *pValue, int nFingerprint ) = 0;

	// AMNOTE: When set, the input files are added to source control; read back with IResourceCompilerContext::unk512
	virtual void unk301( bool bValue ) = 0;
	// AMNOTE: When set, output files are checked out or added in source control; read back with IResourceCompilerContext::unk513
	virtual void unk302( bool bValue ) = 0;
	// AMNOTE: Enables the verbose compile log; read back with IResourceCompilerContext::unk517
	virtual void unk303( bool bValue ) = 0;
	// AMNOTE: The listener receives the compiled output; NULL writes the output file instead
	virtual void unk304( IInMemoryCompileResultsListener *pListener ) = 0;
	// AMNOTE: Sets the compile mode
	virtual void unk305( ResourceCompileMode_t nMode ) = 0;
	// AMNOTE: Sets the output root directory; NULL or "" uses the "GAMEROOT" search path
	virtual void unk306( const char *pPath ) = 0;
	// AMNOTE: Sets the full path of the file to compile and splits it into ContentRoot, ModName and RelativePath
	virtual void unk307( const char *pFullPath ) = 0;
	// AMNOTE: Sets the output resource name; it must be a valid resource name
	virtual void unk308( const char *pResourceName ) = 0;
	// AMNOTE: Compile state: 0 not compiled, 1 failed, 2 up to date or skipped, 3 compiled
	virtual int unk309() = 0;
};

// AMNOTE: A context for another file, handed out by IResourceCompilerContext
abstract_class IResourceCompilerContextAssociate
{
public:
	// AMNOTE: Runs the compile, returns success
	virtual bool CompileImmediately() = 0;

	// AMNOTE: Full path of the file being compiled; same as IResourceCompilerContext::unk611
	virtual const char *unk101() = 0;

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

	// AMNOTE: Adds pszSubasset once to a list kept per pszNamespace, e.g. ( "soundevent", pszSoundEventName ).
	// The lists are saved as the subasset definitions of the resource
	virtual void unk101( const char *pszNamespace, const char *pszSubasset ) = 0;
	// AMNOTE: Adds nNumRefs to a counter kept per pszNamespace and pszSubasset, e.g. ( "soundevent", pszSoundEventName, 1 ).
	// The counters are saved as the subasset references of the resource
	virtual void unk102( const char *pszNamespace, const char *pszSubasset, int nNumRefs ) = 0;
};

// AMNOTE: Passed to IResourceTypeCompiler::CompileResource. As an IErrorListener it reports the messages of the compile
abstract_class IResourceCompilerContext : public IRegisterResourceReference, public IErrorListener
{
public:
	// AMNOTE: nFlags 1 accepts a missing file. nFlags 2 looks the file up as a game file instead of a content file;
	// a compiled resource must then be of a type listed in CompileDependsOnResourceTypes. nFileCRC 0 computes the CRC from the file
	virtual bool RegisterInputDependency( const char *pszFileName, uint32 nFlags, uint32 nFileCRC ) = 0;

	// AMNOTE: Adds a content file to the additional related files of the resource
	virtual void unk111( const char *pszFileName ) = 0;
	// AMNOTE: Adds a game file to the additional related files of the resource
	virtual void unk112( const char *pszFileName ) = 0;

	// AMNOTE: The resource is out of date once IResourceTypeCompiler::CalculateSpecialDependencyFingerprint returns another fingerprint for pszString
	virtual void RegisterSpecialDependency( const char *pszString, int nUserData, uint32 nFingerprint ) = 0;
	// AMNOTE: Same with IResourceTypeCompiler::CalculateSpecialInputDependencyFingerprint. Ignored unless the path is absolute
	virtual void RegisterSpecialInputDependency( const char *pszAbsolutePath, const char *pszSpecial, const KeyValues3 *pUserData, uint32 nFingerprint ) = 0;

	// AMNOTE: Sets the version written to the header of the output file, 0 when not called
	virtual void unk211( uint16 nVersion ) = 0;

	// AMNOTE: GetBoolArg to GetCustomArg get a compile argument by name from this context or its parents.
	// A non-zero nAddArgumentDependency saves the argument with the argument dependencies of the resource
	virtual bool GetBoolArg( const char *pszName, bool bDefault, int nAddArgumentDependency ) = 0;
	virtual int GetIntArg( const char *pszName, int nDefault, int nAddArgumentDependency ) = 0;
	virtual float GetFloatArg( const char *pszName, float flDefault, int nAddArgumentDependency ) = 0;
	virtual const char *GetStringArg( const char *pszName, const char *pszDefault, int nAddArgumentDependency ) = 0;
	virtual CUtlBuffer *GetBinaryBlobArg( const char *pszName, int nAddArgumentDependency ) = 0;
	virtual FloatBitMap_t *GetImageArg( const char *pszName, int nAddArgumentDependency ) = 0;
	virtual void *GetCustomArg( const char *pszName, int nAddArgumentDependency ) = 0;

	// AMNOTE: unk311 to unk413 write to and read from the searchable data of the resource, saved with its edit info.
	// Setting a key again replaces its value and type
	virtual void unk311( const char *pszKey, float flValue ) = 0;
	// AMNOTE: Same as unk311 for an int value
	virtual void unk312( const char *pszKey, int nValue ) = 0;
	virtual void AddSearchableData_Str( const char *pszKey, const char *pszValue ) = 0;

	// AMNOTE: Returns true and copies the value into pValue when pszKey holds a string; pValue is left as is otherwise
	virtual bool unk411( const char *pszKey, CUtlString *pValue ) = 0;
	// AMNOTE: Returns whether pszKey exists; *pValue always gets its value converted to float, 0 when it is missing
	virtual bool unk412( const char *pszKey, float *pValue ) = 0;
	// AMNOTE: Same as unk412 for an int
	virtual bool unk413( const char *pszKey, int *pValue ) = 0;

	// AMNOTE: The main output data stream, written as the DATA block
	virtual CResourceStream *unk414() = 0;
	// AMNOTE: The streaming data, appended to the file after its blocks
	virtual CResourceStream *unk415() = 0;
	// AMNOTE: Blocks added afterwards return their block index. Once called, all added blocks, also earlier ones,
	// are written before the RERL, RED2 and DATA blocks instead of after them
	virtual void unk416() = 0;

	// AMNOTE: Adds a data block, nBlockType is a FourCC like 'CTRL' or 'STAT' and nAlignment a power of 2. The data is copied.
	// Returns the block index, or -1 unless unk416 was called
	virtual int unk417( uint32 nBlockType, const void *pData, int nSize, int nAlignment ) = 0;
	// AMNOTE: Same for a KV3 block, aligned to 16; returns -1 when the KV3 cannot be serialized. Every non-empty string in the KV3
	// with KV3_SUBTYPE_RESOURCE is registered as a reference, with KV3_SUBTYPE_RESOURCE_NAME as a weak reference and
	// with KV3_SUBTYPE_SOUNDEVENT through unk102( "soundevent", pszName, 1 )
	virtual int unk418( uint32 nBlockType, const KeyValues3 *pKV, const KV3ID_t &format, const KV3ID_t &encoding ) = 0;
	// AMNOTE: Gets the data and size of an added block by the block index it was added with; NULL and 0 for any other index,
	// so blocks added before unk416 was called can't be read back
	virtual void unk419( int nBlockIndex, const void **ppData, int *pSize ) = 0;

	// AMNOTE: CreateAssociateContext to unk511 return a new or existing context for another file, or NULL
	virtual IResourceCompilerContextAssociate *CreateAssociateContext( const char *pszFileName ) = 0;
	virtual IResourceCompilerContextChild *CreateChildContext( const char *pszFileName ) = 0;

	// AMNOTE: Same as CreateChildContext for a fused child, e.g. "<resource name>+non_additive.vnmclip"
	virtual IResourceCompilerContextChild *unk511( const char *pszFileName ) = 0;

	// AMNOTE: Set by IResourceCompilerContextChild::unk301
	virtual bool unk512() = 0;
	// AMNOTE: Set by IResourceCompilerContextChild::unk302.
	// When set, output files go through the source control changelist instead of a plain file write
	virtual bool unk513() = 0;
	// AMNOTE: When set, which is the default, failed asserts during the compile are reported as errors instead of warnings
	virtual void unk514( bool bValue ) = 0;
	// AMNOTE: The flag set with unk516
	virtual bool unk515() = 0;
	virtual void unk516( bool bValue ) = 0;
	// AMNOTE: Set by IResourceCompilerContextChild::unk303. Gates most of the per-file status logging, likely a verbose flag
	virtual bool unk517() = 0;
	// AMNOTE: True when a listener was set with IResourceCompilerContextChild::unk304
	virtual bool unk518() = 0;
	// AMNOTE: Set by IResourceCompilerContextChild::unk305
	virtual ResourceCompileMode_t unk519() = 0;
	// AMNOTE: Output root, defaults to the GAMEROOT search path; output files go to <this>/<mod name>/<file>
	virtual const char *unk5110() = 0;
	// AMNOTE: The game root directory
	virtual const char *unk5111() = 0;
	virtual const char *GetContentRoot() = 0;
	virtual KeyValues *GetGameInfo() = 0;

	// AMNOTE: Full path of the file being compiled
	virtual const char *unk611() = 0;
	virtual const char *GetRelativePath() = 0;
	virtual const char *GetResourceName() = 0;
	virtual const char *GetModName() = 0;

	// AMNOTE: Full path of the output resource
	virtual const char *unk711() = 0;
	virtual bool IsChildResource() = 0;

	// AMNOTE: Resolves pFileName (relative to the compiled file, absolute, or on the CONTENT search path) into a full lowercase path
	virtual bool unk811( const char *pFileName, CBufferString &outPath ) = 0;
	// AMNOTE: Same as above, then made relative to CONTENTROOT
	virtual bool unk812( const char *pFileName, CBufferString &outPath ) = 0;
	// AMNOTE: Calls the callback with the full path of every file collected for the vpk being written; a file it returns false for
	// is deleted from disk and left out of the vpk. Returns false when no vpk is being written
	virtual bool unk813( const std::function<bool( const char * )> &callback ) = 0;
	// AMNOTE: Writes buf to <output root>/<mod name>/pFileName, lowercased, and adds the file to the vpk when one is being written;
	// returns false when the write failed
	virtual bool unk814( const char *pFileName, CUtlBuffer &buf ) = 0;
	// AMNOTE: Same as unk814 without adding the file to the vpk
	virtual bool unk815( const char *pFileName, CUtlBuffer &buf ) = 0;
	// AMNOTE: Resets and starts VProf
	virtual void unk816() = 0;
	// AMNOTE: Marks the VProf frame and stops it
	virtual void unk817() = 0;
	// AMNOTE: Prints the VProf report and total time ("Compile stats")
	virtual void unk818() = 0;
	// AMNOTE: Source control changelist for the input files
	virtual const char *unk819() = 0;
	// AMNOTE: Source control changelist for the output files
	virtual const char *unk8110() = 0;
	// AMNOTE: When set, the input dependencies are checked (existence and CRC) in parallel on the thread pool when the
	// edit info is written, instead of one after another
	virtual void unk8111( bool bValue ) = 0;
	// AMNOTE: Likely an IErrorListener: its first virtual is called like IErrorListener::ReportMessage with every message
	// reported during the compile
	virtual void unk8112( void *pValue ) = 0;
	// AMNOTE: True when the file's extension is in the -skiptype list
	virtual bool unk8113( const char *pFileName ) = 0;
	// AMNOTE: True once a warning was reported for this compile
	virtual bool unk8114() = 0;
	// AMNOTE: Severity that VNotify messages of this compile are sent with; 3, the default, keeps each message's own
	virtual void unk8115( int nValue ) = 0;
};

#endif // IRESOURCECOMPILERCONTEXT_H
