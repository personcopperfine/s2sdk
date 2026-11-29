//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's entity picker, which hands the entity clicked in a view to the widget that started it
//
//===========================================================================//

#ifndef TOOLPICKENTITY_H
#define TOOLPICKENTITY_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"
#include "mapdoclib/mapnode.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

// AMNOTE: Told the result of an entity pick. CQEntityPickButton implements it and starts the pick through
// CHammerEditorSession, passing itself
abstract_class IPickEntityTarget
{
public:
	// AMNOTE: Called after each pick with a copy of the pick list; the first node is the one the button reports
	virtual void unk001( CUtlVector< CMapNode * > *pNodes ) = 0;
	// AMNOTE: Called when the tool stops being the active one
	virtual void unk002() = 0;
};

// AMNOTE: The entity picker: a click in a view adds the entity under the pointer to the pick list and hands the list
// to m_unk024. No command or key starts it; CHammerEditorSession fills the members and makes it the active tool
class CToolPickEntity : public CBaseTool
{
public:
	virtual ~CToolPickEntity();
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: Clears the class filter, the kind filter and the hover, empties the pick list and calls unk002 of the
	// target; the target and m_unk021 are kept
	virtual void unk0115() override;
	// AMNOTE: CBaseTool's leave body: switches to the selection tool of the document's select mode
	virtual void unk0127() override;
	// AMNOTE: Hit-tests pView under its own pointer, not pHits; when the node changes it is stored in m_unk025, the
	// class and name of a CMapEntityIONode go to the status line, and the views redraw
	virtual void unk0136( CMapView *pView, const Vector2D &vecPos, CUtlVector< PickContextHitUnk_t > *pHits ) override;
	// AMNOTE: The pick cursor, or its add or remove variant while m_unk021 is set and that modifier is held
	virtual QCursor *unk0143( CMapView *pView ) override;

	// IToolRenderCallbacks
	// AMNOTE: Draws the bounds of the hovered node and, for a CMapEntityIONode, a label with its name
	virtual void unk003( CToolRenderContext *pContext ) override;

public:
	// AMNOTE: Several entities may be picked: the selection add and remove modifiers then add to or remove from the
	// list instead of replacing it
	bool m_unk021;
	// AMNOTE: The class the picked node must be a kind of; the hit's node and then its parents are tried. Empty takes
	// the object that owns the hit
	CUtlString m_unk022;
	// AMNOTE: Not 0: the picked node must be a CMapGameDataNode whose game data class has this kind (the FGD
	// section's kind, 7 for a filter class)
	int m_unk023;
	// AMNOTE: Told the pick list after each pick and the end of the pick; NULL tells no one
	IPickEntityTarget *m_unk024;
	// AMNOTE: The node under the pointer as the hover last found it, NULL for none
	CMapNode *m_unk025;
	// AMNOTE: The pick list; each node in it is drawn highlighted
	CUtlVector< CMapNode * > m_unk026;
};

#endif // TOOLPICKENTITY_H
