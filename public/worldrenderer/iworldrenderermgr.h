#ifndef IWORLDRENDERERMGR_H
#define IWORLDRENDERERMGR_H

#ifdef _WIN32
#pragma once
#endif

#include "mathlib/mathlib.h"
#include "const.h"
#include "appframework/iappsystem.h"
#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "world_defs.h"

class CSceneObject;
class CThreadRWLock_FastRead;
class ISceneWorld;
class IWorld;

abstract_class IComputeWorldOriginCallback
{
public:
	virtual matrix3x4_t ComputeWorldOrigin( const char *pWorldName, SpawnGroupHandle_t hSpawnGroup, IWorld * pWorld ) = 0;
};

// A loaded world
abstract_class IWorld
{
public:
	// AMNOTE: Keeps both; pUnk is an object that is given the block of unk107
	virtual int unk001( void *pUnk, int nUnk ) = 0;
	virtual void Release() = 0;

	virtual void SetWorldTransform( const matrix3x4_t &transform ) = 0;
	virtual const matrix3x4_t &GetWorldTransform() = 0;

	// AMNOTE: Of a pair of numbers; true when the world has no such parts
	virtual bool unk101( uint32 nUnk1, int nUnk2 ) = 0;
	// AMNOTE: Loads the world's nodes (.vwnod), once; with the second argument it waits for them
	virtual void unk102( bool bUnk, bool bBlocking ) = 0;

	// AMNOTE: The entities of a lump, all when the name is empty
	virtual void *unk103( const char *pszLumpName ) = 0;
	virtual void unk104( const char *pszPrefix, const char *pszLumpName, void *pOut, bool bUnk ) = 0;

	// AMNOTE: Two bits of the world's flags
	virtual bool unk105() = 0;
	virtual bool unk106() = 0;
	// AMNOTE: A block in the world
	virtual void *unk107() = 0;

	virtual void GetLayerNames( CUtlVector< CUtlString > *pNames ) = 0;
	// AMNOTE: A bit of the world's 64 bit layer mask; the return value is likely, false when there is no layer of the name
	virtual bool SetLayerVisible( const char *pszLayerName, bool bVisible ) = 0;
	// AMNOTE: Entities of a class of a lump
	virtual void unk201( const char *pszClassname, const char *pszLumpName, void *pOut ) = 0;
};

// One use of a world, what IWorldRendererMgr::CreateWorld gives. AMNOTE: Several can share the loaded world
abstract_class IWorldReference
{
public:
	virtual int AddRef() = 0;
	// The number of references left. Unloaded with the last one, or later when it is still loading
	virtual int Release() = 0;

	virtual bool IsLoaded() = 0;
	virtual bool IsErrorWorld() = 0;
	virtual bool IsMarkedForDeletion() = 0;

	virtual SpawnGroupHandle_t GetSpawnGroupHandle() = 0;

	// Turned as the world is. FLT_MAX and -FLT_MAX when it is not loaded or has no bounds
	virtual void GetWorldBounds( Vector &vMins, Vector &vMaxs ) = 0;

	// AMNOTE: WorldCreateParams_t::m_bUnk43
	virtual bool unk001() = 0;
	// Forgets WorldCreateParams_t::m_pWorldOriginCallback
	virtual void ClearWorldOriginCallback() = 0;
	// AMNOTE: The world has nodes for IWorld::unk102 to load
	virtual bool unk002() = 0;
	// Waits for the resources of the world; one that is not loaded yet will wait when it is
	virtual void ForceBlockingLoad() = 0;

	virtual ISceneWorld *GetSceneWorld() = 0;
	virtual WorldGroupId_t GetWorldGroupId() = 0;

	// IWorld::SetLayerVisible
	virtual bool SetLayerVisible( const char *pszLayerName, bool bVisible ) = 0;
	// AMNOTE: IWorld::unk102 with false first. The resource compiler calls it with true, so it waits, for a world it bakes
	// shadow maps of
	virtual void unk101( bool bUnk ) = 0;
	// AMNOTE: Two pointers or handles from the first part of the world; false when it has none
	virtual bool unk102( void **ppUnk1, void **ppUnk2 ) = 0;
	// Shows or hides the scene objects of the world, which must be loaded; the resource compiler calls it with true after unk101.
	// AMNOTE: The name is not known, the behaviour is read
	virtual void SetVisible( bool bVisible ) = 0;

	// AMNOTE: The same as the other; the names of the two are not known, they are not overloads of one name
	virtual void unk103( Vector *pMins, Vector *pMaxs ) = 0;
};

