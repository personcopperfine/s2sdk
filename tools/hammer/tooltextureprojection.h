//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's texture projection tool, which projects UVs onto the selected faces from a movable frame
//
//===========================================================================//

#ifndef TOOLTEXTUREPROJECTION_H
#define TOOLTEXTUREPROJECTION_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapmesh.h"
#include "mathlib/mathlib.h"
#include "mathlib/vector.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: Placeholder name; the settings of a texture projection, passed as one struct to the projection and to its
// fit
struct TextureProjectionSettingsUnk_t
{
	// AMNOTE: The kind of projection: 0 a plane (CTextureProjectOpPlane), 1 a cylinder (CTextureProjectOpCylinder)
	int m_unk001;
	// AMNOTE: Which axis is U: 0 the first axis, 1 the second
	int m_unk002;
	// AMNOTE: m_unk003 and m_unk004 are the repeats along U and V; 0 maps that axis at world scale
	float m_unk003;
	float m_unk004;
};

// AMNOTE: Placeholder name; the box a texture projection maps into, in the projection's frame
struct TextureProjectionBoundsUnk_t
{
	// AMNOTE: The offset, the box's lower corner
	Vector m_unk001;
	// AMNOTE: The size of the box; the fit makes each component at least 1
	Vector m_unk002;
};

// AMNOTE: Incomplete class, the snapshots and the face set are not typed. The texture projection tool: when it becomes the active one it
// takes the document's face selection and puts its gizmo on the selection's frame; every move of the gizmo and every
// change of the settings projects the UVs onto the faces again as a preview, and Apply or Finish commits the result in
// one undo operation. The tool has no undoable state: the preview is rolled back from the snapshots
class CToolTextureProjection : public CGizmoBasedTool< CBaseTool >
{
public:
	virtual ~CToolTextureProjection();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Also creates the gizmo, the panel (m_unk042) and the listener of EventGizmoTransformSpaceChange_t
	virtual void unk011( CHammerEditorSession *pSession ) override;
	virtual void unk012( CHammerEditorSession *pSession ) override;
	virtual void unk016( QWidget *pParent ) override;
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Takes the document's selection (the faces, their meshes and a snapshot of each), puts the frame on it,
	// projects once and shows the gizmo
	virtual void unk0113() override;
	// AMNOTE: Restores the snapshots, drops the faces and hides the gizmo
	virtual void unk0115() override;
	// AMNOTE: Commits and switches to the selection tool, as the Finish command
	virtual void unk0126() override;
	// AMNOTE: The document's grid snap state, inverted while the snapping toggle modifier is held
	virtual bool unk0146() override;

	// IGizmoListener
	// AMNOTE: Copies the frame m_unk046 to m_unk048; nFlags is not read
	virtual void unk001( uint32 nFlags ) override;
	// AMNOTE: Sets the frame to pTransform times m_unk048 and projects again, without recording
	virtual void unk002( GizmoTransformUnk_t *pTransform ) override;
	// AMNOTE: Puts the gizmo on the frame again and projects again, without recording
	virtual void unk003( GizmoTransformUnk_t *pTransform ) override;

	// IGizmoSnapRules
	// AMNOTE: Returns unk0146
	virtual bool unk002() override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolTextureProjection >, the tool's event bindings
	uint64 m_unk041[6];
	// AMNOTE: The tool's panel, a CQToolTextureProjectionUI
	QWidget *m_unk042;
	// AMNOTE: The meshes the faces of m_unk045 belong to
	CUtlVector< CMapMesh * > m_unk043;
	// AMNOTE: CUtlVector of 16-byte entries, a transformation baseline of each mesh of m_unk043 and the mesh's
	// ITransformable that restores it; restored before each projection and when the tool is cancelled
	uint8 m_unk044[24];
	// AMNOTE: CPolyFaceSelectionSet (abstract in its header, so not a member here), the faces the tool projects onto,
	// copied from the document's selection
	uint8 m_unk045[232];
	// AMNOTE: The projection's frame, where the gizmo is
	matrix3x4_t m_unk046;
	// AMNOTE: The inverse of m_unk046, the transform from the world into the projection's frame
	matrix3x4_t m_unk047;
	// AMNOTE: m_unk046 when the running gizmo drag began
	matrix3x4_t m_unk048;
	// AMNOTE: The gizmo mode: 0 translate, 2 rotate
	int m_unk049;
	// AMNOTE: Every projection first fits m_unk0412 to the faces
	bool m_unk0410;
	TextureProjectionSettingsUnk_t m_unk0411;
	TextureProjectionBoundsUnk_t m_unk0412;
};

#endif // TOOLTEXTUREPROJECTION_H
