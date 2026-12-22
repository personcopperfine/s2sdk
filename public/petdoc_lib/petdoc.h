//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Particle system document of the particle editor: the node tree and its undo history
//
//===========================================================================//

#ifndef PETDOC_H
#define PETDOC_H
#ifdef _WIN32
#pragma once
#endif

#include "mathlib/vector.h"
#include "tier0/keyvalues3.h"
#include "tier0/utlvector.h"
#include "tier0/utlstring.h"
#include "tier0/buffer_string.h"
#include "tier0/globalsymbol.h"
#include "toolutils2/toolattr.h"
#include "toolutils2/undohistory.h"

class CUtlBuffer;
class CPetDoc;
class IAsset;
class CPetRootNode;
class CPetChildNode;
class CPetFunctionNode;
class CPetVariableNode;

// How a control point follows an entity
enum ParticleAttachment_t : int
{
	PATTACH_INVALID = -1,
	PATTACH_ABSORIGIN = 0,
	PATTACH_ABSORIGIN_FOLLOW = 1,
	PATTACH_CUSTOMORIGIN = 2,
	PATTACH_CUSTOMORIGIN_FOLLOW = 3,
	PATTACH_POINT = 4,
	PATTACH_POINT_FOLLOW = 5,
	PATTACH_EYES_FOLLOW = 6,
	PATTACH_OVERHEAD_FOLLOW = 7,
	PATTACH_WORLDORIGIN = 8,
	PATTACH_ROOTBONE_FOLLOW = 9,
	PATTACH_RENDERORIGIN_FOLLOW = 10,
	PATTACH_MAIN_VIEW = 11,
	PATTACH_WATERWAKE = 12,
	PATTACH_CENTER_FOLLOW = 13,
	PATTACH_CUSTOM_GAME_STATE_1 = 14,
	PATTACH_HEALTHBAR = 15,
	MAX_PATTACH_TYPES = 16,
};

enum PulseValueType_t : int
{
	PVAL_INVALID = -1,
	PVAL_BOOL = 0,
	PVAL_INT = 1,
	PVAL_FLOAT = 2,
	PVAL_STRING = 3,
	PVAL_VEC2 = 4,
	PVAL_VEC3 = 5,
	PVAL_QANGLE = 6,
	PVAL_VEC3_WORLDSPACE = 7,
	PVAL_VEC4 = 8,
	PVAL_TRANSFORM = 9,
	PVAL_TRANSFORM_WORLDSPACE = 10,
	PVAL_COLOR_RGB = 11,
	PVAL_GAMETIME = 12,
	PVAL_EHANDLE = 13,
	PVAL_RESOURCE = 14,
	PVAL_RESOURCE_NAME = 15,
	PVAL_SNDEVT_GUID = 16,
	PVAL_SNDEVT_NAME = 17,
	PVAL_ENTITY_NAME = 18,
	PVAL_OPAQUE_HANDLE = 19,
	PVAL_TYPESAFE_INT = 20,
	PVAL_MODEL_MATERIAL_GROUP = 21,
	PVAL_CURSOR_FLOW = 22,
	PVAL_VARIANT = 23,
	PVAL_UNKNOWN = 24,
	PVAL_SCHEMA_ENUM = 25,
	PVAL_PANORAMA_PANEL_HANDLE = 26,
	PVAL_TEST_HANDLE = 27,
	PVAL_ARRAY = 28,
	PVAL_TYPESAFE_INT64 = 29,
	PVAL_PARTICLE_EHANDLE = 30,
	PVAL_ANIM_SEQUENCE = 31,
	PVAL_VDATA_CHOICE = 32,
	PVAL_COUNT = 33,
};

// The type of a Pulse value. Copies are deep
class CPulseValueFullType
{
public:
	CPulseValueFullType() : m_nType( PVAL_INVALID ), m_pElementType( NULL ) {}
	CPulseValueFullType( const CPulseValueFullType &other )
		: m_nType( other.m_nType ), m_pElementType( other.m_pElementType ? new CPulseValueFullType( *other.m_pElementType ) : NULL ), m_SubType( other.m_SubType ) {}
	~CPulseValueFullType()
	{
		delete m_pElementType;
		m_pElementType = NULL;
	}

