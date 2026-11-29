//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's vertex normal paint tool, which bends the vertex normals of meshes with a round brush
//
//===========================================================================//

#ifndef TOOLVERTEXNORMALPAINT_H
#define TOOLVERTEXNORMALPAINT_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapmesh.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: Placeholder name; a mesh of CToolVertexNormalPaint's cache: the mesh, its vertices and the normals the stroke
// started from. Built for each mesh the brush box touches and dropped when the brush moves away
struct VertexNormalPaintMeshUnk_t
{
	CMapMesh *m_unk001;
	// AMNOTE: The vertex positions in the mesh's space, and in world space
	CUtlVector< Vector > m_unk002;
	CUtlVector< Vector > m_unk003;
	// AMNOTE: Three CUtlVectors the poly mesh fills with m_unk002 (the triangles and the original normals among them);
	// their element types are not read
	uint8 m_unk004[24];
	uint8 m_unk005[24];
	uint8 m_unk006[24];
	// AMNOTE: A CUtlVector of one CUtlVector per vertex
	uint8 m_unk007[24];
	// AMNOTE: A CUtlVector
	uint8 m_unk008[24];
	// AMNOTE: The mesh overlaps the brush box
	bool m_unk009;
};

// AMNOTE: Placeholder name; a vertex of the brush preview: the position, the normal it would get and its weight
struct VertexNormalPaintPreviewUnk_t
{
	Vector m_unk001;
	Vector m_unk002;
	float m_unk003;
};

// AMNOTE: The vertex normal paint tool: while painting, every hover moves the normals of the vertices under the brush
// toward the average normal under it (or a frozen normal, or back to their original normals while erasing); a middle
// drag sets the radius. Hammer creates it only for the "Generic Internal" game feature set with
// VertexNormalPaintEnabled
class CToolVertexNormalPaint : public CBaseTool
{
public:
	virtual ~CToolVertexNormalPaint();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Ends the stroke and drops the cache; the same body as unk0115 and the end stage of Paint
	virtual void unk0113() override;
	virtual void unk0115() override;
	// AMNOTE: Places the brush at the first hit (or where the cursor ray crosses the brush plane) and paints there
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the brush, the preview and the debug triangles
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: The brush centre and the normal it paints toward, world space
	Vector m_unk021;
	Vector m_unk022;
	// AMNOTE: The radius (hammer_vertex_normal_paint_initial_brush_radius at creation, 1 to
	// hammer_vertex_normal_paint_brush_size_max), the radius when the scale drag began, the strength
	// (hammer_vertex_normal_paint_initial_strength)
	float m_unk023;
	float m_unk024;
	float m_unk025;
	// AMNOTE: A stroke runs; the erase modifier is held; the freeze modifier is held (m_unk022 is kept)
	bool m_unk026;
	bool m_unk027;
	bool m_unk028;
	// AMNOTE: The cursor position when the scale drag began
	Vector2D m_unk029;
	// AMNOTE: The screen length of one world unit at the brush centre
	float m_unk0210;
	// AMNOTE: The meshes the stroke recorded for undo
	CUtlVector< CMapMesh * > m_unk0211;
	// AMNOTE: The mesh cache
	CUtlVector< VertexNormalPaintMeshUnk_t > m_unk0212;
	// AMNOTE: The preview
	CUtlVector< VertexNormalPaintPreviewUnk_t > m_unk0213;
	// AMNOTE: The debug triangles, three corners each, filled with hammer_vertex_normal_paint_debug_triangulation
	CUtlVector< Vector > m_unk0214;
};

#endif // TOOLVERTEXNORMALPAINT_H
