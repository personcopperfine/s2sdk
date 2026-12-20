//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's vertex paint tool, which paints per-vertex colour, alpha, blend layers, height offsets and detail
// density onto meshes, models and smart props with a round brush
//
//===========================================================================//

#ifndef TOOLPAINTING_H
#define TOOLPAINTING_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapmesh.h"
#include "mapdoclib/mapnode.h"
#include "toolutils2/itoolsresourcelistener.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "mathlib/vector4d.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CPaintStroke;
class CToolPainting;

// AMNOTE: Placeholder name; an object the paint tool can paint, one entry of the list the tool rebuilds from the
// document. A paint target is made for each candidate inside the "Paint On" limit
struct PaintCandidateUnk_t
{
	// AMNOTE: The node
	CMapNode *m_unk001;
	// AMNOTE: The kind: 1 a model, 2 a mesh, 3 a smart prop
	int m_unk002;
	// AMNOTE: What the target made of the candidate keeps and the tool's paintable test is given
	void *m_unk003;
	// AMNOTE: m_unk004 and m_unk005 select the model's paint data when the kind is 1
	int m_unk004;
	int m_unk005;
	// AMNOTE: The mesh when the kind is 2, and m_unk007 the part of it the candidate covers
	CMapMesh *m_unk006;
	int m_unk007;
	// AMNOTE: The smart prop when the kind is 3, with m_unk009 to m_unk0011 selecting its element
	void *m_unk008;
	int m_unk009;
	int m_unk0010;
	int m_unk0011;
};

// AMNOTE: Incomplete class. An object the paint tool paints: it caches the vertex positions and normals of its object
// and one stream of Vector4D values per paint mode, and writes a stream back to the object. Its IToolRenderCallbacks
// unk001 is the common body and unk003 draws the paint visualisation; the other callbacks are empty
class CPaintTargetBase : public IToolRenderCallbacks
{
public:
	virtual ~CPaintTargetBase();
	// AMNOTE: True when pCandidate is the object of this target
	virtual bool unk111( const PaintCandidateUnk_t *pCandidate ) = 0;
	// AMNOTE: Writes the object's bounds
	virtual void unk112( Vector *pMins, Vector *pMaxs ) = 0;
	// AMNOTE: The number of vertices
	virtual int unk113() = 0;
	// AMNOTE: True when the object already has paint data
	virtual bool unk114() = 0;
	virtual void *unk115( void *pUnk ) = 0;
	// AMNOTE: Fills the vertex positions and normals
	virtual void unk116( CUtlVector< Vector > *pPositions, CUtlVector< Vector > *pNormals ) = 0;
	// AMNOTE: The change stamp of the object's stream nStream; a cached stream is read again when it differs
	virtual uint64 unk117( int nStream ) = 0;
	// AMNOTE: Reads the object's stream nStream into pValues, one entry per vertex (per face corner on a mesh); pValues
	// is left empty when the object has no such stream. nStream is a paint mode, 0 to 5: the mesh maps it to its face
	// vertex stream VertexPaintTintColor (Color, Alpha), VertexPaintBlendParams (Blend, Height Offset),
	// VertexPaintBlendParams1 (the secondary blend) or VertexPaintDetailWeight (Detail Density)
	virtual void unk118( int nStream, CUtlVector< Vector4D > *pValues ) = 0;
	// AMNOTE: Records the object's node into the active history (the caller opens the undo operation) and writes
	// pValues to its stream nStream, then updates the object's render data. False when the object has no such stream:
	// the mesh adds a missing stream only for Detail Density, never the tint or blend streams
	virtual bool unk119( int nStream, const CUtlVector< Vector4D > *pValues ) = 0;

public:
	// AMNOTE: The render proxy that registers the target's IToolRenderCallbacks with the document's render scene, the same
	// type as CBaseTool::m_unk111
	uint64 m_unk011[13];
	CToolPainting *m_pTool;
	// AMNOTE: The node, PaintCandidateUnk_t::m_unk001
	CMapNode *m_unk012;
	// AMNOTE: PaintCandidateUnk_t::m_unk003; the tool's paintable test is given it
	void *m_unk013;
	// AMNOTE: The vertex positions and normals unk116 fills, read when m_unk014 is empty
	CUtlVector< Vector > m_unk014;
	CUtlVector< Vector > m_unk015;
	// AMNOTE: The cached streams, one per paint mode (the stream number is the mode, 0 to 5), and the stamps unk117
	// gave when each was read
	CUtlVector< Vector4D > m_unk016[6];
	uint64 m_unk017[6];
};

// AMNOTE: Placeholder name; a 16-byte entry of CPaintTargetMesh::m_unk023, which the target compares with
// CPaintTargetMesh::m_unk022 through the mesh
struct PaintMeshElementUnk_t
{
	uint64 m_unk001[2];
};