struct WorldCreateParams_t
{
	// "<empty>" makes a world without a file, else "maps/<name>/world.vrman" is loaded. "maps/" before the name is taken off
	const char *m_pszWorldName;
	// The map whose .vpk is mounted, the world's when it is empty
	const char *m_pszVPKName;
	ISceneWorld *m_pSceneWorld;
	IComputeWorldOriginCallback *m_pWorldOriginCallback;
	WorldGroupId_t m_nWorldGroupId;
	SpawnGroupHandle_t m_hSpawnGroup;

	// AMNOTE: The names say what each one does where that is known; m_nUnk40 is given to the resource system with the
	// world's resources
	int8 m_nUnk40;
	bool m_bDeferLoad;
	bool m_bUnk42;
	bool m_bUnk43;
	bool m_bUnk44;
	bool m_bUnk45;
	// m_pSceneWorld is not used
	bool m_bCreateSceneWorld;
	bool m_bUnk47;
	bool m_bFailWithoutVPK;
	bool m_bMountVPK;
	bool m_bUnk50;
	bool m_bUnk51;
};

// AMNOTE: A read or write lock that is kept between calls (CSemiAutoRWLockT< CThreadRWLock_FastRead >)
struct WorldRendererMgrLock_t
{
	CThreadRWLock_FastRead *m_pLock;
	int m_nState;
};

