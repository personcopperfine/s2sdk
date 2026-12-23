//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The particle editor tool (pet): "Convert Control Point to Variable"
//
//===========================================================================//

#ifndef PETCONVERTCP_H
#define PETCONVERTCP_H
#ifdef _WIN32
#pragma once
#endif

#include "petdoc_lib/petdoc.h"
#include "tier0/buffer_string.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

class CPetSession;
class IAsset;
struct PetConvertCPState_t;

// AMNOTE: The member names are not known
struct PetNodeLink_t
{
	IAsset *m_pAsset;
	// AMNOTE: CPetRootNode's array the node is in, 9 for none
	int m_nFunctionType;
	// AMNOTE: -1 for the file only
	int m_nIndex;
};

// What a message is about
// AMNOTE: The class template CErrorContextValue< PetNodeLink_t > of the binary; its member names are not known
class CPetNodeErrorContext
{
public:
	virtual ~CPetNodeErrorContext() {}

public:
	PetNodeLink_t m_Value;
	// AMNOTE: "Pet Node"
	const char *m_pszKind;
};

// AMNOTE: Name not known
struct ErrorMessageUnk_t
{
	CBufferString m_Text;
	// AMNOTE: 0 information, 1 warning, 2 error
	int m_nSeverity;
	// AMNOTE: The file, line and column the message names, unset in the conversion's
	CUtlString m_FileName;
	int m_nLine;
	int m_nColumn;
	// AMNOTE: Owned, a CPetNodeErrorContext in the conversion's messages, or NULL
	void *m_pContext;
};

// AMNOTE: The names of the virtuals and members are not known
class CErrorMessageList
{
public:
	// AMNOTE: Copies the message in and counts it
	virtual void unk001( const ErrorMessageUnk_t *pMessage );
	virtual void unk002();

public:
	// AMNOTE: Receives every message too, or NULL
	CErrorMessageList *m_pNext;
	int m_nErrors;
	int m_nWarnings;
	int m_nInfos;
	CUtlVector< ErrorMessageUnk_t > m_Messages;
};

// One step of the conversion: the variable and its undo step, a field's conversion, or the closing event
// AMNOTE: The member names are not known
class CDocumentModifyStepBase
{
public:
	virtual ~CDocumentModifyStepBase() {}
	// AMNOTE: Without bExecute it only checks and reports. 0 it failed, 1 it is or would be done, 2 it does not apply.
	// A step that is executed opens its file in the editor and makes it the active session, with its window raised
	virtual int unk002( bool bExecute, PetConvertCPState_t *pState, CErrorMessageList *pMessages ) = 0;

public:
	IAsset *m_pAsset;
	// AMNOTE: As in PetNodeLink_t
	int m_nFunctionType;
	int m_nIndex;
};

// AMNOTE: Name not known. A file the conversion looks at
struct PetConvertCPFile_t
{
	CUtlString m_Name;
	IAsset *m_pAsset;
	// AMNOTE: Set while the steps are made, NULL for a file that is not open
	CPetSession *m_pSession;
	// AMNOTE: The conversion's own copy of the document, owned
	CPetDoc *m_pDoc;
	// AMNOTE: Owned, in the order they run
	CUtlVector< CDocumentModifyStepBase * > m_Steps;
};

// AMNOTE: Name not known. A conversion, the dialog makes one for a control point. A state is good for one run
struct PetConvertCPState_t
{
	int m_nControlPoint;
	CUtlString m_VariableName;
	// AMNOTE: PVAL_INVALID until something reads the control point; the steps do not check for it
	CPulseValueFullType m_VariableType;
	// AMNOTE: Owned: the file itself, every system above it and every system below it
	CUtlVector< PetConvertCPFile_t * > m_Files;
	bool m_bExecuted;
	CErrorMessageList m_BuildMessages;
	CErrorMessageList m_CheckMessages;
	CErrorMessageList m_ExecuteMessages;
};

#endif // PETCONVERTCP_H
