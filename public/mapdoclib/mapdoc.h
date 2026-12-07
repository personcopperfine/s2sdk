//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The Hammer map document, its root element and its undo history
//
//===========================================================================//

#ifndef MAPDOC_H
#define MAPDOC_H
#ifdef _WIN32
#pragma once
#endif

#include "datamodel/dmelement.h"
#include "mapdoclib/mapnode.h"
#include "mapdoclib/selection.h"
#include "toolutils2/undohistory.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapDoc;
class CMapDocSession;
class CMapRootElement;
class IMapEditScope;

// AMNOTE: A map document or a map file it references (prefabs)
abstract_class IMapFileReference
{
public:
	// AMNOTE: Called before the map file is written; CMapDoc stores the editor version and build in its root and prepares its nodes for the save
	virtual void unk001( bool bUnk ) = 0;
	// AMNOTE: Called after the map file is written; CMapDoc undoes what unk001 prepared
	virtual void unk002() = 0;
	// AMNOTE: CMapDoc sets its map path
	virtual void unk003( const char *pszPath ) = 0;
	virtual bool unk004() = 0;
	virtual bool unk005( void *pUnk ) = 0;
	virtual bool unk006() = 0;
	// AMNOTE: CMapDoc takes pRoot as its root element
	virtual void unk007( CMapRootElement *pRoot, int nUnk ) = 0;
};

// AMNOTE: Undo history of a map document
class CMapDocHistory : public CUndoHistory
{
public:
	// AMNOTE: A second history; Undo and HasEntries also act on it
	CMapDocHistory *m_unk011;
};

// AMNOTE: A named selection set of a map document, a row of the "Selection Sets" dock. Its nodes are in m_unk012, its
// child sets are elements of this class. A hidden set is not a flag of the set: hiding it sets a hidden bit of each of its
// nodes in the document's visibility element, which the map file saves and the map compile leaves out
class CMapSelectionSet : public CDmElement, public IUndoable
{
public:
	uint8 m_unk011[8];
	// AMNOTE: The nodes of the set, a CObjectSelectionSet
	ISelectionSet *m_unk012;
	uint8 m_unk013[24];
	// AMNOTE: Handles of the child sets; an element that is not a CMapSelectionSet is skipped
	CUtlVector< DmElementHandle_t > m_unk014;
	uint8 m_unk015[16];
	// AMNOTE: The name the dock shows
	CUtlString m_unk016;
	uint8 m_unk017[32];
};

// AMNOTE: The selection sets of a map document, CMapRootElement::m_SelectionSets. The functions of the "Selection Sets"
// dock (create, find by name, show or hide, select the nodes, ...) take it as this
struct SelectionSetRootUnk_t
{
	// AMNOTE: The root element it belongs to
	CMapRootElement *m_pRoot;
	// AMNOTE: Handle of a set the find by name searches after the children of the root's m_hRootSelectionSet
	DmElementHandle_t m_unk001;
	uint8 m_unk002[4];
};

// AMNOTE: The DME root element of a map document ("world", "defaultcamera", "3dcameras", "visbility", "mapVariables", "rootSelectionSet", "nodeInstanceData", ...)
class CMapRootElement : public CDmElement
{
public:
	// AMNOTE: The attribute variables "editorversion", "editorbuild", "isprefab", "m_bIsCordoning", "m_bCordonsVisible", "itemFile",
	// "defaultcamera" and "3dcameras"
	uint8 m_unk011[232];
	// AMNOTE: Handle of the world element (the "world" attribute variable, which ends with its CDmAttribute *)
	DmElementHandle_t m_hWorld;
	// AMNOTE: The attribute variables "visbility" and "mapVariables"
	uint8 m_unk111[76];
	// AMNOTE: Handle of the root selection set, a CMapSelectionSet the dock does not show: its child sets are the top
	// level of the dock's tree
	DmElementHandle_t m_hRootSelectionSet;
	// AMNOTE: The attribute variables "m_ReferencedMeshSnapshots" and "nodeInstanceData"
	uint8 m_unk112[108];
	CMapDocHistory *m_pUndoHistory;
	// AMNOTE: The partner of m_pUndoHistory
	CMapDocHistory *m_pRedoHistory;
	SelectionSetRootUnk_t m_SelectionSets;
};

