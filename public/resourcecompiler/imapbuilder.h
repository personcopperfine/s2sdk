//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: Map builder interfaces (visibility, physics, ...): a manager that hands out builders
//
//===========================================================================//

#ifndef IMAPBUILDER_H
#define IMAPBUILDER_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "tier0/utlvector.h"

class CBufferString;
struct AuxiliaryFileDesc_t;

//-----------------------------------------------------------------------------
// Passed to IMapBuilder::Build. Implemented by the resource compiler (CMapBuilderContext).
// It gives a builder the world being compiled, the input/output paths, the compile options
// and a place to hand data to the following steps.
//-----------------------------------------------------------------------------
abstract_class IMapBuilderContext
{
public:
	// AMNOTE: Returns a stored pointer, likely the compile job object. Builders use it for the compile
	// options, for temporary and output paths and to open writers for the output data.
	virtual void *unk001() = 0;

	// AMNOTE: Returns a pointer to an object held inside the context. Its first virtual method returns
	// the object that lists the world's entities.
	virtual void *unk002() = 0;

	// AMNOTE: Returns a stored pointer.
	virtual void *unk003() = 0;

	// AMNOTE: Returns a stored pointer.
	virtual void *unk004() = 0;

	// AMNOTE: Stores an integer.
	virtual void unk005( int ) = 0;

	// AMNOTE: Returns a stored pointer when the argument is not zero, otherwise a shared default object.
	virtual void *unk006( int ) = 0;

	// AMNOTE: Returns a stored pointer.
	virtual void *unk007() = 0;

	// AMNOTE: Collects the func_deformable_density volumes of the world (and, when the world's own key
	// values set mapbuilder_adds_density_modifier, the world itself) into the deformable surface remeshing
	// context returned by the next method, and logs how many volumes were added.
	virtual void unk008() = 0;

	// AMNOTE: Returns the stored deformable surface remeshing context filled by the previous method.
	virtual void *unk009() = 0;

	// AMNOTE: Replaces the contents of an internal vector of 8 byte elements with a copy of the given vector.
	virtual void unk0010( void * ) = 0;

	// AMNOTE: Returns the internal vector of 8 byte elements that the previous method fills.
	virtual void *unk0011() = 0;

	// AMNOTE: Returns a value from the object the third method returns, when it exists and its member is
	// set, otherwise 0. Its result is a small selector (1 to 4) that picks which per step flag column the step queries use.
	virtual int unk0012() = 0;

	// AMNOTE: Returns a flag from the object the third method returns, when it exists and its member is
	// set, otherwise false.
	virtual bool unk0013() = 0;

	// AMNOTE: Returns a value from the object the third method returns, when it exists and its member is
	// set, otherwise 0.
	virtual int64 unk0014() = 0;

	// AMNOTE: Returns the first of two path strings stored in the context. Builders format it into
	// file names and it is likely the content side path of the map being compiled.
	virtual const char *unk0015() = 0;

	// AMNOTE: Returns the second of the two path strings stored in the context; likely the game side path
	// of the map being compiled.
	virtual const char *unk0016() = 0;

	// AMNOTE: Takes a file name or path, makes it relative to the context's paths and appends it to
	// the second (likely game side) path string. The result is written to the buffer.
	virtual void unk0017( const char *, CBufferString * ) = 0;

	// AMNOTE: Writes the path made relative to the second (likely game side) path string, or else to the
	// first (likely content side) one, into the buffer. A path under neither is copied unchanged.
	virtual const char *unk0018( const char *, CBufferString * ) = 0;

	// AMNOTE: Same as the method that composes with the second path string, but appends to the first
	// (likely content side) path string.
	virtual void unk0019( const char *, CBufferString * ) = 0;

	// AMNOTE: Takes a path and, under a lock, records it in an internal string list when the flag is set.
	virtual void unk0020( const char *, bool ) = 0;

	// AMNOTE: Resolves the path against the second (likely game side) path string and hands it to a global
	// service together with a zero. Likely creates that directory: the auxiliary file handling calls it with
	// the directory part of a file path before writing the file.
	virtual void unk0021( const char * ) = 0;

	// AMNOTE: Removes the intermediate build files in the directory belonging to the given path.
	virtual void ClearIntermediateDirectory( const char * ) = 0;

	// AMNOTE: Removes the intermediate build files in the directory belonging to the first path, keeping
	// the files of the file type given as the second argument.
	virtual void ClearIntermediateFilesExcludingFileType( const char *, const char * ) = 0;

	// AMNOTE: Writes a resource manifest (.vrman) for the given file name. The array holds the paths of
	// the resources to list and its length is the count. The manifest path is then recorded through the
	// path-recording method, and a failed save is logged.
	virtual void AddManifest( const char *, const char **, int, uint32 ) = 0;

	// AMNOTE: Appends a string to an internal list of strings.
	virtual void unk301( const char * ) = 0;

	// AMNOTE: Returns how many strings the internal list holds.
	virtual int unk302() = 0;

	// AMNOTE: Returns the string stored at the index in that list, or an empty string when that entry is null.
	virtual const char *unk303( int ) = 0;

	// AMNOTE: Likely tells whether the build step with the given index is enabled for the current compile
	// mode. False when a check on another stored object fails for the index; true when the mode is not
	// one of the four it distinguishes.
	virtual bool unk304( int ) = 0;

	// AMNOTE: Likely a stricter variant of the previous method: false when that one is false, otherwise
	// may check a further per step flag.
	virtual bool unk305( int ) = 0;

	// AMNOTE: Returns a stored flag byte selected by the index.
	virtual uint8 unk306( int ) = 0;

	// AMNOTE: Returns a stored flag byte.
	virtual uint8 unk307() = 0;

	// AMNOTE: Returns a stored flag byte.
	virtual uint8 unk308() = 0;

	// AMNOTE: Returns a stored flag byte.
	virtual uint8 unk309() = 0;

	// AMNOTE: Returns a stored flag byte.
	virtual uint8 unk3010() = 0;

	// AMNOTE: Returns a stored 32 bit value.
	virtual uint32 unk3011() = 0;

	// AMNOTE: Stores a pointer. Likely the data the visibility builder saves as FlatVisClusterVector,
	// which it reads back with the next method.
	virtual void unk3012( void * ) = 0;

	// AMNOTE: Returns the pointer stored by the previous method.
	virtual void *unk3013() = 0;

	// AMNOTE: Stores a pointer. Likely the data the visibility builder saves as MutualVisibilityMatrix,
	// which it reads back with the next method.
	virtual void unk3014( void * ) = 0;

	// AMNOTE: Returns the pointer stored by the previous method.
	virtual void *unk3015() = 0;

	// AMNOTE: Sets a stored flag to true.
	virtual void unk3016() = 0;

	// AMNOTE: Returns the flag set by the previous method.
	virtual bool unk3017() = 0;

	// AMNOTE: Returns a pointer to an object held inside the context.
	virtual void *unk3018() = 0;

	// AMNOTE: Returns the same pointer as the previous method.
	virtual void *unk3019() = 0;

	// AMNOTE: Appends an element of 12 bytes (likely three floats or ints) to an internal vector.
	virtual void unk3020( const void * ) = 0;

	// AMNOTE: Returns the internal vector of 12 byte elements.
	virtual void *unk3021() = 0;

	// AMNOTE: Appends a copy of the given element (1208 bytes) to a second internal vector.
	virtual void unk3022( void * ) = 0;

	// AMNOTE: Returns the internal vector of 1208 byte elements.
	virtual void *unk3023() = 0;

	// AMNOTE: Builds a path from the argument and asks a global service (likely the file system) about
	// it. Returns that answer; likely tells whether the file exists.
	virtual bool unk3024( const char * ) = 0;

	// AMNOTE: Takes the auxiliary files a build step produced. Likely, for each entry, it prepares the
	// output directory, writes the file or checks that it exists, and registers it as an output file.
	virtual void ProcessAuxiliaryFiles( CUtlVector<AuxiliaryFileDesc_t> * ) = 0;
};

//-----------------------------------------------------------------------------
// A single map build step (e.g. visibility, physics). Created by IMapBuilderMgr.
//-----------------------------------------------------------------------------
abstract_class IMapBuilder
{
public:
	virtual ~IMapBuilder() {}

	// AMNOTE: Runs the build step on the map the context supplies. Returns true on success.
	virtual bool Build( IMapBuilderContext *pContext ) = 0;
};

//-----------------------------------------------------------------------------
// App system that creates and destroys map builders. Implemented by the visibility
// and physics builder libraries.
//-----------------------------------------------------------------------------
abstract_class IMapBuilderMgr : public IAppSystem
{
public:
	// AMNOTE: Allocates a new builder and returns it, or NULL if the allocation failed.
	virtual IMapBuilder *CreateBuilder() = 0;

	// AMNOTE: Destroys a builder returned by CreateBuilder. NULL is ignored.
	virtual void DestroyBuilder( IMapBuilder *pBuilder ) = 0;
};

#endif // IMAPBUILDER_H
