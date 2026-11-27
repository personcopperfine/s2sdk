//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's fast texturing tool, which unwraps one island of selected faces into a rectangle of the material
//
//===========================================================================//

#ifndef TOOLFASTTEXTURE_H
#define TOOLFASTTEXTURE_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapmesh.h"
#include "toolutils2/undohistory.h"
#include "mathlib/vector2d.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CToolFastTexture;

// AMNOTE: How a CToolFastTexture maps the faces; the values are named after the commands that select them
enum FastTextureMappingMode_t
{
	FASTTEXTURE_MAPPING_UNWRAP_SQUARE = 0,
	FASTTEXTURE_MAPPING_UNWRAP_CONFORMING,
	// AMNOTE: The "Follow Quads" mapping
	FASTTEXTURE_MAPPING_UNWRAP_QUADS,
	// AMNOTE: Projects the faces on the active view's right and up axes, again each time it is selected
	FASTTEXTURE_MAPPING_PLANAR,
	// AMNOTE: Keeps the UVs the faces had when the tool became the active one
	FASTTEXTURE_MAPPING_USE_EXISTING,
};

// AMNOTE: Placeholder name; a handle of an element of a polygon mesh (a face, a vertex of a face): the element's id,
// whose low 22 bits are its index (0x3FFFFF for none), and the element table of the mesh
struct MeshElementHandleUnk_t
{
	uint32 m_unk001;
	void *m_unk002;
};

// AMNOTE: The undoable state of a CToolFastTexture: the faces, the material and every setting of the mapping
class CToolFastTextureState : public CBaseUndoable
{
public:
	// AMNOTE: unk001, unk002 and the destructor are the class's own; the others keep CBaseUndoable's default bodies
	virtual IUndoable *unk001() override;
	// AMNOTE: Copies pSource into the state; a state with a tool then reloads the material's rectangles when the material
	// changed, computes the mapping again when the mapping mode changed, and writes the UVs to the mesh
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
	virtual ~CToolFastTextureState();

public:
	// AMNOTE: The tool the state belongs to, NULL in a snapshot
	CToolFastTexture *m_pTool;
	// AMNOTE: The mesh whose faces are textured
	CMapMesh *m_unk121;
	// AMNOTE: The material path, the material browser's material when the tool became the active one; it is assigned to
	// the faces then
	CUtlString m_unk122;
	// AMNOTE: The material resource of m_unk122, NULL unless it is a vmat
	void *m_unk123;
	// AMNOTE: m_unk124 and m_unk125 are the corners of the rectangle the faces are mapped into, in UV; (0,0) and (1,1)
	// by default
	Vector2D m_unk124;
	Vector2D m_unk125;
	// AMNOTE: m_unk126 and m_unk127 are the inset of the rectangle in texels, x and y, 0 to 32
	int m_unk126;
	int m_unk127;
	// AMNOTE: m_unk128 flips the mapping horizontally, m_unk129 vertically
	bool m_unk128;
	bool m_unk129;
	FastTextureMappingMode_t m_unk1210;
	// AMNOTE: The axis the alignment edge is laid along: 0 U, 1 V
	int m_unk1211;
	// AMNOTE: The scale mode: 0 fit to the rectangle, 1 world scale, 2 tile U, 3 tile V; not read with
	// FASTTEXTURE_MAPPING_USE_EXISTING
	int m_unk1212;
	// AMNOTE: The tiling mode: 0 keep the aspect ratio, 1 repeat; read only when m_unk1212 is not 0
	int m_unk1213;
	// AMNOTE: The repeat count of the tiling, 1 by default
	float m_unk1214;
	// AMNOTE: The two entries of m_unk1217 the alignment edge runs between, -1 for none
	int m_unk1215[2];
	// AMNOTE: The faces
	CUtlVector< MeshElementHandleUnk_t > m_unk1216;
	// AMNOTE: The face vertices the UVs of m_unk1218 are written to, one UV each
	CUtlVector< MeshElementHandleUnk_t > m_unk1217;
	// AMNOTE: The UVs the mapping computed, before the rectangle, the inset, the flips and the scale apply
	CUtlVector< Vector2D > m_unk1218;
	// AMNOTE: The face vertices of the faces when the tool became the active one, and m_unk1220 the UVs they had then;
	// FASTTEXTURE_MAPPING_USE_EXISTING maps from them
	CUtlVector< MeshElementHandleUnk_t > m_unk1219;
	CUtlVector< Vector2D > m_unk1220;
};

// AMNOTE: Incomplete class, the snapshots, the material's rectangles and the visualisation modes are not typed. The fast
// texturing tool: entered from the face selection tool with one island of faces of one mesh selected, it assigns the
// material browser's material to the faces, maps them into a rectangle of the material and writes the UVs to the mesh
// on every change; its window shows the material and the rectangle
class CToolFastTexture : public CBaseTool
{
public:
	virtual ~CToolFastTexture();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: False, with a message, unless a map view is the active one and the face selection is one island of one
	// mesh with a boundary edge
	virtual bool unk014() override;
	// AMNOTE: Writes the UVs and opens the window
	virtual void unk0113() override;
	// AMNOTE: With nUnk 1 it only takes the snapshots of the mesh again; otherwise it takes the faces, opens the undo
	// operation "Begin Fast Texturing" (which records the mesh), assigns the material and computes the mapping from the
	// settings in m_unk023 to m_unk028
	virtual void unk0114( int nUnk ) override;
	// AMNOTE: Releases the snapshots, keeps the mapping mode, the axis, the rectangle and the inset in m_unk023 to
	// m_unk028 and closes the window
	virtual void unk0115() override;
	// AMNOTE: The Finish command's function
	virtual void unk0126() override;

	// IToolRenderCallbacks
	// AMNOTE: Highlights the faces of the state
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: The window, a CQToolFastTexturePopup; its UV view, a CQUVWidget, is the target of the commands of the
	// ToolFastTexture_UVWidget bind context
	QWidget *m_unk021;
	// AMNOTE: QRect, the window's geometry when it was closed
	int m_unk022[4];
	// AMNOTE: m_unk023 to m_unk028 are the mapping mode, the axis, the corners of the rectangle and the inset the next
	// activation starts with, kept when the tool stops being the active one
	FastTextureMappingMode_t m_unk023;
	int m_unk024;
	Vector2D m_unk025;
	Vector2D m_unk026;
	int m_unk027;
	int m_unk028;
	// AMNOTE: The live state, the one undo records
	CToolFastTextureState m_unk029;
	// AMNOTE: CUtlVector of 16-byte entries, a snapshot of the mesh and the object that restores it; Cancel restores them
	uint8 m_unk0210[24];
	// AMNOTE: The rectangles of the material, which picking a rectangle chooses from
	uint8 m_unk0211[24];
	// AMNOTE: CUtlVector of 960-byte records, the visualisation modes the window shows the material with
	uint8 m_unk0212[24];
};

#endif // TOOLFASTTEXTURE_H
