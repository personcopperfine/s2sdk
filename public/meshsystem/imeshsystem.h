//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The mesh system ("MeshSystem001"): models, their render meshes and the scene objects that draw them
//
//===========================================================================//

#ifndef IMESHSYSTEM_H
#define IMESHSYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "mathlib/mathlib.h"
#include "scenesystem/iscenesystem.h"
#include "tier0/platform.h"
#include "tier0/refcount.h"
#include "tier0/utlstring.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlvector.h"

class CMeshInstance;
class CMeshRayTrace;
class CModel;
class CRenderMesh;
class CTransform;
class IResourceCompilerContext;

// Weak handle to a model's resource binding.
// AMNOTE: Must stay trivially copyable, it is returned in a register on Linux
class HModelWeak
{
public:
	const void *m_pBinding;
};

// AMNOTE: Handle to what a material's attributes hold for unk504. A class, not a pointer: it is returned through memory on Windows
struct MeshSystemUnk2_t
{
	const void *m_unk001;
};

// AMNOTE: One mesh of a model
struct MeshSystemUnk1_t
{
	HModelWeak m_hModel;
	int m_nMesh;
};

//-----------------------------------------------------------------------------
// The mesh system ("MeshSystem001")
//-----------------------------------------------------------------------------
abstract_class IMeshSystem : public IAppSystem
{
public:
	// AMNOTE: Refreshes a render mesh and the draw calls of its scene objects after its data changed
	virtual void unk001( CRenderMesh *pMesh ) = 0;

	// AMNOTE: Creates an empty model and registers it as a resource; pActualName gets the name it is registered under, which has the
	// model extension. bUnk is passed on inverted to the registration. The resource compiler adds the meshes itself
	virtual HModelWeak unk002( const char *pszName, bool bUnk, CUtlString *pActualName ) = 0;

	// AMNOTE: nCount is kept minus one. The arguments after the mesh of the second overload are not known; it also makes the
	// textures and buffers of the mesh's hair
	virtual CMeshInstance *CreateMeshInstance( ISceneObjectDesc *pDesc, int nCount ) = 0;
	virtual void DestroyMeshInstance( CMeshInstance *pInstance ) = 0;

	// AMNOTE: A decal projected with a material: creates the object with its scene object ("ProjectedSceneObjectDesc"), destroys it, and gives
	// its scene object. pUnk is a block of at least 124 bytes
	virtual void *unk101( const void *pUnk ) = 0;
	virtual void unk102( void *pProjected ) = 0;
	virtual CSceneObject *unk103( const void *pProjected ) = 0;

	// AMNOTE: Create one scene object with all the meshes of the model, NULL when the model is not loaded. pszDescName is the scene system's
	// renderable type, NULL is "BaseSceneObjectDesc", which is also used when the type cannot create the object
	virtual CSceneObject *unk201( HModelWeak hModel, const matrix3x4_t &transform, const char *pszDescName, uint64 nTypeFlags, uint64 nFlags, ISceneWorld *pWorld ) = 0;
	virtual CSceneObject *unk201( HModelWeak hModel, const CTransform &transform, const char *pszDescName, uint64 nTypeFlags, uint64 nFlags, ISceneWorld *pWorld ) = 0;
	// AMNOTE: Appends the scene objects of a model that is static: one for each of unk203's parts, or one for the whole model
	virtual bool unk202( HModelWeak hModel, uint64 nTypeFlags, uint64 nFlags, ISceneWorld *pWorld, CUtlVector< CSceneObject * > *pObjects ) = 0;
	// AMNOTE: The scene object of one part, with bounds and tint, of one mesh
	virtual CSceneObject *unk203( const MeshSystemUnk1_t &mesh, int nPart, uint64 nTypeFlags, uint64 nFlags, ISceneWorld *pWorld, ISceneObjectDesc *pDesc ) = 0;
	// AMNOTE: Destroys the mesh instances of the object that are not in the mask, returns how many
	virtual int unk204( CSceneObject *pObject, uint64 nMask ) = 0;

	// AMNOTE: Turns on unk402, and returns the object that holds its results. The resource compiler calls it when a map compile starts
	virtual void *unk301() = 0;

	// AMNOTE: The bounds of a model or of what stands for one; the vectors are zero when hModel is empty
	virtual void unk302( HModelWeak hModel, Vector *pMins, Vector *pMaxs ) = 0;

	// AMNOTE: The type flags of a scene object from the flags of its materials (unk501) and of its draw call; nTypeFlags is what they are
	// merged into, and the result when nDrawFlags has 0x100000
	virtual uint64 unk303( uint32 nMaterialFlags, uint32 nDrawFlags, uint64 nTypeFlags ) = 0;
	// AMNOTE: Sets the type flags of an object from its draw calls again
	virtual void unk304( CSceneObject *pObject ) = 0;
	// AMNOTE: Puts the flags of the material on all the draw calls of the object, then sets its type flags
	virtual void unk305( CSceneObject *pObject, HMaterialWeak hMaterial ) = 0;

	virtual CMeshInstance *CreateMeshInstance( ISceneObjectDesc *pDesc, int nCount, const MeshSystemUnk1_t &mesh, int nUnk1, void *pUnk2, void *pUnk3, void *pUnk4, bool bUnk5, void *pUnk6 ) = 0;

	// Created on the first call for a mesh, with a reference for the caller. NULL until unk301 was called
	virtual CMeshRayTrace *GetMeshRayTrace( CRenderMesh *pMesh ) = 0;
	// AMNOTE: The vector of buffers in the mesh, elements of 112 bytes; also returned
	virtual void *unk401( CRenderMesh *pMesh, void **ppBuffers ) = 0;
	// AMNOTE: Takes one element of unk401's vector out of the counters of memory; the render mesh does it before it frees them
	virtual void unk402( void *pBuffer ) = 0;

	// An empty render mesh, pszName may be NULL
	virtual CRefPtr< CRenderMesh > CreateRenderMesh( const char *pszName ) = 0;
	// The render mesh is being destroyed: its ray trace data is given up
	virtual void OnRenderMeshDestroyed( CRenderMesh *pMesh ) = 0;

	// Loads a model without the resources it refers to; NULL, with a warning, when that fails. With bCompile it is compiled as a child of pContext,
	// else the asset system's or the file's compiled data is used
	virtual CModel *LoadModelSyncNoExtrefs( const char *pszName, bool bCompile, IResourceCompilerContext *pContext ) = 0;

	// AMNOTE: Takes a std::function over, of a type that is not known
	virtual void unk403( void *pFunction ) = 0;

	// AMNOTE: What drawing with the material needs, as flags (translucent, overlay, no shadows, alpha test...); 0 when it is not loaded
	virtual uint32 unk501( HMaterialWeak hMaterial ) = 0;

	// AMNOTE: Adds a function that is called for a model resource, once each, and calls it for those already loaded
	virtual void unk502( void *pfnCallback ) = 0;
	// AMNOTE: Appends all the elements of a vector of pointers
	virtual void unk503( CUtlVector< void * > *pOut ) = 0;

	// AMNOTE: -1 when there is none. The first is a value from a table of the material's vertex shader, the others are the index of a named
	// entry of it
	virtual int unk504( HMaterialWeak hMaterial, int nIndex ) = 0;
	virtual int unk504( HMaterialWeak hMaterial, const char *pszName ) = 0;
	virtual int unk504( HMaterialWeak hMaterial, CUtlStringToken nName ) = 0;
	// AMNOTE: What unk504 looks in: a handle from the material's attributes, NULL when it has none
	virtual MeshSystemUnk2_t unk505( HMaterialWeak hMaterial ) = 0;

	virtual ~IMeshSystem() {}
};

#endif // IMESHSYSTEM_H
