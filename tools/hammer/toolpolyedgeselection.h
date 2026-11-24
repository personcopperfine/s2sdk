//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's edge selection tool, which selects and edits the edges of mesh nodes
//
//===========================================================================//

#ifndef TOOLPOLYEDGESELECTION_H
#define TOOLPOLYEDGESELECTION_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemeshselectiontool.h"
#include "mapdoclib/selectionset.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: The edge selection tool: it picks the edges of mesh nodes for CBaseMeshSelectionTool, and its commands
// extrude, extend, bevel, bridge, merge, split, connect, dissolve, collapse, smooth and snap the selected edges
class CToolPolyEdgeSelection : public CBaseMeshSelectionTool
{
public:
	virtual ~CToolPolyEdgeSelection();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: The base work, then takes the document's CPolyEdgeSelectionSet into m_unk056 and m_unk0414 and creates the
	// panel m_unk057
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Destroys the panel and the gizmo helper
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: Puts the panel into a new layout of pParent and shows it
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Takes the panel out of its parent and hides it
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: The base work only
	virtual void unk0115() override;
	// AMNOTE: The cursor of the selection change m_unk042 makes; the face tool uses the same function
	virtual QCursor *unk0143( CMapView *pView ) override;
	// AMNOTE: Updates the hover and selects the component under the pointer for a right-click menu, keeping the
	// selection when that component is already selected; the face and vertex tools use the same function
	virtual void unk0144( CMapView *pView ) override;
	// AMNOTE: Adds the edge tool's entries to a view's right-click menu
	virtual void unk0145( CMapView *pView, void *pEntries ) override;
	// AMNOTE: Returns m_unk052; the vertex tool uses the same function
	virtual bool unk141() override;
	// AMNOTE: Clears m_unk053 and the hovered mesh, then redraws; the vertex tool uses the same function
	virtual void unk142() override;
	// AMNOTE: Clears the hover when m_unk053 is no longer a valid edge
	virtual void unk143() override;
	// AMNOTE: Picks the edge within m_unk051 pixels of pPos into m_unk053 and its mesh into m_unk0415
	virtual void unk144( int nMode, CMapView *pView, const Vector2D *pPos, int nUnk ) override;
	virtual bool unk145( int nMode, CMapView *pView, const Vector2D *pPos, bool bUnk ) override;
	virtual bool unk146( int nMode, void *pLasso, bool bUnk, bool bUnk2, bool bUnk3 ) override;
	virtual bool unk147() override { return true; }
	virtual void unk148( CUtlVector< CMapMesh * > *pMeshes ) override;
	// AMNOTE: Per mesh extends the selected edges by 0 when all of them are open, else extrudes them by 0 into a strip a
	// quarter of the grid size wide; keeps the meshes, the new faces and the faces they continue in m_unk058 to m_unk0510,
	// and selects the new edges
	virtual void unk1411() override;
	// AMNOTE: After each move of the extruding drag, wraps the texture of the faces they continue onto the new faces of
	// a mesh, or gives them new texture parameters when the two lists differ in length
	virtual void unk1412() override;
	// AMNOTE: Empties m_unk058 to m_unk0510
	virtual void unk1413() override;
	// AMNOTE: "Edges"
	virtual const char *unk1414() override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the base's lasso and the selected and the hovered edges, with their lengths when the editor option
	// to preview edge lengths is on
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: The pick radius in pixels of unk144 and unk145, 8
	int m_unk051;
	// AMNOTE: The selection bounds are shown, returned by unk141; ToggleShowBounds flips it and the panel's "Display
	// Selection Bounds" check box shows it
	bool m_unk052;
	// AMNOTE: The edge under the pointer, a CMeshEdge: the mesh at +0 (NULL without one) and the edge handle at +8
	uint64 m_unk053[3];
	// AMNOTE: How ExtrudeAlongEdges places the profile, the panel's "Profile Origin:": 0 "Absolute", 1 "Object Local"
	int m_unk054;
	// AMNOTE: ExtrudeAlongEdges deletes the profile meshes, the panel's "Delete Profile Object" check box
	bool m_unk055;
	// AMNOTE: The document's edge selection set
	CPolyEdgeSelectionSet *m_unk056;
	// AMNOTE: The panel, a CQToolEdgeSelectionUI
	QWidget *m_unk057;
	// AMNOTE: The meshes of the extruding drag
	CUtlVector< CMapMesh * > m_unk058;
	// AMNOTE: m_unk059 and m_unk0510 are CUtlVectors with one entry per mesh of m_unk058: a CUtlVector of the new faces,
	// and one of the faces each of them continues (filled when the edges were extended)
	uint64 m_unk059[3];
	uint64 m_unk0510[3];
};

#endif // TOOLPOLYEDGESELECTION_H
