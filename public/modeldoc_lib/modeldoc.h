//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The ModelDoc document: the node tree of a .vmdl file and its undo history
//
//===========================================================================//

#ifndef MODELDOC_H
#define MODELDOC_H
#ifdef _WIN32
#pragma once
#endif

#include "modeldoc_lib/modeldocnode.h"
#include "toolutils2/undohistory.h"
#include "tier0/utlbuffer.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: Placeholder name, the binary has none. Incomplete struct, only these members are known: a prefab's file loaded
// for the documents that show it
struct ModelDocPrefabUnk_t
{
	// AMNOTE: The file's absolute path in the content folder, lower case with backslashes; the name as it was given when
	// there is no such file
	CUtlString m_unk001;
	// AMNOTE: The prefab's own document, NULL when it did not load
	CModelDoc *m_unk002;
};

// AMNOTE: Incomplete class, only the tree, the undo histories, the flags and the file time are known
class CModelDoc : public IUndoDoc, public IUndoListener
{
public:
	virtual void unk001( IUndoable *pUndoable ) override;
	virtual void unk002( IUndoable *pUndoable, IUndoable *pParent, int nIndex ) override;
	virtual void unk003( CUndoHistory *pHistory ) override;

	// AMNOTE: Updates the selection sets
	virtual void unk001( int nPhase ) override;

	// Creates a node of the type named pszName under pParent (the root when NULL) and adds it to the document. NULL when
	// the type is not registered, abstract or not allowed in this document, or when the add fails.
	// AMNOTE: With bit 1 of nFlags clear, a non-empty pszName is first made unique in the type's namespace; bit 2 skips a
	// check of the document's flags whose meaning is not known
	CModelDocNode *CreateNode( const CToolNodeTypeName &typeName, const char *pszName, CModelDocNode *pParent, int nFlags );
	// Removes the nodes with their children; nodes whose type is a container list are skipped
	bool RemoveNodes( CModelDocNode **ppNodes, int nCount );
	// Starts a new undo step labelled by the formatted text in the history of the top parent document. There is no end
	// call: the step stays open until the next one starts, and the changes recorded meanwhile belong to it
	void BeginUndoStep( PRINTF_FORMAT_STRING const char *pszFormat, ... ) FMTFUNCTION( 2, 3 );
	// Take the last step of the history back, or make the last undone one again; nothing in a read-only document.
	// AMNOTE: An update of the document follows each step
	void Undo();
	void Redo();
	// Sets the modified flag and posts the document modified event when it was clear
	void SetModified();
	// AMNOTE: The node holding the document's primary selection, found by its type
	CModelDocNode *GetPrimarySelectionSet();
	// Replaces the document with the KV3 text in pBuffer (format modeldoc41) and resets the undo histories. False, with the
	// error in pError, when the text does not parse
	bool LoadFromKV3( CUtlBuffer *pBuffer, CUtlString *pError );
	// Writes the document as KV3 text (format modeldoc41) to pBuffer. False, with the error in pError, when it fails
	bool SerializeToKV3( CUtlBuffer *pBuffer, CUtlString *pError );
	// AMNOTE: Moves pNode under pNewParent; both must be in this document. Returns the node in its new place (a copy when the
	// node has to be made again), NULL when it fails
	CModelDocNode *ReparentNode( CModelDocNode *pNode, CModelDocNode *pNewParent );

	// AMNOTE: Placement construction and destruction of a document of its own, as copy and paste use it for the nodes on the
	// way: unk201( pMemory, 2, NULL, NULL ) makes an empty document without an undo history, unk202 ends it and frees none
	// of its own memory
	static CModelDoc *unk201( void *pMemory, int nFlags, CModelDoc *pSource, CModelDoc *pParent );
	void unk202();
	// AMNOTE: Copies pSource with its children under the same parent, as the last child. An empty name takes the source's with
	// "_copy"; the name is made unique. NULL when the node cannot be made. Opens no undo step and does not refuse a container
	// list. The document it works on is the source's, not this one
	CModelDocNode *unk203( CModelDocNode *pSource, const char *pszName );
	// AMNOTE: Makes a node of the type in pNode's parent (the last child), copies the attributes both have, moves the children
	// over, removes pNode and gives the new node its name. NULL when pNode is a container list, is not in this document, has no
	// parent or the type cannot be made. Does not check that the parent or the children allow the type
	CModelDocNode *unk204( CModelDocNode *pNode, const CToolNodeTypeName &typeName );
	// AMNOTE: Copies the nodes with their children to pTarget: under its scratch area, a container list under its own kind. A
	// node below another node of the set is skipped. Names are kept
	void unk205( const CModelDocNodeSet *pNodes, CModelDoc *pTarget );
	// AMNOTE: Copies nodes, of any document, with their children into this one, under pParent or, when it is NULL, under a node
	// named like the source's parent or the type's default parent. The children of a container list go to this document's list
	// of that type, whatever pParent is. nFlags is given to CreateNode with 2 set, so the names must be free. Stops at the
	// first node that fails, with the reason in pError when it is not NULL; the nodes made before it stay
	bool unk206( const CModelDocNodeSet *pNodes, CModelDocNode *pParent, int nFlags, CUtlString *pError, CModelDocNodeSet *pNewNodes );
	// AMNOTE: Renames the nodes of this document whose names pTarget has in the same namespace; with nMode 1 a name that a
	// prefab's node has is left
	void unk207( CModelDoc *pTarget, int nMode );
	// AMNOTE: The parent for nodes added without one: the only node of a type all of them can go under, lists first; NULL when
	// there is none, or more than one of each such type. The nodes can be in another document. Changes nothing
	CModelDocNode *unk208( CModelDocNode *const *ppNodes, int nCount );
	// AMNOTE: Closes the open undo step, which is taken out again when nothing was recorded in it; what the menus call after
	// a wizard ran
	void unk209();

public:
	// AMNOTE: The document modified event is posted to it too, while m_unk003 is not above 0
	void *m_unk001;
	uint8 m_unk002[72];
	int m_unk003;
	uint8 m_unk004[852];
	int m_unk005;
	bool m_bModified;
	CModelDocNode *m_pRoot;
	CUndoHistory *m_pUndoHistory;
	// AMNOTE: m_pUndoHistory's partner
	CUndoHistory *m_pRedoHistory;
	bool m_unk101;
	void *m_unk102;
	// AMNOTE: The document sub type; a node type is allowed in a document by CModelDocNodeType::m_unk1024[m_unk103]
	int8 m_unk103;
	// AMNOTE: Flags: 1 read-only, 2 no undo history of its own, 8 the nodes are not editable
	int m_unk104;
	void *m_unk105;
	// AMNOTE: A child document's parent; a child document opens its undo steps in its top parent's history
	CModelDoc *m_pParent;
	uint64 m_unk201;
	// AMNOTE: The prefabs the document and its prefabs show, in the top parent document only
	CUtlVector< ModelDocPrefabUnk_t * > m_unk202;
	// The time of the file when it was loaded
	int64 m_nFileTime;
	uint8 m_unk301[24];
};

#endif // MODELDOC_H
