//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The post-processing editor's document session: the .vpost layer stack, its undo document and the preview
//
//===========================================================================//

#ifndef POSTPROCESSEDITORSESSION_H
#define POSTPROCESSEDITORSESSION_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"
#include "tier0/utlbinaryblock.h"
#include "mathlib/vector.h"
#include "schemasystem/minschema.h"
#include "resourcesystem/resourcehandle.h"
#include "toolutils2/ibindtarget.h"
#include "toolutils2/undohistory.h"
#include "toolutils2/undoableeditorsession.h"

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;
class CUtlBuffer;
class CPostProcessEditorApp;
class CQToolSceneWidgetAutoUpdate;
struct InfoForResourceTypeCTextureBase;

// AMNOTE: Not saved: a layer's class gives its type
enum LayerType_t
{
	LAYER_TYPE_LEVELS = 0,
	LAYER_TYPE_VIBRANCE,
	LAYER_TYPE_BRIGHTNESS_CONTRAST,
	LAYER_TYPE_LUT,
	LAYER_TYPE_COLOR_BALANCE,
	LAYER_TYPE_COLOR_TINT,
	LAYER_TYPE_HUE_SATURATION,
	LAYER_TYPE_CURVES,
	LAYER_TYPE_TONEMAPPING,
	LAYER_TYPE_BLOOM,
	LAYER_TYPE_VIGNETTE,
	LAYER_TYPE_LOCAL_CONTRAST,
	LAYER_TYPE_FOG_SCATTERING,
	LAYER_TYPE_LOCAL_EXPOSURE,
	MAX_LAYER_TYPES,
};

enum BloomBlendMode_t
{
	BLOOM_BLEND_ADD = 0,
	BLOOM_BLEND_SCREEN,
	BLOOM_BLEND_BLUR,
};

// AMNOTE: No field uses it
enum LayerMaskType_t
{
	LAYER_MASK_LUMINOSITY = 0,
	LAYER_MASK_COLOR_RANGE,
};

struct PostProcessingTonemapParameters_t
{
	float m_flExposureBias;
	float m_flShoulderStrength;
	float m_flLinearStrength;
	float m_flLinearAngle;
	float m_flToeStrength;
	float m_flToeNum;
	float m_flToeDenom;
	float m_flWhitePoint;
	float m_flLuminanceSource;
	float m_flExposureBiasShadows;
	float m_flExposureBiasHighlights;
	float m_flMinShadowLum;
	float m_flMaxShadowLum;
	float m_flMinHighlightLum;
	float m_flMaxHighlightLum;
};

struct PostProcessingBloomParameters_t
{
	BloomBlendMode_t m_blendMode;
	float m_flBloomStrength;
	float m_flScreenBloomStrength;
	float m_flBlurBloomStrength;
	float m_flBloomThreshold;
	float m_flBloomThresholdWidth;
	float m_flSkyboxBloomStrength;
	float m_flBloomStartValue;
	float m_flComputeBloomStrength;
	float m_flComputeBloomThreshold;
	float m_flComputeBloomRadius;
	float m_flComputeBloomEffectsScale;
	float m_flComputeBloomLensDirtStrength;
	float m_flComputeBloomLensDirtBlackLevel;
	float m_flBlurWeight[5];
	Vector m_vBlurTint[5];
};

struct PostProcessingVignetteParameters_t
{
	float m_flVignetteStrength;
	Vector2D m_vCenter;
	float m_flRadius;
	float m_flRoundness;
	float m_flFeather;
	Vector m_vColorTint;
};

struct PostProcessingLocalContrastParameters_t
{
	float m_flLocalContrastStrength;
	float m_flLocalContrastEdgeStrength;
	float m_flLocalContrastVignetteStart;
	float m_flLocalContrastVignetteEnd;
	float m_flLocalContrastVignetteBlur;
};

struct PostProcessingFogScatteringParameters_t
{
	float m_fRadius;
	float m_fScale;
	float m_fCubemapScale;
	float m_fVolumetricScale;
	float m_fGradientScale;
	float m_fWaterScale;
	float m_fWaterDensity;
	float m_fWaterDepthBlurRadius;
};

struct PostProcessingLocalExposureParameters_t
{
	float m_fShadowOffsetEV;
	float m_fHighlightOffsetEV;
	float m_fSigma;
	float m_fBoostLocalContrast;
};