// AMNOTE: A paint target on a mesh, or on the faces, edges or vertices of a mesh the "Paint On" limit selects
class CPaintTargetMesh : public CPaintTargetBase
{
public:
	virtual ~CPaintTargetMesh();
	virtual bool unk111( const PaintCandidateUnk_t *pCandidate ) override;
	virtual void unk112( Vector *pMins, Vector *pMaxs ) override;
	virtual int unk113() override;
	virtual bool unk114() override;
	virtual void *unk115( void *pUnk ) override;
	virtual void unk116( CUtlVector< Vector > *pPositions, CUtlVector< Vector > *pNormals ) override;
	virtual uint64 unk117( int nStream ) override;
	virtual void unk118( int nStream, CUtlVector< Vector4D > *pValues ) override;
	virtual bool unk119( int nStream, const CUtlVector< Vector4D > *pValues ) override;

public:
	CMapMesh *m_unk021;
	// AMNOTE: PaintCandidateUnk_t::m_unk007
	int m_unk022;
	// AMNOTE: The parts of the mesh that are painted
	CUtlVector< PaintMeshElementUnk_t > m_unk023;
};

// AMNOTE: A paint target on a model: the paint data of its model helper. It has no stream 3
class CPaintTargetModel : public CPaintTargetBase
{
public:
	virtual bool unk111( const PaintCandidateUnk_t *pCandidate ) override;
	virtual void unk112( Vector *pMins, Vector *pMaxs ) override;
	virtual int unk113() override;
	virtual bool unk114() override;
	virtual void *unk115( void *pUnk ) override;
	virtual void unk116( CUtlVector< Vector > *pPositions, CUtlVector< Vector > *pNormals ) override;
	virtual uint64 unk117( int nStream ) override;
	virtual void unk118( int nStream, CUtlVector< Vector4D > *pValues ) override;
	virtual bool unk119( int nStream, const CUtlVector< Vector4D > *pValues ) override;

public:
	// AMNOTE: PaintCandidateUnk_t::m_unk005 and m_unk004, in this order
	int m_unk021;
	int m_unk022;
};

// AMNOTE: A paint target on an element of a smart prop. It has no stream 3
class CPaintTargetSmartProp : public CPaintTargetBase
{
public:
	virtual bool unk111( const PaintCandidateUnk_t *pCandidate ) override;
	virtual void unk112( Vector *pMins, Vector *pMaxs ) override;
	virtual int unk113() override;
	virtual bool unk114() override;
	virtual void *unk115( void *pUnk ) override { return nullptr; }
	virtual void unk116( CUtlVector< Vector > *pPositions, CUtlVector< Vector > *pNormals ) override;
	virtual uint64 unk117( int nStream ) override;
	virtual void unk118( int nStream, CUtlVector< Vector4D > *pValues ) override;
	virtual bool unk119( int nStream, const CUtlVector< Vector4D > *pValues ) override;

public:
	// AMNOTE: The node, and PaintCandidateUnk_t::m_unk008 to m_unk0011
	CMapNode *m_unk021;
	void *m_unk022;
	int m_unk023;
	int m_unk024;
	int m_unk025;
};

// AMNOTE: Placeholder name; the noise of a brush, copied into every dab
struct PaintNoiseUnk_t
{
	// AMNOTE: 0 none, 1 fractal
	int m_unk001;
	// AMNOTE: The seed
	int m_unk002;
	// AMNOTE: The octaves, 1 to 4
	int m_unk003;
	// AMNOTE: The scale and the intensity
	float m_unk004;
	float m_unk005;
	// AMNOTE: The noise is relative to the brush
	bool m_unk006;
};

// AMNOTE: Placeholder name; the brush every paint mode has, the start of each mode's block in PaintSettingsUnk_t
struct PaintBrushUnk_t
{
	// AMNOTE: The radius (0 or more), the strength and the hardness (both 0 to 1). The hardness shapes the falloff: 1 a
	// flat disc, 0 a linear cone
	float m_unk001;
	float m_unk002;
	float m_unk003;
	PaintNoiseUnk_t m_unk004;
	// AMNOTE: The ambient occlusion bake: the trace mode (0 against the targets, 1 against the world), the square root
	// of the number of rays (2 to 25), the trace distance, the trace offset and the strength
	int m_unk005;
	int m_unk006;
	float m_unk007;
	float m_unk008;
	float m_unk009;
	// AMNOTE: Zeroed by the settings' initialisation
	float m_unk0010;
	// AMNOTE: The ambient occlusion bake adds a ground plane below the targets
	bool m_unk0011;
};

