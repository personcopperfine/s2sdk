//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The subrect editor's window: the image view, the properties and material docks, the status bar and the menus
//
//===========================================================================//

#ifndef QSUBRECTEDITOR_SESSIONWINDOW_H
#define QSUBRECTEDITOR_SESSIONWINDOW_H
#ifdef _WIN32
#pragma once
#endif

#include "subrecteditor/subrecteditor_session.h"

class CQSubrectEditorImageWidget;
class CQSubrectEditorPropertiesWidget;
class IEmbeddedAssetPicker;
class QAction;
class QComboBox;
class QDockWidget;
class QMenu;

// AMNOTE: Incomplete class: the Qt base (QDockWidget) is not declared; neither is IAssetSelectionListener, the second
// base, which follows it inside m_unk001. The "Active Material" dock; the methods are its Qt slots
class CQSubrectEditorMaterialPicker
{
public:
	void OnReferringMaterialSelected( int nIndex );
	void OnPreviewTextureSelected( int nIndex );

public:
	uint8 m_unk001[56];
	// AMNOTE: The dock's event bindings
	CToolEventMapRegistrationHelper< CQSubrectEditorMaterialPicker > m_EventMapHelper;
	// AMNOTE: "Referring Materials:"
	QComboBox *m_pReferringMaterialsCombo;
	// AMNOTE: "Preview Texture:"
	QComboBox *m_pPreviewTextureCombo;
	// AMNOTE: The "Subrect Preview Material" field
	IEmbeddedAssetPicker *m_pMaterialPicker;
	CSubrectEditorSession *m_pSession;
	// AMNOTE: The texture of each item of m_pPreviewTextureCombo
	CUtlVector< HRenderTexture > m_PreviewTextures;
};

// AMNOTE: Incomplete class: the CQStatusBar base is not declared
class CQSubrectEditorStatusBar
{
public:
	uint8 m_unk001[88];
	CSubrectEditorSession *m_pSession;
};

// AMNOTE: Incomplete class: the CQBaseEditorWnd base is not declared; neither is IBindTarget, the second base, which
// follows it inside m_unk001
class CQSubrectEditorSessionWindow
{
public:
	// AMNOTE: The bind command "ResetLayout": docks and shows both panels and resizes the window to 1920 x 1200
	void ResetLayout();
	// AMNOTE: Qt slot, run before the Edit menu shows: sets the Undo and Redo texts and which actions are enabled.
	// m_pSession must have a document
	void UpdateEditMenu();

public:
	uint8 m_unk001[256];
	// AMNOTE: The window's event bindings
	CToolEventMapRegistrationHelper< CQSubrectEditorSessionWindow > m_EventMapHelper;
	CSubrectEditorSession *m_pSession;
	// AMNOTE: The docks ResetLayout docks and shows
	CUtlVector< QDockWidget * > m_DockWidgets;
	CQSubrectEditorPropertiesWidget *m_pPropertiesWidget;
	CQSubrectEditorMaterialPicker *m_pMaterialPickerDock;
	CQSubrectEditorImageWidget *m_pImageWidget;
	CQSubrectEditorStatusBar *m_pStatusBar;
	QMenu *m_pEditMenu;
	// AMNOTE: The Edit menu's items
	QAction *m_pUndoAction;
	QAction *m_pRedoAction;
	QAction *m_pSelectAllAction;
	QAction *m_pClearSelectionAction;
	QAction *m_pDeleteAction;
	QAction *m_pSnapToGridAction;
	QAction *m_pGridEnabledAction;
	QAction *m_pDecreaseGridSizeAction;
	QAction *m_pIncreaseGridSizeAction;
	QMenu *m_pViewMenu;
};

#endif // QSUBRECTEDITOR_SESSIONWINDOW_H
