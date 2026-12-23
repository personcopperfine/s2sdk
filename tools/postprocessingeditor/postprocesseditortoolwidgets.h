//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The post-processing editor's "Layer Settings" panels, one per layer type, and the controls and plot curves
// they are built from. The methods are Qt slots. A panel's SyncUIToLayer copies its controls into the layer and updates
// the preview; unless noted it opens no undo step and leaves the modified flags alone (CQLayerToolWidget::BeginModify
// does both), and without a layer it does nothing. A slider with a 0..10000 range covers the noted range of its field
//
//===========================================================================//

#ifndef POSTPROCESSEDITORTOOLWIDGETS_H
#define POSTPROCESSEDITORTOOLWIDGETS_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/utlvector.h"
#include "tier0/platform.h"
#include "mathlib/vector2d.h"
#include "postprocessingeditor/postprocesseditormainwnd.h"

class CQColorSwatch;
class CQCurveEditPlotWidget;
class CQMultiSlider;
class QButtonGroup;
class QCheckBox;
class QComboBox;
class QGridLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class QSlider;
class QStackedWidget;
class QString;
class QToolButton;

// AMNOTE: A plot curve drawn as a line through its values. It adds no members
class CQLinePlotCurve : public CQAbstractPlotCurve
{
};

// AMNOTE: A curve edited by dragging its points. It has the Qt signal ControlPointsChanged
class CQControlPointPlotCurve : public CQLinePlotCurve
{
public:
	CUtlVector< Vector2D > m_ControlPoints;
	// AMNOTE: The index of the point that is drawn highlighted
	int m_unk111;
};

// AMNOTE: Incomplete class: the QWidget base is not declared. The editor of one channel's curve; it has the Qt signal
// CurveChanged
class CQCurvesControlWidget
{
public:
	uint8 m_unk001[48];
	CQCurveEditPlotWidget *m_pPlotWidget;
};

// AMNOTE: Incomplete class: the QWidget base is not declared. The sliders and value boxes of one channel of the Levels panel.
// The Update slots set the controls and raise the matching Qt signal (BlackPointChanged, WhitePointChanged,
// GammaChanged, OutputBlackLevelChanged, OutputWhiteLevelChanged), which makes the panel write the layer
class CQLevelsControlWidget
{
public:
	void UpdateBlackAndGammaSliderRange( int nWhitePointVal );
	void UpdateWhiteAndGammaSliderRange( int nBlackPointVal );
	void UpdateBlackPoint( int nValue );
	void UpdateWhitePoint( int nValue );
	// AMNOTE: Takes the position of the middle handle
	void UpdateGamma( int nGammaSliderVal );
	// AMNOTE: Clamps to 0.01..9.99
	void UpdateGamma( float flGamma );
	void UpdateBlackOutputLevel( int nValue );
	void UpdateWhiteOutputLevel( int nValue );
	void OnBlackPointTextChanged( const QString &text );
	void OnWhitePointTextChanged( const QString &text );
	void OnGammaTextChanged();
	void OnBlackOutputLevelTextChanged( const QString &text );
	void OnWhiteOutputLevelTextChanged( const QString &text );

public:
	uint8 m_unk001[48];
	// AMNOTE: The handles for the black point, the gamma and the white point
	CQMultiSlider *m_pInputSlider;
	// AMNOTE: The handles for the output black and white levels
	CQMultiSlider *m_pOutputSlider;
	QLineEdit *m_pBlackPointEdit;
	QLineEdit *m_pWhitePointEdit;
	QLineEdit *m_pGammaEdit;
	QLineEdit *m_pOutputBlackEdit;
	QLineEdit *m_pOutputWhiteEdit;
	float m_flGamma;
};

// AMNOTE: SyncUIToLayer reads the value boxes of all four channels, without clamping
class CQLevelsToolWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();

public:
	CLevelsColorCorrectionLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	// AMNOTE: "RGB", "Red", "Green", "Blue"
	QComboBox *m_pChannelCombo;
	QStackedWidget *m_pStackedWidget;
	// AMNOTE: In the order of the combo box
	CQLevelsControlWidget *m_pLevelsControls[4];
};

class CQVibranceToolWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();

public:
	CVibranceColorCorrectionLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	QSlider *m_pVibranceSlider;
	QSlider *m_pSaturationSlider;
};

class CQBrightnessContrastToolWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();

public:
	CBrightnessContrastColorCorrectionLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	QSlider *m_pBrightnessSlider;
	QSlider *m_pContrastSlider;
};

class CQColorLookupToolWidget : public CQLayerToolWidget
{
public:
	// AMNOTE: Sets the layer's file name from the box. It opens an undo step itself and updates the panels too
	void SyncUIToLayer();
	// AMNOTE: Opens a file dialog. A file that loads sets the layer's file name and table in an undo step; one that does not opens
	// a message box
	void OnLoad();
	// AMNOTE: Loads the layer's file again, in an undo step; a message box when that fails
	void OnReload();
	// AMNOTE: Opens a save dialog and writes an identity lookup image
	void OnSaveReference();

public:
	CColorLookupColorCorrectionLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	// AMNOTE: Read only
	QLineEdit *m_pFileNameEdit;
	QLabel *m_pImageLabel;
	// AMNOTE: A QPixmap: the lookup image that m_pImageLabel shows
	ALIGN8 uint8 m_unk111[32] ALIGN8_POST;
};

// AMNOTE: The sliders show one tonal range at a time: SyncUIToLayer writes that range and the check box
class CQColorBalanceToolWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();
	// AMNOTE: Shows the range of the checked button
	void SyncLayerToUI();

public:
	CColorBalanceColorCorrectionLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	// AMNOTE: Ids 0 "Shadows", 1 "Midtones", 2 "Highlights"
	QButtonGroup *m_pRangeButtons;
	QSlider *m_pRedCyanSlider;
	QSlider *m_pGreenMagentaSlider;
	QSlider *m_pBlueYellowSlider;
	QCheckBox *m_pPreserveLuminosityCheckBox;
	// AMNOTE: Set while SyncLayerToUI runs, so SyncUIToLayer does nothing
	bool m_bSyncingUI;
};

class CQColorTintToolWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();
	void SyncLayerToUI();

public:
	CColorTintColorCorrectionLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	CQColorSwatch *m_pTintColorSwatch;
	QSlider *m_pStrengthSlider;
	QCheckBox *m_pPreserveLuminosityCheckBox;
	// AMNOTE: Set while SyncLayerToUI runs, so SyncUIToLayer does nothing
	bool m_bSyncingUI;
};

// AMNOTE: The sliders show one colour at a time: SyncUIToLayer writes the combo box's colour only
class CQHueSaturationToolWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();
	// AMNOTE: Shows the combo box's colour
	void SyncLayerToUI();

public:
	CHueSaturationColorCorrectionLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	// AMNOTE: "Master", "Reds", "Yellows", "Greens", "Cyans", "Blues", "Magentas"
	QComboBox *m_pColorCombo;
	QSlider *m_pHueSlider;
	QSlider *m_pSaturationSlider;
	// AMNOTE: Labelled "Lightness:"
	QSlider *m_pBrightnessSlider;
	// AMNOTE: Set while SyncLayerToUI runs, so SyncUIToLayer does nothing
	bool m_bSyncingUI;
};

// AMNOTE: SyncUIToLayer copies the control points of all four curves into the layer
class CQCurvesToolWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();
	// AMNOTE: Copies the layer's points into the curves and redraws them
	void SyncLayerToUI();

public:
	CCurvesColorCorrectionLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	// AMNOTE: "RGB", "Red", "Green", "Blue": the order of the arrays below
	QComboBox *m_pChannelCombo;
	QStackedWidget *m_pStackedWidget;
	CQCurvesControlWidget *m_pCurveControls[4];
	CQControlPointPlotCurve m_ControlPointCurves[4];
	// AMNOTE: The splines through the control points, 256 values each. The RGB editor also shows those of red, green and blue
	CQLinePlotCurve m_SplineCurves[4];
};

