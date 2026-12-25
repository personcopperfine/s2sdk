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
#include "mathlib/aabb.h"
#include "tier0/utlbuffer.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

class CBufferString;
class CDeformableSurfaceRemeshingContext;
class CMapDoc;
class IMapDataProvider;
class IResourceCompilerContext;
class IVPhysics2World;
class RayTracingEnvironment;

// AMNOTE: The "mapUsageType" of a map, a string in the map file
enum MapUsageType_t : int
{
	MAP_USAGE_STANDARD = 0,
	MAP_USAGE_BACKGROUND = 1,
	MAP_USAGE_SKYBOX = 2,
	MAP_USAGE_MINIGAME = 3,
	MAP_USAGE_SHARED_ENVIRONMENT = 4,
};

// AMNOTE: The steps of a map build in the order they run, named after the compile arguments that ask for them
enum MapBuildStep_t : int
{
	MAP_BUILD_STEP_WORLD = 0,
	MAP_BUILD_STEP_PHYS = 1,
	// AMNOTE: The world step runs the visibility builder when this step is on; it does nothing on its own
	MAP_BUILD_STEP_VIS = 2,
	MAP_BUILD_STEP_LOD = 3,
	MAP_BUILD_STEP_GRIDNAV = 4,
	MAP_BUILD_STEP_NAV = 5,
	MAP_BUILD_STEP_BAKEDLIGHTING = 6,
	MAP_BUILD_STEP_SAREVERB = 7,
	MAP_BUILD_STEP_SAPATHS = 8,
	MAP_BUILD_STEP_SACUSTOMDATA = 9,
	MAP_BUILD_STEP_COUNT,
};

// A file a build step hands to IMapBuilderContext::ProcessAuxiliaryFiles
struct AuxiliaryFileDesc_t
{
	// AMNOTE: The kind of file, "snapshot_file" for a particle snapshot
	CUtlString m_unk001;
	// AMNOTE: Appended to the map's path without its extension; ProcessAuxiliaryFiles replaces it with the whole path
	CUtlString m_unk002;
	CUtlBuffer m_unk003;
	// AMNOTE: 0 writes the buffer as a finished game file, any other value as an intermediate file that is then compiled
	int m_unk004;
	// AMNOTE: With an empty buffer: compiles the intermediate file when it exists
	bool m_unk005;
	// AMNOTE: Deletes the files in the output directory that no descriptor with this flag names
	bool m_unk006;
};