// AMNOTE: Edit scopes open on a map document
class CEditScopeStack : public IUndoable
{
public:
	virtual IUndoable *unk001() override;
	virtual void unk002( IUndoable *pSource ) override;
	virtual void unk003() override;
	virtual void unk004() override;
	virtual void unk005() override;
	virtual void unk006( bool ) override;
	virtual void unk007() override;
	virtual bool unk008() override;
	virtual void *unk009() override;
	virtual void unk0010( void * ) override;
	virtual int unk0011() override;
	virtual void unk0012() override;

public:
	CMapDoc *m_pDoc;
	// AMNOTE: The innermost scope is the last
	CUtlVector< IMapEditScope * > m_Scopes;
};

class CMapDoc : public IMapFileReference, public IUndoDoc, public IUndoListener
{
public:
	virtual void unk001( bool bUnk ) override;
	virtual void unk002() override;
	virtual void unk003( const char *pszPath ) override;
	virtual bool unk004() override;
	virtual bool unk005( void *pUnk ) override;
	virtual bool unk006() override;
	virtual void unk007( CMapRootElement *pRoot, int nUnk ) override;

	virtual void unk001( IUndoable *pUndoable ) override;
	virtual void unk002( IUndoable *pUndoable, IUndoable *pParent, int nIndex ) override;
	virtual void unk003( CUndoHistory *pHistory ) override;

	// AMNOTE: nPhase is 0 before an undo or redo and 1 after it
	virtual void unk001( int nPhase ) override;

public:
	uint8 m_unk001[96];
	CMapDocSession *m_pDocSession;
	CMapRootElement *m_pRoot;
	// AMNOTE: The CMapWorld
	CMapNode *m_pWorld;
	uint8 m_unk101[8];
	CEditScopeStack m_EditScopeStack;
	uint8 m_unk201[88];
	bool m_bActive;
	CSelection *m_pSelection;
	// AMNOTE: The document's mesh context, a CMapMeshContext, which the mesh operations of the tools take; it holds only
	// the document
	void *m_unk301;
	// AMNOTE: A second object of the same layout, which the face texturing operations take
	void *m_unk302;
	uint8 m_unk303[1344];
	// AMNOTE: The visibility of the world's nodes has to be applied again: set by each change of the nav display, of the
	// prefab visibility and of the selection sets' force-all-visible; the per-frame update applies it and clears it
	bool m_unk304;
	uint8 m_unk305[3];
	// AMNOTE: The flags the document was created with; 2 suppresses the update notifications of the nodes
	uint32 m_unk306;
	uint8 m_unk307[4];
	// AMNOTE: Above 0 while the updates are suppressed. A node refresh and an EventInstanceTargetChanged that come up
	// meanwhile are noted in m_unk309 and m_unk3010 and done when the count returns to 0
	int m_unk308;
	bool m_unk309;
	bool m_unk3010;
	uint8 m_unk3011[22];
	// AMNOTE: The map file's path
	CUtlString m_Path;
	uint8 m_unk401[56];
	// AMNOTE: The cordon manager, a CCordonMgr: the document at +0x30, the count of the cordons at +0x38 and their array
	// at +0x40
	uint8 m_unk402[80];
	uint8 m_unk403[811];
	// AMNOTE: The nav mesh is always visible
	bool m_unk404;
	// AMNOTE: The nav markup is visible, true at first
	bool m_unk405;
	// AMNOTE: The lighting preview is locked
	bool m_unk406;
	uint8 m_unk407[1];
	// AMNOTE: All selection sets are shown; the selection set editor's "Show All" inverts it
	bool m_unk408;
	uint8 m_unk409[104];
	// AMNOTE: The contents of the prefabs are visible, true at first
	bool m_unk4010;
	uint8 m_unk4011[503];
	// AMNOTE: The physics simulation of the physics tool, NULL while the tool has none
	void *m_unk4012;
	uint8 m_unk4013[8];
};

#endif // MAPDOC_H