// AMNOTE: It adds four virtuals to those of CQLayerToolWidget's panels, one per preset button; each fills a
// PostProcessingTonemapParameters_t with its preset. The sliders and value boxes are in the order of the first eight fields
// of those parameters, exposure bias to white point; the others have no control
class CQTonemappingToolWidget : public CQLayerToolWidget
{
public:
	// AMNOTE: Writes the eight parameters. bUndoRecord only selects whether the preview is updated: neither value opens an undo
	// step
	void SyncUIToLayer( bool bUndoRecord = true );
	void SyncLayerToUI();
	// AMNOTE: Redraws the plot from the layer
	void RebuildPlotCurve();
	// AMNOTE: Applies preset i in an undo step it opens itself, and updates the preview and the panels
	void SetFilmicPreset( int i );

public:
	CToneMappingLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	CQPlotWidget *m_pPlotWidget;
	// AMNOTE: The plotted curve, 1000 values
	CQLinePlotCurve m_Curve;
	uint8 m_unk111[8];
	// AMNOTE: A second curve, not added to the plot
	CQLinePlotCurve m_unk112;
	// AMNOTE: 0..10000 across the range of each parameter, not in its unit
	QSlider *m_pSliders[8];
	uint8 m_unk211[56];
	QLineEdit *m_pValueEdits[8];
	uint8 m_unk311[56];
	// AMNOTE: "Linear (S1)"
	QToolButton *m_pLinearPresetButton;
	// AMNOTE: "Low Contrast"
	QToolButton *m_pLowContrastPresetButton;
	// AMNOTE: "High Contrast"
	QToolButton *m_pHighContrastPresetButton;
	// AMNOTE: "Hable (U2/HLVR)"
	QToolButton *m_pHablePresetButton;
	// AMNOTE: Set while SyncLayerToUI runs; no method of the panel reads it
	bool m_bSyncingUI;
	// AMNOTE: The setting "PostProcessingEditor/filmic_linear_scale": the white point slider is linear, not in stops
	bool m_bLinearScale;
};

// AMNOTE: With the setting "PostProcessingEditor/compute_bloom" the panel has only the compute controls, otherwise only the
// others, and both slots handle the matching fields. Slider ranges: bloom, screen and blur strength 0..10, 0..1, 0..1,
// threshold and fade 0..10, skybox strength 0..1, blur weights 0..1; compute strength 0..1, threshold 0..8, radius
// 0.3..0.6, effects scale 0..2, lens dirt strength 0..1, lens dirt black level 0..0.2
class CQBloomToolWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();
	void SyncLayerToUI();

public:
	CBloomLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	QGridLayout *m_pLayout;
	// AMNOTE: "Additive", "Screen", "Blur"
	QComboBox *m_pBlendModeCombo;
	// AMNOTE: The additive, screen and blur strengths, the threshold, the fade, the skybox strength and the five blur weights
	QSlider *m_pSliders[11];
	QLineEdit *m_pValueEdits[11];
	// AMNOTE: The grid row of each of m_pSliders. SyncLayerToUI shows the rows of the blend mode
	int m_unk111[11];
	// AMNOTE: The blur tints
	CQColorSwatch *m_pBlurTintSwatches[5];
	// AMNOTE: Set while SyncLayerToUI runs, so SyncUIToLayer does nothing
	bool m_bSyncingUI;
	// AMNOTE: Strength, threshold, radius, effects scale, lens dirt strength and lens dirt black level
	QSlider *m_pComputeSliders[6];
	QLineEdit *m_pComputeValueEdits[6];
	// AMNOTE: The grid row of each of m_pComputeSliders
	int m_unk211[6];
	bool m_bComputeBloom;
};

// AMNOTE: Slider ranges: strength -1..1, radius 0..3, feather and roundness 0..1
class CQVignetteToolWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();
	void SyncLayerToUI();
	// AMNOTE: Empty
	void RebuildPlotCurve();
	// AMNOTE: Sets both center boxes to 0 and calls SyncUIToLayer. It opens no undo step itself: a click of the button also calls
	// BeginModify and EndModify
	void RecenterVignette();

