//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The subrect editor's "Rectangle Properties" panel
//
//===========================================================================//

#ifndef QSUBRECTEDITOR_PROPERTIESWIDGET_H
#define QSUBRECTEDITOR_PROPERTIESWIDGET_H
#ifdef _WIN32
#pragma once
#endif

#include "subrecteditor/subrecteditor_session.h"

class QCheckBox;
class QLabel;
class QLineEdit;
class QPushButton;

// AMNOTE: Incomplete class: the Qt base (QDockWidget) is not declared; neither is IBindTarget, the second base, which
// follows it inside m_unk001. The methods are its Qt slots; m_pSession must not be NULL
class CQSubrectEditorPropertiesWidget
{
public:
	// AMNOTE: The check boxes: sets "allowRotation" or "allowTiling" in the properties of the selected rectangles, any
	// state but unchecked as true. Opens its own undo step
	void OnAllowRotationStateChanged( int nState );
	void OnAllowTilingStateChanged( int nState );
	// AMNOTE: The edits below take the texts of the line edits, in pixels of the preview, and open their own undo step.
	// The bounds apply only with exactly one rectangle selected, ordered, clamped and snapped to pixels
	void OnRectangleBoundsEdited();
	void OnRectangleInsetXEdited();
	void OnRectangleInsetYEdited();
	// AMNOTE: The "Create" and "Adjust" buttons: checks the other one and posts SubrectEditorEvent_ModeChanged_t
	void OnCreateModeClicked( bool bChecked );
	void OnAdjustModeClicked( bool bChecked );

public:
	uint8 m_unk001[64];
	// AMNOTE: The panel's event bindings
	CToolEventMapRegistrationHelper< CQSubrectEditorPropertiesWidget > m_EventMapHelper;
	CSubrectEditorSession *m_pSession;
	// AMNOTE: "Left", "Top", "Right" and "Bottom"
	QLineEdit *m_pLeftEdit;
	QLineEdit *m_pTopEdit;
	QLineEdit *m_pRightEdit;
	QLineEdit *m_pBottomEdit;
	// AMNOTE: "Inset X" and "Inset Y"
	QLineEdit *m_pInsetXEdit;
	QLineEdit *m_pInsetYEdit;
	// AMNOTE: The " / <size>" labels after the edits
	QLabel *m_pLeftSizeLabel;
	QLabel *m_pTopSizeLabel;
	QLabel *m_pRightSizeLabel;
	QLabel *m_pBottomSizeLabel;
	QLabel *m_pInsetXSizeLabel;
	QLabel *m_pInsetYSizeLabel;
	// AMNOTE: "Allow Rotation" and "Allow Tiling"
	QCheckBox *m_pAllowRotationCheckBox;
	QCheckBox *m_pAllowTilingCheckBox;
	QPushButton *m_pCreateButton;
	QPushButton *m_pAdjustButton;
};

#endif // QSUBRECTEDITOR_PROPERTIESWIDGET_H
