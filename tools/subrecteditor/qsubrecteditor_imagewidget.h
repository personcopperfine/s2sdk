//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The subrect editor's image view: draws the background texture, grid and rectangles; mouse selecting, drawing and reshaping
//
//===========================================================================//

#ifndef QSUBRECTEDITOR_IMAGEWIDGET_H
#define QSUBRECTEDITOR_IMAGEWIDGET_H
#ifdef _WIN32
#pragma once
#endif

#include "subrecteditor/subrecteditor_session.h"

class QPoint;

// AMNOTE: Placeholder name; how a selecting input changes the selection, from the held modifiers. The value is also
// the index of the cursor shown
enum SubrectEditorSelectionMode_t : int
{
	SUBRECT_EDITOR_SELECTION_REPLACE = 1,
	SUBRECT_EDITOR_SELECTION_ADD = 2,
	SUBRECT_EDITOR_SELECTION_REMOVE = 3,
	// AMNOTE: Both the add and the remove modifier
	SUBRECT_EDITOR_SELECTION_TOGGLE = 4,
	// AMNOTE: Replaces the selection only with a rectangle that is not selected yet; the widget does not set it
	SUBRECT_EDITOR_SELECTION_REPLACE_UNSELECTED = 5,
	// AMNOTE: Adjust mode or its modifier; SelectUnderCursor selects nothing in it
	SUBRECT_EDITOR_SELECTION_ADJUST = 6,
};

// AMNOTE: Placeholder name; the state of a Drag or AdjustDrag
enum SubrectEditorDragState_t : int
{
	SUBRECT_EDITOR_DRAG_NONE = 0,
	// AMNOTE: The input is down and has not moved a rectangle yet
	SUBRECT_EDITOR_DRAG_PRESSED = 1,
	SUBRECT_EDITOR_DRAG_MOVING = 2,
};

// AMNOTE: Placeholder name; what a drag reshapes. Top is the smaller y of the texture. A corner or an edge is grabbed
// within 0.015 of the texture
enum SubrectEditorDragPart_t : int
{
	// AMNOTE: Draws a new rectangle
	SUBRECT_EDITOR_DRAG_PART_NEW = 0,
	// AMNOTE: Moves the whole rectangle; what a press that grabs no edge or corner gets, inside the rectangle or not
	SUBRECT_EDITOR_DRAG_PART_WHOLE = 2,
	SUBRECT_EDITOR_DRAG_PART_BOTTOM = 3,
	SUBRECT_EDITOR_DRAG_PART_TOP = 4,
	SUBRECT_EDITOR_DRAG_PART_LEFT = 5,
	SUBRECT_EDITOR_DRAG_PART_RIGHT = 6,
	SUBRECT_EDITOR_DRAG_PART_BOTTOM_LEFT = 7,
	SUBRECT_EDITOR_DRAG_PART_BOTTOM_RIGHT = 8,
	SUBRECT_EDITOR_DRAG_PART_TOP_LEFT = 9,
	SUBRECT_EDITOR_DRAG_PART_TOP_RIGHT = 10,
};

