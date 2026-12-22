//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The particle editor tool (pet): application and document session
//
//===========================================================================//

#ifndef PETAPP_H
#define PETAPP_H
#ifdef _WIN32
#pragma once
#endif

#include "assetsystem/iassetsystem.h"
#include "mathlib/vector.h"
#include "petdoc_lib/petdoc.h"
#include "tier0/globalsymbol.h"
#include "tier0/keyvalues3.h"
#include "tier0/utlhashtable.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "toolutils2/baseeditorapp.h"
#include "toolutils2/baseeditorsession.h"
#include "toolutils2/ibindtarget.h"
#include "toolutils2/itoolsresourcelistener.h"

class CPetSession;
class CQPetMainWnd;

// AMNOTE: Stub, the engine's hash is not declared: its tables can be iterated, not searched or changed
struct ParticleParamIDHashFunctor
{
};

// AMNOTE: Name not known. A variable of a particle system or of one it is connected to by references, as the
// "Add Variable" dialog lists them: a name another system has forces the new variable to that variable's type
struct PetSharedVariable_t
{
	CUtlString m_Name;
	CPulseValueFullType m_Type;
	bool m_bIsPublic;
	CUtlString m_FileName;
	// AMNOTE: It is one of the open system's own
	bool m_bInThisFile;
	// AMNOTE: How many references up (a parent's) or down (a child's) its system is, 0 for the other way
	int m_nParentDepth;
	int m_nChildDepth;
};

// AMNOTE: Name not known. A Pulse value and its type, as the editor hands a named parameter's value to the preview
struct PetPulseValue_t
{
	// AMNOTE: The value itself when its type takes 8 bytes or less and no more alignment than that, else a pointer to
	// it, owned
	uint64 m_Storage;
	CPulseValueFullType m_Type;
};

// AMNOTE: Name not known. The preview's values of a control point or a named parameter
struct PetControlPointValue_t
{
	Vector m_vecPosition;
	QAngle m_angAngles;
	// AMNOTE: A named parameter's value
	KeyValues3 m_Value;
	ParticleAttachment_t m_iAttachType;
	// AMNOTE: 0 self, 1 parent, 2 self with wearables
	int m_nEntityScope;
	CUtlString m_attachmentName;
	CUtlString m_BindingExpression;
	// AMNOTE: 0 none, 1 position, 2 orientation, 3 color
	int m_nGizmoMode;
	// AMNOTE: The editor's row is expanded
	bool m_bExpanded;
};

// AMNOTE: Name not known. What the preview found about a control point or a named parameter the effect uses
struct PetControlPointInfo_t
{
	// AMNOTE: The gizmo modes it takes: 2 position, 3 orientation, 4 and 9 both of them, 6 color, others none
	int m_nKind;
	// AMNOTE: Its default is seeded, or a configuration's driver is loaded
	bool m_bInitialized;
	// AMNOTE: The effect drives its transform, a written one is ignored
	bool m_bDrivenByEffect;
	// AMNOTE: A named parameter's type
	CPulseValueFullType m_Type;
};

// AMNOTE: Name not known. A session's values per control point. A setter adds a record for a key the session's
// m_ControlPoints does not have, and can move the table's records
class CPetControlPointValues
{
public:
	// AMNOTE: Returns true when the record changed. The preview ignores it for a control point the effect drives
	bool SetTransform( const ParticleParamID_t &key, const Vector &vecPosition, const QAngle &angAngles );
	// AMNOTE: nScope is 0 to 2 and is not checked. Can change the attachment names of other control points too. Set the
	// scope first, then the attach type, then the attachment name
	void SetEntityScope( const ParticleParamID_t &key, int nScope );
	// AMNOTE: nAttachType is not checked
	void SetAttachType( const ParticleParamID_t &key, ParticleAttachment_t nAttachType );
	// AMNOTE: The name is not checked against the model
	void SetAttachmentName( const ParticleParamID_t &key, const char *pszName );
	// AMNOTE: nMode is 0 to 3, a mode the control point's m_nKind does not take is ignored
	void SetGizmoMode( const ParticleParamID_t &key, int nMode );

public:
	CUtlHashtable< ParticleParamID_t, PetControlPointValue_t, ParticleParamIDHashFunctor > m_Values;
	CPetSession *m_pSession;
};

// AMNOTE: Incomplete class, only the document, the control points, the preview state and the asset are known
class CPetSession : public CSimpleSharedWindowEditorSession, public IBindTarget
{
public:
	virtual bool unk031() = 0;

	// AMNOTE: Compiles the document in memory through its asset, without writing the file
	void RecompileResource();

public:
	// AMNOTE: The event target that receives the session's events after its own (CPetApp::m_unk031)
	void *m_unk031;
	// AMNOTE: The session's own event target, it receives its events first
	uint8 m_unk032[72];
	// AMNOTE: The session posts its events only while this is 0
	int m_unk033;
	uint8 m_unk034[52];
	CPetDoc *m_pDoc;
	uint8 m_unk131[40];
	// AMNOTE: The control points and named parameters the effect uses, resynced on the tool's frame
	CUtlHashtable< ParticleParamID_t, PetControlPointInfo_t, ParticleParamIDHashFunctor > m_ControlPoints;
	CPetControlPointValues *m_pControlPointValues;
	// AMNOTE: The selected control point of the preview, its m_nIndex is -1 for none
	ParticleParamID_t m_SelectedControlPoint;
	// AMNOTE: The name of the document's selected control point configuration
	CUtlString m_ConfigurationName;
	// AMNOTE: The preview's models by PetControlPointValue_t::m_nEntityScope
	CUtlString m_ScopeModels[3];
	uint8 m_unk235[24];
	CUtlVector< CUtlString > m_unk236;
	// AMNOTE: Writing a member posts nothing: the preview doesn't pick it up until PetEvent_PreviewStateChanged_t is posted
	PetPreviewState_t m_PreviewState;
	// AMNOTE: The document's asset; the preview compiles the document into it as an in-memory replacement (unk503)
	IAsset *m_unk332;
	uint8 m_unk333[136];
};

// AMNOTE: Incomplete class, it adds no virtual of its own
class CPetApp : public CSimpleEditorSharedWindowApp< CPetSession, CQPetMainWnd >, public IToolsResourceListener
{
public:
	// AMNOTE: The event target the sessions and their documents post their events to after their own
	void *m_unk031;
	CUtlVector< CUtlString > m_unk032;
	uint8 m_unk033[24];
};

#endif // PETAPP_H
