#ifndef RESOURCEEDITINFO_H
#define RESOURCEEDITINFO_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "resourcefile/resourcestream.h"
#include "resourcefile/resourcetype.h"
#include "tier0/buffer_string.h"
#include "tier0/keyvalues3.h"
#include "tier0/platform.h"
#include "tier0/utlvector.h"

// AMNOTE: Edit info of a compiled resource, the 'RED2' block (KV3, format "generic"), written by the resource compiler
// and read back to decide whether an existing compiled file is up to date. A legacy 'REDI' block (ResourceEditInfoBlock_t) is converted into it on load
// The compiler sorts every list with V_stricmp_fast before it writes the block, and the top-level members of the three KeyValues3 tables by name
class CResourceEditInfo
{
public:
	struct InputDependency_t
	{
		// AMNOTE: Path relative to m_SearchPath, with '/' slashes
		CBufferString m_RelativeFilename;
		// AMNOTE: Directory below the GAMEROOT or CONTENTROOT search path that holds the file (the mod, two levels for "*_addons")
		CBufferString m_SearchPath;
		// AMNOTE: CRC32 of the file contents, 0 when the file is missing
		uint32 m_nFileCRC;
		bool m_bOptional;
		bool m_bFileExists;
		// AMNOTE: Found through the GAME search path instead of CONTENT
		bool m_bIsGameFile;
	};

	struct ArgumentDependency_t
	{
		CBufferString m_ParameterName;
		// AMNOTE: "IntArg", "FloatArg", "StringArg", "BinaryBlobArg", "ImageArg" or "CustomArg"
		CBufferString m_ParameterType;
		uint32 m_nFingerprint;
		// AMNOTE: Fingerprint of the default value the compiler asked with
		uint32 m_nFingerprintDefault;
	};

	struct SpecialDependency_t
	{
		CBufferString m_String;
		CBufferString m_CompilerIdentifier;
		uint32 m_nFingerprint;
		uint32 m_nUserData;
	};

	struct SpecialInputDependency_t
	{
		CBufferString m_CompilerIdentifier;
		// AMNOTE: Relative to the GAMEROOT or CONTENTROOT search path
		CBufferString m_RootRelativePath;
		bool m_bIsGameFile;
		CBufferString m_Special;
		uint32 m_nFingerprint;
		KeyValues3 m_UserData;
	};

	struct AdditionalRelatedFile_t
	{
		CBufferString m_RelativeFilename;
		CBufferString m_SearchPath;
		bool m_bIsGameFile;
	};

public:
	CUtlVector<InputDependency_t> m_InputDependencies;
	CUtlVector<InputDependency_t> m_AdditionalInputDependencies;
	CUtlVector<ArgumentDependency_t> m_ArgumentDependencies;
	CUtlVector<SpecialDependency_t> m_SpecialDependencies;
	CUtlVector<SpecialInputDependency_t> m_SpecialInputDependencies;
	CUtlVector<AdditionalRelatedFile_t> m_AdditionalRelatedFiles;
	// AMNOTE: Resource names of the child resources compiled with this one
	CUtlVector<CBufferString> m_ChildResourceList;
	CUtlVector<CResourceName> m_WeakReferenceList;
	// AMNOTE: The compiler always sets IsChildResource in it, an int32 of 0 or 1
	KeyValues3 m_SearchableUserData;
	// AMNOTE: Table of type name -> table of name -> reference count
	KeyValues3 m_SubassetReferences;
	// AMNOTE: Table of type name -> array of names
	KeyValues3 m_SubassetDefinitions;
	// AMNOTE: Set when the data was converted from a legacy 'REDI' block; not saved
	bool m_unk101;
};

// AMNOTE: The start of a legacy 'REDI' block, older than 'RED2'. No longer written, but still converted into a CResourceEditInfo on load.
// A resource that has a 'RED2' block is read from that one alone
struct ResourceEditInfoBlock_t
{
	struct InputDependency_t
	{
		enum Flags_t : uint32
		{
			FLAG_OPTIONAL = ( 1 << 0 ),
			FLAG_FILE_EXISTS = ( 1 << 1 ),
			FLAG_IS_GAME_FILE = ( 1 << 2 ),
		};

		CResourceString m_RelativeFilename;
		CResourceString m_SearchPath;
		uint32 m_nFileCRC;
		uint32 m_nFlags;
	};

	struct ArgumentDependency_t
	{
		CResourceString m_ParameterName;
		CResourceString m_ParameterType;
		uint32 m_nFingerprint;
		uint32 m_nFingerprintDefault;
	};

	struct SpecialDependency_t
	{
		CResourceString m_String;
		CResourceString m_CompilerIdentifier;
		uint32 m_nFingerprint;
		uint32 m_nUserData;
	};

	struct AdditionalRelatedFile_t
	{
		CResourceString m_RelativeFilename;
		// AMNOTE: Starts with a '*', which is not part of the path, for a game file
		CResourceString m_SearchPath;
	};

	struct ChildResource_t
	{
		// AMNOTE: Not read, likely the resource id
		uint64 m_unk001;
		CResourceString m_Name;
		uint32 m_unk002;
	};

	struct UserDataInt_t
	{
		CResourceString m_Name;
		int32 m_nValue;
	};

	struct UserDataFloat_t
	{
		CResourceString m_Name;
		float32 m_flValue;
	};

	struct UserDataString_t
	{
		CResourceString m_Name;
		CResourceString m_Value;
	};

	CResourceArray<InputDependency_t> m_InputDependencies;
	CResourceArray<InputDependency_t> m_AdditionalInputDependencies;
	CResourceArray<ArgumentDependency_t> m_ArgumentDependencies;
	CResourceArray<SpecialDependency_t> m_SpecialDependencies;
	// AMNOTE: Not read, the type of the elements is not known
	CResourceArray<uint8> m_unk101;
	CResourceArray<AdditionalRelatedFile_t> m_AdditionalRelatedFiles;
	CResourceArray<ChildResource_t> m_ChildResourceList;
	// The three tables go into CResourceEditInfo::m_SearchableUserData
	CResourceArray<UserDataInt_t> m_UserDataInt;
	CResourceArray<UserDataFloat_t> m_UserDataFloat;
	// AMNOTE: "VSInputSignature" is left out of the conversion
	CResourceArray<UserDataString_t> m_UserDataString;
};

#endif // RESOURCEEDITINFO_H
