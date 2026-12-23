//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The model editor tool (ModelDoc): the wizards of its menus
//
//===========================================================================//

#ifndef MODELDOC_WIZARD_H
#define MODELDOC_WIZARD_H
#ifdef _WIN32
#pragma once
#endif

#include "modeldoc_editor/model_preview_root.h"
#include "modeldoc_lib/modeldocnode.h"
#include "tier0/keyvalues3.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CModelDoc;
class CModelDocEditorSession;

// AMNOTE: A node type a wizard takes
struct ModelDocWizardTypeUnk_t
{
	CToolNodeTypeName m_unk001;
	// AMNOTE: 0 the type itself; 1 also a node with a descendant of the type, 2 one below a node of it, 3 as 2 for a folder
	int m_unk002;
};

// AMNOTE: The base of the wizards, one static object each. The constructor adds it to the registry, a CUtlVector the
// menus and the node editors look it up in. The run slots return 0 when the wizard did its work, 1 when it did nothing
// or was cancelled; the callers ignore it. Each caller opens the undo step (the title) unless m_unk006 is set, and hands
// over an empty KeyValues3 or the options of a node editor: a wizard that reads them does not test for NULL
class CBaseModelDocWizard
{
public:
	// AMNOTE: Runs with nothing selected; offered when m_unk005 is set
	virtual int unk001( CModelDocEditorSession *pSession, CModelDoc *pDoc, CModelPreviewRoot *pPreview, KeyValues3 *pOptions ) { return 1; }
	// AMNOTE: Runs on the selected nodes, which unk004 took
	virtual int unk002( CModelDocEditorSession *pSession, CModelDoc *pDoc, CUtlVector< CModelDocNode * > *pNodes, KeyValues3 *pOptions ) { return 1; }
	// AMNOTE: Runs on the selected parts of the preview, whose type name is one of m_unk008
	virtual int unk003( CModelDocEditorSession *pSession, CModelDoc *pDoc, CUtlVector< CModelPreviewPart * > *pParts, KeyValues3 *pOptions ) { return 1; }
	// AMNOTE: The wizard takes the nodes: every one of them passes unk005, and there is one
	virtual bool unk004( CModelDocNode **ppNodes, int nCount );
	virtual bool unk005( CModelDocNode *pNode );

public:
	// AMNOTE: The title, which is the label of the undo step
	CUtlString m_unk001;
	// AMNOTE: The name the registry is searched for, without case; two wizards have none
	CUtlString m_unk002;
	// AMNOTE: The path of its image
	CUtlString m_unk003;
	// AMNOTE: The description
	CUtlString m_unk004;
	bool m_unk005;
	// AMNOTE: It opens its own undo step
	bool m_unk006;
	CUtlVector< ModelDocWizardTypeUnk_t > m_unk007;
	// AMNOTE: The type names the menus list it under, those of preview parts too ("Bone")
	CUtlVector< CUtlString > m_unk008;
};

#endif // MODELDOC_WIZARD_H
