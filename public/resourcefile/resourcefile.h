#ifndef RESOURCEFILE_H
#define RESOURCEFILE_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "resourcefile/resourcestream.h"
#include "resourcefile/resourcetype.h"
#include "tier0/platform.h"

// One entry of the block table of a compiled resource file
struct ResourceBlockEntry_t
{
	// Resolves the relative offset of m_nOffset; NULL when it is 0
	const void *GetData() const { return m_nOffset ? (const uint8 *)&m_nOffset + m_nOffset : nullptr; }

	// FourCC of the block, like 'DATA', 'RED2' or 'RERL'
	uint32 m_nBlockID;
	// Offset of the block data, relative to this member; not 0 for an empty block
	int32 m_nOffset;
	uint32 m_nSize;
};

// Start of a compiled resource file. The block table follows it, then the blocks in table order,
// each padded with zeroes to its alignment from the file start ('RERL' 4, 'RED2' and 'DATA' 16, other blocks
// the alignment they were added with). Nothing pads the end of the last block: the streaming data follows it
// directly, at m_nNonStreamingDataSize, which need not be aligned
struct ResourceFileHeader_t
{
	// Resolves the relative offset of m_nBlockOffset; NULL when it is 0
	const ResourceBlockEntry_t *GetBlocks() const { return m_nBlockOffset ? (const ResourceBlockEntry_t *)( (const uint8 *)&m_nBlockOffset + m_nBlockOffset ) : nullptr; }

	// Returns the first block with this FourCC, or NULL
	const ResourceBlockEntry_t *FindBlock( uint32 nBlockID ) const
	{
		const ResourceBlockEntry_t *pBlocks = GetBlocks();
		for ( uint32 i = 0; pBlocks && i < m_nBlockCount; i++ )
		{
			if ( pBlocks[i].m_nBlockID == nBlockID )
				return &pBlocks[i];
		}

		return nullptr;
	}

	// Size of the header, the block table and the blocks, padding included
	uint32 m_nNonStreamingDataSize;
	// AMNOTE: Always 12; readers refuse other values
	uint16 m_nHeaderVersion;
	// AMNOTE: Version of the resource type's data, set by its compiler; 0 when the compiler sets none.
	// Only the type's loader reads it: most refuse a version they don't expect, some pick a layout by it and some ignore it
	uint16 m_nVersion;
	// Offset of the block table, relative to this member
	int32 m_nBlockOffset;
	uint32 m_nBlockCount;
};

// One external reference of a compiled resource file
struct ResourceRefInfo_t
{
	// CResourceName::GetId() of the referenced resource
	ResourceId_t m_ResourceId;
	CResourceString m_ResourceName;
};

// Content of the 'RERL' block: the resources this one holds strong references to, each one once and sorted by name
// with V_stricmp_fast. The entries follow aligned to 8, then their names, unaligned and in the same order.
// The block is left out when there are no references
struct ResourceExtRefList_t
{
	// Returns the entry with this id, or NULL
	const ResourceRefInfo_t *FindEntry( ResourceId_t id ) const
	{
		for ( uint32 i = 0; i < m_ResourceRefInfoList.Count(); i++ )
		{
			if ( m_ResourceRefInfoList[i].m_ResourceId.m_Value == id.m_Value )
				return &m_ResourceRefInfoList[i];
		}

		return nullptr;
	}

	CResourceArray<ResourceRefInfo_t> m_ResourceRefInfoList;
};

#endif // RESOURCEFILE_H
