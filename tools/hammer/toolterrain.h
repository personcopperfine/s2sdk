//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's terrain tool, which creates terrains and paints their layers with a round brush
//
//===========================================================================//

#ifndef TOOLTERRAIN_H
#define TOOLTERRAIN_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapnode.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: Placeholder name; the four numbers of a CEditBrush: the radius (128, at least 0), the pressure (1, 0 to 1)
// and two more floats (1); the paint uses only the radius
struct EditBrushSettingsUnk_t
{
	float m_unk001;
	float m_unk002;
	float m_unk003;
	float m_unk004;
};

// AMNOTE: Placeholder name; a terrain of a stroke and its selected layers, grouped from the selection
struct TerrainStrokeTargetUnk_t
{
	// AMNOTE: The CMapTerrain
	CMapNode *m_unk001;
	CUtlVector< CMapNode * > m_unk002;
};

// AMNOTE: Incomplete class, only the members its renderer reads. The terrain tool's brush: where it is, its settings
// and the action; its render callback draws the circle
class CEditBrush : public IToolRenderCallbacks
{
public:
	// AMNOTE: The common body of the interface (the one CPaintTargetBase has); unk002, unk004, unk005 and unk006 are
	// empty
	virtual void unk001( void *pLayers, void *pUnk, int nUnk ) override;
	virtual void unk002( CToolRenderContext *pContext ) override {}
	// AMNOTE: Draws the brush circle at m_unk011, green, or red while erasing, and the radius or pressure text while
	// adjusting
	virtual void unk003( CToolRenderContext *pContext ) override;
	virtual void unk004( CToolRenderContext *pContext ) override {}
	virtual void unk005( void *pUnk ) override {}
	virtual void unk006( float flUnk ) override {}

public:
	// AMNOTE: The surface point under the cursor, world space
	Vector m_unk011;
	EditBrushSettingsUnk_t m_unk012;
	// AMNOTE: The action: 1 paint, 2 erase, 3 smooth, 4 alternate (3 and 4 paint as 1), 5 adjust the radius, 6 adjust
	// the pressure
	int m_unk013;
};

// AMNOTE: The terrain tool: a left drag paints the selected paintable layers under the brush (erasing with the erase
// modifier), a middle drag sets the radius or the pressure, and the panel's buttons create terrains, layers and
// features. Hammer creates it only for the "Generic Internal" game feature set with TerrainTools
class CToolTerrain : public CBaseTool
{
public:
	virtual ~CToolTerrain();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Also registers the tool with the document's terrain system and hooks m_unk027 with m_unk024 as its
	// render callback
	virtual void unk011( CHammerEditorSession *pSession ) override;
	// AMNOTE: Undoes unk011's registrations
	virtual void unk012( CHammerEditorSession *pSession ) override;
	// AMNOTE: Puts the panel, a CQToolTerrainUI, into pParent
	virtual void unk016( QWidget *pParent ) override;
	// AMNOTE: Forgets the panel when pWidget is its parent
	virtual void unk017( QWidget *pWidget ) override;
	// AMNOTE: Sets the select mode to objects, selects a terrain when none owns the selection, shows the brush
	virtual void unk0113() override;
	// AMNOTE: Hides the brush
	virtual void unk0115() override;
	// AMNOTE: Moves the brush to the first hit under vecPos
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CToolTerrain >, the tool's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The tool's panel, a CQToolTerrainUI
	QWidget *m_unk022;
	// AMNOTE: 0 idle, 1 painting, 2 adjusting
	int m_unk023;
	CEditBrush m_unk024;
	// AMNOTE: The cursor position when the adjust drag began, and the brush settings then
	Vector2D m_unk025;
	EditBrushSettingsUnk_t m_unk026;
	// AMNOTE: The render proxy that registers m_unk024 with the document's render scene (the type of CBaseTool's
	// m_unk111)
	uint64 m_unk027[13];
	// AMNOTE: The targets of the running stroke
	CUtlVector< TerrainStrokeTargetUnk_t > m_unk028;
};

#endif // TOOLTERRAIN_H
