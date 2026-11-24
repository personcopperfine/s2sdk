//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's project mesh tool, which moves the vertices of the selected meshes along a direction until they
// hit the world
//
//===========================================================================//

#ifndef TOOLMESHPROJECTION_H
#define TOOLMESHPROJECTION_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "toolutils2/undohistory.h"
#include "mathlib/vector.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapMesh;
class CToolMeshProjection;

// AMNOTE: The direction each vertex is traced along; the panel's "Direction:" combo box
enum ProjectionDirectionMode_t
{
	// AMNOTE: The active view's forward vector, CToolMeshProjection::m_unk023
	VIEW_DIRECTION = 0,
	// AMNOTE: The reverse of each vertex's surface normal
	SURFACE_NORMAL,
	// AMNOTE: The reverse of the work plane's normal
	WORLD_DOWN,
	// AMNOTE: The mesh node's own -Z axis
	OBJECT_DOWN,
};

// AMNOTE: Placeholder name
// AMNOTE: The projection settings, passed whole to each projection; the panel writes each field under its own undo
// operation and projects again
struct MeshProjectionParamsUnk_t
{
	ProjectionDirectionMode_t m_unk001;
	// AMNOTE: "Surface Offset": the final position moves back along the direction by this
	float m_unk002;
	// AMNOTE: "Normal Offset": the final position moves along the hit surface's normal by this
	float m_unk003;
	// AMNOTE: "Start Offset": each trace starts this far back along the direction
	float m_unk004;
	// AMNOTE: "Max Distance": the farthest a vertex moves; 10000 in a new tool
	float m_unk005;
	// AMNOTE: "Hit Backfaces": the traces hit back faces too
	bool m_unk006;
};

// AMNOTE: The undoable state of a CToolMeshProjection: the settings and what it projects
class CToolMeshProjectionState : public CBaseUndoable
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
	virtual ~CToolMeshProjectionState();

public:
	// AMNOTE: The tool the state belongs to, NULL in a snapshot; restoring a snapshot into it copies m_unk121, m_unk122
	// and m_unk124, projects again and refreshes the panel
	CToolMeshProjection *m_pTool;
	MeshProjectionParamsUnk_t m_unk121;
	// AMNOTE: The meshes to project, taken from the active selection set when the tool is enabled while this is empty;
	// emptied when the tool becomes active and when it is left
	CUtlVector< CMapMesh * > m_unk122;
	// AMNOTE: A CUtlVector with one entry per mesh of m_unk122, a CUtlVector of its faces: all of them for an object
	// selection, the selected ones for a face selection. Restoring a snapshot leaves it as it is
	uint64 m_unk123[3];
	// AMNOTE: A CUtlVector with one entry per mesh of m_unk122, a CUtlVector of its vertices, for a vertex selection or
	// the vertices of an edge selection
	uint64 m_unk124[3];
};

// AMNOTE: The project mesh tool: entering it projects the selection at once, from a snapshot of each mesh taken then;
// every later projection starts again from that snapshot
class CToolMeshProjection : public CBaseTool
{
public:
	virtual ~CToolMeshProjection();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: True with a selection holding a mesh, or a face, edge or vertex selection that is not empty; else logs
	// "Mesh Project: Selection must contain at least one mesh or mesh component."
	virtual bool unk014() override;
	// AMNOTE: Builds the panel, a CQToolMeshProjectionUI, into m_unk024 and fills it from m_unk022.m_unk121
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Forgets the panel
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Reads the view direction into m_unk023, takes the selection, snapshots and projects (Begin), and listens for
	// events
	virtual void unk0113() override;
	// AMNOTE: Unless forced, opens the undo operation "Activate Projection Tool", records the tool manager's state and
	// empties m_unk022.m_unk122 and m_unk022.m_unk124
	virtual void unk0114( int nUnk ) override;
	// AMNOTE: Stops listening and frees the work entries, leaving the meshes as they are
	virtual void unk0115() override;
	// AMNOTE: Unless forced, opens the undo operation "Drop Projection Tool", records the tool manager's state and
	// m_unk022, and empties m_unk022.m_unk122 and m_unk022.m_unk124
	virtual void unk0116( int nUnk ) override;
	// AMNOTE: Switches to the selection tool of the current select mode, keeping the projected meshes, as the command
	// Finish does
	virtual void unk0126() override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolMeshProjection >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The live state, the one undo records
	CToolMeshProjectionState m_unk022;
	// AMNOTE: The active view's forward vector, read when the tool is enabled and by UpdateProjection; (0, 0, -1)
	// without a view
	Vector m_unk023;
	// AMNOTE: The tool's panel, a CQToolMeshProjectionUI ("Project Mesh")
	QWidget *m_unk024;
	// AMNOTE: One work entry of 0x3578 bytes per mesh: the mesh, a snapshot of its polymesh taken when the tool was
	// enabled, its faces (+0x3548) and its vertices (+0x3560)
	CUtlVector< void * > m_unk025;
};

#endif // TOOLMESHPROJECTION_H