// AMNOTE: Incomplete class: the Qt base is not declared; neither is IBindTarget, the second base, which follows the
// QWidget inside m_unk001. The methods are the handlers of the "SubrectEditorImageWidget" bind context and what they use.
// UpdateModifierState, DragBegin, DragUpdate and DragEnd read QCursor::pos, so they cannot be driven without a pointer;
// the widget's handlers of the mode and document events read it too. SelectHold, SelectRelease, SelectNext and
// SelectPrev act on m_RectanglesUnderCursor, which pointer movement fills
class CQSubrectEditorImageWidget
{
public:
	// AMNOTE: "NudgeUp", "NudgeDown", "NudgeLeft" and "NudgeRight": moves the selection by nX, nY grid cells (1024 cells
	// with the grid off), snapped unless the remove modifier is held. Opens its own undo step, "Create Rectangle".
	// Re-creates each rectangle in the active set, so inset and properties are lost and only the last one stays selected.
	// Every selected rectangle must be in the active set: any other is read through a NULL pointer
	void Nudge( int nX, int nY );
	// AMNOTE: "Select", run when the input is still down after the hold delay: selects under the cursor and starts
	// cycling every 500 ms
	void SelectHold();
	// AMNOTE: "Select", run when the input goes up: selects under the cursor unless SelectHold ran, and stops the cycling
	void SelectRelease();
	void SelectNext();
	void SelectPrev();
	// AMNOTE: "Drag" and "AdjustDrag", press: records the position and, in adjust mode, the rectangle and the part
	// grabbed. Looks the rectangle up in the active set
	void DragBegin();
	// AMNOTE: The pointer moved during the drag. The first move opens the undo step "Create Rectangle" and, when a
	// rectangle was grabbed, deletes it
	void DragUpdate();
	// AMNOTE: The input went up: after a move, adds the dragged bounds to the active set and selects them, so a reshaped
	// rectangle has lost its inset and properties. Empty bounds add nothing, and the grabbed rectangle stays deleted
	void DragEnd();
	// AMNOTE: "AddToSelection", "RemoveFromSelection" and "SetAdjustMode", down and up: sets the selection mode,
	// m_bAdjusting and m_bSnapToGrid from the held modifiers, then handles the pointer position anew
	void UpdateModifierState();

	// AMNOTE: Applies m_nSelectionMode to the first rectangle under the cursor, in its own undo step "Select Rectangle"
	// (none when adding a selected one, removing an unselected one, or in adjust mode). With none under the cursor only
	// the replace mode does anything: it clears the selection
	void SelectUnderCursor();
	// AMNOTE: With exactly one rectangle selected among several under the cursor, selects the next or previous of them in
	// its own undo step, "Select Next" or "Select Previous". The selection cycle timer passes true
	void CycleSelection( bool bNext );

	// AMNOTE: From 0..1 of the texture to the widget's pixels and back
	QPoint TextureToWidget( Vector2D vecTexture );
	Vector2D WidgetToTexture( QPoint pos );

public:
	uint8 m_unk001[64];
	// AMNOTE: The widget's event bindings
	CToolEventMapRegistrationHelper< CQSubrectEditorImageWidget > m_EventMapHelper;
	CSubrectEditorSession *m_pSession;
	// AMNOTE: A QPixmap: the background texture's image
	uint8 m_BackgroundPixmap[32];
	// AMNOTE: A QPixmap: m_BackgroundPixmap scaled to the widget
	uint8 m_ScaledBackgroundPixmap[32];
	// AMNOTE: A QTimer, connected to the slot OnSelectionCycleTimer
	uint8 m_SelectionCycleTimer[32];
	// AMNOTE: The rectangles of the active set under the cursor, the one with the nearest centre first
	CUtlVector< SubrectRectangleId_t > m_RectanglesUnderCursor;
	// AMNOTE: The rectangle an adjust drag grabs, kept while it stays under the cursor
	SubrectRectangleId_t m_AdjustRectangle;
	// AMNOTE: 1 from SelectHold until SelectRelease
	int m_nSelectHeld;
	SubrectEditorSelectionMode_t m_nSelectionMode;
	// AMNOTE: QCursor objects, indexed by SubrectEditorSelectionMode_t
	uint8 m_Cursors[7][8];
	SubrectEditorDragState_t m_nDragState;
	// AMNOTE: Zeroed at construction
	int m_unk101;
	SubrectEditorDragPart_t m_nDragPart;
	// AMNOTE: A QPoint, in widget pixels: the fixed corner of the drag, or the last position when the whole rectangle moves
	int m_nDragAnchorX;
	int m_nDragAnchorY;
	// AMNOTE: The bounds being dragged, in 0..1 of the texture
	Vector2D m_vecDragMin;
	Vector2D m_vecDragMax;
	// AMNOTE: The grabbed rectangle
	SubrectRectangleId_t m_DragRectangle;
	// AMNOTE: Adjust mode, from the properties panel's mode or the held adjust modifier
	bool m_bAdjusting;
	// AMNOTE: The mode set by the "Adjust" button
	bool m_bAdjustMode;
	// AMNOTE: False while the remove modifier is held
	bool m_bSnapToGrid;
};

#endif // QSUBRECTEDITOR_IMAGEWIDGET_H
