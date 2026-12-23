//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Undo history of the Workshop Tools documents
//
//===========================================================================//

#ifndef UNDOHISTORY_H
#define UNDOHISTORY_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/utlvector.h"
#include "tier0/utlstring.h"
#include "tier0/platform.h"

// AMNOTE: A document state the undo history records
abstract_class IUndoable
{
public:
	// AMNOTE: Returns a snapshot of this object
	virtual IUndoable *unk001() = 0;
	// AMNOTE: Restores this object from a snapshot
	virtual void unk002( IUndoable *pSource ) = 0;
	// AMNOTE: Destroys the object
	virtual void unk003() = 0;
	virtual void unk004() = 0;
	virtual void unk005() = 0;
	virtual void unk006( bool ) = 0;
	virtual void unk007() = 0;
	virtual bool unk008() = 0;
	virtual void *unk009() = 0;
	virtual void unk0010( void * ) = 0;
	virtual int unk0011() = 0;
	virtual void unk0012() = 0;
};

abstract_class IUndoListener
{
public:
	virtual void unk001( int ) = 0;
};

class CBaseUndoable : public IUndoable
{
public:
	virtual ~CBaseUndoable() = 0;
};

class CUndoHistory;

abstract_class IUndoDoc
{
public:
	// AMNOTE: Removes the node pUndoable from the document
	virtual void unk001( IUndoable *pUndoable ) = 0;
	// AMNOTE: Adds the node pUndoable back under pParent at nIndex among its children; CMapDoc puts it under no node when
	// pParent is NULL, CModelDoc under its root node
	virtual void unk002( IUndoable *pUndoable, IUndoable *pParent, int nIndex ) = 0;
	// AMNOTE: Called on an undo or redo with the history the step moves to; CMapDoc records its selection into it
	virtual void unk003( CUndoHistory *pHistory ) = 0;
};

// AMNOTE: Placeholder name; a step of an undo history (the label the Edit menu shows and the undoables it records)
struct UndoGroup_t
{
	// AMNOTE: Pointers to the recorded entries (0x50-byte objects)
	CUtlVector< void * > m_unk001;
	CUndoHistory *m_unk002;
	// AMNOTE: Taken from a global counter when the step is created
	int m_nSerial;
	char m_szName[128];
	bool m_unk101;
	bool m_unk102;
	CUtlString m_unk103;
	// AMNOTE: 16 bytes, likely a KeyValues3
	uint8 m_unk104[16];
};

// AMNOTE: Incomplete class, only the step list and the partner history are known
class CUndoHistory
{
public:
	virtual ~CUndoHistory() = 0;
	// AMNOTE: Records pUndoable as deleted in the last step, opening an unnamed step when there is none; undoing the step
	// puts it back. Returns 0 when nothing is recorded, 1 when recorded, 2 when the step already records it as deleted
	virtual int unk101( IUndoable *pUndoable ) = 0;
	// AMNOTE: Undoes the last step and moves it to m_pPartner; on a redo history (the partner of an undo history) this redoes
	virtual void Undo() = 0;
	// AMNOTE: A step can be undone
	virtual bool HasEntries() = 0;

	// AMNOTE: Placeholder name; appends a step labelled pszLabel (up to 127 characters) and empties the redo history.
	// Nothing closes a step: the next one ends it. Returns false, and does nothing, while m_bBeginningStep is set or
	// m_nScopeDepth is not 0, and true also when the history records nothing. The editors pass no merge data
	bool BeginStep( const char *pszLabel, void *pMergeData = NULL );
	// AMNOTE: Placeholder name; stores a copy of pUndoable in the last step, opening an unnamed step when there is none;
	// undoing the step restores it. Call it before changing pUndoable
	void KeepState( IUndoable *pUndoable );

public:
	CUtlVector< UndoGroup_t * > m_unk001;
	uint8 m_unk002[88];
	// AMNOTE: The document whose IUndoDoc methods the history calls; NULL until the owner sets it
	IUndoDoc *m_pDoc;
	// AMNOTE: The history that receives the undone steps (the redo history of the undo history and back)
	CUndoHistory *m_pPartner;
	uint8 m_unk101[9];
	// AMNOTE: Set while a step is being opened; no other one is opened meanwhile
	bool m_bBeginningStep;
	// AMNOTE: While above 0 no new step is opened
	int m_nScopeDepth;
	uint8 m_unk201[1048];
};

#endif // UNDOHISTORY_H
