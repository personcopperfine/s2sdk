//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The animation system ("AnimationSystem_001") and its utilities ("AnimationSystemUtils_001")
//
//===========================================================================//

#ifndef IANIMATIONSYSTEM_H
#define IANIMATIONSYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "mathlib/transform.h"
#include "meshsystem/imeshsystem.h"
#include "tier0/platform.h"
#include "tier0/refcount.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

class CAnimationGroupResource;
class CModel;
class CNmGraphInstance;
class CUtlBuffer;
class IAnimationHelper;
class IAnimGraphDebugReplay;
class IAnimGraphModelBinding;

// AMNOTE: What unk701 makes the graph instance from; 56 bytes that are read, there may be more
struct AnimGraphInstanceDesc_t
{
	// AMNOTE: Resource binding of the graph; the call fails when it is not loaded
	const void *m_pGraph;
	uint32 m_nEntity;
	// AMNOTE: The name kept with the instance is the first of the two that is not empty
	const char *m_pszName;
	const char *m_pszFallbackName;
	const void *m_pUnk32;
	const char *m_pszUnk40;
	bool m_bUnk48;
	// Whether IAnimationSystem::unk703, unk704 and unk706 look at it
	bool m_bDebug;
};

// The number of an animation event. AMNOTE: The name is not known; -1 is no event
class AnimEventIndex_t
{
public:
	AnimEventIndex_t() : m_nIndex( -1 ) {}
	explicit AnimEventIndex_t( int nIndex ) : m_nIndex( nIndex ) {}

	int m_nIndex;
};

// AMNOTE: Two numbers, 0 and the highest event index plus one
class AnimEventRange_t
{
public:
	AnimEventRange_t() : m_nFirst( 0 ), m_nEnd( 0 ) {}

	int m_nFirst;
	int m_nEnd;
};

