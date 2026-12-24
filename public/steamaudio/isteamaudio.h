//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The Steam Audio system ("SteamAudio001"): baking of reverb, paths and custom data for maps, and their playback
//
//===========================================================================//

#ifndef ISTEAMAUDIO_H
#define ISTEAMAUDIO_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "mathlib/aabb.h"
#include "mathlib/mathlib.h"
#include "mathlib/vector.h"
#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

class CSteamAudioMaterial;
class CUtlBuffer;
class ISteamAudioSimulationData;
class ISteamAudioSource;
class IVPhysics2World;
class KeyValues3;

// Distances are in inches
struct SteamAudioReverbSettings_t
{
	int m_nNumRays;
	int m_nNumBounces;
	float m_flIRDuration;
	int m_nAmbisonicsOrder;
	bool m_bExportScene;
};

struct SteamAudioReverbClusteringSettings_t
{
	bool m_bEnableClustering;
	int m_nCubeMapResolution;
	float m_flDepthThreshold;
};

struct SteamAudioReverbCompressionSettings_t
{
	bool m_bEnableCompression;
	float m_flQuality;
};

struct SteamAudioPathSettings_t
{
	int m_nNumVisSamples;
	float m_flProbeVisRadius;
	float m_flProbeVisThreshold;
	float m_flProbePathRange;
};

struct SteamAudioCustomDataOcclusionSettings_t
{
	bool m_bEnablePathing;
	bool m_bEnableReflections;
	int m_nReflectionRays;
	int m_nReflectionBounces;
};

struct SteamAudioCustomDataDimensionsSettings_t
{
	int m_nAmbisonicsOrderOutsideField;
	int m_nAmbisonicsOrderInsideSizeField;
	float m_flOutsideThreshold;
	float m_flSizeThreshold;
	float m_flInsideThreshold;
};

// AMNOTE: The name of the struct and of its first three members are not known
struct SteamAudioCustomDataSettings_t
{
	bool m_bBakeOcclusion;
	bool m_bBakeDimensions;
	bool m_bBakeMaterials;
	SteamAudioCustomDataOcclusionSettings_t m_occlusionSettings;
	SteamAudioCustomDataDimensionsSettings_t m_dimensionsSettings;
};

class CSteamAudioProbeLineSegment
{
public:
	Vector m_vStart;
	Vector m_vEnd;
	CUtlVector< float > m_vecIntervals;
	CUtlVector< int > m_vecProbeIndices;
};

class CSteamAudioProbeGrid
{
public:
	AABB_t m_aabb;
	float m_flSpacing;
	int m_nx;
	int m_ny;
	int m_nz;
	CUtlVector< CSteamAudioProbeLineSegment > m_vecLineSegments;
	CUtlVector< Vector > m_vecProbes;
};

// AMNOTE: The names of the structs from here on are not known, their members were read

// How probes are placed
struct SteamAudioProbeSettings_t
{
	float m_flSpacing;
	float m_flHeightAboveFloor;
	// Probes from a CSteamAudioProbeGrid, "steamaudio_reverb_new_generation"
	bool m_bUseGrid;
	// AMNOTE: More than one layer of probes; likely
	bool m_bUnk9;
};

struct SteamAudioMesh_t
{
	CUtlVector< Vector > m_vecVertices;
	CUtlVector< int > m_vecIndices;
	// One for each triangle
	CUtlVector< int > m_vecMaterialIndices;
};

class ISteamAudioScene;

// What is baked, for the map itself or for one of its movable parts
struct SteamAudioBakeReverbRequest_t
{
	ISteamAudioScene *m_pScene;
	CUtlVector< Vector > m_vecProbes;
	CUtlVector< float > m_vecProbeWeights;
	CSteamAudioProbeGrid *m_pGrid;
	SteamAudioProbeSettings_t m_probeSettings;
	SteamAudioReverbSettings_t m_reverbSettings;
	SteamAudioReverbClusteringSettings_t m_clusteringSettings;
	SteamAudioReverbCompressionSettings_t m_compressionSettings;
	int m_nThreads;
	bool m_bMovable;
	// AMNOTE: The scene was created for the GPU
	bool m_bGPU;
	matrix3x4_t m_movableTransform;
	AABB_t m_movableBounds;
	CUtlString m_strMovableName;
};

