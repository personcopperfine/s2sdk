#ifndef RESOURCESTREAM_H
#define RESOURCESTREAM_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "tier0/platform.h"

// AMNOTE: A growing byte buffer that a resource is written into. Offsets inside the written data are
// relative to their own position (int32, 0 means null), so the buffer can move or grow without fixups.
// The engine exports none of these classes: use the streams it hands out
class CResourceStreamBase
{
public:
	virtual ~CResourceStreamBase() {}

	// AMNOTE: Makes at least nNewCommit bytes from the start of the buffer writable; fatal error when it can't
	virtual void Commit( uint32 nNewCommit ) = 0;

public:
	uint8 *m_pData;
	uint32 m_nAllocated;
	uint32 m_nUsed;
};

abstract_class CResourceStream : public CResourceStreamBase
{
public:
	// AMNOTE: Set to 3 on construction
	uint32 m_unk001;
	// AMNOTE: Largest alignment requested so far, starts at 4
	uint32 m_unk002;
};

// AMNOTE: Reserves address space up front and commits it in 64 KB steps, the data never moves
abstract_class CResourceStreamVM : public CResourceStream
{
public:
	uint32 m_nReserved;
	// AMNOTE: Memory allocator stats id for the committed memory, -1 for none
	uint32 m_nAllocId;
};

// AMNOTE: Fixed size buffer, writing past its end is a fatal error
abstract_class CResourceStreamFixed : public CResourceStream
{
public:
	bool m_bOwnsMemory;
};

#endif // RESOURCESTREAM_H