//-----------------------------------------------------------------------------
// The world renderer manager ("WorldRendererMgr001")
//-----------------------------------------------------------------------------
abstract_class IWorldRendererMgr : public IAppSystem
{
public:
	// Gives another reference when the world is there already. NULL when it cannot be loaded
	virtual IWorldReference *CreateWorld( const WorldCreateParams_t &params ) = 0;

	// NULL for a wrong index
	virtual IWorldReference *GetWorld( int nIndex ) = 0;
	// AMNOTE: The world without a file, with another reference; NULL when there is none
	virtual IWorldReference *unk001() = 0;
	// With a lock it is taken for reading, and still held on return
	virtual int GetWorldCount( WorldRendererMgrLock_t *pLock ) = 0;
	// AMNOTE: The number of worlds whose load is deferred
	virtual int unk002() = 0;
	virtual const char *GetWorldName( int nIndex ) = 0;

	// AMNOTE: Of a reference, the loaded world; NULL while it is not loaded
	virtual IWorld *unk003( int nIndex ) = 0;
	virtual IWorld *unk003( IWorldReference *pReference ) = 0;
	// AMNOTE: The pointer after the loaded world
	virtual void *unk004( int nIndex ) = 0;

	// -1 when there is none. The lock is taken for reading, and still held on return
	virtual int FindWorld( WorldGroupId_t nWorldGroupId, const char *pszWorldName, WorldRendererMgrLock_t *pLock ) = 0;

	// AMNOTE: Of the worlds of a group: load a part of them, given by a number, and whether it is loaded in all of them
	virtual void unk101( WorldGroupId_t nWorldGroupId, int nUnk ) = 0;
	virtual bool unk102( WorldGroupId_t nWorldGroupId, int nUnk ) = 0;
	// Of all the worlds of a group
	virtual void GetWorldBounds( WorldGroupId_t nWorldGroupId, Vector &vMins, Vector &vMaxs ) = 0;
	// AMNOTE: Appends a pointer of each part of the worlds of a group
	virtual void unk103( WorldGroupId_t nWorldGroupId, CUtlVector< void * > *pOut ) = 0;
	// AMNOTE: Append pairs of pointers, 16 bytes, of the worlds of a group or of one block of a world; false when there are none
	virtual bool unk104( WorldGroupId_t nWorldGroupId, void *pOut ) = 0;
	virtual bool unk104( void *pUnk, void *pOut ) = 0;
	// AMNOTE: IWorld::unk104 of each loaded world of a group, with false last
	virtual void unk105( WorldGroupId_t nWorldGroupId, const char *pszPrefix, const char *pszLumpName, void *pOut ) = 0;
	// AMNOTE: IWorld::unk103, of the first world when pReference is NULL
	virtual void *unk106( IWorldReference *pReference, const char *pszLumpName ) = 0;

	// AMNOTE: Whether the world has any child world of the name; an empty name is any, and the first of them. The two differ only for a name
	// that is not found
	virtual bool unk107( IWorldReference *pReference, const char *pszName ) = 0;
	virtual bool unk108( IWorldReference *pReference, const char *pszName ) = 0;

	// AMNOTE: ForceBlockingLoad for the worlds whose spawn group has nValue under the mask
	virtual void unk109( uint32 nMask, uint32 nValue ) = 0;
	// Goes on with the deferred loads, and deletes the worlds that have no references
	virtual void ServiceWorldRequests() = 0;
	// AMNOTE: FindWorld and unk003 in one
	virtual IWorld *unk110( WorldGroupId_t nWorldGroupId, const char *pszWorldName ) = 0;

	// AMNOTE: Add an object to a list, once, and remove it
	virtual void unk201( void *pListener ) = 0;
	virtual void unk202( void *pListener ) = 0;
	// AMNOTE: The number of worlds that are to be deleted
	virtual int unk203() = 0;
	virtual void unk204( void *pUnk ) = 0;
	virtual void unk205( void *pUnk ) = 0;

	// AMNOTE: A list of pairs of strings
	virtual int unk301() = 0;
	virtual const char *unk302( int nIndex ) = 0;
	virtual const char *unk303( int nIndex ) = 0;

	// AMNOTE: Moves the values unk407 sets towards their targets; unk402 overrides both arguments, FLT_MAX for none
	virtual void unk401( float flUnk1, float flUnk2 ) = 0;
	virtual void unk402( float flUnk1, float flUnk2 ) = 0;

	// The scene object of a tile of grass; NULL when it cannot be made. AMNOTE: The first argument is a block of the tile's data; the
	// resource compiler's map editor code gives four strong material handles and what follows them, with NULL and true last
	virtual CSceneObject *CreateGrassTileSceneObject( const void *pTile, const matrix3x4_t &transform, ISceneWorld *pWorld, void *pUnk, bool bUnk ) = 0;

	// AMNOTE: A point that follows a target: created with a radius, moved, and destroyed
	virtual void *unk403( float flRadius ) = 0;
	virtual void unk404( void *pPoint, void *pUnk, const Vector *pTarget, float flUnk1, float flUnk2, bool bUnk ) = 0;
	virtual void unk405( void *pPoint ) = 0;
	virtual void unk406( void *pUnk, const Vector *pTarget, float flUnk1, const Vector *pDirection, float flUnk2, bool bUnk ) = 0;

	// AMNOTE: Values kept for a world by a pointer: set, remove, get
	virtual void unk407( void *pKey, const Vector *pVec, float flPercent, float flTime, bool bNow ) = 0;
	virtual void unk408( void *pKey ) = 0;
	virtual void unk409( void *pKey, Vector *pUnk1, Vector *pUnk2, Vector *pUnk3 ) = 0;
	virtual void unk410( void *pKey, float flUnk ) = 0;

	// AMNOTE: Appends IWorldReference::GetSceneWorld of the worlds of a group
	virtual void unk501( WorldGroupId_t nWorldGroupId, CUtlVector< ISceneWorld * > *pSceneWorlds ) = 0;
	// AMNOTE: Goes through the loaded worlds that have IWorldReference::unk001
	virtual void unk502() = 0;

	// AMNOTE: Two lists of pointers: add or remove, and whether it is in the list
	virtual void unk601( void *pUnk, bool bAdd ) = 0;
	virtual bool unk602( void *pUnk ) = 0;
	virtual void unk603( void *pUnk, bool bAdd ) = 0;
	virtual bool unk604( void *pUnk ) = 0;

	// AMNOTE: Five values kept for a pointer: set, get (false when there are none), remove
	virtual void unk605( void *pKey, float flUnk1, float flUnk2, float flUnk3, float flUnk4, float flUnk5 ) = 0;
	virtual bool unk606( void *pKey, float *pflUnk1, float *pflUnk2, float *pflUnk3, float *pflUnk4, float *pflUnk5 ) = 0;
	virtual void unk607( void *pKey ) = 0;

	// AMNOTE: Mounts the .vpk of a map; a CWorldVPKReference, NULL when it cannot be mounted
	virtual void *unk701( const char *pszMapName ) = 0;
};

#endif // IWORLDRENDERERMGR_H
