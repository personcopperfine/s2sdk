//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The post-processing editor's window: the layer list, layer settings, layer mask and undo docks, the toolbar
// and the MDI frame of a session
//
//===========================================================================//

#ifndef POSTPROCESSEDITORMAINWND_H
#define POSTPROCESSEDITORMAINWND_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/utlvector.h"
#include "tier0/platform.h"
#include "postprocessingeditor/postprocesseditorsession.h"

class CQAssetSelectionWidget;
class CQPlotWidget;
class CQToolSceneWidgetAutoUpdate;
class CQUndoHistoryWidget;
class CToolSceneModel;
class QAction;
class QCheckBox;
class QComboBox;
class QDockWidget;
class QMenu;
class QPushButton;
class QSlider;
class QSpinBox;
class QStackedWidget;
class QStandardItem;
class QStandardItemModel;
class QToolBar;
class QToolButton;
class QWidget;

// AMNOTE: Incomplete class: the QObject base is not declared. A curve of a plot widget; it adds one virtual, which draws
// the curve with a QPainter, and the Qt signal CurveChanged
class CQAbstractPlotCurve
{
public:
	ALIGN8 uint8 m_unk001[16] ALIGN8_POST;
	// AMNOTE: The curve's values, drawn with the index as x
	CUtlVector< float > m_unk002;
	// AMNOTE: A QColor
	uint8 m_unk003[16];
};

// AMNOTE: The "Layer Mask" panel's curve: 256 values, drawn as a filled area
class CQLuminosityMaskPlotCurve : public CQAbstractPlotCurve
{
};

// AMNOTE: Incomplete class: the QWidget base is not declared. The base of the "Layer Settings" panels, one per layer
// type. It has no members for the layer and the session: each panel holds its own, and adds virtuals that take both to
// show them and that return the layer and the session
class CQLayerToolWidget
{
public:
	// AMNOTE: Placeholder name. A new panel of the layer's type showing pLayer, or an empty QWidget when pLayer is NULL;
	// NULL for an unknown type
	static QWidget *CreateForLayer( CColorCorrectionLayer *pLayer, CPostProcessEditorSession *pSession );

	// AMNOTE: Qt slot: opens the undo step "Modify layer %s" and marks the document modified; does nothing without a layer
	void BeginModify();
	// AMNOTE: Qt slot: clears m_unk002 and, with a layer, updates the preview and the panels
	void EndModify();

public:
	ALIGN8 uint8 m_unk001[48] ALIGN8_POST;
	// AMNOTE: Set by BeginModify, cleared by EndModify
	bool m_unk002;
};

// AMNOTE: Incomplete class: the QWidget base is not declared. The "Layer Mask" panel; the methods are its Qt slots. It
// adds virtuals that take the layer and the session to show them and that return each. Without a mask on the layer the
// slots that edit it do nothing
class CQLayerMaskWidget
{
public:
	// AMNOTE: Copies the controls into the mask and updates the preview. Opens no undo step: BeginModify does
	void SyncUIToLayer();
	// AMNOTE: Redraws the curve from the mask, all zero without one
	void UpdateLuminosityCurve();
	// AMNOTE: The presets set center, width and shape and leave the inversion. They open no undo step: the buttons call
	// BeginModify first. Shadows is 0, 100, 0
	void ApplyShadowsPreset();
	// AMNOTE: 128, 82, 20
	void ApplyMidtonesPreset();
	// AMNOTE: 255, 100, 0
	void ApplyHighlightsPreset();
	// AMNOTE: Opens the undo step "Modify layer mask %s" and marks the document modified
	void BeginModify();
	// AMNOTE: Updates the preview and the panels
	void EndModify();

public:
	uint8 m_unk001[48];
	CColorCorrectionLayer *m_pLayer;
	CPostProcessEditorSession *m_pSession;
	QStackedWidget *m_pStackedWidget;
	// AMNOTE: "Invert Mask"
	QCheckBox *m_pInvertCheckBox;
	// AMNOTE: "Luminosity:", "Width:" and "Shape:"
	QSlider *m_pCenterSlider;
	QSlider *m_pWidthSlider;
	QSlider *m_pShapeSlider;
	CQPlotWidget *m_pCurvePlot;
	CQLuminosityMaskPlotCurve m_Curve;
	// AMNOTE: Set while the mask is copied into the controls, so SyncUIToLayer does not write it back
	bool m_bSyncingUI;
};

// AMNOTE: Incomplete class: the QListView base is not declared. The layer list's view: its overrides of startDrag and
// dropEvent emit the Qt signals BeginDropEvent and EndDropEvent( bool bInternalDrop )
class CQLayerListView
{
public:
	ALIGN8 uint8 m_unk001[48] ALIGN8_POST;
	// AMNOTE: Cleared when a drag starts, set by a drop on the view
	bool m_bInternalDrop;
};