public:
	CVignetteLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	QGridLayout *m_pLayout;
	QSlider *m_pStrengthSlider;
	QSlider *m_pRadiusSlider;
	QSlider *m_pFeatherSlider;
	QSlider *m_pRoundnessSlider;
	QLabel *m_pStrengthLabel;
	QLabel *m_pRadiusLabel;
	QLabel *m_pFeatherLabel;
	QLabel *m_pRoundnessLabel;
	CQColorSwatch *m_pTintColorSwatch;
	QLineEdit *m_pCenterXEdit;
	QLineEdit *m_pCenterYEdit;
	QPushButton *m_pRecenterButton;
	// AMNOTE: Set while SyncLayerToUI runs; no method of the panel reads it
	bool m_bSyncingUI;
};

// AMNOTE: Slider ranges: -2..2, the vignette blur 0..1
class CQLocalContrastWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();
	void SyncLayerToUI();
	// AMNOTE: Empty
	void RebuildPlotCurve();

public:
	CLocalContrastLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	QGridLayout *m_pLayout;
	QSlider *m_pStrengthSlider;
	QSlider *m_pEdgeStrengthSlider;
	QSlider *m_pVignetteStartSlider;
	QSlider *m_pVignetteEndSlider;
	QSlider *m_pVignetteBlurSlider;
	QLabel *m_pStrengthLabel;
	QLabel *m_pEdgeStrengthLabel;
	QLabel *m_pVignetteStartLabel;
	QLabel *m_pVignetteEndLabel;
	QLabel *m_pVignetteBlurLabel;
	// AMNOTE: Set while SyncLayerToUI runs; no method of the panel reads it
	bool m_bSyncingUI;
};

// AMNOTE: Slider ranges: radius 0.5..0.9, the others 0..1
class CQFogScatteringWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();
	void SyncLayerToUI();

public:
	CFogScatteringLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	QGridLayout *m_pLayout;
	QSlider *m_pRadiusSlider;
	QSlider *m_pScaleSlider;
	QSlider *m_pCubemapScaleSlider;
	QSlider *m_pVolumetricScaleSlider;
	QSlider *m_pGradientScaleSlider;
	QSlider *m_pWaterScaleSlider;
	QSlider *m_pWaterDensitySlider;
	QSlider *m_pWaterDepthBlurRadiusSlider;
	QLabel *m_pRadiusLabel;
	QLabel *m_pScaleLabel;
	QLabel *m_pCubemapScaleLabel;
	QLabel *m_pVolumetricScaleLabel;
	QLabel *m_pGradientScaleLabel;
	QLabel *m_pWaterScaleLabel;
	QLabel *m_pWaterDensityLabel;
	QLabel *m_pWaterDepthBlurRadiusLabel;
	// AMNOTE: Set while SyncLayerToUI runs; no method of the panel reads it
	bool m_bSyncingUI;
};

// AMNOTE: Slider ranges: the offsets 0..8, the others 0..1
class CQLocalExposureWidget : public CQLayerToolWidget
{
public:
	void SyncUIToLayer();
	void SyncLayerToUI();

public:
	CLocalExposureLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	QGridLayout *m_pLayout;
	QSlider *m_pShadowOffsetSlider;
	QSlider *m_pHighlightOffsetSlider;
	// AMNOTE: Labelled "Exposure Tolerance"
	QSlider *m_pSigmaSlider;
	QSlider *m_pBoostLocalContrastSlider;
	QLabel *m_pShadowOffsetLabel;
	QLabel *m_pHighlightOffsetLabel;
	QLabel *m_pSigmaLabel;
	QLabel *m_pBoostLocalContrastLabel;
	// AMNOTE: Set while SyncLayerToUI runs; no method of the panel reads it
	bool m_bSyncingUI;
};

#endif // POSTPROCESSEDITORTOOLWIDGETS_H