	CPulseValueFullType &operator=( const CPulseValueFullType &other )
	{
		// Copied first, other may be this or an element type of this
		CPulseValueFullType *pElementType = other.m_pElementType ? new CPulseValueFullType( *other.m_pElementType ) : NULL;
		m_nType = other.m_nType;
		m_SubType = other.m_SubType;
		delete m_pElementType;
		m_pElementType = pElementType;
		return *this;
	}

public:
	PulseValueType_t m_nType;
	// AMNOTE: An array's (PVAL_ARRAY) element type, owned, NULL for any other type
	CPulseValueFullType *m_pElementType;
	CGlobalSymbolCaseSensitive m_SubType;
};

// AMNOTE: Incomplete class, only its document and its table are known
class CBasePetNode : public CBaseKV3DataWithFGDClass, public IToolAttrNotifyRoot
{
public:
	// AMNOTE: The node's kind: for a function node the index of the root's node array it is in (0 to 6), 7 for a
	// child, 8 for a variable, 9 for the root
	virtual int unk021() = 0;
	// AMNOTE: Name of the node's schema class: "CParticleSystemDefinition" for the root, "ParticleChildrenInfo_t" for
	// a child, "ParticleNamedValueSource_t" for a variable, the table's "_class" for a function
	virtual const char *GetClassName() = 0;
	// AMNOTE: True only for a child, the root, a function, a variable node
	virtual bool unk121() = 0;
	virtual bool unk122() = 0;
	virtual bool unk123() = 0;
	virtual bool unk124() = 0;
	// AMNOTE: this when the node is of the class, else NULL
	virtual CPetChildNode *unk125() = 0;
	virtual CPetRootNode *unk126() = 0;
	virtual CPetFunctionNode *unk127() = 0;
	virtual CPetVariableNode *unk128() = 0;
	// AMNOTE: m_unk003
	virtual KeyValues3 *unk129() = 0;
	virtual KeyValues3 *unk1210() = 0;
	// AMNOTE: Copies the node's KeyValues3 into pOut; the root writes its node arrays with it
	virtual void unk1211( KeyValues3 *pOut ) = 0;
	// AMNOTE: Replaces the node's KeyValues3 by a copy of pIn; the root reads its node arrays with it
	virtual void unk1212( const KeyValues3 *pIn ) = 0;
	// AMNOTE: False when the node's m_bDisableOperator (a child's m_bDisableChild) is set
	virtual bool unk1213() = 0;
	// AMNOTE: Sets the node's m_bDisableOperator (a child's m_bDisableChild) to !bEnabled
	virtual void unk1214( bool bEnabled ) = 0;
	// AMNOTE: Writes the node's row of the function list: its name into pName (the definition's friendly name, a
	// child's file name), its value into pValue, "Edit node" into pUnk
	virtual void unk1215( CBufferString *pName, CBufferString *pValue, CBufferString *pUnk ) = 0;

public:
	// AMNOTE: The document the node belongs to
	CPetDoc *m_unk001;
	uint64 m_unk002;
	// AMNOTE: The node's table, an instance of its schema class
	KeyValues3 m_unk003;
};

// A control point or a named parameter of a particle system
struct ParticleParamID_t
{
	// AMNOTE: The control point's number, -1 for a named parameter
	int m_nIndex;
	// AMNOTE: 0 for a control point
	uint32 m_nNameHash;
	// AMNOTE: NULL for a control point
	CGlobalSymbolCaseSensitive m_Name;
};

// AMNOTE: Name not known. What a control point follows in the preview, an entry of a configuration's m_drivers
struct PetControlPointDriver_t
{
	ParticleParamID_t m_iControlPoint;
	ParticleAttachment_t m_iAttachType;
	CUtlString m_attachmentName;
	Vector m_vecOffset;
	QAngle m_angOffset;
	// AMNOTE: "self", "parent" or "self_with_wearables"
	CUtlString m_entityName;
};