// AMNOTE: Incomplete class: the QWidget base is not declared. The "Postprocessing Layers" panel: the opacity box, the
// list and the buttons. The methods are its Qt slots; it also has the Qt signal
// SelectionChanged( CUtlVector< int > selectedLayerIndexes ). The slots that edit layers need a session
class CQLayerListWidget
{
public:
	// AMNOTE: Selects the list's rows in the session, an undo step "Select" when the selection differs; does nothing
	// while the list is rebuilt
	void OnSelectionChanged();
	// AMNOTE: Inserts a layer of the LayerType_t nType at the current row, one undo step
	void OnAddLayer( int nType );
	// AMNOTE: One undo step; does nothing without a selection
	void DeleteSelectedLayers();
	// AMNOTE: One undo step, opened even when every selected layer has a mask; does nothing without a selection
	void AddLayerMaskToSelectedLayers();
	// AMNOTE: One undo step, opened even when no selected layer has a mask; does nothing without a selection
	void DeleteLayerMaskFromSelectedLayers();
	// AMNOTE: Clamps to 0..100; one undo step, opened even without a selection
	void SetLayerOpacity( int nOpacity );
	// AMNOTE: Shows the opacity of the first selected layer; without a selection shows 100 and disables the box
	void UpdateOpacitySpinBox();
	// AMNOTE: Selects the list's rows in the session like OnSelectionChanged; does nothing without a session
	void UpdateSessionSelection();
	// AMNOTE: Enables the mask and delete buttons from the selection
	void UpdateButtons();
	// AMNOTE: A check box change shows or hides the layer and clears the selection, one undo step; a changed text renames
	// it, one undo step
	void OnLayerItemChanged( QStandardItem *pItem );
	// AMNOTE: Records the selected rows in m_DragDropSelection
	void BeginDragDropLayerMove();
	// AMNOTE: With bValid and a changed order, moves the layers in one undo step and rebuilds the list
	void FinishDragDropLayerMove( bool bValid );

public:
	uint8 m_unk001[48];
	CPostProcessEditorSession *m_pSession;
	CQLayerListView *m_pListView;
	QStandardItemModel *m_pModel;
	// AMNOTE: The rows that were selected when a drag started
	CUtlVector< int > m_DragDropSelection;
	QSpinBox *m_pOpacitySpinBox;
	// AMNOTE: A QIcon per layer type
	uint8 m_unk101[MAX_LAYER_TYPES * 8];
	// AMNOTE: The QIcon of a layer mask
	uint8 m_unk102[8];
	// AMNOTE: The QIcon of a disabled layer mask
	uint8 m_unk103[8];
	// AMNOTE: Set while the list is rebuilt or cleared, so OnSelectionChanged does nothing
	bool m_bRebuildingList;
	QPushButton *m_pAddLayerButton;
	QToolButton *m_pAddMaskButton;
	QToolButton *m_pRemoveMaskButton;
	QToolButton *m_pDeleteLayerButton;
};

// AMNOTE: Incomplete class: the CQBaseEditorMdiWnd base is not declared. The editor's one window. The session methods
// that update the panels need it. The methods are its Qt slots
class CPostProcessEditorMainWnd
{
public:
	// AMNOTE: Docks and shows the four docks in their starting places
	void OnResetLayout();
	// AMNOTE: Run before the Edit menu shows: sets the Undo and Redo texts and which actions are enabled
	void UpdateEditMenu();
	// AMNOTE: Sets the app's preview model to the picker's and updates every preview
	void OnNewModelPicked();
	// AMNOTE: Sets the app's light rig to the combo box's when it differs and updates every preview
	void OnNewRigPicked();
	// AMNOTE: Passes the "Global Preview" check to the engine's post-processing system
	void ToggleGlobalOverride( bool bEnabled );

public:
	uint8 m_unk001[272];
	// AMNOTE: "Postprocessing Layers", "Layer Settings", "Layer Mask" and "Undo"
	QDockWidget *m_pLayerDock;
	QDockWidget *m_pLayerSettingsDock;
	QDockWidget *m_pLayerMaskDock;
	QDockWidget *m_pUndoDock;
	// AMNOTE: The widget of m_pLayerSettingsDock: the CQLayerToolWidget panel of m_pShownLayer, or an empty QWidget
	QWidget *m_pLayerSettingsWidget;
	CQLayerMaskWidget *m_pLayerMaskWidget;
	// AMNOTE: The layer of the "Layer Settings" panel
	CColorCorrectionLayer *m_pShownLayer;
	// AMNOTE: The "Main" toolbar
	QToolBar *m_pToolBar;
	QMenu *m_pViewMenu;
	QMenu *m_pEditMenu;
	// AMNOTE: The Edit menu's items
	QAction *m_pUndoAction;
	QAction *m_pRedoAction;
	QAction *m_pCopyLayersAction;
	QAction *m_pPasteLayersAction;
	// AMNOTE: "Global Preview"
	QAction *m_pGlobalPreviewAction;
	uint8 m_unk101[16];
	// AMNOTE: The preview model picker
	CQAssetSelectionWidget *m_pModelPicker;
	// AMNOTE: The light rigs
	QComboBox *m_pLightRigCombo;
	// AMNOTE: The widget of m_pUndoDock
	CQUndoHistoryWidget *m_pUndoHistoryWidget;
	CQLayerListWidget *m_pLayerListWidget;
};

// AMNOTE: Incomplete class: the CQBaseEditorMdiFrame base is not declared; neither is IBaseEditorSessionListener, the
// second base, which follows it inside m_unk001. The frame of one session's preview viewport
class CQPostProcessEditorFrame
{
public:
	uint8 m_unk001[80];
	CPostProcessEditorSession *m_pSession;
	CQToolSceneWidgetAutoUpdate *m_pPreviewWidget;
	// AMNOTE: The preview model's node in the viewport's scene
	CToolSceneModel *m_pPreviewModelNode;
};

#endif // POSTPROCESSEDITORMAINWND_H
