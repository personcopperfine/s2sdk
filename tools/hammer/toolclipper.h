//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's clipping tool, which cuts the selected meshes, faces or edges with a plane
//
//===========================================================================//

#ifndef TOOLCLIPPER_H
#define TOOLCLIPPER_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "toolutils2/undohistory.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapMesh;
class CToolClipper;

// AMNOTE: Placeholder name
// AMNOTE: A mesh node the clipper cuts, with the faces or the edges of it that were selected
struct ClipNodeUnk_t
{
	CMapMesh *m_unk001;
	// AMNOTE: A CUtlVector of the node's selected faces (16-byte items), filled when the clip kind is 1
	uint64 m_unk002[3];
	// AMNOTE: A CUtlVector of the node's selected edges (16-byte items), filled when the clip kind is 2
	uint64 m_unk003[3];
};

// AMNOTE: Placeholder name
// AMNOTE: The preview of the cut of one ClipNodeUnk_t: new mesh nodes that are not in the document until the cut is
// applied
struct ClipResultUnk_t
{
	// AMNOTE: The part in front of the plane, for clip kinds 1 and 2 the cut copy of the node; NULL when it was not made
	CMapMesh *m_unk001;
	// AMNOTE: The part behind the plane, made only for clip kind 0
	CMapMesh *m_unk002;
	// AMNOTE: m_unk003 to m_unk006 are CUtlVectors of 16-byte items: the new cap faces of m_unk001 and of m_unk002, and
	// the new edges of a kind 2 cut
	uint64 m_unk003[3];
	uint64 m_unk004[3];
	uint64 m_unk005[3];
	uint64 m_unk006[3];
};

// AMNOTE: The undoable state of a CToolClipper: what it cuts and how
class CToolClipperState : public CBaseUndoable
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
	virtual ~CToolClipperState();

public:
	// AMNOTE: The tool the state belongs to, NULL in a snapshot; restoring a snapshot into it rebuilds the tool's preview
	CToolClipper *m_pTool;
	// AMNOTE: The nodes to cut, gathered from the active selection set when the tool becomes active and after each cut
	CUtlVector< ClipNodeUnk_t > m_unk121;
	// AMNOTE: Which side a cut of kind 0 or 1 keeps: 0 the front, 1 the back, 2 both; the panel's "Keep Mode" buttons
	int m_unk122;
	// AMNOTE: The clip kind, what the selection held: -1 nothing, 0 objects, 1 faces, 2 edges
	int m_unk123;
	// AMNOTE: A cut of kind 0 or 1 closes the cut with new faces; the panel's "Cap new surfaces" check box
	bool m_unk124;
};

// AMNOTE: The clipping tool: the plane of CBaseToolPlane cuts the gathered nodes. The preview is rebuilt whenever the
// plane or an option changes, and applying the cut puts the preview's nodes into the document in place of the gathered
// ones
class CToolClipper : public CBaseToolPlane
{
public:
	virtual ~CToolClipper();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Builds the panel into pParent and enables its options for clip kinds 0 and 1 only
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Forgets the panel
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Enables the panel's options for clip kinds 0 and 1 only
	virtual void unk0113() override;
	// AMNOTE: Unless forced, opens the undo operation "Begin Clipping", records the tool manager's state and the tool,
	// gathers the nodes from the active selection set, clears the selection and records each gathered node
	virtual void unk0114( int nUnk ) override;
	// AMNOTE: Unless forced, opens the undo operation "End Clipping", records the tool manager's state and the tool, sets
	// flag 8 of the gathered nodes in the document again (building a preview clears it), forgets them and drops the
	// preview
	virtual void unk0116( int nUnk ) override;
	// AMNOTE: Checks the panel's next keep mode button for clip kinds 0 and 1, as the command CycleClipMode does
	virtual void unk0117() override;
	// AMNOTE: Applies the cut and returns to the selection tool, as the command FinishClip does
	virtual void unk0126() override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;
	// AMNOTE: Records m_unk031 and the plane state into the open undo operation
	virtual void unk021() override;
	// AMNOTE: Rebuilds the preview from the plane, or drops it when no plane is set, and updates the panel
	virtual void unk022() override;

	// IToolRenderCallbacks
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: The live state, the one undo records
	CToolClipperState m_unk031;
	// AMNOTE: The preview, one entry per entry of m_unk031.m_unk121
	CUtlVector< ClipResultUnk_t > m_unk032;
	// AMNOTE: The tool's panel, a CQToolClipperUI: the keep mode buttons and the "Cap new surfaces" check box write
	// m_unk031
	QWidget *m_unk033;
};

#endif // TOOLCLIPPER_H