struct ParticlePreviewBodyGroup_t
{
	CUtlString m_bodyGroupName;
	int m_nValue;
};

// AMNOTE: Name not known. What the preview shows the system on. A session has one, a configuration's m_previewState is
// a copy of it
struct PetPreviewState_t
{
	CUtlString m_previewModel;
	// AMNOTE: The low 16 bits are an economy item's definition index, bit 31 leaves its display set out
	int m_nModSpecificData;
	// AMNOTE: 0 none, 1 grid, 2 plane
	int m_groundType;
	CUtlString m_sequenceName;
	int m_nFireParticleOnSequenceFrame;
	CUtlString m_hitboxSetName;
	CUtlString m_materialGroupName;
	// AMNOTE: Only the body groups whose value isn't 0
	CUtlVector< ParticlePreviewBodyGroup_t > m_vecBodyGroups;
	float m_flPlaybackSpeed;
	float m_flParticleSimulationRate;
	bool m_bShouldDrawHitboxes;
	bool m_bShouldDrawAttachments;
	bool m_bShouldDrawAttachmentNames;
	bool m_bShouldDrawControlPointAxes;
	bool m_bAnimationNonLooping;
	bool m_bSequenceNameIsAnimClipPath;
	Vector m_vecPreviewGravity;
	Vector m_vecPreviewWind;
};

// AMNOTE: Name not known. An entry of the table's m_controlPointConfigurations
struct PetControlPointConfiguration_t
{
	CUtlString m_name;
	CUtlVector< PetControlPointDriver_t > m_drivers;
	PetPreviewState_t m_previewState;
};

// AMNOTE: The particle system the document edits: its table holds the system's own properties, its nodes and
// control point configurations are kept apart and written back into it on save
class CPetRootNode : public CBasePetNode
{
public:
	// AMNOTE: The nodes by kind (CBasePetNode::unk021), the file's m_PreEmissionOperators, m_Emitters,
	// m_Initializers, m_Operators, m_ForceGenerators, m_Constraints, m_Renderers, m_Children and m_NamedValueLocals
	CUtlVector< CBasePetNode * > m_unk011[9];
	CUtlVector< PetControlPointConfiguration_t * > m_controlPointConfigurations;
};

// AMNOTE: A child system of the root's m_Children: its table is a ParticleChildrenInfo_t (m_ChildRef, m_flDelay, ...)
class CPetChildNode : public CBasePetNode
{
};

// AMNOTE: A function of the system (an operator, initializer, emitter, renderer, ...): its table is an instance of
// the function's class
class CPetFunctionNode : public CBasePetNode
{
public:
	// AMNOTE: The root's node array it is in (0 to 6), unk021 returns it
	int m_unk011;
};

// AMNOTE: Incomplete class, a variable of the root's m_NamedValueLocals: its table is a ParticleNamedValueSource_t.
// Only where its two tool attributes are is known
class CPetVariableNode : public CBasePetNode
{
public:
	// AMNOTE: The attribute m_ValueType, a CPetEditableType (a CPulseEditableType)
	uint8 m_unk011[112];
	// AMNOTE: The attribute m_DefaultConfig, a CPetVariableConfiguration (m_ConfigName, m_iAttachType,
	// m_strEntityScope, m_strAttachmentName, m_BoundValuePath)
	uint8 m_unk012[88];
};

struct PetDocSelection_t
{
	// AMNOTE: Kind of the selected node
	int m_unk001;
	// AMNOTE: The node's index within its kind's array, 0 for the root
	int m_unk002;
};

// AMNOTE: Incomplete class, its event dispatcher and its set of changed nodes are not known
class CPetDoc : public CBaseUndoable, public IUndoListener
{
public:
	// AMNOTE: Records the document in the open step of m_pUndoHistory
	virtual void unk021() = 0;