// AMNOTE: The data of a post_processing_settings resource
struct PostProcessingResource_t
{
	bool m_bHasTonemapParams;
	PostProcessingTonemapParameters_t m_toneMapParams;
	bool m_bHasBloomParams;
	PostProcessingBloomParameters_t m_bloomParams;
	bool m_bHasVignetteParams;
	PostProcessingVignetteParameters_t m_vignetteParams;
	bool m_bHasLocalContrastParams;
	PostProcessingLocalContrastParameters_t m_localConstrastParams;
	int m_nColorCorrectionVolumeDim;
	CUtlBinaryBlock m_colorCorrectionVolumeData;
	bool m_bHasColorCorrection;
	bool m_bHasFogScatteringParams;
	PostProcessingFogScatteringParameters_t m_fogScatteringParams;
	bool m_bHasLocalExposureParams;
	PostProcessingLocalExposureParameters_t m_localExposureParams;
};

// AMNOTE: The luminosity mask of a layer; "Add Mask" makes it with the center 128, the width 82, the shape 0
class CLayerMask
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() = 0;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const = 0;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) = 0;
	virtual const char *GetClassname() = 0;

public:
	int m_nLumMaskCenter;
	int m_nLumMaskWidth;
	int m_nLumMaskShape;
	bool m_bInverted;
};

// AMNOTE: The base of the layer classes of a .vpost
class CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() = 0;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const = 0;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) = 0;
	virtual const char *GetClassname() = 0;
	virtual ~CColorCorrectionLayer() = 0;
	// AMNOTE: Applies the layer to the nCount colours of pColors in place (a colour lookup volume). The six parameter
	// layers (tone mapping, bloom, vignette, local contrast, fog scattering, local exposure) change nothing and return false
	virtual bool unk101( Vector *pColors, int nCount ) = 0;

public:
	CUtlString m_name;
	int m_nOpacityPercent;
	bool m_bVisible;
	CLayerMask *m_pLayerMask;
	// AMNOTE: Set by the constructor of the layer's class
	LayerType_t m_nType;
};

// AMNOTE: The black and white points are in 0..255, a gamma of 1 is neutral
class CLevelsColorCorrectionLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CLevelsColorCorrectionLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	int m_nInputBlackPointRGB;
	int m_nInputBlackPointR;
	int m_nInputBlackPointG;
	int m_nInputBlackPointB;
	int m_nInputWhitePointRGB;
	int m_nInputWhitePointR;
	int m_nInputWhitePointG;
	int m_nInputWhitePointB;
	int m_nOutputBlackPointRGB;
	int m_nOutputBlackPointR;
	int m_nOutputBlackPointG;
	int m_nOutputBlackPointB;
	int m_nOutputWhitePointRGB;
	int m_nOutputWhitePointR;
	int m_nOutputWhitePointG;
	int m_nOutputWhitePointB;
	float m_flGammaRGB;
	float m_flGammaR;
	float m_flGammaG;
	float m_flGammaB;
};

// AMNOTE: Percentages, 0 changes nothing
class CVibranceColorCorrectionLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CVibranceColorCorrectionLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	int m_nVibrance;
	int m_nSaturation;
};

// AMNOTE: Percentages, 0 changes nothing
class CBrightnessContrastColorCorrectionLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CBrightnessContrastColorCorrectionLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	int m_nBrightness;
	int m_nContrast;
};

// AMNOTE: Changes nothing while m_lut is empty or m_nDim is 0
class CColorLookupColorCorrectionLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CColorLookupColorCorrectionLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	CUtlString m_fileName;
	// AMNOTE: m_nDim^3 RGB triples in 0..1
	CUtlVector< float > m_lut;
	int m_nDim;
};

// AMNOTE: The balances are percentages of shadows (S), midtones (M) and highlights (H)
class CColorBalanceColorCorrectionLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CColorBalanceColorCorrectionLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	int m_nRedCyanBalS;
	int m_nRedCyanBalM;
	int m_nRedCyanBalH;
	int m_nGreenMagentaBalS;
	int m_nGreenMagentaBalM;
	int m_nGreenMagentaBalH;
	int m_nBlueYellowBalS;
	int m_nBlueYellowBalM;
	int m_nBlueYellowBalH;
	bool m_bPreserveLuminosity;
};

// AMNOTE: The tint colour is in 0..255, the strength is a percentage
class CColorTintColorCorrectionLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CColorTintColorCorrectionLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	int m_nTintColorR;
	int m_nTintColorG;
	int m_nTintColorB;
	int m_nStrength;
	bool m_bPreserveLuminosity;
};

