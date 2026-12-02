//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's block tool, which drags out a box and builds a primitive mesh in it
//
//===========================================================================//

#ifndef TOOLBLOCK_H
#define TOOLBLOCK_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "hammer/hammereditorsession.h"
#include "toolutils2/undohistory.h"
#include "mathlib/aabb.h"
#include "mathlib/vector.h"
#include "mathlib/vmatrix.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CToolBlock;
class CMapNode;

// AMNOTE: The primitives the block tool builds: the row index of its table of BlockPrimitiveUnk_t and the item data of the
// tool panel's geometry type box. Enumerator names follow the names in the rows; the type name and the prefix are in no
// binary
enum BlockPrimitiveType_t
{
	BLOCK_PRIMITIVE_QUAD = 0,
	BLOCK_PRIMITIVE_BLOCK,
	BLOCK_PRIMITIVE_CYLINDER,
	BLOCK_PRIMITIVE_SPIKE,
	BLOCK_PRIMITIVE_SPHERE,

	BLOCK_PRIMITIVE_COUNT,
};

// AMNOTE: A row of the block tool's table of primitives, one per BlockPrimitiveType_t
struct BlockPrimitiveUnk_t
{
	// AMNOTE: The name the geometry type box shows: "quad", "block", "cylinder", "spike", "sphere"
	const char *m_unk001;
	// AMNOTE: 0, 0, 8, 4, 8 in the five rows
	int m_unk002;
	// AMNOTE: m_unk003 and m_unk004 are the least and the most sides the primitive takes; the builder clamps the side
	// count into them when m_unk005 is set
	int m_unk003;
	int m_unk004;
	// AMNOTE: The primitive has a side count: the cylinder, the spike and the sphere
	bool m_unk005;
};

// AMNOTE: The parameters the block tool hands its builder with the box, the primitive's type and the material; the
// builder copies them whole
struct BlockPrimitiveParamsUnk_t
{
	// AMNOTE: The side count, read for a BlockPrimitiveUnk_t whose m_unk005 is set
	int m_unk001;
	// AMNOTE: m_unk002 and m_unk003 are set by the tool to fixed values and read by no primitive of the table.
	// m_unk002 is thirteen 4-byte values, ints and floats (its third is the float 180.0); m_unk003 is the float 360.0
	int m_unk002[13];
	float m_unk003;
};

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

// AMNOTE: The undoable state of a CToolBlock: the box and the plane it was drawn on
class CToolBlockState : public IUndoable
{
public:
	// AMNOTE: unk001, unk002 and unk003 are the class's own; the others have the bodies CBaseUndoable gives them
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

public:
	// AMNOTE: The tool the state belongs to, NULL in a snapshot; restoring a snapshot into it rebuilds the tool's preview
	// and gizmo
	CToolBlock *m_pTool;
	// AMNOTE: The box in the frame of m_unk113, invalid while the tool holds no box
	AABB_t m_unk111;
	// AMNOTE: The drag that made the box began with the align to surface modifier held
	bool m_unk112;
	// AMNOTE: The plane the box is drawn on. A drag in a 3D view puts its origin at the point the drag began (at the
	// corner of the face under the cursor when m_unk112 is set); a drag in a 2D view uses the document's work plane
	WorkPlaneUnk_t m_unk113;
};

// AMNOTE: Incomplete class, the event bindings, the panel and the cursors are not declared. The block tool: a drag in
// a view makes a box, the gizmo resizes it, and committing builds the panel's primitive in it as a new mesh
class CToolBlock : public CGizmoBasedTool< CBaseTool3D >
{
public:
	virtual ~CToolBlock();
	virtual CBaseBindTargetDescriptor *unk105() override;
	virtual void unk011( CHammerEditorSession *pSession ) override;
	virtual void unk012( CHammerEditorSession *pSession ) override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Drops the box without building a mesh
	virtual void unk0110() override;
	virtual void unk0113() override;
	// AMNOTE: Builds the mesh of a box the tool still holds
	virtual void unk0115() override;
	// AMNOTE: Builds the mesh when the tool holds a box
	virtual void unk0126() override;
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;
	virtual QCursor *unk0143( CMapView *pView ) override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;
	virtual int unk021( CMapView *pView, const Vector2D &vecPos, int nUnk ) override { return 0; }

	// IToolRenderCallbacks
	virtual void unk002( CToolRenderContext *pContext ) override;
	virtual void unk003( CToolRenderContext *pContext ) override;
	virtual void unk004( CToolRenderContext *pContext ) override;

	// IHitTestable
	virtual void unk001( PickContextUnk_t *pContext ) override;

	// IGizmoListener
	// AMNOTE: Opens the undo operation of a resize, records m_unk0412 into it and copies the box to m_unk042
	virtual void unk001( uint32 nFlags ) override;
	// AMNOTE: Sets the box to m_unk042 moved by pTransform, and updates the preview
	virtual void unk002( GizmoTransformUnk_t *pTransform ) override;
	virtual void unk003( GizmoTransformUnk_t *pTransform ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolBlock >, the tool's event bindings
	uint64 m_unk041[6];
	// AMNOTE: The box when the running gizmo drag began
	AABB_t m_unk042;
	// AMNOTE: The id of the preview of the mesh to build, -1 without one
	int m_unk043;
	// AMNOTE: The document's work plane when the last drag began
	WorkPlaneUnk_t m_unk044;
	// AMNOTE: m_unk045 and m_unk046 are the corners where the drag began and where it is, in the frame of the plane of
	// m_unk0412
	Vector m_unk045;
	Vector m_unk046;
	// AMNOTE: A drag of a new box is running
	bool m_unk047;
	// AMNOTE: The last drag began in a 2D view
	bool m_unk048;
	// AMNOTE: The panel's geometry type is the quad, so the box may have no height; written by the panel
	bool m_unk049;
	// AMNOTE: The tool's panel, a CQToolBlockUI. The primitive to build and its settings are read from its widgets
	QWidget *m_unk0410;
	// AMNOTE: QCursor[5], the tool's cursor and the four resize cursors of the gizmo's handles
	void *m_unk0411[5];
	// AMNOTE: The live state, the one undo records
	CToolBlockState m_unk0412;
	// AMNOTE: The material the mesh is built with instead of the session's current one when it is set; cleared when the
	// tool stops being the active one
	CUtlString m_unk0413;
	// AMNOTE: The listeners, told of the box and of each mesh the tool builds
	CUtlVector< IToolBlockListener * > m_unk0414;
};

#endif // TOOLBLOCK_H