struct SteamAudioBakePathingRequest_t
{
	ISteamAudioScene *m_pScene;
	CUtlVector< Vector > m_vecProbes;
	CUtlVector< float > m_vecProbeWeights;
	SteamAudioProbeSettings_t m_probeSettings;
	SteamAudioPathSettings_t m_pathSettings;
	int m_nThreads;
	bool m_bMovable;
	matrix3x4_t m_movableTransform;
	AABB_t m_movableBounds;
	CUtlString m_strMovableName;
};

struct SteamAudioBakeDimensionsRequest_t
{
	IVPhysics2World *m_pWorld;
	ISteamAudioScene *m_pScene;
	CUtlVector< Vector > m_vecProbes;
	CUtlVector< float > m_vecProbeWeights;
	SteamAudioProbeSettings_t m_probeSettings;
	SteamAudioCustomDataDimensionsSettings_t m_dimensionsSettings;
	int m_nThreads;
	bool m_bMovable;
	matrix3x4_t m_movableTransform;
	AABB_t m_movableBounds;
	CUtlString m_strMovableName;
};

// From 0 to 1
typedef void ( *SteamAudioProgressCallback_t )( float flProgress, void *pContext );

// Center and size of a box with a rotation
struct SteamAudioVolume_t
{
	// A quaternion. Zero from ISteamAudio::unk401, which works as no rotation
	float m_flRotation[4];
	Vector m_vCenter;
	Vector m_vSize;
};

//-----------------------------------------------------------------------------
// The geometry sound is traced in
//-----------------------------------------------------------------------------
abstract_class ISteamAudioScene
{
public:
	virtual ~ISteamAudioScene() {}

	// Loads "maps/<name>" with .sareverb, .sapaths, .custom.occlusion, .custom.dimensions and .custom.materials. pUnk is not used
	virtual void LoadBakedData( void *pUnk, const char *pszMapName ) = 0;

	// AMNOTE: Takes the mesh in; pMaterial, one for all of it, may be NULL, then the materials come from the surface properties
	virtual void SetMesh( const SteamAudioMesh_t &mesh, bool bGPU, const CSteamAudioMaterial *pMaterial ) = 0;
	// AMNOTE: The mesh and its materials as they are given to Steam Audio, from "scripts/surfaceproperties_steamaudio.txt"
	virtual void unk001( const SteamAudioMesh_t &mesh, CUtlVector< Vector > *pVertices, CUtlVector< int > *pIndices, CUtlVector< CSteamAudioMaterial > *pMaterials, CUtlVector< int > *pMaterialIndices ) = 0;
	virtual ISteamAudioSimulationData *GetSimulationData() = 0;
	// An .obj and two .mtl files
	virtual bool ExportOBJ( const SteamAudioMesh_t &mesh, const char *pszPath ) = 0;

	// ppGrid gets a grid when the settings ask for one; ISteamAudio::DestroyProbeGrid frees it. AMNOTE: The resource compiler gives a seventh value,
	// NULL, that is not used
	virtual int GenerateProbes( const SteamAudioVolume_t &volume, const SteamAudioProbeSettings_t &settings, CUtlVector< Vector > *pProbes, CUtlVector< float > *pWeights, CSteamAudioProbeGrid **ppGrid, void *pUnk ) = 0;

	// Write the baked data to the buffer, false when there are no probes, too many of them, or it fails
	virtual bool BakeOcclusion( const CUtlVector< Vector > &probes, const CUtlVector< float > &weights, const SteamAudioCustomDataOcclusionSettings_t &settings, int nThreads, CUtlBuffer *pBuffer, SteamAudioProgressCallback_t pfnProgress, void *pContext ) = 0;
	// AMNOTE: This and unk003 are the same: set a flag
	virtual void unk002() = 0;
	virtual bool BakeMaterials( IVPhysics2World *pWorld, const CUtlVector< Vector > &probes, const CUtlVector< float > &weights, int nThreads, CUtlBuffer *pBuffer, SteamAudioProgressCallback_t pfnProgress, void *pContext ) = 0;
	virtual void unk003() = 0;
	// AMNOTE: Does nothing
	virtual void unk004() = 0;
};

// AMNOTE: Called with the ends of a line, in inches, and whether something is in its way; likely
typedef void ( *SteamAudioVisibilityCallback_t )( const Vector &vFrom, const Vector &vTo, bool bOccluded );

// The sound that comes along the baked paths between two points
struct SteamAudioPathResult_t
{
	// A gain for each band, 1 when they were not asked for
	int m_nBands;
	float *m_pflBandGains;
	// The ambisonics coefficients
	int m_nCoefficients;
	float *m_pflCoefficients;
	// AMNOTE: At most 1, and 1 for two points less than a meter apart
	float m_flUnk20;
	// AMNOTE: The direction the sound comes from
	Vector m_vDirection;
};