//-----------------------------------------------------------------------------
// The animation system ("AnimationSystem_001")
//-----------------------------------------------------------------------------
abstract_class IAnimationSystem : public IAppSystem
{
public:
	// AMNOTE: The animation data of a model (CAnimContainer): creates an empty one, and destroys the model's
	virtual void *unk001() = 0;
	virtual void unk002( CModel *pModel ) = 0;

	// AMNOTE: Decodes a batch of animation, the largest function of the class
	virtual void unk003( void *pBatch ) = 0;

	// AMNOTE: unk111 then unk301, when both give something
	virtual void unk101( HModelWeak hModel, int nUnk1, void *pUnk2, void *pUnk3, int nUnk4, void *pUnk5, int nUnk6, void *pUnk7, void *pUnk8 ) = 0;

	// AMNOTE: Handed on to an object of the model's animation data; nUnk picks it, a wrong number the first
	virtual void *unk102( CModel *pModel, int nUnk, void *pUnk ) = 0;
	virtual void *unk103( CModel *pModel, int nUnk, void *pUnk ) = 0;
	virtual void *unk104( CModel *pModel, int nUnk1, void *pUnk2, float flUnk3, float flUnk4, void *pUnk5, void *pUnk6 ) = 0;
	virtual void *unk105( CModel *pModel, int nUnk, void *pUnk ) = 0;
	virtual void *unk106( CModel *pModel, int nUnk1, void *pUnk2, void *pUnk3 ) = 0;
	virtual void *unk107( CModel *pModel, int nUnk1, void *pUnk2, float flUnk3, void *pUnk4 ) = 0;

	// AMNOTE: A transform of a bone after another; the index is in what pUnk2 points to
	virtual bool unk108( int nUnk1, const void *pUnk2, const CTransform *pBones, const CTransform *pLocal, CTransform *pOut ) = 0;
	virtual bool unk109( HModelWeak hModel, int nUnk1, const void *pUnk2, int nBoneCount, const CTransform *pBones, CTransform *pOut ) = 0;

	// AMNOTE: The name of one of the model's bones or groups, which a console variable gives by number or by name; "root" for a wrong one
	virtual const char *unk201( CModel *pModel ) = 0;
	// AMNOTE: One number that is set and read
	virtual void unk202( int nUnk ) = 0;
	virtual int unk203() = 0;

	// Shared activities have fixed numbers, private ones get the next free one. False when the name or the number is taken
	virtual bool RegisterSharedActivity( const char *pszName, int nIndex ) = 0;
	// The number it has when it is there already. AMNOTE: The return value for a name that is a shared activity is not read (a warning is given)
	virtual int RegisterPrivateActivity( const char *pszName ) = 0;
	// -1 when there is none
	virtual int GetActivityIndex( const char *pszName ) = 0;
	virtual const char *GetActivityName( int nIndex ) = 0;
	virtual int GetHighestActivityIndex() = 0;

	// Writes a compiled animation graph as KeyValues3 (encoding binary_auto, format animgraph32), false and a message when that fails.
	// This is all of the DATA block of a compiled .vanmgrph
	virtual bool SaveAnimGraph( IAnimGraphModelBinding *pAnimGraph, CUtlBuffer *pBuffer, CUtlString *pError ) = 0;

	virtual CRefPtr< IAnimGraphDebugReplay > CreateAnimGraphDebugReplay() = 0;
	// AMNOTE: Files under DEFAULT_WRITE_PATH; what is wrong is written to the last argument
	virtual CRefPtr< IAnimGraphDebugReplay > LoadAnimGraphDebugReplay( const CUtlString &strFileName, CUtlString *pError ) = 0;
	virtual bool SaveAnimGraphDebugReplay( CRefPtr< IAnimGraphDebugReplay > pReplay, const CUtlString &strFileName ) = 0;

	// AMNOTE: A static object
	virtual void *unk204() = 0;

	virtual void FrameUpdate() = 0;

	// AMNOTE: pUnk2 is an animation group (CAnimationGroup), which gets a reference
	virtual CAnimationGroupResource *CreateAnimationGroupResource( void *pUnk1, void *pUnk2, const char *pszName ) = 0;
	virtual CAnimationGroupResource *AddRefAnimationGroupResource( CAnimationGroupResource *pResource ) = 0;
	virtual void ReleaseAnimationGroupResource( CAnimationGroupResource *pResource ) = 0;

	// AMNOTE: Transforms of nBoneCount bones; pBoneMask, a bit for each bone, may be NULL
	virtual void unk301( HModelWeak hModel, int nUnk1, void *pUnk2, void *pUnk3, int nUnk4, const CTransform *pUnk5, int nBoneCount, CTransform *pOut1, CTransform *pOut2, const uint32 *pBoneMask ) = 0;

	// AMNOTE: A list of strings: the number, one of them (empty for a wrong index), and the index of one, which is added when it is not there
	virtual int unk401() = 0;
	virtual const char *unk402( int nIndex ) = 0;
	virtual int unk403( const char *pszName ) = 0;

	// The same as the activities, for animation events, with flags
	virtual bool RegisterSharedEvent( const char *pszName, int nIndex, uint32 nFlags ) = 0;
	// The flags are added to those of an event that is there already; no event, and a warning, for the name of a shared one
	virtual AnimEventIndex_t RegisterPrivateEvent( const char *pszName, uint32 nFlags ) = 0;
	virtual AnimEventIndex_t GetEventIndex( const char *pszName ) = 0;
	virtual void GetEventIndexAndFlags( const char *pszName, AnimEventIndex_t *pIndex, uint32 *pFlags ) = 0;
	virtual const char *GetEventName( AnimEventIndex_t nIndex ) = 0;
	virtual uint32 GetEventFlags( AnimEventIndex_t nIndex ) = 0;
	virtual AnimEventRange_t GetEventRange() = 0;

	// AMNOTE: Makes an animation group resource from the KeyValues3 of its parts
	virtual CAnimationGroupResource *unk501( const void *pDesc ) = 0;

	// NULL when the graph is not loaded
	virtual CNmGraphInstance *CreateGraphInstance( const AnimGraphInstanceDesc_t &desc ) = 0;
	virtual void DestroyGraphInstance( CNmGraphInstance *pInstance ) = 0;
	// AMNOTE: Appends records of 48 bytes for the instances and the graphs in them that fit pFilter
	virtual void unk601( const void *pFilter, void *pOut ) = 0;
	// AMNOTE: Appends a record of 48 bytes for each instance
	virtual void unk602( void *pOut ) = 0;
	// Sets AnimGraphInstanceDesc_t::m_bDebug
	virtual void SetGraphInstanceDebug( CNmGraphInstance *pInstance, bool bDebug ) = 0;
	// AMNOTE: Whether it is one of the instances or in one of them
	virtual bool unk603( CNmGraphInstance *pInstance ) = 0;

	virtual ~IAnimationSystem() {}
};

//-----------------------------------------------------------------------------
// "AnimationSystemUtils_001"
//-----------------------------------------------------------------------------
abstract_class IAnimationSystemUtils
{
public:
	// Plays the animation of one model. AMNOTE: The resource compiler gives NULL as the second argument
	virtual IAnimationHelper *CreateAnimationHelper( HModelWeak hModel, void *pUnk ) = 0;
	virtual void DestroyAnimationHelper( IAnimationHelper *pHelper ) = 0;

	virtual ~IAnimationSystemUtils() {}
};

#endif // IANIMATIONSYSTEM_H
