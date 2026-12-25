#ifndef RESOURCESTREAM_H
#define RESOURCESTREAM_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "tier0/platform.h"

#include <string.h>

// Offset of a string, relative to this member. 0 means an empty string
class CResourceString
{
public:
	const char *Get() const { return m_nOffset ? (const char *)&m_nOffset + m_nOffset : ""; }

	int32 m_nOffset;
};

// Offset of a T, relative to this member. 0 means NULL
template < class T >
class CResourcePointer
{
public:
	T *Get() const { return m_nOffset ? (T *)( (uint8 *)&m_nOffset + m_nOffset ) : nullptr; }
	void Set( const T *pTarget ) { m_nOffset = pTarget ? (int32)( (const uint8 *)pTarget - (const uint8 *)&m_nOffset ) : 0; }

	int32 m_nOffset;
};

// m_nCount elements of T, the first at m_nOffset relative to this member. m_nOffset is 0 when m_nCount is 0
template < class T >
class CResourceArray
{
public:
	T *Base() const { return m_nOffset ? (T *)( (uint8 *)&m_nOffset + m_nOffset ) : nullptr; }
	uint32 Count() const { return m_nCount; }
	T &operator[]( uint32 i ) const { return Base()[i]; }

	int32 m_nOffset;
	uint32 m_nCount;
};

// AMNOTE: A growing byte buffer that a resource is written into. Offsets inside the written data are
// relative to their own position (int32, 0 means null), so the buffer can move or grow without fixups.
// The buffer starts zeroed and bytes are never taken back, so newly allocated bytes read as zero.
// The engine exports none of these classes: use the streams it hands out
class CResourceStreamBase
{
public:
	virtual ~CResourceStreamBase() {}

	// AMNOTE: Makes at least nNewCommit bytes from the start of the buffer writable; fatal error when it can't
	virtual void Commit( uint32 nNewCommit ) = 0;

	// Reserves nSize bytes at the end of the data, unaligned, and returns their start
	uint8 *Allocate( uint32 nSize )
	{
		if ( m_nAllocated < m_nUsed + nSize )
			Commit( m_nUsed + nSize );

		uint8 *pData = m_pData + m_nUsed;
		m_nUsed += nSize;
		return pData;
	}

	// Copies the string with its terminator to the end of the data, unaligned, and points pString at it.
	// An empty string writes nothing and stores 0
	// AMNOTE: pString must stay valid across a Commit; it does for streams whose data never moves
	void WriteString( CResourceString *pString, const char *pszValue )
	{
		uint32 nLength = pszValue ? (uint32)strlen( pszValue ) : 0;
		if ( nLength == 0 )
		{
			pString->m_nOffset = 0;
			return;
		}

		uint8 *pDest = Allocate( nLength + 1 );
		memcpy( pDest, pszValue, nLength + 1 );
		pString->m_nOffset = (int32)( pDest - (uint8 *)&pString->m_nOffset );
	}

public:
	uint8 *m_pData;
	uint32 m_nAllocated;
	uint32 m_nUsed;
};

abstract_class CResourceStream : public CResourceStreamBase
{
public:
	// Pads the data with zeroes until its size minus nOffset is a multiple of nAlignment, a power of two
	void Align( uint32 nAlignment, int nOffset = 0 )
	{
		if ( m_unk002 < nAlignment )
			m_unk002 = nAlignment;

		if ( nAlignment & ( nAlignment - 1 ) )
			Plat_FatalError( "Wrong alignment %d\n", nAlignment );

		int nPadding = ( nOffset - (int)m_nUsed ) & ( nAlignment - 1 );
		if ( nPadding > 0 )
			memset( Allocate( nPadding ), 0, nPadding );
	}

	// Aligns the data to nAlignment and reserves nCount elements of T for pArray. Stores offset 0 when nCount is 0
	// AMNOTE: pArray must stay valid across a Commit; it does for streams whose data never moves
	template < class T >
	T *AllocateArray( CResourceArray< T > *pArray, uint32 nCount, uint32 nAlignment = alignof( T ) )
	{
		Align( nAlignment );
		T *pElements = (T *)Allocate( nCount * sizeof( T ) );
		pArray->m_nOffset = nCount ? (int32)( (uint8 *)pElements - (uint8 *)&pArray->m_nOffset ) : 0;
		pArray->m_nCount = nCount;
		return pElements;
	}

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