//-----------------------------------------------------------------------------
// Passed to IMapBuilder::Build. Implemented by the resource compiler (CMapBuilderContext).
// It gives a builder the world being compiled, the input/output paths, the compile options
// and a place to hand data to the following steps.
//-----------------------------------------------------------------------------
abstract_class IMapBuilderContext
{
public:
	// AMNOTE: The compile of the .vmap file. Builders read the compile arguments from it, which they query by name
	// (for example sabakestrictmode, sacustombake_threads), and create the child compiles of their output with it
	virtual IResourceCompilerContext *unk001() = 0;

	// AMNOTE: Read access to the map; its first method returns the map world, the root of the node tree
	virtual IMapDataProvider *unk002() = 0;

	// AMNOTE: The map document being compiled. It is empty when the skipmapload argument is set
	virtual CMapDoc *unk003() = 0;

	// AMNOTE: A physics world with the collision of the map, built when the game has the nav step enabled; otherwise NULL
	virtual IVPhysics2World *unk004() = 0;

	// AMNOTE: Stores an integer. The world builder passes whether the vis step is on, before it fills the environment
	// unk006 returns for the same value
	virtual void unk005( int ) = 0;

	// AMNOTE: A ray tracing environment, empty at first: the context's own one when the argument is not zero, otherwise
	// one shared by all contexts. The world builder fills it and saves it as the input of the visibility compile
	virtual RayTracingEnvironment *unk006( int ) = 0;

	// AMNOTE: The data collected for the nav step, 32 bytes: a vector of 72 byte elements, which become avoid areas of the
	// nav mesh, and a pointer to the collision of the map, NULL when unk004 is
	virtual void *unk007() = 0;

	// AMNOTE: Collects the func_deformable_density volumes of the world (and, when the world's own key
	// values set mapbuilder_adds_density_modifier, the world itself) into the deformable surface remeshing
	// context returned by unk009, and logs how many volumes were added.
	virtual void unk008() = 0;

	// AMNOTE: Returns the stored deformable surface remeshing context filled by unk008.
	virtual CDeformableSurfaceRemeshingContext *unk009() = 0;

	// AMNOTE: Replaces the contents of an internal vector of 8 byte elements with a copy of the given vector.
	virtual void unk0010( void * ) = 0;

	// AMNOTE: Returns the internal vector of 8 byte elements that unk0010 fills.
	virtual void *unk0011() = 0;

	// AMNOTE: The usage type of the map; which steps a build may run depends on it
	virtual MapUsageType_t unk0012() = 0;

	// AMNOTE: Whether the map is a standard one whose tile grid names another map (unk0014); only the world and lod steps
	// run then
	virtual bool unk0013() = 0;

	// AMNOTE: The other map the tile grid names, "" or NULL without one. When it is set, unk0015
	// is its path without the extension
	virtual const char *unk0014() = 0;

	// AMNOTE: The path of the map below its content directory, without the extension (maps\<name>)
	virtual const char *unk0015() = 0;

	// AMNOTE: The directory of the map's intermediate files (<temp>\valve\rc_mapbld_<process id>\content\<mod>\<unk0015>).
	// It is created for the build, is on the CONTENT search path during it and is deleted at its end
	virtual const char *unk0016() = 0;

	// AMNOTE: Writes the full path of a file in the directory unk0016 returns into the buffer. A path below that directory
	// or below unk0015 is made relative first
	virtual void unk0017( const char *, CBufferString * ) = 0;

	// AMNOTE: Writes the path made relative to unk0016, or else to unk0015, into the buffer. A path under neither is copied unchanged.
	virtual const char *unk0018( const char *, CBufferString * ) = 0;

	// AMNOTE: Same as unk0017 for unk0015: the resource name of a file of the map.
	virtual void unk0019( const char *, CBufferString * ) = 0;

	// AMNOTE: With flag 1, queues a file in the directory unk0016 returns for compiling; the queue is compiled after the step.
	// Can be called from several threads. No other flag is known
	virtual void unk0020( const char *, uint32 nFlags ) = 0;

	// AMNOTE: Creates a directory below the one unk0016 returns
	virtual void unk0021( const char * ) = 0;

	// AMNOTE: Removes the intermediate build files in the directory belonging to the given path.
	virtual void ClearIntermediateDirectory( const char * ) = 0;

	// AMNOTE: Removes the intermediate build files in the directory belonging to the first path, keeping
	// the files of the file type given as the second argument.
	virtual void ClearIntermediateFilesExcludingFileType( const char *, const char * ) = 0;

	// AMNOTE: Writes a resource manifest (.vrman) for the given file name. The array holds the paths of
	// the resources to list and its length is the count. The manifest path and the flags are then
	// passed to unk0020; a failed save is logged.
	virtual void AddManifest( const char *, const char **, int, uint32 nFlags ) = 0;

	// AMNOTE: Appends a resource name to the resources that the map's manifest (world.vrman) lists besides those of the steps.
	virtual void unk301( const char * ) = 0;

	// AMNOTE: Returns how many resource names were added with unk301.
	virtual int unk302() = 0;

	// AMNOTE: Returns the resource name with the index, or an empty string when that entry is null.
	virtual const char *unk303( int ) = 0;

	// AMNOTE: Whether the game (ResourceCompiler/DefaultMapBuilders in gameinfo.gi) and the usage type of the map allow
	// the step
	virtual bool unk304( int nStep ) = 0;

	// AMNOTE: Same as unk304, and when unk0013 is true only for the steps such a map runs
	virtual bool unk305( int nStep ) = 0;

	// AMNOTE: Whether the step runs in this build: asked for by its compile argument (all steps when none is, or with "all")
	// and allowed by unk305
	virtual bool unk306( int nStep ) = 0;

	// AMNOTE: Whether the compile arguments name single steps
	virtual bool unk307() = 0;

	// AMNOTE: Whether only the entities are built ("entities" without "world" or "all")
	virtual bool unk308() = 0;

	// AMNOTE: Whether this build bakes the lighting
	virtual bool unk309() = 0;

	// AMNOTE: Whether the map has baked lighting, from this build or in lightmaps an earlier one left. The baked
	// shadow index assignment does nothing when it is false, and
	// the world renderer builder's light vis membership precompute runs only when it is set (and the
	// setting ResourceCompiler/BakedLighting/LightmapChannels/direct_light_shadows, likely a game info key,
	// is non-zero).
	virtual bool unk3010() = 0;

	// AMNOTE: The "deformables" argument: 0 none, 1 ifdirty, 2 forced; 2 without it
	virtual int unk3011() = 0;

	// AMNOTE: Sets the boxes of each vis cluster, which the visibility compile gets as its FlatVisClusterVector argument and
	// fills. The world builder passes a new empty vector before it runs the visibility builder, or NULL without the vis step.
	// The context deletes it
	virtual void unk3012( CUtlVector< CUtlVector< AABB_t > > * ) = 0;

	// AMNOTE: Returns the pointer stored by unk3012. The world renderer builder skips the light vis
	// membership precompute when it is null; otherwise it captures it in the callback it runs on each
	// light's bounding box, whose output, likely the vis cluster indices, it writes under
	// precomputed_vis_clusters.
	virtual CUtlVector< CUtlVector< AABB_t > > *unk3013() = 0;

	// AMNOTE: Sets the matrix the visibility compile gets as its MutualVisibilityMatrix argument, in the same way
	virtual void unk3014( CUtlVector< CUtlVector< float > > * ) = 0;

	// AMNOTE: Returns the pointer stored by unk3014.
	virtual CUtlVector< CUtlVector< float > > *unk3015() = 0;

	// AMNOTE: Sets a stored flag to true.
	virtual void unk3016() = 0;

	// AMNOTE: Returns the flag set by unk3016.
	virtual bool unk3017() = 0;

	// AMNOTE: The FGD data of the game, 336 bytes
	virtual void *unk3018() = 0;

	// AMNOTE: Returns the same pointer as unk3018.
	virtual void *unk3019() = 0;

	// AMNOTE: Appends an element of 12 bytes (likely three floats or ints) to an internal vector.
	virtual void unk3020( const void * ) = 0;

	// AMNOTE: Returns the internal vector of 12 byte elements.
	virtual void *unk3021() = 0;

	// AMNOTE: Appends a copy of the given element (1208 bytes) to a second internal vector.
	virtual void unk3022( void * ) = 0;

	// AMNOTE: Returns the internal vector of 1208 byte elements.
	virtual void *unk3023() = 0;

	// AMNOTE: Whether the compiled file of a resource of the map exists in the output directory
	virtual bool unk3024( const char * ) = 0;

	// AMNOTE: Writes the files a build step produced or queues them for compiling, and removes stale ones
	virtual void ProcessAuxiliaryFiles( CUtlVector<AuxiliaryFileDesc_t> * ) = 0;
};

//-----------------------------------------------------------------------------
// A single map build step (e.g. visibility, physics). Created by IMapBuilderMgr.
//-----------------------------------------------------------------------------
abstract_class IMapBuilder
{
public:
	virtual ~IMapBuilder() {}

	// AMNOTE: Runs the build step on the map the context supplies. Returning false fails the map build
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
