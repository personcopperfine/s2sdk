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
	uint8 m_unk201[32];
	// The time of the file when it was loaded
	int64 m_nFileTime;
	uint8 m_unk301[24];
};

#endif // MODELDOC_H
