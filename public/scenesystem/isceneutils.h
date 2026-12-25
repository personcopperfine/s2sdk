#ifndef ISCENEUTILS_H
#define ISCENEUTILS_H

#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "scenesystem/iscenesystem.h"
#include "mathlib/vector4d.h"
#include "color.h"
#include <memory>

class CModel;
class ITonemapSystem;
class IVolumetricFog;
class CWindController;
class CRenderGraphBuilder;
class CCharacterDecalRenderer;
class IProceduralLayerRenderer;
struct SceneLayerOutputs_t;
struct ScreenSpaceVertex_t;
struct pixelvis_queryparams_t;

class ISceneUtils : public IAppSystem
{
public:

	virtual void Add2xDownsampleLayerToView( ISceneView *pView, HRenderTexture hTexture, void *pUnk, bool bUnk ) = 0;
	virtual void Add4xDownsampleLayerToView( ISceneView *pView, HRenderTexture hTexture, void *pUnk, bool bUnk ) = 0;
	virtual void Add2xDownsampleLayerToView( ISceneView *pView, uint64 nTextureIndex, void *pUnk, bool bUnk ) = 0;
	virtual void Add4xDownsampleLayerToView( ISceneView *pView, uint64 nTextureIndex, void *pUnk, bool bUnk ) = 0;
	virtual ISceneLayer *AddSimpleLayerToView( ISceneView *pView, const char *pszLayerName, const RenderViewport_t &viewport, const CUtlStringToken &token, uint64 nFlags, uint64 nUnk, const SceneLayerOutputs_t &outputs ) = 0;
	virtual void AddTranslucentScreenspaceLayerToView( ISceneView *pView, const void *pUnk1, const void *pUnk2, const void *pUnk3, void *pUnk4, bool bUnk ) = 0;
	virtual void RenderScreenQuad( IRenderContext *pRenderContext, Vector *pUnk, const char *pszUnk ) = 0;
	// AMNOTE: pMSAAModes and pImageLayouts point to one entry per texture and render target; the entry types are unknown.
	virtual ISceneLayer *AddTextureBarrierLayer( ISceneView *pView, const char *pszDebugName, int nTextureCount, const HRenderTexture *pTextures, int nRenderTargetCount, const HSceneViewRenderTarget *pRenderTargets, const void *pMSAAModes, const void *pImageLayouts ) = 0;
	virtual std::shared_ptr< ITonemapSystem > CreateTonemapSystem() = 0;
	virtual IVolumetricFog *CreateVolumetricFog() = 0;
	virtual void DestroyVolumetricFog( IVolumetricFog *pVolumetricFog ) = 0;
	virtual CWindController *CreateWindController() = 0;
	virtual void DestroyWindController( CWindController *pWindController ) = 0;
	virtual void RegisterRenderingPipeline( IRenderingPipeline *pPipeline ) = 0;
	virtual void UnregisterRenderingPipeline( IRenderingPipeline *pPipeline ) = 0;
	virtual IRenderingPipeline *FindRenderingPipeline( CUtlStringToken token ) = 0;
	virtual void AliasRenderingPipeline( const char *pszAlias, CUtlStringToken token ) = 0;
	virtual ISceneLayer *AddTextureDebugLayer( ISceneView *pView, const char *pDebugName, const SceneLayerOutputs_t &outputs, const RenderViewport_t &viewport, HSceneViewRenderTarget hTexture, int nDebugShowTextureMode, bool bTextureIsSrgb ) = 0;
	virtual ISceneLayer *AddTextureDebugLayer( ISceneView *pView, const char *pDebugName, const SceneLayerOutputs_t &outputs, const RenderViewport_t &viewport, HRenderTexture hTexture, int nDebugShowTextureMode, bool bTextureIsSrgb ) = 0;
	virtual CViewId AppendViewProducerToViewId( CViewId viewId, int nViewProducer ) = 0;
	virtual int AllocateViewProducerIndex() = 0;
	virtual bool PixelVisibility_IsAvailable() const = 0;
	virtual float PixelVisibility_FractionVisible( const pixelvis_queryparams_t &params, int *pQueryHandle, const CViewId &viewId ) = 0;
	virtual void PixelVisibility_IssueQuery( const pixelvis_queryparams_t &params, int *pQueryHandle, IRenderContext *pRenderContext, const CFrustum &frustum, const CViewId &viewId ) = 0;
	virtual void PixelVisibility_AppendViewProducerToViewIdsForPlayerQueries( int nUnk1, int nUnk2 ) = 0;
	virtual void ComputeScreenSpaceVertices( const RenderViewport_t &viewport, int nDestX, int nDestY, int nDestWidth, int nDestHeight, float flSrcTextureX0, float flSrcTextureY0, float flSrcTextureX1, float flSrcTextureY1, int nSrcTextureWidth, int nSrcTextureHeight, ScreenSpaceVertex_t *pVertices ) = 0;
	virtual IProceduralLayerRenderer *CreateFullscreenQuadRenderer( HMaterialWeak hMaterial, const Color &modulationColor ) = 0;
	virtual IProceduralLayerRenderer *CreateScalableAORenderer( void *pUnk, RenderMultisampleType_t nMultisampleType, float flRadius, float flBias, float flStrength, bool bBlur, int nUnk ) = 0;
	virtual IProceduralLayerRenderer *CreateSignalSemaphoreRenderer( const char *pszName ) = 0;
	virtual void unk101( int nUnk1, int nUnk2, const void *pUnk1, float *pUnk2, bool bUnk ) = 0;
	virtual void FilterTexture( void *pUnk1, void *pUnk2, uint64 nUnk1, uint32 nUnk2, uint32 nUnk3, void *pUnk3, int *pUnk4, int *pUnk5, bool bUnk1, void *pUnk6, const void *pUnk7, bool bUnk2, int *pUnk8 ) = 0;
	virtual void CreateFilterLayerRenderer( void *pUnk1, void *pUnk2, int nUnk1, const void *pUnk3, int nUnk2, int nUnk3, void *pUnk4, const void *pUnk5, const void *pUnk6, void *pUnk7, const void *pUnk8 ) = 0;
	virtual void *CreateMDL() = 0;
	virtual CSceneObject *Create6FaceSkybox( ISceneWorld *pWorld, HMaterialWeak *pMaterials, CUtlStringToken token ) = 0;
	virtual CCharacterDecalRenderer *CreateCharacterDecalRenderer() = 0;
	virtual void DestroyCharacterDecalRenderer( CCharacterDecalRenderer *pRenderer ) = 0;
	virtual void Compute3DSkyboxFrustum( const CFrustum &inFrustum, const Vector &vSkyboxOrigin, const QAngle &vSkyboxAngles, const Vector &vSkyboxCameraOrigin, float flSkyboxScale, CFrustum *pOutSkyboxFrustum ) = 0;
	virtual void unk201( void *pUnk1, int nUnk1, uint8 nUnk2, uint8 nUnk3 ) = 0;
	virtual bool FindClipSpaceRectForObject( const CSceneObject *pObject, const ISceneView *pView, Vector4D &vRect ) = 0;
	// AMNOTE: Creates the visible shape of a light source. nShape: 1 rectangle, 2 disc, 3 sphere, 4 tube, 5 capsule; vSize holds the half
	// sizes of a rectangle or a disc, or the radius and the half length. NULL for any other shape
	virtual CSceneObject *unk301( const Vector &vColor, uint8 nShape, const Vector &vSize, ISceneWorld *pWorld ) = 0;
	// AMNOTE: Sets the color of an object unk301 made; the brightness is scaled by the area of the shape
	virtual void unk302( CSceneObject *pObject, const Vector &vColor ) = 0;
	virtual void unk303( void *pUnk1, int nUnk1 ) = 0;
	virtual void GPUSort( void *pUnk1, void *pUnk2, void *pUnk3, uint32 nUnk1, void *pUnk4, uint32 nUnk2, uint32 nUnk3 ) = 0;
	virtual void unk401() = 0;
	virtual std::shared_ptr< CRenderGraphBuilder > CreateRenderGraphBuilder( void *pUnk ) = 0;
	virtual IProceduralLayerRenderer *CreateSimplePostProcessingLayerRenderer( const void *pUnk, bool bUnk ) = 0;
	virtual IProceduralLayerRenderer *CreateQuadRenderer( HMaterialWeak hMaterial, const Color &modulationColor, const RenderViewport_t &viewport ) = 0;
	// AMNOTE: Sets the attributes the eye shader reads from the model's "eye_data_list" and its eye attachments; returns the
	// constant buffer it made (EyeBallDataConstants_t), if any. pHasEyes may be NULL
	virtual ConstantBufferHandle_t unk501( const CModel *pModel, CRenderAttributes *pAttributes, bool *pHasEyes ) = 0;
	virtual void unk502( ISceneView *pView, void *pUnk1, const char *pszName, bool bUnk ) = 0;
	virtual void unk503( ISceneView *pView, void *pUnk1, const char *pszName, bool bUnk ) = 0;
	virtual void unk504( void *pUnk1, const void *pUnk2, void *pUnk3, int nUnk1, int nUnk2 ) = 0;
};

#endif // ISCENEUTILS_H
