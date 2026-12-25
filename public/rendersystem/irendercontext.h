//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: Render context: records and submits GPU work (draws, dispatches, copies, queries) for a render device
//
//===========================================================================//

#ifndef IRENDERCONTEXT_H
#define IRENDERCONTEXT_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/basetypes.h"
#include "tier0/recttypes.h"
#include "rendersystem/rendersystemtypes.h"

struct BufferDesc_t;
class CBarrierHelperVulkan;

abstract_class IRenderContext
{
public:
	// AMNOTE: Likely resets bound state selected by a bit mask: bits 0x1, 0x4, 0x20 and 0x10000 unbind shader
	// stages 0, 2, 3 and 4 through unk2012, bit 0x2 unbinds through unk2011; bits 0x80, 0x100 and 0x200
	// reset further state.
	virtual void unk001( int nUnk ) = 0;

	// AMNOTE: Likely binds render targets: reads a 128-byte state block that ends in a 16-bit count,
	// skips the work when it equals the state already bound.
	virtual void unk002( const void *pUnk ) = 0;

	// AMNOTE: Likely resolves a rect of the render target held in the context into pDstTexture.
	// Logs and does nothing when the rect lies outside the source render target.
	virtual void unk003( const int *pSrcRect, int nUnk1, int nUnk2, void *pDstTexture ) = 0;

	// AMNOTE: Same as unk003, but the source render target is the one stored at index nSrcIndex.
	virtual void unk004( int nSrcIndex, const int *pSrcRect, int nUnk1, int nUnk2, void *pDstTexture ) = 0;

	virtual int unk005( int nUnk ) = 0;

	// AMNOTE: Logs an error when the texture has no GPU image.
	virtual void ClearUnorderedAccessViewUint( void *pTexture, int nUnk, const uint32 *pValues ) = 0;

	// AMNOTE: Logs an error when the texture has no GPU image.
	virtual void ClearUnorderedAccessViewFloat( void *pTexture, int nUnk, const float *pValues ) = 0;

	// AMNOTE: Likely marks the selected attachments' contents as not needed: nFlags bit 0 sets the load op and
	// bit 1 the store op to don't-care (Vulkan values 2 and 1). nGroupMask selects the attachments (one
	// bit each, only when its entry is non-null; bit 8 and bit 9 for two more).
	virtual void unk201( int nGroupMask, uint8 nFlags ) = 0;

	// AMNOTE: Does nothing.
	virtual void unk202() = 0;

	// AMNOTE: Likely sets one viewport of the given position and size (depth range 0 to 1), then
	// forwards pUnk to another method. bUnk skips a count of the pixels outside the viewport.
	virtual uint32 unk203( const void *pUnk, int nX, int nY, int nWidth, int nHeight, bool bUnk ) = 0;

	// AMNOTE: Likely ends the current command buffer, then submits it.
	virtual uint64 unk204() = 0;

	// AMNOTE: Likely ends the current command buffer; returns the current command stream chunk (likely) and
	// detaches it from the context, or null when there is none.
	virtual void *unk205() = 0;

	// AMNOTE: Appends an 8-byte value to a list kept on the current command list object (likely a command stream
	// chunk); creates that object when there is none.
	virtual void unk206( void *pUnk ) = 0;

	// AMNOTE: Appends an 8-byte value to a second list kept on the current command list object (likely a command
	// stream chunk); creates that object when there is none.
	virtual void unk207( void *pUnk ) = 0;

	// AMNOTE: Copies out the 28-byte element nIndex of the array that unk209 sets (likely the viewports).
	virtual void unk208( void *pOut, int nIndex ) = 0;

	// AMNOTE: Likely sets the viewports: nCount elements of 28 bytes each; the first dword is
	// not compared, the four ints after it are position and size, the two floats the depth range.
	virtual void unk209( int nCount, const void *pElements ) = 0;

	// AMNOTE: Likely sets the scissor rects: nCount rects of four ints (x, y, width, height). A negative
	// x or y is clamped to zero and taken off the width or height.
	virtual void unk2010( int nCount, const int *pRects ) = 0;

	// AMNOTE: Likely binds a shader with a fixed first parameter of 1 (see unk2012).
	virtual void unk2011( void *pShader, void *pUnk, const void *pUnk2 ) = 0;

	// AMNOTE: Likely binds a shader to a stage; passing null as pShader unbinds that stage.
	virtual void unk2012( uint32 nStage, void *pShader ) = 0;

	// AMNOTE: Same as unk2014 with nSlice passed as -1.
	virtual void unk2013( uint32 nIndex, void *pTexture, uint8 nUnk1, int nGroup, uint8 nUnk2, int nUnk3 ) = 0;

	// AMNOTE: Likely binds pTexture for shader reads at entry nIndex of group nGroup as a view (nSlice -1 likely
	// meaning the whole texture).
	virtual void unk2014( uint32 nIndex, void *pTexture, int nSlice, uint8 nUnk1, int nGroup, uint8 nUnk2, int nUnk3 ) = 0;

	// AMNOTE: pBindings points at an array of nCount 32-byte entries; each entry holds a
	// texture pointer (likely a texture resource), a buffer pointer, and a flag that selects
	// which of the two is bound.
	virtual void unk2015( uint32 nFirst, int nCount, const void *pBindings, int nTableIndex ) = 0;

	// AMNOTE: Takes the same 32-byte entries as unk2015, writing them into a separate binding table.
	virtual void unk2016( int nFirst, int nCount, const void *pBindings, int nTableIndex ) = 0;

	// AMNOTE: Binds a single texture (likely); forwards the resolved texture, a code (5, 1 or
	// 1000117000), a byte read from the texture's data, a value of 1, 2 or 6 and nArg4 to another
	// context function.
	virtual void unk2017( const void *pTexture, uint8 nArg2, uint32 nArg3, int nArg4 ) = 0;

	// AMNOTE: Builds a sampler state (likely) from five small fields and binds it (likely) with a
	// fixed trailing selector of 0.
	virtual void unk2018( uint32 nFirst, uint8 nArg1, uint8 nArg2, uint8 nArg3, uint8 nArg4, uint8 nArg5 ) = 0;

	// AMNOTE: Same as unk2018, with a fixed trailing selector of 1.
	virtual void unk2019( uint32 nFirst, uint8 nArg1, uint8 nArg2, uint8 nArg3, uint8 nArg4, uint8 nArg5 ) = 0;

	// AMNOTE: pDesc points at a 12-byte (three dword) sampler state description (likely).
	virtual void unk2020( uint32 nFirst, const void *pDesc, int nTableIndex ) = 0;

	// AMNOTE: pDescs points at an array of nCount 12-byte sampler state descriptions (likely).
	virtual void unk2021( uint32 nFirst, int nCount, const void *pDescs, int nTableIndex ) = 0;

	// AMNOTE: pEntries holds nCount 8-byte entries, either a tagged value (low bit set) or a
	// pointer to a handle node; a null entry selects a default.
	virtual void unk2022( uint32 nFirst, int nCount, const uint64 *pEntries, uint64 nArg4, uint64 nArg5 ) = 0;

	// AMNOTE: Returns the tagged value unk2022 accepts in pEntries (likely). pHandle is a handle
	// node whose data holds a pointer at +88 and an int at +96.
	virtual uint64 unk2023( const void *pHandle, int nArg2, uint64 nArg3 ) = 0;

	// AMNOTE: Copies one block of nSize bytes into the buffer; nSize is clamped to the buffer size
	// when the buffer's mode field is 1; otherwise nSize must equal the buffer size or nothing is
	// copied.
	virtual void unk2024( void *pBuffer, const void *pData, uint32 nSize ) = 0;

	// AMNOTE: Copies nCount blocks of nSize bytes, one per pointer in ppData, into consecutive
	// elements of the buffer starting at element nFirst. nSize follows the same rule as unk2024:
	// clamped when the buffer's mode field is 1, otherwise it must equal the buffer size or nothing
	// is copied.
	virtual void unk2025( void *pBuffer, int nFirst, uint32 nCount, const void *const *ppData, uint32 nSize ) = 0;

	// AMNOTE: Writes the mapped pointer and a zero offset into pOut. Calls the base context's
	// implementation and then replaces the mapped pointer with one from the context's upload memory (likely),
	// then clears the rounded size at that pointer.
	virtual void *LockDynamicConstantBuffer( uint32 nSize, void *pOut ) = 0;

	// AMNOTE: Appends a 16-byte command (one 8-byte value) to a command stream (likely); a zero
	// value appends nothing.
	virtual void unk301( uint64 nArg1 ) = 0;

	// AMNOTE: Array form of LockDynamicConstantBuffer (likely): nCount elements of nSize bytes,
	// each rounded up to 16 bytes and to an alignment from the render device (likely the constant
	// buffer alignment). pOut receives the
	// mapped pointer, a zero offset at +8 and the element stride at +16.
	virtual void *unk302( int nSize, int nCount, void *pOut ) = 0;

	// AMNOTE: Appends a 24-byte command (one 8-byte value and one int) to a command stream
	// (likely); a zero value appends nothing.
	virtual void unk303( uint64 nArg1, int nArg2 ) = 0;

	// AMNOTE: Forwards to the four-argument form that takes a buffer and an element index, with
	// element index 0 and nArg3 as that form's last argument.
	virtual void unk304( uint64 nArg1, void *pBuffer, int nArg3 ) = 0;

	// AMNOTE: pBuffer is likely a dynamic constant buffer object as returned by the lock
	// functions (null selects a default); nElement offsets into it by the buffer's element
	// stride. The last argument is never read here.
	virtual void unk305( uint64 nArg1, void *pBuffer, int nElement, int nArg4 ) = 0;

	// AMNOTE: Copies nSize bytes, up to a size limit read from an object the context holds,
	// into a context-owned block and records nSize.
	virtual void unk306( const void *pData, uint32 nSize ) = 0;

	// AMNOTE: Forwards to the render device. Likely the get of a group of four state slots (get,
	// set, set override, set by index) over a single 8-byte state value.
	virtual uint64 unk307() = 0;

	// AMNOTE: Sets the group-one state value unless an override is set, in which case the
	// override wins.
	virtual void unk308( uint64 nState ) = 0;

	// AMNOTE: Sets the group-one override that unk308 prefers.
	virtual void unk309( uint64 nState ) = 0;

	// AMNOTE: Forwards to the render device. Likely the get of group two (get, set, set
	// override, set by index): an 8-byte state value and an int.
	virtual uint64 unk3010() = 0;

	// AMNOTE: Sets the group-two pair unless an override is set.
	virtual void unk3011( uint64 nState, int nArg2 ) = 0;

	// AMNOTE: Sets the group-two override that unk3011 prefers.
	virtual void unk3012( uint64 nState, int nArg2 ) = 0;

	// AMNOTE: Forwards to the render device. Likely the get of group three (get, set, set
	// override, set by index): an 8-byte state value, four floats and an int.
	virtual uint64 unk3013() = 0;

	// AMNOTE: Sets the group-three state, four floats (compared per float; NaN or infinity
	// always counts as a change) and an int, unless an override is set. pFloats
	// may be null to leave the floats alone.
	virtual void unk3014( uint64 nState, const float *pFloats, int nArg3 ) = 0;

	// AMNOTE: Sets the group-three override that unk3014 prefers; a null pFloats stores zeros.
	virtual void unk3015( uint64 nState, const float *pFloats, int nArg3 ) = 0;

	// AMNOTE: Records nIndex and sets the group-one state from the render device's table entry
	// for that index.
	virtual void unk3016( int nIndex ) = 0;

	// AMNOTE: Sets a one-byte flag that shares its change bit with group one.
	virtual void unk3017( bool bFlag ) = 0;

	// AMNOTE: Records nIndex and sets the group-three state from the render device's table entry
	// for that index, with the int fixed to -1; pFloats may be null.
	virtual void unk3018( int nIndex, const float *pFloats ) = 0;

	// AMNOTE: Records nIndex and sets the group-two state and int from the render device's tables
	// for that index.
	virtual void unk3019( int nIndex ) = 0;

	// AMNOTE: Writes 0x2000000 / nArg1 to *pOut1 and 0x2000000 / nArg2 to *pOut2 (0x2000000 for
	// a zero divisor); either output pointer may be null.
	virtual void unk3020( uint32 nArg1, uint32 nArg2, uint32 *pOut1, uint32 *pOut2 ) = 0;

	// AMNOTE: Returns 0 for a null handle; a deleted buffer asserts and also returns 0.
	virtual uint64 unk3021( VertexBufferHandle_t hBuffer ) = 0;

	// AMNOTE: Creates the buffer and, when the described size is not zero, locks it; *ppData receives the locked memory.
	virtual VertexBufferHandle_t unk3022( const BufferDesc_t &desc, void **ppData ) = 0;

	// AMNOTE: Does nothing unless the buffer is currently locked.
	virtual void unk3023( VertexBufferHandle_t hBuffer, int nSize ) = 0;

	// AMNOTE: Same arguments as unk3022.
	virtual VertexBufferHandle_t unk3024( const BufferDesc_t &desc, void **ppData ) = 0;

	// AMNOTE: Same arguments as unk3023.
	virtual void unk3025( VertexBufferHandle_t hBuffer, int nSize ) = 0;

	// AMNOTE: Bit 0x4000 of nFlags selects a buffer carved out of a shared pool (no lock); otherwise the buffer is locked and *ppData receives the memory.
	virtual VertexBufferHandle_t unk3026( const BufferDesc_t &desc, int nFlags, int nParam1, void **ppData ) = 0;

	// AMNOTE: Does nothing for a null handle or when the buffer has flag bit 0x4000 set (likely the unk3026 pool flag); otherwise calls unk3023.
	virtual void unk3027( VertexBufferHandle_t hBuffer ) = 0;

	// AMNOTE: Same arguments as unk3030.
	virtual bool unk3028( VertexBufferHandle_t hBuffer, uint64 nSize, void **ppData ) = 0;

	// AMNOTE: Same arguments as unk3031.
	virtual void unk3029( VertexBufferHandle_t hBuffer, uint64 nSize ) = 0;

	// AMNOTE: Likely locks the buffer; *ppData is 0 and the call returns false for a null handle, a buffer that is already locked, a zero size, or a size larger than the buffer.
	virtual bool unk3030( VertexBufferHandle_t hBuffer, uint64 nSize, void **ppData ) = 0;

	// AMNOTE: Called by unk3023 with a trailing zero argument that this function does not read.
	virtual void unk3031( VertexBufferHandle_t hBuffer, uint64 nSize ) = 0;

	// AMNOTE: Likely locks a sub-range; *ppData is 0 and the call returns false for a null handle or when nOffset + nSize exceeds the buffer size.
	virtual bool unk3032( VertexBufferHandle_t hBuffer, uint64 nOffset, uint64 nSize, void **ppData ) = 0;

	virtual void unk3033( VertexBufferHandle_t hBuffer, int nParam1, uint64 nParam2, uint64 nParam3 ) = 0;

	// AMNOTE: Same arguments as unk3032.
	virtual bool unk3034( VertexBufferHandle_t hBuffer, uint64 nOffset, uint64 nSize, void **ppData ) = 0;

	// AMNOTE: Same arguments as unk3033.
	virtual void unk3035( VertexBufferHandle_t hBuffer, int nParam1, uint64 nParam2, uint64 nParam3 ) = 0;

	// AMNOTE: pCallback points to an object holding two pointers; when pCallback is not null, holds a non-null pointer, and the handle is null or the buffer path did not succeed, the function at its second pointer is called as pfn( first pointer, nParam1, nParam4 ) and its result is returned.
	virtual bool unk3036( VertexBufferHandle_t hBuffer, uint64 nParam1, uint64 nParam2, int nParam3, void *pCallback, uint64 nParam4 ) = 0;

	// AMNOTE: Same arguments as unk3036.
	virtual bool unk3037( VertexBufferHandle_t hBuffer, uint64 nParam1, uint64 nParam2, int nParam3, void *pCallback, uint64 nParam4 ) = 0;

	virtual bool unk3038( const void *pObject ) = 0;

	// AMNOTE: Likely binds an index buffer; nElementSize is only compared with 2.
	virtual bool unk3039( VertexBufferHandle_t hBuffer, int nElementSize, int nOffset ) = 0;

	// AMNOTE: Same arguments as unk3041.
	virtual bool unk3040( VertexBufferHandle_t hBuffer, int nOffset ) = 0;

	// AMNOTE: Likely binds an index buffer using the element size stored in the buffer.
	virtual bool unk3041( VertexBufferHandle_t hBuffer, int nOffset ) = 0;

	virtual bool unk3042( uint32 nParam, const void *pObject ) = 0;

	// AMNOTE: Likely binds a vertex buffer; an nStride of -1 uses a value stored in the buffer (likely its element size).
	virtual bool unk3043( uint32 nSlot, VertexBufferHandle_t hBuffer, int nOffset, int nStride ) = 0;

	// AMNOTE: Same arguments as unk3045.
	virtual bool unk3044( uint32 nSlot, VertexBufferHandle_t hBuffer, int nOffset, int nStride ) = 0;

	// AMNOTE: Same arguments as unk3043.
	virtual bool unk3045( uint32 nSlot, VertexBufferHandle_t hBuffer, int nOffset, int nStride ) = 0;

	// AMNOTE: pRegion may be null. nParam4 is not read.
	virtual void unk3046( HRenderTexture hTexture, uint64 nParam1, uint64 nParam2, int nParam3, int nParam4, int nParam5, const Rect3D_t *pRegion, int nParam6, uint64 nParam7, uint64 nParam8 ) = 0;

	// AMNOTE: pData points to a 16-byte holder (pointer plus reference-count block) that the call releases; a null pRect selects the whole mip level (a negative nMip selects the full size).
	virtual void unk3047( HRenderTexture hTexture, void *pData, uint32 nParam, int nMip, const Rect_t *pRect ) = 0;

	virtual void unk3048() = 0;

	// AMNOTE: pCallback points to a 16-byte holder (pointer plus reference-count block) that the call releases.
	virtual void ReadBuffer( VertexBufferHandle_t hBuffer, void *pCallback, int nParam1, int nParam2 ) = 0;

	// AMNOTE: Returns 0 for a null or deleted buffer; otherwise returns a newly allocated 24-byte state object.
	virtual void *QueuePolledBufferReadback( VertexBufferHandle_t hBuffer, int nParam1, int nParam2 ) = 0;

	// AMNOTE: pCallback points to a 16-byte holder (pointer plus reference-count block) that the call releases. The argument after hBuffer1 is not read.
	virtual void ReadBufferIndirect( VertexBufferHandle_t hBuffer1, uint64 nUnused, VertexBufferHandle_t hBuffer2, uint32 nOffset, void *pCallback ) = 0;

	virtual void unk601( HRenderTexture hTexture ) = 0;

	// AMNOTE: Does nothing for a null texture; logs and does nothing when a texture fails to resolve.
	virtual void CopyTexture( HRenderTexture hTexture1, HRenderTexture hTexture2, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5, int nParam6, int nParam7 ) = 0;

	// AMNOTE: Does nothing for a null texture; logs and does nothing when a texture fails to resolve.
	virtual void CopyFromVolumeTexture( HRenderTexture hTexture1, HRenderTexture hTexture2, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5, int nParam6, int nParam7, int nParam8 ) = 0;

	// AMNOTE: Likely copies a range between two GPU buffers; the copy size is clamped to what both ranges hold
	// (likely pDstBuffer is the destination, pSrcBuffer the source).
	// Both buffer arguments are checked for deletion; a deleted buffer triggers an assert.
	virtual void unk801( void *pDstBuffer, uint32 nDstOffset, void *pSrcBuffer, uint32 nSrcOffset, uint64 nSize ) = 0;

	// AMNOTE: Checks pBuffer for deletion (assert); when it is not deleted, calls unk801. The first two
	// arguments are not read by this function itself.
	virtual void unk802( void *pUnk1, void *pUnk2, void *pBuffer ) = 0;

	// AMNOTE: Forwards to unk802 without arguments of its own.
	virtual void unk803() = 0;

	// AMNOTE: Forwards to a shared helper.
	virtual void unk804() = 0;

	// AMNOTE: Likely a non-indexed draw: binds state for the primitive type, then draws.
	virtual void unk805( int nPrimitiveType, uint32 nFirstVertex, uint32 nVertexCount ) = 0;

	// AMNOTE: Likely a non-indexed, instanced draw.
	virtual void unk806( int nPrimitiveType, uint32 nFirstVertex, uint32 nVertexCount, uint32 nInstanceCount ) = 0;

	// AMNOTE: Likely an indexed draw (one instance); draws nothing when the index count is not positive.
	virtual void unk807( int nPrimitiveType, uint32 nFirstIndex, int nIndexCount, int nUnused, int nBaseVertex ) = 0;

	// AMNOTE: Likely an indexed, instanced draw; draws nothing when the index count is not positive.
	virtual void unk808( int nPrimitiveType, uint32 nFirstIndex, int nIndexCount, uint32 nInstanceCount, int nUnused, int nBaseVertex, int nFirstInstance ) = 0;

	// AMNOTE: Likely several indexed draws in one call: pDraws holds nDraws entries of three uint32 each.
	virtual void unk809( int nPrimitiveType, int nDraws, const void *pDraws, uint32 nInstanceCount, int nFirstInstance ) = 0;

	// AMNOTE: nPrimitiveType is only passed on; likely the primitive type, as in unk805.
	// Logs "DrawInstancedIndirect failed - invalid drawarg buffer" and draws nothing when pDrawArgs is null.
	virtual void DrawInstancedIndirect( int nPrimitiveType, void *pDrawArgs, int nOffset ) = 0;

	// AMNOTE: nPrimitiveType is only passed on; likely the primitive type, as in unk805.
	// Logs "DrawIndexedInstancedIndirect failed - invalid drawarg buffer" and draws nothing when pDrawArgs is null.
	virtual void DrawIndexedInstancedIndirect( int nPrimitiveType, void *pDrawArgs, int nOffset ) = 0;

	// AMNOTE: nPrimitiveType is only passed on; likely the primitive type, as in unk805.
	// nDrawCount is likely the draw count: DrawIndexedInstancedIndirect passes the constant 1 in its
	// place to the same internal call.
	// Logs "MultiDrawIndexedInstancedIndirect failed - invalid drawarg buffer" and draws nothing when pDrawArgs is null.
	virtual void MultiDrawIndexedInstancedIndirect( int nPrimitiveType, int nDrawCount, void *pDrawArgs, int nOffset ) = 0;

	// AMNOTE: Needs driver support; otherwise it only logs "Vulkan driver doesn't support
	// MultiDrawIndexedInstancedIndirectCount" and draws nothing. A null pDrawArgs or pDrawCount
	// buffer logs an "invalid drawarg buffer" / "invalid drawcount buffer" error and draws nothing.
	virtual void MultiDrawIndexedInstancedIndirectCount( int nPrimitiveType, void *pDrawCount, int nDrawCountOffset, int nMaxDrawCount, void *pDrawArgs, int nDrawArgsOffset ) = 0;

	// AMNOTE: Likely a compute dispatch: the three values are rounded up to whole multiples of three
	// group sizes read from the bound object (likely the compute shader's thread-group size), so they
	// are likely thread counts rather than group counts. Nothing is dispatched when no such object is
	// bound or a group size is zero.
	virtual void unk1201( int nThreadsX, int nThreadsY, int nThreadsZ ) = 0;

	// AMNOTE: Logs "DispatchComputeShaderIndirect failed - invalid dispatch buffer." and dispatches nothing when pDispatchArgs is null.
	virtual void DispatchComputeShaderIndirect( void *pDispatchArgs, int nOffset ) = 0;

	// AMNOTE: Takes an entry count and an array of 40-byte entries that reference buffers; sizes and
	// aligns them and processes each entry.
	virtual void unk1301( int nEntries, void *pEntries ) = 0;

	// AMNOTE: Marks the object as used by the current frame and sets a second flag on it (likely "updated"); likely allocates
	// a 120-byte record for it when it has none yet.
	virtual void unk1302( void *pObject ) = 0;

	// AMNOTE: Marks the object as used by the current frame and hands it to a shared helper.
	virtual void unk1303( void *pObject ) = 0;

	// AMNOTE: Marks the object as used by the current frame and hands it to a shared helper
	// together with four further values.
	virtual void unk1304( void *pObject, int nUnk1, int nUnk2, void *pUnk3, int nUnk4 ) = 0;

	// AMNOTE: Does nothing unless the device reports a feature as supported (likely a ray-tracing
	// capability); otherwise remembers pObject as the current one and passes a handle stored in the
	// object to a device call together with a constant (likely binding it as the current ray-tracing
	// pipeline).
	virtual void unk1305( void *pObject ) = 0;

	// AMNOTE: Does nothing when pObject is null. Otherwise marks the object that starts 16 bytes before
	// pObject as used by the current frame (skipped when that address would be null), then hands
	// both pointers to a shared helper.
	virtual void unk1306( void *pObject ) = 0;

	// AMNOTE: Does nothing unless the device reports a feature as supported (likely a ray-tracing
	// capability); otherwise submits the object's four 24-byte records plus three counts
	// (likely width, height and depth of a ray dispatch).
	virtual void unk1307( void *pObject, int nWidth, int nHeight, int nDepth ) = 0;

	// AMNOTE: Same as unk1307, but takes a buffer and an offset into it (likely the indirect form).
	// A deleted buffer triggers an assert and nothing is submitted.
	virtual void unk1308( void *pObject, void *pBuffer, int nOffset ) = 0;

	// AMNOTE: Takes an entry count and an array of 48-byte entries that reference buffers; sizes and aligns
	// them and processes each entry.
	virtual void unk1309( int nEntries, void *pEntries ) = 0;

	// AMNOTE: Logs "FillGPUBuffer failed - invalid buffer." and fills nothing when pBuffer is null.
	// Each of nMask1 to nMask4 is translated bit by bit into a 64-bit flag mask, two by one helper
	// and two by another (likely pipeline-stage and access masks; likely the state the buffer is in
	// before and after the fill).
	virtual void FillGPUBuffer( void *pBuffer, int nFillValue, uint32 nMask1, uint32 nMask2, uint32 nMask3, uint32 nMask4 ) = 0;

	// AMNOTE: Forwards to another method of this interface without arguments of its own.
	virtual void unk1401() = 0;

	// AMNOTE: Likely queues a flush request on this context: puts a command with a wait event into the
	// context's command buffer, submits it (likely), and blocks until the event is signalled.
	virtual void unk1402() = 0;

	// AMNOTE: Does not use this context: acquires a render context of its own, runs the same blocking
	// request as unk1402 on it, then calls the device. Likely blocks the calling thread until the GPU
	// has finished all queued work.
	virtual void ForceFlushGPU() = 0;

	// AMNOTE: Empty method.
	virtual void unk1501() = 0;

	// AMNOTE: Returns a global render-system object (likely the render device).
	virtual void *unk1502() = 0;

	// AMNOTE: Likely begins a debug region with a default color (0xFFFFFF) and the given name;
	// forwards to unk1504.
	virtual void unk1503( const char *pszName ) = 0;

	// AMNOTE: Likely begins a named debug region: nColor is a packed 8-bit-per-channel color.
	// The label is recorded only when a global flag and a device flag are both set (likely "debug
	// labels enabled"). Separately, when another global option is set and pszName is not null, the
	// name is copied into a shared ring buffer and passed to a further device call (likely a GPU
	// crash checkpoint).
	virtual void unk1504( uint32 nColor, const char *pszName ) = 0;

	// AMNOTE: Likely ends the debug region opened by unk1504. Recorded only when a global flag and a device
	// flag are both set (likely "debug labels enabled").
	virtual void unk1505() = 0;

	// AMNOTE: Likely inserts a debug marker with a default color (0xFFFFFF) and the given name;
	// forwards to a method taking a color and a name.
	virtual void unk1506( const char *pszName ) = 0;

	// AMNOTE: Does nothing unless a global flag (and, when a global object has the sub-object
	// that holds it, a flag of that sub-object) is set. Otherwise passes a structure with
	// pszLabel and a color to a device function; each of the four color bytes is divided
	// by 255 and handed on as a float. Likely begins a debug label: the structure's type
	// value is the Vulkan debug-utils label type.
	virtual void unk1507( uint32 nColor, const char *pszLabel ) = 0;

	// AMNOTE: When RenderDoc is loaded, calls the function held by pSource to produce a list of
	// named values and hands every entry (name, value tag, payload) to the RenderDoc API
	// object together with nValue. The member of pSource that holds the function must be
	// set; a null one throws std::bad_function_call.
	virtual void unk1508( int nValue, const void *pSource ) = 0;

	// AMNOTE: Does nothing unless one of two flags (a global one and one of the RenderDoc API
	// object) is set. Otherwise works on the entries of pSource like unk1508, but passes the
	// likely command buffer (the first value of the context's current recording object) instead of nValue to the RenderDoc API object, and with bNoValues set
	// it passes every entry without its value.
	virtual void unk1509( const void *pSource, bool bNoValues ) = 0;

	// AMNOTE: Starts a query and calls a method of the implementing class with it. A null pQuery is
	// ignored. Logs a warning and does nothing when the query is of another kind than the
	// occlusion or pipeline statistics ones, when it is already in progress, or when no
	// Vulkan memory pool can be had for it.
	virtual void BeginQuery( void *pQuery ) = 0;

	// AMNOTE: Ends a query and calls a method of the implementing class with it. A null pQuery is
	// ignored. Logs a warning and does nothing when BeginQuery failed for the query, when
	// the query's state does not allow ending it, or when no Vulkan memory pool can be had
	// for it.
	virtual void EndQuery( void *pQuery ) = 0;

	// AMNOTE: When a global flag is set, calls a device function with the likely command buffer and
	// nValue, then clears a bit in a flags word of this context.
	virtual void unk1701( uint8 nValue ) = 0;

	// AMNOTE: When a global flag is set, calls a device function with the likely command buffer.
	virtual void unk1702() = 0;

	// AMNOTE: Creates a CBarrierHelperVulkan and stores it in *ppOut; returns ppOut.
	// AMNOTE: The body returns the new object through a hidden return pointer, so this is
	// likely an owning smart pointer returned by value; the pointer form here has the
	// same calling convention.
	virtual CBarrierHelperVulkan **unk1703( CBarrierHelperVulkan **ppOut ) = 0;

	// AMNOTE: Resolves each of the nCount texture handles in ppTextures to its GPU resource (null
	// entries are skipped; a handle that does not resolve gets the error texture and a log
	// message), builds one 24-byte record per handle from the resource and the matching
	// entry of pValues, and passes the records and their count on to a method of the
	// implementing class.
	virtual void unk1704( int nCount, void **ppTextures, const int *pValues ) = 0;

	// AMNOTE: Calls a method of the implementing class with nValue and pData in two of its
	// parameters and zero in the others.
	virtual void unk1705( uint32 nValue, void *pData ) = 0;

	// AMNOTE: Calls the same method of the implementing class as unk1705, with nValue and pData in
	// two other parameters and zero in the rest.
	virtual void unk1706( int nValue, void *pData ) = 0;

	// AMNOTE: Calls the same method of the implementing class as unk1705 without passing any
	// argument of its own.
	virtual void unk1707() = 0;

	// AMNOTE: Resolves each of the nCount texture handles in ppTextures to its GPU resource (a
	// handle that does not resolve gets the error texture and a log message) and reads
	// values from pValues.
	virtual void unk1708( int nCount, void **ppTextures, const int *pValues ) = 0;

	// AMNOTE: Resolves each of the nCount texture handles in ppTextures to its GPU resource (null
	// entries are skipped; a handle that does not resolve gets the error texture and a log
	// message) and, when the resulting list is not empty, passes it and its length to a
	// method of the implementing class.
	virtual void unk1709( int nCount, void **ppTextures ) = 0;

	// AMNOTE: Takes a pointer to a structure of several counted arrays. For each part that is not
	// empty it calls unk1709, unk1704 or a method of the implementing class.
	virtual void unk17010( const void *pBatch ) = 0;

	// AMNOTE: Appends one byte to a growable byte list held by this context.
	virtual void unk17011( uint8 nValue ) = 0;

	// AMNOTE: Removes the last byte of the list that unk17011 appends to (does nothing if empty).
	virtual void unk17012() = 0;

	// AMNOTE: Empty body.
	virtual void unk17013() = 0;

	// AMNOTE: Empty body.
	virtual void unk17014() = 0;

	// AMNOTE: Empty body.
	virtual void unk17015() = 0;

	// AMNOTE: Always returns 0.
	virtual int unk17016() = 0;

	// AMNOTE: Appends a 16-byte record (a 4-byte header, then nValue) to the context's command
	// stream, allocating a new chunk first when the current one is nearly full.
	virtual void unk17017( uint64 nValue ) = 0;

	// AMNOTE: Returns the object cached in the context's current recording object, creating and caching it first when
	// there is none.
	virtual void *unk17018() = 0;

	// AMNOTE: Sets the semaphore to wait on at begin. If one is already set, logs a
	// warning and keeps the old one.
	virtual void SemaphoreWaitAtBegin( uint64 nSemaphore ) = 0;

	// AMNOTE: Appends an 8-byte record (a 4-byte header, then nValue) to the context's command
	// stream, allocating a new chunk first when the current one is nearly full.
	virtual void unk1801( int nValue ) = 0;

	// AMNOTE: Appends a 72-byte record to the context's command stream: a header, bFlagA, bFlagB,
	// pTextureA, pTextureB, four values, and 16 bytes copied from each of pRegionA and
	// pRegionB. When bFlagA is set, first resolves both texture handles to GPU resources
	// and passes each to a helper of the context's current recording object (with the value 6 for pTextureA
	// and 7 for pTextureB).
	virtual void unk1802( void *pTextureA, void *pTextureB, uint32 nValueA, uint32 nValueB, int nValueC, int nValueD,
						 const void *pRegionA, const void *pRegionB, bool bFlagA, bool bFlagB ) = 0;

	// AMNOTE: Returns the address 16 bytes into this object.
	virtual void *unk1803() = 0;

	// AMNOTE: Logs a warning and returns unless the device supports VK_EXT_device_generated_commands.
	// Otherwise calls a method of the implementing class with nValueA, nValueB, the members
	// of pBufferA at offsets 184 and 32, bFlag, the members of pBufferB at offsets 184 and
	// 32, nValueC, the member of pBufferC at offset 184 (zero when pBufferC is null) and
	// nValueD. When pBufferA or pBufferB is null or deleted, or pBufferC is deleted, nothing
	// is called; a deleted buffer also fails an assert. Likely marks each buffer as used: raises its member at offset 8 to
	// this context's current value and sets a flag.
	virtual void ExecuteGeneratedCommands( uint64 nValueA, uint64 nValueB, void *pBufferA, bool bFlag, void *pBufferB,
										   int nValueC, void *pBufferC, int nValueD ) = 0;

	// AMNOTE: Logs a warning and returns unless the device supports VK_EXT_device_generated_commands.
	// Otherwise calls a method of the implementing class with nValueA, nValueB, the members
	// of pBufferA at offsets 184 and 32, the members of pBufferB at offsets 184 and 32,
	// nValueC, the member of pBufferC at offset 184 (zero when pBufferC is null) and
	// nValueD. When pBufferA or pBufferB is null or deleted, or pBufferC is deleted, nothing
	// is called; a deleted buffer also fails an assert. Likely marks each buffer as used: raises its member at offset 8 to
	// this context's current value and sets a flag.
	virtual void PreprocessGeneratedCommands( uint64 nValueA, uint64 nValueB, void *pBufferA, void *pBufferB, int nValueC,
											  void *pBufferC, int nValueD ) = 0;

	// AMNOTE: Calls a private helper with the value 12; when that
	// returns nonzero, calls a device function with the likely command buffer and the three values.
	virtual void unk2001( uint32 nValueA, uint32 nValueB, uint32 nValueC ) = 0;

	// AMNOTE: Logs a warning and does nothing when pIndirectBuffer is null. A deleted buffer fails
	// an assert and nothing is called. Otherwise raises the buffer's member at offset 8 to
	// this context's current value, sets a flag in it, and calls a method of the
	// implementing class with the buffer's members at offsets 152 and 136 (the latter plus
	// nOffset).
	virtual void DrawMeshTasksIndirect( void *pIndirectBuffer, int nOffset ) = 0;

	// AMNOTE: Logs a warning and does nothing when pIndirectBuffer or pCountBuffer is null. A deleted
	// buffer fails an assert and nothing is called. Otherwise raises both buffers' members at
	// offset 8 to this context's current value, sets a flag in each, and calls a method of the
	// implementing class with the members at offsets 152 and 136 of pIndirectBuffer (the
	// latter plus nOffset), the same two members of pCountBuffer (the latter plus
	// nCountOffset), nValueA and nValueB.
	virtual void DrawMeshTasksIndirectCount( void *pIndirectBuffer, int nOffset, void *pCountBuffer, int64 nCountOffset,
											 int nValueA, int nValueB ) = 0;

	// AMNOTE: Logs a warning and does nothing when pBuffer is null. A deleted buffer fails an assert
	// and nothing is called. Otherwise calls a method of the implementing class with the
	// buffer's members at offsets 152 and 136 (the latter plus nOffset).
	virtual void BeginConditionalRendering( void *pBuffer, uint32 nOffset ) = 0;

	// AMNOTE: Calls a method of the implementing class with the likely command buffer, then a device
	// function with the same value.
	virtual void unk2301() = 0;

	// AMNOTE: Empty body.
	virtual void unk2302() = 0;

	// AMNOTE: Stores nValueA and nValueB in this context and sets a bit in a flags word of this context, but only
	// when either differs from the stored value.
	virtual void unk2303( int nValueA, int nValueB ) = 0;

	virtual ~IRenderContext() {}

	// AMNOTE: Returns false when pBuffer is null; a deleted buffer fails an assert and also gives
	// false. Otherwise raises the buffer's member at offset 8 to one more than a 32-bit value of
	// a global object, sets a flag in the buffer, calls a method of the implementing class with the
	// buffer's members at offsets 152 and 136 (the latter plus nOffset) and whether nValue
	// differs from 2, and returns true.
	virtual bool unk2401( void *pBuffer, int nOffset, int nValue ) = 0;
};

#endif // IRENDERCONTEXT_H
