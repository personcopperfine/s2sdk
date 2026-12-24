//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The material system ("VMaterialSystem2_001")
//
//===========================================================================//

#ifndef IMATERIALSYSTEM2_H
#define IMATERIALSYSTEM2_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "mathlib/vector4d.h"
#include "rendersystem/rendersystemtypes.h"
#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

class CRenderAttributes;
class HMaterialWeak; // Defined in scenesystem/iscenesystem.h
class IMaterial2;
class IMaterialMode;
class IRenderContext;
class KeyValues3;

struct MaterialRenderablePass_t;
struct RsDepthBiasStateOverride_t;
struct RsStencilStateOverride_t;

// AMNOTE: Registered with the material system; called when the shaders are reloaded
abstract_class IShaderReloadListener
{
public:
	// AMNOTE: No caller is known, so their arguments are not known
	virtual void unk001() = 0;
	virtual void unk002() = 0;
};

// Registered with the material system; called when IMaterialSystem2::SetMaterialParam changed a parameter
abstract_class IMaterialEditListener
{
public:
	virtual void unk001( HMaterialWeak hMaterial, const char *pszParam, const Vector4D &vValue ) = 0;
};

//-----------------------------------------------------------------------------
// The material system ("VMaterialSystem2_001")
//-----------------------------------------------------------------------------
abstract_class IMaterialSystem2 : public IAppSystem
{
public:
	// AMNOTE: The name kept for a key, "*** UNKNOWN ***" when there is none; likely a shader mode
	virtual const char *unk001( const uint32 *pKey ) = 0;
	// AMNOTE: Set two flags of the material system. The resource compiler sets the first when it starts
	virtual void unk002() = 0;
	virtual void unk003() = 0;

	// Loads the material when it is not loaded. An empty handle when the name is empty or not a material's
	virtual HMaterialWeak FindOrLoadMaterial( const char *pszName ) = 0;

	// AMNOTE: Set the render state a pass draws with; nothing happens for a pass without a material mode. The second overload
	// takes the context's own attributes as pContextAttributes. nUnk1 and nUnk2 are the last two arguments of SetRenderStateForMode
	virtual void unk101( const CRenderAttributes *pAttributes, const CRenderAttributes *pContextAttributes, IRenderContext *pContext, RenderInputLayout_t hLayout, const MaterialRenderablePass_t &pass, const RsStencilStateOverride_t *pStencil, const RsDepthBiasStateOverride_t *pDepthBias, int nUnk1, uint32 nUnk2 ) = 0;
	virtual void unk101( const CRenderAttributes *pAttributes, IRenderContext *pContext, RenderInputLayout_t hLayout, const MaterialRenderablePass_t &pass, const RsStencilStateOverride_t *pStencil, const RsDepthBiasStateOverride_t *pDepthBias, int nUnk1, uint32 nUnk2 ) = 0;
	// AMNOTE: A value of one shader stage of the pass, or NULL; nStage is one of eight values
	virtual void *unk102( int nStage, const MaterialRenderablePass_t &pass ) = 0;
	// AMNOTE: Fills pOut, up to nMaxCount records of 12 bytes, for one shader stage of the pass; returns how many there are
	virtual int unk103( int nStage, const MaterialRenderablePass_t &pass, void *pOut, int nMaxCount ) = 0;
	// AMNOTE: False when the pass has no material mode; pOut is a vector the
	// function fills, of a type that is not known
	virtual bool unk104( int nStage, const MaterialRenderablePass_t &pass, void *pOut ) = 0;

	// Runs the frame callbacks. AMNOTE: Command buffers of materials are updated here too
	virtual void FrameUpdate() = 0;

	// Refused, with a message, for a process launched from Steam
	virtual void EnableDynamicShaderCompile() = 0;
	virtual bool IsDynamicShaderCompileEnabled() = 0;

	// Parses one to four floats, "[1 1 1 1]" or without the bracket; the last one given fills the rest. False when the material
	// is not loaded or has no such parameter. The IMaterialEditListeners are called in both cases once the material is found
	virtual bool SetMaterialParam( HMaterialWeak hMaterial, const char *pszParam, const char *pszValue ) = 0;

	typedef void ( *FrameCallback_t )();
	// FrameUpdate calls it
	virtual void AddFrameCallback( FrameCallback_t pfnCallback ) = 0;
	virtual void RemoveFrameCallback( FrameCallback_t pfnCallback ) = 0;

	// AMNOTE: Makes the next FrameUpdate go through the loaded materials
	virtual void unk201() = 0;

	// AMNOTE: Copy of a loaded material; with nMode 1 its name gets "_copy" and a number
	virtual HMaterialWeak unk202( HMaterialWeak hMaterial, int nMode, bool bUnk ) = 0;
	// AMNOTE: Create a material from the members of pParams, "Shader" among them. The first starts from hMaterial and gives an empty handle when
	// that is not loaded
	virtual HMaterialWeak unk203( const char *pszName, HMaterialWeak hMaterial, const KeyValues3 *pParams, uint32 nUnk1, bool bUnk ) = 0;
	virtual HMaterialWeak unk204( const char *pszName, const KeyValues3 *pParams, uint32 nUnk1, bool bUnk ) = 0;
	// AMNOTE: The material holds a reference to pUnk, which may be NULL
	virtual HMaterialWeak unk205( const char *pszName, const KeyValues3 *pParams, void *pUnk, bool bUnk ) = 0;

	// "setting.shaderquality" as 0 or 1, 1 when it is not set
	virtual int GetShaderQuality() = 0;

	// AMNOTE: Clears a block of 36 bytes and returns 0
	virtual int unk301( void *pUnk ) = 0;
	// AMNOTE: A counter, and what increases it
	virtual uint32 unk302() = 0;
	virtual void unk303() = 0;
	// AMNOTE: The keys of unk001's table whose second name is in pNames, or all of them when it is NULL
	virtual void unk304( CUtlVector< uint32 > *pKeys, const CUtlVector< CUtlString > *pNames ) = 0;

	// Writes the shader and the parameters of a loaded material as a table; false when it is not loaded
	virtual bool SaveMaterialParams( HMaterialWeak hMaterial, KeyValues3 *pParams ) = 0;
	// AMNOTE: Appends the textures of the material's parameters; the type of the elements is likely
	virtual void unk401( HMaterialWeak hMaterial, CUtlVector< HRenderTexture > *pTextures ) = 0;

	// Not checked for duplicates
	virtual void AddShaderReloadListener( IShaderReloadListener *pListener ) = 0;
	virtual void RemoveShaderReloadListener( IShaderReloadListener *pListener ) = 0;

	// Binds the shaders and states of a mode; false when they are not available, then nothing may be drawn.
	// AMNOTE: The short overload passes NULL for the pointers, 0x7FFFFFFF and 0
	virtual bool SetRenderStateForMode( IMaterialMode *pMode, const CRenderAttributes *pAttributes, IRenderContext *pContext ) = 0;
	virtual bool SetRenderStateForMode( IMaterialMode *pMode, const CRenderAttributes *pAttributes, IRenderContext *pContext, RenderInputLayout_t hLayout, const RsStencilStateOverride_t *pStencil, const RsDepthBiasStateOverride_t *pDepthBias, int nUnk1, uint32 nUnk2 ) = 0;

	// AMNOTE: Hands the render device the textures of the materials, each with its value
	virtual void unk501( uint32 nCount, IMaterial2 *const *ppMaterials, const uint16 *pValues ) = 0;
	// AMNOTE: The loaded material with this number, which every material gets when it is created
	virtual HMaterialWeak unk502( int nMaterial ) = 0;

	// "pc" or "vulkan": the platform the shaders are compiled for, after the render device. The empty render device,
	// which has no platform of its own, gives "vulkan" when gameinfo has RenderSystem/VulkanOnly
	virtual void GetShaderPlatformName( CUtlString *pName ) = 0;
	// AMNOTE: The same as a number: 0 for "pc", 2 for "vulkan"
	virtual int GetShaderPlatform() = 0;

	// AMNOTE: Sets a flag and returns the previous value. The resource compiler sets it when it starts
	virtual bool unk601( bool bUnk ) = 0;

	// A listener is added once
	virtual void AddMaterialEditListener( IMaterialEditListener *pListener ) = 0;
	virtual void RemoveMaterialEditListener( IMaterialEditListener *pListener ) = 0;

	virtual ~IMaterialSystem2() {}
};

#endif // IMATERIALSYSTEM2_H
