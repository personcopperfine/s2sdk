//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: A map open in Hammer
//
//===========================================================================//

#ifndef HAMMEREDITORSESSION_H
#define HAMMEREDITORSESSION_H
#ifdef _WIN32
#pragma once
#endif

#include "assetsystem/iassetsystem.h"
#include "toolutils2/baseeditorsession.h"
#include "toolutils2/ibindtarget.h"
#include "toolutils2/itoolsresourcelistener.h"
#include "mapdoclib/mapdoc.h"
#include "mathlib/vector.h"
#include "mathlib/vmatrix.h"
#include "hammer/toolmanager.h"
#include "tier0/utlstring.h"
#include "tier0/platform.h"

class CMapViewMgr;
class CHammerEditorSession;

// AMNOTE: Name not known. Hammer's editor settings, one global object
struct HammerEditorSettings_t
{
	uint8 m_unk001[45];
	bool m_bShowGameObjectsOnly;
	bool m_bShowVisContributorsOnly;
	bool m_bShowAcousticGeometryOnly;
	bool m_bShowToolsMaterials;
	uint8 m_unk002[3559];
};

abstract_class IBindableCommandListener
{
public:
	virtual void unk001( int, void *, int ) = 0;
};

abstract_class IMapDocSession
{
public:
	// AMNOTE: Updates the views of the owning session
	virtual void unk001() = 0;
	virtual void unk002() = 0;
	virtual bool unk003() = 0;
	virtual void unk004() = 0;
};

// AMNOTE: Placeholder name; a work plane, the plane the tools draw on, with the transform between its frame and the world
struct WorkPlaneUnk_t
{
	// AMNOTE: The origin
	Vector m_unk001;
	// AMNOTE: m_unk002 and m_unk003 are the plane's two axes
	Vector m_unk002;
	Vector m_unk003;
	// AMNOTE: The transform from the plane's frame to the world: the two axes and the normal, with the origin as the
	// translation
	VMatrix m_unk004;
	// AMNOTE: The inverse of m_unk004
	VMatrix m_unk005;
	// AMNOTE: The normal, the cross product of the two axes
	Vector m_unk006;
	// AMNOTE: The plane distance, the origin projected onto the normal
	float m_unk007;
};

// AMNOTE: Owns the map document of a CHammerEditorSession
class CMapDocSession : public IMapDocSession
{
public:
	virtual ~CMapDocSession() = 0;

public:
	uint8 m_unk001[8];
	CMapDoc m_Doc;
	CHammerEditorSession *m_pOwner;
	uint8 m_unk101[568];
};

class CHammerEditorSession : public CBaseEditorSession, public IBindTarget, public IToolsResourceListener, public IBindableCommandListener, public IAssetFileListener
{
public:
	// AMNOTE: The document's path, an empty string without a document
	virtual const CUtlString &GetMapFilePath() = 0;

public:
	uint8 m_unk011[160];
	CToolManager *m_pToolManager;
	uint8 m_unk111[8];
	CMapViewMgr *m_pViewMgr;
	CMapDocSession *m_pDocSession;
	uint8 m_unk211[296];
};

#endif // HAMMEREDITORSESSION_H
