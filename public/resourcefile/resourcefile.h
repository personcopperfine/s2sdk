#ifndef RESOURCEFILE_H
#define RESOURCEFILE_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "tier0/platform.h"

// One entry of the block table of a compiled resource file
struct ResourceBlockEntry_t
{
	// Resolves the relative offset of m_nOffset; NULL when it is 0
	const void *GetData() const { return m_nOffset ? (const uint8 *)&m_nOffset + m_nOffset : nullptr; }

	// FourCC of the block, like 'DATA', 'RED2' or 'RERL'
	uint32 m_nBlockID;
	// Offset of the block data, relative to this member
	int32 m_nOffset;
	uint32 m_nSize;
};

// Start of a compiled resource file. The block table follows it, then the blocks in table order,
// each aligned (DATA and KV3 blocks to 16 bytes, padded with zeroes); the streaming data follows
// the last block, at m_nNonStreamingDataSize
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
	// AMNOTE: Version of the resource type's data, set by its compiler; 0 when the compiler sets none
	uint16 m_nVersion;
	// Offset of the block table, relative to this member
	int32 m_nBlockOffset;
	uint32 m_nBlockCount;
};

#endif // RESOURCEFILE_H
