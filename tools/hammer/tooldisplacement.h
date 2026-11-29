//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's displacement tool, which sculpts the vertices of a mesh with a round brush
//
//===========================================================================//

#ifndef TOOLDISPLACEMENT_H
#define TOOLDISPLACEMENT_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapdoc.h"
#include "mapdoclib/mapmesh.h"
#include "mapdoclib/selectionset.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: Placeholder name; the settings of one brush mode of CToolMeshDisplacement, which its panel edits
struct DisplacementModeUnk_t
{
	// AMNOTE: The radius (4 to the largest map coordinate), the strength (0.01 to 1) and the offset (0 to 1, times the
	// radius: the plane offset of Clay, the amount of Pinch and Inflate)
	float m_unk001;
	float m_unk002;
	float m_unk003;
	// AMNOTE: The falloff curve: in weight, out weight, in slope, out slope (each 0 to 1), and the preset the panel
	// picked them from
	float m_unk004;
	float m_unk005;
	float m_unk006;
	float m_unk007;
	int m_unk008;
	// AMNOTE: The normal mode: 0 the average normal under the brush, 1 the screen, 2 the normal where the stroke began,
	// 3 to 5 the X, Y or Z axis. Saved to the editor config per mode
	int m_unk009;
	// AMNOTE: "Update Plane": Flatten measures the plane again on every dab
	bool m_unk0010;
	// AMNOTE: "Save Radius": the mode keeps its own radius when it is switched to
	bool m_unk0011;
	// AMNOTE: "Exclude Backfaces": the dab is given the view direction and leaves vertices facing away
	bool m_unk0012;
	// AMNOTE: The strength is scaled by the square of the pen pressure
	bool m_unk0013;
};

// AMNOTE: Placeholder name; a 16-byte vertex entry of DisplacementBrushUnk_t::m_unk0010
struct DisplacementBrushVertexUnk_t
{
	uint64 m_unk001[2];
};

// AMNOTE: Placeholder name; the brush of CToolMeshDisplacement, which applies the dabs of a stroke to one mesh and
// records it for undo. An operation runs from the first dab after m_unk003 is set until the finish, which adapts the
// faces to the moved vertices and resets the brush
struct DisplacementBrushUnk_t
{
	// AMNOTE: The session's document, which the operation records into
	CMapDoc *m_unk001;
	// AMNOTE: The mesh of the running operation, NULL before its first dab
	CMapMesh *m_unk002;
	// AMNOTE: An operation was started and its first dab not applied yet; that dab opens the undo operation
	bool m_unk003;
	// AMNOTE: 1 while an operation runs
	int m_unk004;
	// AMNOTE: The centre of the last dab; a dab is split into sub-dabs along the way from it
	Vector m_unk005;
	// AMNOTE: The plane height the flatten ops measured
	float m_unk006;
	// AMNOTE: The falloff table, 0 at the edge to 1 at the centre
	float m_unk007[512];
	uint8 m_unk008[8];
	// AMNOTE: The original vertex positions of the operation and its lookups
	uint8 m_unk009[1472];
	// AMNOTE: The vertices the operation moved
	CUtlVector< DisplacementBrushVertexUnk_t > m_unk0010;
};

// AMNOTE: Incomplete class, the ring and the cursors are not typed. The displacement tool: a left drag in a 3D view
// applies the current brush mode's dabs to the mesh under the cursor, a middle drag sets the radius and the strength,
// and the held modifiers turn any mode into smoothing, erasing or its reverse
class CToolMeshDisplacement : public CBaseTool
{
public:
	// AMNOTE: The brush modes, the values of the Mode commands
	enum BrushMode_t
	{
		BRUSH_MODE_PUSHPULL = 0,
		BRUSH_MODE_FLATTEN,
		BRUSH_MODE_MOVE,
		BRUSH_MODE_CLAY,
		BRUSH_MODE_SMOOTH,
		BRUSH_MODE_ERASE,
		BRUSH_MODE_PINCH,
		BRUSH_MODE_INFLATE,
	};

	virtual ~CToolMeshDisplacement();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Also points the brush at the session's document
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Puts the panel, a CQToolMeshDisplacementUI, into pParent
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Forgets the panel when pWidget is its parent
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Makes the selected objects filter set from the selection and loads each mode's saved normal mode
	virtual void unk0113() override;
	// AMNOTE: Frees the filter set and clears the three face handles
	virtual void unk0115() override;
	// AMNOTE: In a 3D view, while no stroke and no radius drag runs, moves the brush to the surface under vecPos
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;
	// AMNOTE: One of the fourteen cursors, by the op of the running stroke or the op the mode and the modifiers give
	virtual QCursor *unk0143( CMapView *pView ) override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the brush ring at the hit and the filter set's highlight
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: The brush mode
	BrushMode_t m_unk021;
	// AMNOTE: The op of the running stroke, 0 while none runs: 1 raise, 2 lower, 3 smooth, 4 erase, 5 to 7 flatten (both
	// ways, raise only, lower only), 8 and 9 clay, 10 and 11 move, 12 and 13 pinch, 14 inflate
	int m_unk022;
	// AMNOTE: The radius drag: 0 none, 1 running, 2 running with the smooth modifier held
	int m_unk023;
	// AMNOTE: "Flatten mode": 0 center, 1 raise, 2 lower
	int m_unk024;
	// AMNOTE: "Smooth amount", 0.01 to 1
	float m_unk025;
	// AMNOTE: m_unk0216 replaces the normal mode
	bool m_unk026;
	// AMNOTE: The settings of each mode, by BrushMode_t
	DisplacementModeUnk_t m_unk027[8];
	// AMNOTE: Zeroed by the constructor
	bool m_unk028;
	// AMNOTE: The cursor position when the radius drag began and at its last step
	Vector2D m_unk029;
	Vector2D m_unk0210;
	// AMNOTE: The stroke anchor, the brush centre, the hit under the cursor and the plane point, world space
	Vector m_unk0211;
	Vector m_unk0212;
	Vector m_unk0213;
	Vector m_unk0214;
	// AMNOTE: The normal at the anchor, the average normal under the brush, the picked normal and the normal the dab
	// moves along
	Vector m_unk0215;
	Vector m_unk0216;
	Vector m_unk0217;
	Vector m_unk0218;
	uint8 m_unk0219[12];
	DisplacementBrushUnk_t m_unk0220;
	uint8 m_unk0221[8];
	// AMNOTE: The face under the anchor, the face under the cursor (the one the dabs are applied to) and the face the
	// ring is projected onto
	CMeshFace m_unk0222;
	CMeshFace m_unk0223;
	CMeshFace m_unk0224;
	// AMNOTE: The tool's panel, a CQToolMeshDisplacementUI
	QWidget *m_unk0225;
	// AMNOTE: QCursor[14]
	void *m_unk0226[14];
	// AMNOTE: The number of points of the ring and the points
	int m_unk0227;
	Vector m_unk0228[128];
	// AMNOTE: "Apply Displacement To" is "Selected Objects": only meshes in m_unk0231 are traced
	bool m_unk0229;
	// AMNOTE: "Highlight Selected Objects"
	bool m_unk0230;
	// AMNOTE: The selected objects filter set, made while the tool is the active one
	CPolyFaceSelectionSet *m_unk0231;
};

#endif // TOOLDISPLACEMENT_H
