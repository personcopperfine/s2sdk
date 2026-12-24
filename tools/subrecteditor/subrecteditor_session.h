//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The subrect editor's document session: the .rect rectangle sets, their undo document and the preview
//
//===========================================================================//

#ifndef SUBRECTEDITOR_SESSION_H
#define SUBRECTEDITOR_SESSION_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/keyvalues3.h"
#include "tier0/utlstring.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"
#include "mathlib/vector2d.h"
#include "color.h"
#include "rendersystem/irenderdevice.h"
#include "toolutils2/baseeditorsession.h"
#include "toolutils2/ibindtarget.h"
#include "toolutils2/toolevents.h"
#include "toolutils2/undohistory.h"

class CQSubrectEditorSessionWindow;
class CSubrectEditorApp;
class IAsset;

// AMNOTE: Placeholder name; what left clicks in the image do, the "Create" and "Adjust" buttons of the properties panel
enum SubrectEditorMode_t : uint8
{
	SUBRECT_EDITOR_MODE_ADJUST = 0,
	SUBRECT_EDITOR_MODE_CREATE = 1,
};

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

// AMNOTE: Posted on the session when its background texture changes, when the texture system reports a residency change
// of it, and with no texture when the session is destroyed
struct SubrectEditorEvent_BackgroundTextureChanged_t
{
	HRenderTexture m_hTexture;
};

// AMNOTE: Posted by the session when the grid is turned on or off and by the bigger and smaller grid commands
struct SubrectEditorEvent_GridsizeChanged_t
{
};

// AMNOTE: Posted on the session when the "Create" or "Adjust" button of the properties panel is clicked
struct SubrectEditorEvent_ModeChanged_t
{
	SubrectEditorMode_t m_nMode;
};

// AMNOTE: Posted by the session after it took a new preview material
struct SubrectEditorEvent_PreviewMaterialChanged_t
{
	IAsset *m_pAsset;
};

// AMNOTE: Posted by the session when its file path changes
struct SubrectEditorEvent_SessionPathChanged_t
{
	CUtlString m_Path;
};

// AMNOTE: Posted by the document, and by the widgets that edit it, after every change of its rectangles or selection,
// and after an undo or redo
struct SubrectDocumentEvent_DocumentModified_t
{
};

// AMNOTE: Posted by the same code when CSubrectDocument::m_bModified is about to change; the handlers run before the
// document's flag is written
struct SubrectDocumentEvent_DocumentModifiedFlagChanged_t
{
	bool m_bModified;
};

// AMNOTE: Placeholder name; identifies a rectangle. Both members are -1 for none
struct SubrectRectangleId_t
{
	int m_nSetId;
	// AMNOTE: The rectangle's handle in its set, an index into SubrectRectangleSet_t::m_HandleToIndex
	int m_nHandle;
};

// AMNOTE: Placeholder name; a rectangle of a .rect, in 0..1 of the texture. The .rect stores m_Min, m_Max and m_Inset
// as integers in 1/32768 of the texture: saving clamps to 0..1 and truncates
struct SubrectRectangle_t
{
	SubrectRectangleId_t m_Id;
	// AMNOTE: A random colour the editor draws it in, not saved
	Color m_Color;
	Vector2D m_Min;
	Vector2D m_Max;
	Vector2D m_Inset;
	// AMNOTE: The rectangle's "properties" table ("allowRotation", "allowTiling")
	KeyValues3 m_Properties;
};

// AMNOTE: Placeholder name; a named set of rectangles of a .rect
struct SubrectRectangleSet_t
{
	// AMNOTE: Removes the rectangle, moving the last one into its place, so pointers into m_Rectangles are invalidated.
	// Returns false when the set does not hold it. Posts nothing and leaves the selection alone
	bool RemoveRectangle( SubrectRectangleId_t id );
	// AMNOTE: Replaces the contents with a set of a .rect; nId becomes m_nId
	void LoadFromKeyValues3( KeyValues3 *pSet, int nId );

	// AMNOTE: The m_nSetId of its rectangles
	int m_nId;
	CUtlString m_Name;
	KeyValues3 m_Properties;
	CUtlVector< SubrectRectangle_t > m_Rectangles;
	// AMNOTE: The index into m_Rectangles of each handle, -1 for a free one
	CUtlVector< int > m_HandleToIndex;
};

// AMNOTE: What an undo step records of a document: the sets and the selection
class CSubrectDocumentState : public CBaseUndoable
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
	// AMNOTE: Writes the sets as "RectangleSets", not the selection
	void SaveToKeyValues3( KeyValues3 *pDocument );
	// AMNOTE: Empties the state and loads "RectangleSets": no selection, the first set active. Returns false, with the
	// reason in pError (must not be NULL), when the member is missing; the state is then left empty
	bool LoadFromKeyValues3( KeyValues3 *pDocument, CUtlString *pError );

public:
	CUtlVector< SubrectRectangleSet_t > m_RectangleSets;
	// AMNOTE: The selected rectangles
	CUtlVector< SubrectRectangleId_t > m_Selection;
	// AMNOTE: The index into m_RectangleSets of the set new rectangles go into, -1 for none
	int m_nActiveSet;
};

