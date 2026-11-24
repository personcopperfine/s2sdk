//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's nav mesh tool, which generates and previews the map's nav mesh, and its walkable seed tool
//
//===========================================================================//

#ifndef TOOLNAVMESHPOLYCLIP_H
#define TOOLNAVMESHPOLYCLIP_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "engine2/itoolservice.h"
#include "mapdoclib/mapentity.h"
#include "mapdoclib/mapnode.h"
#include "mathlib/vector.h"
#include "mathlib/vmatrix.h"
#include "tier0/utlstring.h"
#include "tier0/platform.h"

// AMNOTE: A listener of a CToolBlock (its m_unk0414), told of the block tool's box and of the meshes it builds
abstract_class IToolBlockListener
{
public:
	// AMNOTE: The box changed: vecMins and vecMaxs are the box in the frame of the plane it is drawn on, matPlane that
	// plane's transform to the world
	virtual void unk001( const Vector &vecMins, const Vector &vecMaxs, const VMatrix &matPlane ) = 0;
	// AMNOTE: The tool built pNode from the box
	virtual void unk002( CMapNode *pNode ) = 0;
};

// AMNOTE: The nav mesh tool, the selection tool of the Nav select mode. Its panel, a CQToolNavMeshPolyclipUI, holds the
// generation parameters; its commands generate the nav mesh from the map or load the compiled one into the map's
// CMapNavData node, reset the parameters, or switch to the walkable seed tool or to the block tool for a markup block.
// While it is the active one the document's nav editing flag is set and nav markup is shown
class CToolNavMeshPolyclip : public CBaseTool, public INavListener, public IToolBlockListener
{
public:
	virtual ~CToolNavMeshPolyclip();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Also attaches the render proxy to the document and creates the panel
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Also deletes the panel
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: True only when the engine's ToolService_001 is connected
	virtual bool unk014() override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Registers the tool's event bindings and its nav listener, saves the document's nav markup visibility in
	// m_unk022, shows nav markup, sets the document's nav editing flag, finds or creates the map's CMapNavData node and
	// copies its generation parameters (the game's defaults for a new node) into the panel
	virtual void unk0113() override;
	// AMNOTE: Releases the nav data's preview; unless a return tool is pending, restores the nav markup visibility from
	// m_unk022 and clears the nav editing flag; unregisters the nav listener and the event bindings
	virtual void unk0115() override;
	// AMNOTE: Restores the nav markup visibility from m_unk022 and clears the document's nav editing flag
	virtual void unk0118() override;
	// AMNOTE: Shows m_unk029 in the panel's status line while m_unk028 is set; when the panel's generation parameters
	// differ from the nav data node's, marks the session modified and writes them into the node
	virtual void unk0121() override;

	// INavListener
	// AMNOTE: Enables the panel's preview controls and sets two of its check boxes from the nav data
	virtual void unk001() override;

	// IToolBlockListener
	virtual void unk001( const Vector &vecMins, const Vector &vecMaxs, const VMatrix &matPlane ) override {}
	// AMNOTE: Puts the markup block pNode under m_unk025, creating that entity first (the game's NavMarkupEntity class)
	// when there is none or it was deleted; records both into the open undo operation
	virtual void unk002( CMapNode *pNode ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolNavMeshPolyclip >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The document's nav markup visibility when the tool became the active one
	bool m_unk022;
	// AMNOTE: m_unk023, m_unk024 and m_unk026 are set by the constructor (false, -1, empty) and freed by the destructor;
	// nothing else reads or writes them
	bool m_unk023;
	int m_unk024;
	// AMNOTE: The markup entity the blocks of the block tool are put under; cleared when the tool becomes or stops being
	// the active one, so each activation starts a new one
	CMapEntity *m_unk025;
	CUtlString m_unk026;
	// AMNOTE: The tool's panel, a CQToolNavMeshPolyclipUI. The generation parameters are read from its widgets
	QWidget *m_unk027;
	// AMNOTE: unk0121 shows m_unk029 in the panel's status line while it is set; only the constructor writes it
	bool m_unk028;
	CUtlString m_unk029;
	// AMNOTE: The handle of the map's CMapNavData node the generation, the load and unk0113 work on, -1 for none
	uint32 m_unk0210;
	// AMNOTE: The handle of the CMapNavData node the node lookup found last, -1 for none
	uint32 m_unk0211;
	// AMNOTE: The top of the document's instance edit scope stack at that lookup: the cached handle is used only while
	// it is unchanged, and no nav data is found or created while an edit scope is open
	void *m_unk0212;
	// AMNOTE: The panel's "Save Debug Stages" and "Save Recast Debug Stages" check boxes flip them; generation passes them on
	bool m_unk0213;
	bool m_unk0214;
};

// AMNOTE: The walkable seed tool. A click in the active view, when it is a 3D view, creates a point_nav_walkable with
// zero angles at the first hit under the pointer, or where the pointer's ray meets the work plane, rounded to the grid
// in the work plane's frame; it selects the entity and switches to the selection tool of the document's select mode.
// It has no member of its own
class CToolNavPlaceWalkable : public CBaseTool
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: The tool's cursor, from navplacewalkable_tool_cursor.png
	virtual QCursor *unk0143( CMapView *pView ) override;
};

#endif // TOOLNAVMESHPOLYCLIP_H
