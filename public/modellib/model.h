//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The compiled model
//
//===========================================================================//

#ifndef MODELLIB_MODEL_H
#define MODELLIB_MODEL_H
#ifdef _WIN32
#pragma once
#endif

#include "mathlib/mathlib.h"
#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

// AMNOTE: The names, offsets and values are the schema's
struct ModelSkeletonData_t
{
	// AMNOTE: Incomplete enum, only the flags the tools' export filters by are here
	enum BoneFlags_t : uint32
	{
		FLAG_CLOTH = 0x8,
		FLAG_ANIMATION = 0x40,
		FLAG_PROCEDURAL = 0x400000,
	};

	CUtlVector< CUtlString > m_boneName;
	CUtlVector< int16 > m_nParent;
	CUtlVector< float32 > m_boneSphere;
	// AMNOTE: BoneFlags_t of each bone; its count is the model's number of bones
	CUtlVector< uint32 > m_nFlag;
	CUtlVector< Vector > m_bonePosParent;
	CUtlVector< Quaternion > m_boneRotParent;
	CUtlVector< float32 > m_boneScaleParent;
};

// AMNOTE: Incomplete class, only the skeleton is known. What a model's ResourceBindingBase_t has in m_pData
class CModel
{
public:
	uint8 m_unk001[304];
	ModelSkeletonData_t m_modelSkeleton;
};

#endif // MODELLIB_MODEL_H
