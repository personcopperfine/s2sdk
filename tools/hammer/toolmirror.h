//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's mirror tool, which makes a mirrored copy of the selected objects or faces across a plane
//
//===========================================================================//

#ifndef TOOLMIRROR_H
#define TOOLMIRROR_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "toolutils2/undohistory.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapNode;
class CToolMirror;

// AMNOTE: The undoable state of a CToolMirror: what it mirrors
class CToolMirrorState : public CBaseUndoable
{
public:
	// AMNOTE: unk001, unk002 and the destructor are the class's own; the others keep CBaseUndoable's default bodies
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
	virtual ~CToolMirrorState();

public:
	// AMNOTE: The tool the state belongs to, NULL in a snapshot; restoring a snapshot into it rebuilds the tool's preview
	CToolMirror *m_pTool;
	// AMNOTE: The nodes to mirror, taken from the active selection set when the tool becomes active: the selected objects,
	// or the meshes of a face selection
	CUtlVector< CMapNode * > m_unk121;
	// AMNOTE: A CUtlVector with one entry per mesh of m_unk121 for a face selection, a CUtlVector of its selected faces
	// (16-byte items); empty for an object selection, which makes the tool copy whole nodes
	uint64 m_unk122[3];
};

// AMNOTE: The mirror tool: the plane of CBaseToolPlane mirrors copies of the gathered nodes. The copies are put into the
// document when the preview is first built and mirrored again whenever the plane changes; applying keeps them as new
// nodes, or merges each one into its mesh for a face selection
class CToolMirror : public CBaseToolPlane
{
public:
	virtual ~CToolMirror();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Unless forced, opens the undo operation "Begin Mirror", records the tool manager's state and the tool, takes
	// the nodes from the active selection set and clears the selection
	virtual void unk0114( int nUnk ) override;
	// AMNOTE: Removes the copies from the document and resets the plane
	virtual void unk0115() override;
	// AMNOTE: Applies the mirror and returns to the selection tool, as the command Finish does
	virtual void unk0126() override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;
	// AMNOTE: Records m_unk033 and the plane state into the open undo operation
	virtual void unk021() override;
	// AMNOTE: Makes the copies if there are none and mirrors them across the plane, or removes them when no plane is set
	virtual void unk022() override;

	// IToolRenderCallbacks
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: A CUtlVector of 16-byte entries, one per copy, made from the copy when it is put into the document; each
	// mirror first restores its copy through it, and applying or removing the copies releases them
	uint64 m_unk031[3];
	// AMNOTE: The copies, one per entry of m_unk033.m_unk121, NULL where none was made
	CUtlVector< CMapNode * > m_unk032;
	// AMNOTE: The live state, the one undo records
	CToolMirrorState m_unk033;
};

#endif // TOOLMIRROR_H
