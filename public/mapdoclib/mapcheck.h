//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The map checks of a Hammer map document ("Check Map For Problems")
//
//===========================================================================//

#ifndef MAPCHECK_H
#define MAPCHECK_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapDoc;
class CMapNode;
class CMapCheckIssueInfo;
class CMapWorldCheckContext;

// AMNOTE: How serious a problem is (the registered Qt type "MapCheckSeverity_t"); the problems list names the
// values "Info", "Warning" and "Error". The value names are chosen
enum MapCheckSeverity_t
{
	MAP_CHECK_SEVERITY_INFO = 0,
	MAP_CHECK_SEVERITY_WARNING = 1,
	MAP_CHECK_SEVERITY_ERROR = 2,
};

// AMNOTE: A kind of problem. Each kind is one object that every problem of the kind points at:
// CMapCheckIssue_InvalidParent, _MissingReference, _Duplicates, _NavLinks, _MovableNavMesh, _NonPathNodePathClass,
// _BoundingBoxes, _PlayerStart, _MissingTarget, _InvalidMaterial, _UnusedKeyValues, _EmptyEntities, _ProxyCycle,
// _InvalidOutput (through the abstract CMapCheckIssue, which adds the fix) and CMapCheckIssue_FixedStrings
abstract_class IMapCheckIssue
{
public:
	virtual ~IMapCheckIssue() {}
	virtual MapCheckSeverity_t GetSeverity() = 0;
	// AMNOTE: The kind's name: the problems list's "Type" column ("Empty Entity", "Invalid Target", ...)
	virtual const char *GetName() = 0;
	// AMNOTE: The kind's explanation for one problem: what is wrong and what a fix does (the dialog's text box)
	virtual void GetHelp( CMapCheckIssueInfo *pInfo, CUtlString *pOut ) = 0;
	// AMNOTE: The one-line description of one problem: the problems list's "Description" column
	virtual void Describe( CMapCheckIssueInfo *pInfo, CUtlString *pOut ) = 0;
	// AMNOTE: The kind can fix a problem (CMapCheckIssue_FixedStrings answers false, every other kind true)
	virtual bool CanFix() = 0;
};

// AMNOTE: One problem a check reported
abstract_class IMapCheckIssueInfo
{
public:
	virtual ~IMapCheckIssueInfo() {}
	virtual IMapCheckIssue *GetIssue() = 0;
	// AMNOTE: The node the problem is about: the node handle, else the node with m_nNodeID in the context's root; NULL
	// when there is none
	virtual CMapNode *GetNode() = 0;
	virtual CMapWorldCheckContext *GetContext() = 0;
	virtual bool unk001() = 0;
};

// AMNOTE: The problem the check functions create (CMapWorldCheckContext's report function, 0x50 bytes)
class CMapCheckIssueInfo : public IMapCheckIssueInfo
{
public:
	IMapCheckIssue *m_pIssue;
	// AMNOTE: The fix of this problem ran and succeeded
	bool m_bFixed;
	uint8 m_unk101[7];
	// AMNOTE: The handle of the node the problem is about: two list links, the node, the handle's own address
	void *m_unk102[2];
	CMapNode *m_pNode;
	void *m_unk103;
	// AMNOTE: The node's id in the context's map (the node's id at the report), 0 without a node
	int m_nNodeID;
	uint8 m_unk104[4];
	// AMNOTE: What the problem is about when it is not a node
	void *m_unk105;
	CMapWorldCheckContext *m_pContext;
};

// AMNOTE: Incomplete class, only the document, the root node, the name and the problems are known. The checks of one
// map: the active map, or a prefab's map; one object of 0xB8 bytes per map a check run looks at
class CMapWorldCheckContext
{
public:
	virtual ~CMapWorldCheckContext() {}
	// AMNOTE: Reports one problem: creates a CMapCheckIssueInfo for the object the first argument names (may be NULL)
	// and the kind (the second) and appends it to m_Issues
	virtual CMapCheckIssueInfo *unk001( void *, IMapCheckIssue * ) = 0;
	virtual uint32 unk002() = 0;
	// AMNOTE: m_Name
	virtual const char *GetName() = 0;
	// AMNOTE: The context's root node is the document's root: the context is the active map, not a prefab's
	virtual bool unk003() = 0;
	virtual void *unk004() = 0;
	virtual void *unk005() = 0;
	virtual void unk006() = 0;
	virtual bool unk007( void *, void *, uint32 ) = 0;
	virtual bool unk008( void *, void * ) = 0;
	virtual bool unk009() = 0;

	CMapDoc *m_pDoc;
	// AMNOTE: The handle of the context's root node (the world, or a prefab's world): two list links, the node, the
	// handle's own address
	void *m_unk101[2];
	CMapNode *m_pRoot;
	void *m_unk102;
	// AMNOTE: The path of node ids from the document's world to the root
	uint8 m_unk103[32];
	CUtlVector< int > m_unk104;
	// AMNOTE: The map's path relative to the CONTENT search path
	CUtlString m_Name;
	// AMNOTE: The nodes the checks look at
	CUtlVector< CMapNode * > m_unk105;
	CUtlVector< void * > m_unk106;
	// AMNOTE: The problems reported so far
	CUtlVector< CMapCheckIssueInfo * > m_Issues;
};

// AMNOTE: The result of a check run, the member at +0x70 of the problems dialog (CQMapCheckDlg). The run function
// (MapCheckRun_Run: run, document, mask, progress listener or NULL) frees the contexts of the run before, then
// creates one context for the document's map and one per prefab map it references and runs every check on each;
// mask bit 0 checks only the visible nodes, bit 1 only the active map or prefab. With a NULL document it only
// frees the contexts. The name is chosen
struct MapCheckRun_t
{
	void *m_unk001;
	CUtlVector< CMapWorldCheckContext * > m_Contexts;
};

#endif // MAPCHECK_H