// AMNOTE: Placeholder name; the block of the Color and the Alpha mode
struct PaintColorBrushUnk_t
{
	PaintBrushUnk_t m_unk001;
	// AMNOTE: The colour painted; (0, 0, 0, value) in the Alpha mode
	Vector4D m_unk002;
};

// AMNOTE: Placeholder name; the block of the Blend and the secondary blend mode: one row of the panel per layer
struct PaintBlendBrushUnk_t
{
	PaintBrushUnk_t m_unk001;
	// AMNOTE: The weight of each layer, 0 to 255
	int m_unk002[5];
	// AMNOTE: The layer's check box is ticked; those of layers 1 to 4 make the channel mask the Blend mode paints
	bool m_unk003[5];
	// AMNOTE: The layer's tile is selected; those of layers 1 to 4 make the value the secondary blend paints
	bool m_unk004[5];
};

// AMNOTE: Placeholder name; the block of the Height Offset mode
struct PaintHeightBrushUnk_t
{
	PaintBrushUnk_t m_unk001;
	// AMNOTE: "Allow lowering heights"
	bool m_unk002;
	// AMNOTE: The layer's tile is selected and the layer is in the material
	bool m_unk003[4];
};

// AMNOTE: Placeholder name; the paint tool's settings, which its panel reads whole and its widgets write
struct PaintSettingsUnk_t
{
	// AMNOTE: The "Paint On" limit: 0 everything, 1 the selected objects, 2 the selected faces, 3 the selected edges, 4
	// the selected vertices
	int m_unk001;
	// AMNOTE: The paint mode: 0 Color, 1 Alpha, 2 Blend, 3 the secondary blend layer, 4 Height Offset, 5 Detail Density,
	// -1 none. Blend paints as 3 while the PaintSecondaryBlend modifier is held
	int m_unk002;
	// AMNOTE: One block per mode, in the order of m_unk002
	PaintColorBrushUnk_t m_unk003;
	PaintColorBrushUnk_t m_unk004;
	PaintBlendBrushUnk_t m_unk005;
	PaintBlendBrushUnk_t m_unk006;
	PaintHeightBrushUnk_t m_unk007;
	PaintBrushUnk_t m_unk008;
	// AMNOTE: The Detail Density value, painted as the first channel
	float m_unk009;
	// AMNOTE: "Back-Facing Surfaces", passed into every dab
	bool m_unk0010;
	// AMNOTE: "Show Verts"
	bool m_unk0011;
	// AMNOTE: "Trace Against Bounding Box": the brush follows the targets' bounds instead of their surfaces
	bool m_unk0012;
	// AMNOTE: "Highlight Paintable Selection"
	bool m_unk0013;
	// AMNOTE: "Limit To Active Material"
	bool m_unk0014;
	// AMNOTE: "Debug Mode", and m_unk0016 the channel it shows, 0 to 3
	bool m_unk0015;
	int m_unk0016;
};

// AMNOTE: Placeholder name; one entry of PaintMaterialInfoUnk_t::m_unk009
struct PaintMaterialLayerUnk_t
{
	// AMNOTE: The layer
	int m_unk001;
	CUtlString m_unk002;
};

// AMNOTE: Placeholder name; what the active material offers the paint tool, read from its attributes when the targets
// are rebuilt
struct PaintMaterialInfoUnk_t
{
	// AMNOTE: The blend kind: 0 none, 1 multiblend (the Blend mode), 2 height blend (the Height Offset mode), 0xFF the
	// material reported more than one
	uint8 m_unk001;
	// AMNOTE: The layers are in BGRA order (attribute VertexPaintUILayerOrderBGRA)
	bool m_unk002;
	// AMNOTE: The number of layers (VertexPaintUI2Layer to VertexPaintUI5Layer, or VertexPaintLayerCount)
	int8 m_unk003;
	// AMNOTE: One bit per layer of a height blend (VertexPaintHeightBlend_Layer%i)
	uint8 m_unk004;
	// AMNOTE: m_unk005 to m_unk008 are int attributes of the material, by hash: 0x643BC8AA, 0x405DB7EF, 0x8E4D84A0 and
	// the detail density one. m_unk006 changes the floor the Color and Alpha modes paint with; m_unk007 disables the
	// secondary blend layer
	bool m_unk005;
	bool m_unk006;
	bool m_unk007;
	bool m_unk008;
	CUtlVector< PaintMaterialLayerUnk_t > m_unk009;
};

// AMNOTE: Placeholder name; one dab of the brush: what CToolPainting builds from its hit and the current mode's block
// before it paints the targets around the centre
struct PaintDabUnk_t
{
	// AMNOTE: The centre and the surface normal there, world space
	Vector m_unk001;
	Vector m_unk002;
	// AMNOTE: The radius and its square
	float m_unk003;
	float m_unk004;
	// AMNOTE: Back-facing vertices are painted too
	bool m_unk005;
	PaintNoiseUnk_t m_unk006;
};

