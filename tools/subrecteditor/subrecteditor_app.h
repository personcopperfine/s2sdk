//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The subrect editor application (ToolSystem2_001): one window per open .rect
//
//===========================================================================//

#ifndef SUBRECTEDITOR_APP_H
#define SUBRECTEDITOR_APP_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "toolutils2/baseeditorapp.h"
#include "subrecteditor/subrecteditor_session.h"

// AMNOTE: Placeholder name; an entry of "RectangleFilePreferences" in the tool settings
struct RectangleFilePreference_t
{
	// AMNOTE: The .rect file
	CUtlString m_FileName;
	CUtlString m_PreviewMaterial;
};

// AMNOTE: Incomplete class, it adds no virtual of its own
class CSubrectEditorApp : public CBaseEditorSeparateWindowApp
{
public:
	// AMNOTE: The command of the "SubrectEditorApp" bind context: opens an untitled session
	void NewEditorWindow();
	// AMNOTE: Stores the material of a file and moves the file to the front of m_RectangleFilePreferences; an empty file
	// name is ignored
	void RememberPreviewMaterial( const char *pszFileName, const char *pszMaterial );

public:
	// AMNOTE: The root event target of the sessions and their documents
	ToolEventTarget_t *m_pEventTarget;
	// AMNOTE: Most recently set first; the first 100 are saved
	CUtlVector< RectangleFilePreference_t > m_RectangleFilePreferences;
};

#endif // SUBRECTEDITOR_APP_H