struct SteamAudioDirectSettings_t
{
	// AMNOTE: 0 one ray, 1 a volume of m_flRadius with m_nSamples rays; likely
	int m_nOcclusionType;
	// 0 neither occlusion nor transmission, 1 occlusion, 2 both
	uint32 m_nOcclusionMode;
	float m_flRadius;
	int m_nSamples;
};

// The gains of the sound that comes straight from one point to another
struct SteamAudioDirectResult_t
{
	float m_flDistanceAttenuation;
	float m_flAirAbsorption[3];
	// AMNOTE: Always 0
	float m_flUnk10;
	float m_flOcclusion;
	float m_flTransmission[3];
	float m_flDirectivity;
};

//-----------------------------------------------------------------------------
// The Steam Audio system ("SteamAudio001")
//-----------------------------------------------------------------------------
abstract_class ISteamAudio : public IAppSystem
{
public:
	virtual ~ISteamAudio() {}

	// Makes the CUDA and OptiX devices when they are not there; false when they cannot be made
	virtual bool InitGPU() = 0;

	// AMNOTE: The first is empty. The caller owns the scenes
	virtual ISteamAudioScene *CreateScene() = 0;
	virtual ISteamAudioScene *CreateSceneFromMesh( const SteamAudioMesh_t &mesh, bool bGPU, const CSteamAudioMaterial *pMaterial ) = 0;
	// AMNOTE: The scenes that are played, with a key each: the first one, add, take out without destroying
	virtual ISteamAudioScene *unk001() = 0;
	virtual void *unk002( const void *pKey, ISteamAudioScene *pScene ) = 0;
	virtual ISteamAudioScene *unk003( const void *pKey ) = 0;
	// The first takes the key out and destroys its scene
	virtual void DestroyScene( const void *pKey ) = 0;
	virtual void DestroyScene( ISteamAudioScene *pScene ) = 0;

	// AMNOTE: The listener moved: updates the probes around it
	virtual void unk101( const Vector &vListener ) = 0;

	// AMNOTE: Processors of sound (CSource3DProcessor, CPathingProcessor, CDirectProcessor, CHybridReverbProcessor), each with the function that
	// destroys it
	virtual void *unk201( const Vector &vUnk ) = 0;
	virtual void unk202( void *pProcessor ) = 0;
	virtual void *unk203( const Vector &vUnk ) = 0;
	virtual void unk204( void *pProcessor ) = 0;
	virtual void *unk205( const int *pChannels ) = 0;
	virtual void unk206( void *pProcessor ) = 0;
	virtual void *unk207( int nChannels ) = 0;

	// AMNOTE: Sources of the simulator by number, -1 when it fails
	virtual int unk208() = 0;
	virtual void unk209( uint32 nSource ) = 0;
	// AMNOTE: Sources of the reverb simulation
	virtual ISteamAudioSource *unk210() = 0;
	virtual void unk211( ISteamAudioSource *pSource ) = 0;

	// The file name with the extension replaced: ".sareverb", ".sapaths", or the one given
	virtual CUtlString GetReverbFileName( const char *pszFileName ) = 0;
	virtual CUtlString GetPathingFileName( const char *pszFileName ) = 0;
	virtual CUtlString GetCustomDataFileName( const char *pszFileName, const char *pszExtension ) = 0;
	// The same for the name of a map, under "maps/"
	virtual CUtlString GetReverbFileNameForMap( const char *pszMapName ) = 0;
	virtual CUtlString GetPathingFileNameForMap( const char *pszMapName ) = 0;
	virtual CUtlString GetCustomDataFileNameForMap( const char *pszMapName, const char *pszExtension ) = 0;

	// AMNOTE: The bounds of a physics world as center and size
	virtual SteamAudioVolume_t unk401( IVPhysics2World *pWorld ) = 0;

	// What to bake a map with: the defaults of gameinfo ("ResourceCompiler/SteamAudio"), then the map's keys, "steamaudio_reverb_..." and so on.
	// AMNOTE: m_bUseGrid and m_bUnk9 of the probe settings are left as they are
	virtual void GetReverbSettings( const KeyValues3 *pMapKeys, int *pGridGenerationType, bool *pbFilterUsingVolumes, bool *pbFilterUsingNavMesh, SteamAudioProbeSettings_t *pProbeSettings, SteamAudioReverbSettings_t *pReverbSettings, SteamAudioReverbClusteringSettings_t *pClusteringSettings, SteamAudioReverbCompressionSettings_t *pCompressionSettings, int *pRebakeOption ) = 0;
	virtual void GetPathingSettings( const KeyValues3 *pMapKeys, int *pGridGenerationType, bool *pbFilterUsingVolumes, bool *pbFilterUsingNavMesh, SteamAudioProbeSettings_t *pProbeSettings, SteamAudioPathSettings_t *pPathSettings, int *pRebakeOption ) = 0;
	virtual void GetCustomDataSettings( const KeyValues3 *pMapKeys, int *pGridGenerationType, bool *pbFilterUsingVolumes, bool *pbFilterUsingNavMesh, SteamAudioProbeSettings_t *pProbeSettings, SteamAudioCustomDataSettings_t *pCustomDataSettings, int *pRebakeOption ) = 0;
	// Half of the processors, or all but one with a command line option
	virtual int GetBakeThreadCount() = 0;

	// AMNOTE: The sound that reaches vListener from vSource around corners. nSource is one unk208 made; the arrays of the result are the
	// system's own and last until the next call. pfnVisibility, which may be NULL, is called for the lines that are tested
	virtual SteamAudioPathResult_t unk501( const Vector &vSource, const Vector &vListener, bool bFindAlternatePaths, bool bEQ, bool bNormalize, int nSource, SteamAudioVisibilityCallback_t pfnVisibility, bool *pbFound ) = 0;
	// AMNOTE: The part of the samples around two points that see each other, 1 without a scene
	virtual float unk502( const Vector &vFrom, const Vector &vTo, float flRadius, int nSamples ) = 0;
	// AMNOTE: The direct sound between two points; every gain is 1 and the transmission 0 without a scene
	virtual SteamAudioDirectResult_t unk503( const Vector &vSource, const Vector &vListener, const SteamAudioDirectSettings_t &settings ) = 0;
	// AMNOTE: A pointer into the system
	virtual void *unk504() = 0;

	// AMNOTE: An impulse response
	virtual void *unk505() = 0;
	virtual void unk506( const Vector &vUnk ) = 0;
	virtual ISteamAudioSimulationData *CreateSimulationData() = 0;
	virtual void DestroySimulationData( ISteamAudioSimulationData *pData ) = 0;
	// AMNOTE: A console variable
	virtual bool unk507() = 0;

	// Bake all the requests and write one file's data to the buffer
	virtual bool BakeReverb( const CUtlVector< SteamAudioBakeReverbRequest_t > &requests, CUtlBuffer *pBuffer, SteamAudioProgressCallback_t pfnProgress, void *pContext ) = 0;
	virtual bool BakePathing( const CUtlVector< SteamAudioBakePathingRequest_t > &requests, CUtlBuffer *pBuffer, SteamAudioProgressCallback_t pfnProgress, void *pContext ) = 0;
	virtual bool BakeDimensions( const CUtlVector< SteamAudioBakeDimensionsRequest_t > &requests, CUtlBuffer *pBuffer, SteamAudioProgressCallback_t pfnProgress, void *pContext ) = 0;

	// AMNOTE: The lock of what unk603 sets
	virtual void unk601() = 0;
	virtual void unk602() = 0;
	virtual void unk603( int nKey, const float *pflUnk ) = 0;
	// AMNOTE: The mean of eleven bands
	virtual void unk604( const float *pflBands, float *pflMean ) = 0;
	// AMNOTE: Pick bands out of eleven, or put them in another order
	virtual void unk605( const float *pflBands, float *pflOut ) = 0;
	virtual void unk606( const float *pflBands, float *pflOut ) = 0;
	virtual void unk607( const float *pflBands, float *pflOut ) = 0;
	virtual void unk608( const float *pflBands, float *pflOut ) = 0;
	virtual void unk609( const float *pflBands, float *pflOut ) = 0;
	virtual int unk610( int nIndex ) = 0;
	virtual int unk611( int nIndex ) = 0;

	virtual CSteamAudioProbeGrid *CreateProbeGrid() = 0;
	virtual void DestroyProbeGrid( CSteamAudioProbeGrid *pGrid ) = 0;

	// AMNOTE: Asks for a bake while the game runs; pfnUnk is called with its result. And whether one of a mode is asked for
	virtual void unk701( int nMode, int nUnk, float flUnk, void *pfnUnk ) = 0;
	virtual bool unk702( int nMode ) = 0;
};

#endif // ISTEAMAUDIO_H