// AMNOTE: Hues are shifts in degrees, saturations and brightnesses are percentages
class CHueSaturationColorCorrectionLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CHueSaturationColorCorrectionLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	int m_nHueMaster;
	int m_nHueRed;
	int m_nHueYellow;
	int m_nHueGreen;
	int m_nHueCyan;
	int m_nHueBlue;
	int m_nHueMagenta;
	int m_nSaturationMaster;
	int m_nSaturationRed;
	int m_nSaturationYellow;
	int m_nSaturationGreen;
	int m_nSaturationCyan;
	int m_nSaturationBlue;
	int m_nSaturationMagenta;
	int m_nBrightnessMaster;
	int m_nBrightnessRed;
	int m_nBrightnessYellow;
	int m_nBrightnessGreen;
	int m_nBrightnessCyan;
	int m_nBrightnessBlue;
	int m_nBrightnessMagenta;
};

class CToneMappingLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CToneMappingLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	PostProcessingTonemapParameters_t m_params;
};

class CBloomLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CBloomLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	PostProcessingBloomParameters_t m_params;
};

class CVignetteLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CVignetteLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	PostProcessingVignetteParameters_t m_params;
};

// AMNOTE: The curve points are in 0..255. A channel goes through its own curve, then through the RGB curve
class CCurvesColorCorrectionLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CCurvesColorCorrectionLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

	// AMNOTE: Placeholder name; replaces the points of a channel (0 RGB, 1 red, 2 green, 3 blue) with a copy of points
	// and recomputes its spline. Another channel is ignored
	void SetCurvePoints( int nChannel, const CUtlVector< Vector2D > &points );

public:
	CUtlVector< Vector2D > m_curvePointsRGB;
	CUtlVector< Vector2D > m_curvePointsR;
	CUtlVector< Vector2D > m_curvePointsG;
	CUtlVector< Vector2D > m_curvePointsB;
	// AMNOTE: Not saved: the second derivatives of the cubic splines through the four point lists, in the same order, one
	// per point. Loading and editing the points recompute them
	CUtlVector< float > m_unk111;
	CUtlVector< float > m_unk112;
	CUtlVector< float > m_unk113;
	CUtlVector< float > m_unk114;
};

class CLocalContrastLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CLocalContrastLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	PostProcessingLocalContrastParameters_t m_params;
};

class CFogScatteringLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CFogScatteringLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	PostProcessingFogScatteringParameters_t m_params;
};

class CLocalExposureLayer : public CColorCorrectionLayer
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding() override;
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const override;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) override;
	virtual const char *GetClassname() override;
	virtual ~CLocalExposureLayer() override;
	virtual bool unk101( Vector *pColors, int nCount ) override;

public:
	PostProcessingLocalExposureParameters_t m_params;
};

// AMNOTE: The root object of a .vpost
class CPostProcessData
{
public:
	virtual SchemaMetaInfoHandle_t<CSchemaClassInfo> Schema_DynamicBinding();
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext );
	virtual const char *GetClassname();

public:
	// AMNOTE: The first layer is the top row of the editor's list and is applied last. Adding and pasting a layer make its
	// name unique (a trailing number is counted up, a name without one gets " 1"); renaming does not
	CUtlVector< CColorCorrectionLayer * > m_layers;
};

// AMNOTE: What an undo step records of a session: unk001 copies the whole document into a new one, unk002 copies one back
class CPostProcessDoc : public CBaseUndoable
{
public:
	virtual IUndoable *unk001() override;
	virtual void unk002( IUndoable *pSource ) override;
	virtual void unk003() override;
	virtual void unk004() override;
	virtual void unk005() override;
	virtual void unk006( bool bUnk ) override;
	virtual void unk007() override;
	virtual bool unk008() override;
	virtual void *unk009() override;
	virtual void unk0010( void *pUnk ) override;
	virtual int unk0011() override;
	virtual void unk0012() override;

public:
	CPostProcessData m_Data;
	// AMNOTE: Parallel to m_Data.m_layers: true for a selected layer
	CUtlVectorFixedGrowable< bool, 32 > m_Selection;
	// AMNOTE: Set by an edit, cleared by a save and a load; an undo or redo restores it and sets the session's modified
	// flag from it
	bool m_bModified;
};

