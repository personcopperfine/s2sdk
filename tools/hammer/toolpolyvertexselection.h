//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's vertex selection tool, which selects and edits the vertices of mesh nodes
//
//===========================================================================//

#ifndef TOOLPOLYVERTEXSELECTION_H
#define TOOLPOLYVERTEXSELECTION_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemeshselectiontool.h"
#include "mapdoclib/selectionset.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: The vertex selection tool: it picks the vertices of mesh nodes for CBaseMeshSelectionTool, drags a selected
// vertex directly, and its commands merge, connect, bevel and snap the selected vertices
class CToolPolyVertexSelection : public CBaseMeshSelectionTool
{
public:
	virtual ~CToolPolyVertexSelection();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: The base work, then takes the document's CPolyVertexSelectionSet into m_unk054 and m_unk0414 and creates
	// the panel m_unk055
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Destroys the panel and the gizmo helper
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: Puts the panel into a new layout of pParent, fills it from m_unk056, m_unk057 and unk141 and shows it
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Takes the panel out of its parent and hides it
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: The size-all cursor while a Select press can drag the hovered vertex or drags it, else the cursor of the
	// selection change m_unk042 makes
	virtual QCursor *unk0143( CMapView *pView ) override;
	// AMNOTE: Updates the hover and selects the component under the pointer for a right-click menu, keeping the
	// selection when that component is already selected; the face and edge tools use the same function
	virtual void unk0144( CMapView *pView ) override;
	// AMNOTE: Adds the vertex tool's entries to a view's right-click menu
	virtual void unk0145( CMapView *pView, void *pEntries ) override;
	// AMNOTE: Returns m_unk052; the edge tool uses the same function
	virtual bool unk141() override;
	// AMNOTE: Clears m_unk053 and the hovered mesh, then redraws; the edge tool uses the same function
	virtual void unk142() override;
	// AMNOTE: Clears the hover when m_unk053 is no longer a valid vertex
	virtual void unk143() override;
	// AMNOTE: Picks the vertex within m_unk051 pixels of pPos into m_unk053 and its mesh into m_unk0415
	virtual void unk144( int nMode, CMapView *pView, const Vector2D *pPos, int nUnk ) override;
	virtual bool unk145( int nMode, CMapView *pView, const Vector2D *pPos, bool bUnk ) override;
	virtual bool unk146( int nMode, void *pLasso, bool bUnk, bool bUnk2, bool bUnk3 ) override;
	virtual bool unk147() override { return true; }
	virtual void unk148( CUtlVector< CMapMesh * > *pMeshes ) override;
	// AMNOTE: A vertex is hovered, m_unk042 is 1 (replace) and the hovered vertex is selected
	virtual bool unk149() override;
	// AMNOTE: The world position of the hovered vertex when unk149 is true, else zero
	virtual void unk1410( CMapView *pView, const Vector2D *pPos, Vector *pPosition ) override;
	// AMNOTE: Per mesh extends or extrudes the selected vertices by 0, keeps the meshes and the new faces in m_unk058
	// and m_unk059, and selects the new vertices
	virtual void unk1411() override;
	// AMNOTE: Gives the new faces of the extruding drag new texture parameters
	virtual void unk1412() override;
	// AMNOTE: Empties m_unk058 and m_unk059
	virtual void unk1413() override;
	// AMNOTE: "Vertices"
	virtual const char *unk1414() override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the base's lasso and the selected and the hovered vertices
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: The pick radius in pixels of unk144 and unk145, 8
	int m_unk051;
	// AMNOTE: The selection bounds are shown, returned by unk141; ToggleShowBounds flips it and the panel's "Display
	// Selection Bounds" check box shows it
	bool m_unk052;
	// AMNOTE: The vertex under the pointer, a CMeshVertex: the mesh at +0 (NULL without one) and the vertex handle at +8
	uint64 m_unk053[3];
	// AMNOTE: The document's vertex selection set
	CPolyVertexSelectionSet *m_unk054;
	// AMNOTE: The panel, a CQToolVertexSelectionUI
	QWidget *m_unk055;
	// AMNOTE: The distance the Merge command takes, the panel's "Range:" combo box
	MergeRange_t m_unk056;
	// AMNOTE: The distance of MERGE_RANGE_UNK2, 0.1 at first; the panel's "Distance:" spin box
	float m_unk057;
	// AMNOTE: The meshes of the extruding drag
	CUtlVector< CMapMesh * > m_unk058;
	// AMNOTE: A CUtlVector with one entry per mesh of m_unk058: a CUtlVector of the new faces
	uint64 m_unk059[3];
};

#endif // TOOLPOLYVERTEXSELECTION_H
