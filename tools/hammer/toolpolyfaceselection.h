//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's face selection tool, which selects and edits the faces of mesh nodes
//
//===========================================================================//

#ifndef TOOLPOLYFACESELECTION_H
#define TOOLPOLYFACESELECTION_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basemeshselectiontool.h"
#include "mapdoclib/selectionset.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: A texture algorithm the polygon mesh's texture initialisation (hammer!0x1808DE060) applies to each listed face:
// slot 0 gets the face's texture shift and scale and changes them
abstract_class IPolyMeshTextureAlgorithmAxes
{
public:
	virtual void unk001( void *, void *, void *, int, int, int, Vector2D *pShift, const Vector2D *pScale ) = 0;
};

// AMNOTE: The algorithm of the face tool's NudgeTexture commands: slot 0 adds m_unk001 / scale to the shift, so the texture
// moves by a world distance whatever the face's scale. The command builds it on the stack and hands it per mesh to
// hammer!0x1809B4B00 with the face list, the edited UV set and the identity matrix
class CShiftTexturesByWorldDistanceAlgorithm : public IPolyMeshTextureAlgorithmAxes
{
public:
	virtual void unk001( void *, void *, void *, int, int, int, Vector2D *pShift, const Vector2D *pScale ) override;

public:
	// AMNOTE: The distance in world units along the texture's U and V axes
	Vector2D m_unk001;
};

// AMNOTE: Incomplete class, the lifted tile properties and the lists of an extruding drag are not declared in detail.
// The face selection tool: it picks the faces of mesh nodes for CBaseMeshSelectionTool, and its commands extrude,
// slice, bevel, bridge and texture the selected faces
class CToolPolyFaceSelection : public CBaseMeshSelectionTool
{
public:
	virtual ~CToolPolyFaceSelection();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: The base work, then takes the document's CPolyFaceSelectionSet into m_unk0516 and m_unk0414 and creates the
	// panel m_unk0515
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Destroys the panel and the gizmo helper
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: Puts the panel into pParent and fills it from the selection set
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Takes the panel out of the tool's container and hides it
	virtual void unk017( QWidget *pWidget ) override;
	virtual void unk0113() override;
	// AMNOTE: Resets the slice counts to 1 by 1 in the tool and the panel and clears m_unk054, then the base work
	virtual void unk0115() override;
	// AMNOTE: The cursor of the selection change m_unk042 makes
	virtual QCursor *unk0143( CMapView *pView ) override;
	// AMNOTE: Updates the hover and selects the face under the pointer for a right-click menu, keeping the selection when
	// that face is already selected
	virtual void unk0144( CMapView *pView ) override;
	// AMNOTE: Adds the face tool's entries to a view's right-click menu
	virtual void unk0145( CMapView *pView, void *pEntries ) override;
	// AMNOTE: The selection bounds are shown when both of their editor options are on
	virtual bool unk141() override;
	virtual void unk142() override;
	virtual void unk143() override;
	virtual void unk144( int nMode, CMapView *pView, const Vector2D *pPos, int nUnk ) override;
	virtual bool unk145( int nMode, CMapView *pView, const Vector2D *pPos, bool bUnk ) override;
	virtual bool unk146( int nMode, void *pLasso, bool bUnk, bool bUnk2, bool bUnk3 ) override;
	virtual bool unk147() override { return true; }
	virtual void unk148( CUtlVector< CMapMesh * > *pMeshes ) override;
	// AMNOTE: Extrudes the selected faces by 0 on each mesh, keeps the new side faces and edges in m_unk0519 and
	// m_unk0520, and selects the extruded faces
	virtual void unk1411() override;
	// AMNOTE: Updates the side faces of the extruding drag after a move
	virtual void unk1412() override;
	// AMNOTE: Empties m_unk0518 and m_unk0519
	virtual void unk1413() override;
	// AMNOTE: "Faces"
	virtual const char *unk1414() override;
	// AMNOTE: Sets m_unk042 as the base does, then updates the face highlight of the selection
	virtual void unk1415() override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the base's lasso and the snapped reflect pivot, the selected and the hovered faces, and the quad slice
	// preview
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: The face under the pointer
	CMeshFace m_unk051;
	// AMNOTE: m_unk052 and m_unk053 are the columns and rows a QuadSlice cuts each face into, 1 at first and after each
	// slice; the panel's slice spin boxes write them
	int m_unk052;
	int m_unk053;
	// AMNOTE: The quad slice preview of m_unk052 by m_unk053 is drawn on the selected faces; cleared by QuadSlice and
	// when the tool is disabled
	bool m_unk054;
	// AMNOTE: Justify fits the bounds of all selected faces together; the texture widget's "Treat as one" check box
	bool m_unk055;
	// AMNOTE: m_unk056 to m_unk058 are the filters of SelectContiguousFiltered, the panel's Use Material, Use UV Island
	// and Use Normal check boxes; m_unk058 is on at first
	bool m_unk056;
	bool m_unk057;
	bool m_unk058;
	// AMNOTE: m_unk059 and m_unk0510 are the hotspot mapping scale, X and Y, 1 at first
	float m_unk059;
	float m_unk0510;
	// AMNOTE: The position the reflect pie caches, NULL without one
	Vector *m_unk0511;
	// AMNOTE: The snapped reflect pivot in the view widget's pixels
	Vector2D m_unk0512;
	// AMNOTE: The vertex position the reflect pie snapped its pivot to, and whether it did
	Vector *m_unk0513;
	bool m_unk0514;
	// AMNOTE: The panel, a CQToolFaceSelectionUI
	QWidget *m_unk0515;
	// AMNOTE: The document's face selection set
	CPolyFaceSelectionSet *m_unk0516;
	// AMNOTE: The tile properties TraceAndLiftMaterial lifts from a tile mesh and PaintMaterial gives to one: a
	// CUtlString, a 56-byte block at +0x10 and a CUtlVector at +0x48
	uint64 m_unk0517[12];
	// AMNOTE: The meshes of the extruding drag
	CUtlVector< CMapMesh * > m_unk0518;
	// AMNOTE: m_unk0519 and m_unk0520 are CUtlVectors with one entry per mesh of m_unk0518: a CUtlVector of the new side
	// faces, and one of the new edges
	uint64 m_unk0519[3];
	uint64 m_unk0520[3];
};

#endif // TOOLPOLYFACESELECTION_H