// AMNOTE: Incomplete class, the event bindings and the per-material memory are not declared. The vertex paint tool: a
// left drag paints the current mode's value with the current mode's brush onto the targets around the surface under
// the cursor, a middle drag sizes the brush, and the commands fill, reset, invert, strip or bake the targets' paint
class CToolPainting : public CBaseTool, public IToolsResourceListener
{
public:
	virtual ~CToolPainting();
	// AMNOTE: Unless a brush drag runs or the view CMapViewMgr holds is busy, samples the surface under the cursor in that
	// view without painting: the hit, the cursor state and the hover's vertices
	virtual void unk101() override;
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Also releases the targets
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: Puts the panel, a CQPaintToolUI, into pParent, gives it the settings and rebuilds the targets
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Forgets the panel when pWidget is its parent
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Syncs the active material, sets the highlight flags, rebuilds the targets when the active world changed
	// and registers the tool's event bindings
	virtual void unk0113() override;
	// AMNOTE: Unregisters the event bindings, releases the material, finishes the strokes and drops the targets
	virtual void unk0115() override;
	// AMNOTE: When m_unk0222 is set, checks whether the world's models need their paint data remapped and shows or
	// hides the panel's remap bar
	virtual void unk0121() override;
	virtual void unk0140() override { unk0139(); }
	// AMNOTE: The cursor by m_unk027: the invalid cursor for 0, the warning cursor for 1 and 2, for 3 the eyedropper
	// while SampleVertexColor is held in the Color or Alpha mode, else the paint cursor
	virtual QCursor *unk0143( CMapView *pView ) override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the brush, the hovered vertices and the paint visualisation
	virtual void unk003( CToolRenderContext *pContext ) override;

	// IToolsResourceListener
	virtual int unk001() override { return 0; }
	// AMNOTE: When the active material is among the reloaded resources, syncs it again and rebuilds the targets
	virtual void unk002( const void *pResources ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolPainting >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The paintable objects of the active world
	CUtlVector< PaintCandidateUnk_t > m_unk022;
	// AMNOTE: The targets made of the candidates inside the "Paint On" limit
	CUtlVector< CPaintTargetBase * > m_unk023;
	// AMNOTE: The last sample hit a target in reach; m_unk025 and m_unk026 are the hit and its normal. A dab is centred
	// on them
	bool m_unk024;
	Vector m_unk025;
	Vector m_unk026;
	// AMNOTE: The cursor state of the last sample: 0 nothing under the cursor, 1 a surface but no target in reach, 2 an
	// object outside the limit or not paintable, 3 targets in reach
	int m_unk027;
	// AMNOTE: The colours, positions and normals of the vertices the last hover sample found near the hit
	CUtlVector< Vector4D > m_unk028;
	CUtlVector< Vector > m_unk029;
	CUtlVector< Vector > m_unk0210;
	// AMNOTE: Zeroed by the constructor
	void *m_unk0211;
	// AMNOTE: The strokes of the running drag, one per target touched
	CUtlVector< CPaintStroke * > m_unk0212;
	// AMNOTE: The centre of the last dab, and the distance moved since it; a dab is painted when the distance passes 8
	Vector m_unk0213;
	float m_unk0214;
	// AMNOTE: A brush size drag runs, from the cursor position m_unk0216
	bool m_unk0215;
	Vector2D m_unk0216;
	// AMNOTE: The colour of the vertex nearest the hit while SampleVertexColor is held
	Vector4D m_unk0217;
	// AMNOTE: The tool's panel, a CQPaintToolUI
	QWidget *m_unk0218;
	// AMNOTE: The highlight of the selected objects, faces, edges and vertices: set while "Highlight Paintable
	// Selection" is on and the limit is that one
	bool m_unk0219[4];
	uint8 m_unk0220[36];
	// AMNOTE: The world the targets were built from, a CMapWorld
	void *m_unk0221;
	// AMNOTE: The remap check of unk0121 is due
	bool m_unk0222;
	// AMNOTE: The panel's remap bar stays hidden
	bool m_unk0223;
	PaintSettingsUnk_t m_unk0224;
	// AMNOTE: The active material, a resource handle
	void *m_unk0225;
	PaintMaterialInfoUnk_t m_unk0226;
	// AMNOTE: QCursor[4], the paint, invalid, warning and eyedropper cursors
	void *m_unk0227[4];
	// AMNOTE: The paint mode and the blend blocks remembered per material name
	uint8 m_unk0228[32];
};

#endif // TOOLPAINTING_H
