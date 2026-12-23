//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The post-processing editor application (ToolSystem2_001): one main window, one session per open .vpost
//
//===========================================================================//

#ifndef POSTPROCESSEDITORAPP_H
#define POSTPROCESSEDITORAPP_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/utlstring.h"
#include "tier0/platform.h"
#include "resourcesystem/resourcehandle.h"
#include "toolutils2/undoableeditorsession.h"
#include "postprocessingeditor/postprocesseditorsession.h"

class CPostProcessEditorMainWnd;
struct InfoForResourceTypeCModel;

// AMNOTE: Incomplete class, it adds no virtual of its own. The preview model and the light rig are put into every
// session's preview; the tool settings remember them, the .vpost does not
class CPostProcessEditorApp : public CEditorAppWithUndo< CPostProcessEditorSession, CPostProcessEditorMainWnd >
{
public:
	// AMNOTE: The commands of the "PostProcessEditorApp" bind context, which also binds Undo and Redo of the base.
	// ImageToCSV asks for a .png with a file dialog and writes the colours of its first row to <path of the .png>.csv; no
	// document is touched
	void ImageToCSV();
	// AMNOTE: CopyLayersToClipboard and PasteLayersFromClipboard of the active session; do nothing without one
	void Copy();
	void Paste();

	// AMNOTE: Does nothing when pszModelName is the current name. Loads the model, releasing the old one; a name that does
	// not load is kept with no model. With bUpdatePreviews, also puts the model and the light rig into the preview of
	// every open session and reframes its camera, which needs the main window
	void SetPreviewModel( const char *pszModelName, bool bUpdatePreviews );

public:
	// AMNOTE: "models/dev/sphere.vmdl" unless the tool settings hold another
	CUtlString m_PreviewModelName;
	CStrongHandle< InfoForResourceTypeCModel > m_hPreviewModel;
	// AMNOTE: The name of the preview's light rig
	CUtlString m_PreviewLightRigName;
};

#endif // POSTPROCESSEDITORAPP_H