// AMNOTE: Incomplete class, it adds no virtual of its own. The constructor starts the document with one tone mapping layer.
// Writing the .vpost, once the layers serialise, ignores the result of the file write, clears m_Doc.m_bModified and the
// session's modified flag, and asks the asset system to recompile the file. Reading one clears both histories and empties
// m_Doc before it opens the file, so a failed read leaves an empty document; a successful one selects no layer and clears
// both flags.
// The methods below that open an undo step also set m_Doc.m_bModified and the session's modified flag. The indices
// MoveLayers and SelectLayers take must be valid. Showing, hiding and renaming a layer and editing its parameters have no
// method here
class CPostProcessEditorSession : public CUndoableEditorSessionBase, public IBindTarget, public IUndoListener
{
public:
	// AMNOTE: The command of the "PostProcessEditorSession" bind context, the same as DeleteSelectedLayers
	void Delete();
	// AMNOTE: Inserts a new layer of nType at nIndex (clamped to the layer count), makes it the only selected one and
	// updates the preview and the panels. With bUndo false there is no undo step and no modified flag. Returns NULL for
	// an unknown type
	CColorCorrectionLayer *AddLayer( LayerType_t nType, int nIndex, bool bUndo );
	// AMNOTE: Removes the selected layers in one undo step and leaves nothing selected; does nothing without a selection
	void DeleteSelectedLayers();
	// AMNOTE: Gives each selected layer without a mask a new one, in one undo step, which is opened even when all have one;
	// does nothing without a selection
	void AddLayerMasks();
	// AMNOTE: Removes the masks of the selected layers, in one undo step, which is opened even when none has one; does
	// nothing without a selection
	void DeleteLayerMasks();
	// AMNOTE: Sets the opacity of the selected layers, clamped to 0..100, in one undo step, opened even without a selection
	void SetLayerOpacity( int nPercent );
	// AMNOTE: Reorders the layers in one undo step: order has one entry per layer, the old index of the layer that moves
	// to that position. selection holds the new indices of the layers to select
	void MoveLayers( const CUtlVector< int > &order, const CUtlVector< int > &selection );
	// AMNOTE: Makes the layers of these indices the selection and, for the active session, updates the panels, which needs
	// the main window. Does nothing when they already are the selection. With bUndo it is an undo step named "Select"
	void SelectLayers( const CUtlVector< int > &indices, bool bUndo );
	// AMNOTE: Puts the selected layers on the system clipboard as the KV3 text of a .vpost; does nothing without a selection
	void CopyLayersToClipboard();
	// AMNOTE: Inserts the layers of a .vpost text on the system clipboard at the top, in one undo step, and selects them.
	// A pasted tone mapping, bloom, vignette or local contrast layer first removes a layer of its type. Does nothing when
	// the clipboard has no text or it does not load
	void PasteLayersFromClipboard();
	// AMNOTE: Remakes the preview volumes, textures and resource from the layers; with bUpdatePanels, and when this is the
	// active session, also the layer list and the layer settings, which needs the main window. Opens no undo step and
	// leaves the modified flags alone
	void UpdatePreview( bool bUpdatePanels );
	// AMNOTE: Placeholder name; appends the .vpost text of pData to pOut. Returns false, with the reason in pError, when
	// a layer fails to serialise. The first two arguments are not read
	static bool SaveDataToKV3( void *pUnused1, void *pUnused2, const CPostProcessData *pData, CUtlString *pError,
		CUtlBuffer *pOut );

public:
	CPostProcessEditorApp *m_pApp;
	// AMNOTE: The preview viewport, which is given m_PreviewResource and m_hPreviewTexture32; NULL until the session has
	// a window
	CQToolSceneWidgetAutoUpdate *m_pPreviewWidget;
	// AMNOTE: The 16^3 and 32^3 colour lookup volumes of the preview. Red runs fastest, then green, then blue: the entry
	// of (r, g, b) is at r + dim * (g + dim * b). Its bytes in memory are red, green, blue and 255.
	// They start as the identity, then each visible layer with an opacity above 0 is applied, from the last index to the
	// first, weighted by its opacity and its mask
	uint32 m_PreviewVolume16[4096];
	uint32 m_PreviewVolume32[32768];
	// AMNOTE: The textures of the two volumes
	CStrongHandle< InfoForResourceTypeCTextureBase > m_hPreviewTexture16;
	CStrongHandle< InfoForResourceTypeCTextureBase > m_hPreviewTexture32;
	// AMNOTE: The parameters of the visible layers, the last of each type winning. m_bHasColorCorrection is true, the
	// volume members are left empty: the preview takes the volume as a texture
	PostProcessingResource_t m_PreviewResource;
	CPostProcessDoc m_Doc;
};

#endif // POSTPROCESSEDITORSESSION_H
