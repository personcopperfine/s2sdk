//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Hammer's walkable seed tool, which places a point_nav_walkable where a 3D view is clicked
//
//===========================================================================//

#ifndef TOOLNAVMESHPOLYCLIP_H
#define TOOLNAVMESHPOLYCLIP_H
#ifdef _WIN32
#pragma once
#endif

#include "hammer/basetool.h"

// AMNOTE: The walkable seed tool. A click in the active view, when it is a 3D view, creates a point_nav_walkable with
// zero angles at the first hit under the pointer, or where the pointer's ray meets the work plane, rounded to the grid
// in the work plane's frame; it selects the entity and switches to the selection tool of the document's select mode.
// It has no member of its own
class CToolNavPlaceWalkable : public CBaseTool
{
public:
	virtual CBaseBindTargetDescriptor *unk105() override;
	// AMNOTE: The tool's cursor, from navplacewalkable_tool_cursor.png
	virtual QCursor *unk0143( CMapView *pView ) override;
};

#endif // TOOLNAVMESHPOLYCLIP_H