	// Starts a new undo step labelled pszLabel; the whole document is recorded in it. bNotify posts the document modified
	// event. There is no end call: the step stays open until the next one starts
	void BeginUndoStep( const char *pszLabel, bool bNotify );
	// Adds a function of the schema class pszClass to the root's array nFunctionType, in an "Add %s '%s'" undo step
	// labelled with pszDisplayName (pszClass when it is NULL or empty)
	// AMNOTE: pUnk is a field of the picker item, not known
	CPetFunctionNode *AddFunctionNode( const char *pszDisplayName, const char *pszClass, int nFunctionType, void *pUnk );
	// Removes pNode from the root's array nFunctionType and deletes it, in a "Remove '%s'" undo step
	void RemoveNode( int nFunctionType, CBasePetNode *pNode );
	// Moves pNode within its array, in a "Move '%s'" undo step. nIndex is the slot to insert at, counted before pNode is
	// taken out: 0 to the array's count. It is not range checked, and m_Selection is not updated
	void MoveNode( CBasePetNode *pNode, int nIndex );
	// Adds a variable to the root's m_NamedValueLocals, in an "Add Variable %s" undo step. m_pUndoHistory must not be
	// NULL, and neither the name nor the type is checked
	CPetVariableNode *AddVariable( const char *pszName, CPulseValueFullType type );
	// Replaces the selection with pNode, in a "Select Element" undo step when bUndoStep is set. Pass m_pRoot for the
	// system's base properties
	// AMNOTE: pNode must be m_pRoot or a current member of its arrays, else an entry of kind 9 and index -1 is stored,
	// which the editor cannot resolve. Read m_Selection for the outcome
	void SelectNode( CBasePetNode *pNode, bool bUndoStep );
	// Adds pNode to the selection, in an "Add Element To Selection" undo step when bUndoStep is set. Nothing is posted
	// when it is selected already
	// AMNOTE: The same rule for pNode as SelectNode
	void AddNodeToSelection( CBasePetNode *pNode, bool bUndoStep );
	// Takes pNode out of the selection, in a "Deselect Element" undo step when bUndoStep is set
	void DeselectNode( CBasePetNode *pNode, bool bUndoStep );
	// Selects the root, always in a "Select Base Properties" undo step
	void SelectBaseProperties();
	// Moves the system to the editor's behavior version and replaces the classes the version has no longer, in an
	// "Update to Current Version" undo step
	void UpdateToCurrentVersion();
	// Enables or disables pNode, in a "Toggle %s" undo step
	void ToggleNode( CBasePetNode *pNode, bool bEnabled );
	// Adds a child system referencing pAsset, in an "Add Child" undo step
	CPetChildNode *AddChild( IAsset *pAsset );
	// Points pChild at pAsset, in a "Set Child" undo step
	CPetChildNode *SetChild( CPetChildNode *pChild, IAsset *pAsset );
	// Adds the nodes of a clipboard table: "System_Definition" for the root's values and one array per function type
	void Paste( const KeyValues3 *pClipboard );
	// Writes the document to pszFileName as KV3 text; false with the reason in pError when it fails
	// AMNOTE: pUnk is a std::function the session passes
	bool SaveToFile( const char *pszFileName, CUtlString *pError, void *pUnk );
	// Writes the same text to buf
	// AMNOTE: pUnk as for SaveToFile. It is a std::function of the KeyValues3 about to be written, called unless it is empty
	bool SaveToBuffer( CUtlBuffer &buf, CUtlString *pError, void *pUnk );

public:
	// AMNOTE: The event target that receives the document's events after m_unk002 (the one the application holds and
	// its sessions share), NULL for an undo snapshot
	void *m_unk001;
	// AMNOTE: The document's event dispatcher
	uint8 m_unk002[72];
	// AMNOTE: No event is posted while it is above 0
	int m_unk003;
	CUtlVector< PetDocSelection_t > m_Selection;
	CPetRootNode *m_pRoot;
	CUndoHistory *m_pUndoHistory;
	// AMNOTE: m_pUndoHistory's partner
	CUndoHistory *m_unk101;
	// AMNOTE: A string per renderer node ("Unused" for an empty one), rebuilt after a change and on undo
	CUtlVector< CUtlString > m_unk102;
	// AMNOTE: The nodes changed since m_unk102 was rebuilt, a 32-byte set
	uint8 m_unk103[32];
};

#endif // PETDOC_H