// AMNOTE: Incomplete class, it adds no virtual of its own. Its IUndoDoc methods do nothing; its IUndoListener method sets
// m_bModified after an undo or redo.
// The editing methods below set m_bModified and post the document events, but open no undo step: record m_State in a
// step of m_pUndoHistory first
class CSubrectDocument : public IUndoDoc, public IUndoListener
{
public:
	// AMNOTE: Replaces m_State with the .rect file; posts nothing and leaves m_bModified alone. pErrors must not be NULL.
	// A file that cannot be read or parsed leaves m_State as it was, one without sets leaves it empty
	bool LoadFile( const char *pszFileName, CUtlString *pErrors );
	// AMNOTE: Adds a rectangle with no inset to the active set, creating a set when there is none; it is not selected.
	// Returns an id of -1, -1 when no set is active
	SubrectRectangleId_t AddRectangle( const Vector2D &vecMin, const Vector2D &vecMax );
	// AMNOTE: Removes the rectangles and drops them from the selection; unknown ids are skipped
	void DeleteRectangles( const SubrectRectangleId_t *pIds, int nCount );
	// AMNOTE: Placeholder name; changes the selection by nMode. The id must be in the active set: it is not checked, and
	// SUBRECT_EDITOR_SELECTION_ADD adds it again when it is selected already
	void SelectRectangle( SubrectRectangleId_t id, SubrectEditorSelectionMode_t nMode );
	// AMNOTE: Replaces the contents of rectangles with those of the ids, skipping unknown handles; the set of every id
	// must exist. The pointers are valid until a rectangle is added or removed
	void GetRectangles( const SubrectRectangleId_t *pIds, int nCount, CUtlVector< SubrectRectangle_t * > &rectangles );
	// AMNOTE: Rounds m_Min and m_Max to a grid of nCellsX by nCellsY cells; an axis that would become empty is kept
	void SnapRectangles( const SubrectRectangleId_t *pIds, int nCount, int nCellsX, int nCellsY );
	// AMNOTE: Sets a member of the m_Properties of the rectangles
	void SetRectangleBoolProperty( const SubrectRectangleId_t *pIds, int nCount, const CKV3MemberName &name, bool bValue );

public:
	ToolEventTarget_t m_EventTarget;
	CSubrectDocumentState m_State;
	// AMNOTE: 100 steps; m_pRedoHistory is its partner
	CUndoHistory *m_pUndoHistory;
	CUndoHistory *m_pRedoHistory;
	// AMNOTE: Set by an edit and after an undo or redo
	bool m_bModified;
};

// AMNOTE: Incomplete class, it adds no virtual of its own. The methods need m_pDoc
class CSubrectEditorSession : public CSimpleBaseEditorSession, public IBindTarget, public ITextureResidencyListener
{
public:
	// AMNOTE: The commands of the "SubrectEditorSession" bind context. ClearSelection, SelectAll, Delete and SnapToGrid
	// open their own undo step
	void ToggleGrid();
	// AMNOTE: Bigger cells, so m_nGridSize goes down
	void BiggerGrid();
	void SmallerGrid();
	void Undo();
	void Redo();
	void ClearSelection();
	// AMNOTE: Selects the rectangles of the active set
	void SelectAll();
	void Delete();
	// AMNOTE: Snaps the selection to 1 << m_nGridSize cells per axis, 1024 with the grid off
	void SnapToGrid();

	// AMNOTE: Takes a vmat asset; other assets, NULL and the current one are ignored. A titled session remembers it for
	// its file in the tool settings. Also updates the background texture and posts the changes
	void SetPreviewMaterial( IAsset *pAsset );
	// AMNOTE: Makes the texture nTexture of the preview material the background and posts the change; no texture without
	// a preview material. The editor passes "representativetexture"
	void SetBackgroundFromMaterial( CUtlStringToken nTexture );
	// AMNOTE: The pixel size the properties panel shows rectangles in, asked from the preview material; 1024 without one.
	// May load the material
	int GetPreviewWidth();
	int GetPreviewHeight();
	// AMNOTE: Placeholder name; appends every vmat asset whose input files include this session's file
	void FindReferringMaterials( CUtlVector< IAsset * > &materials );

public:
	// AMNOTE: The session's event bindings
	CToolEventMapRegistrationHelper< CSubrectEditorSession > m_EventMapHelper;
	// AMNOTE: The session's events
	ToolEventTarget_t m_EventTarget;
	CQSubrectEditorSessionWindow *m_pWindow;
	CSubrectDocument *m_pDoc;
	// AMNOTE: Its dispatcher receives the events of m_pDocumentEventSource, so handlers stay registered here when the
	// session replaces its document
	ToolEventTarget_t m_DocumentEventTarget;
	CSubrectDocument *m_pDocumentEventSource;
	// AMNOTE: The preview material, a vmat asset; remembered per file in the tool settings, not saved in the .rect
	IAsset *m_pPreviewMaterial;
	// AMNOTE: The background texture
	HRenderTexture m_hBackgroundTexture;
	bool m_bGridEnabled;
	// AMNOTE: 1 to 8: the grid has 1 << m_nGridSize cells along the longer side of the background
	int m_nGridSize;
};

#endif // SUBRECTEDITOR_SESSION_H
