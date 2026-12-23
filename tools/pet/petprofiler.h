//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The particle editor tool (pet): the times of the previewed system
//
//===========================================================================//

#ifndef PETPROFILER_H
#define PETPROFILER_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/buffer_string.h"
#include "tier0/utlvector.h"

class CQParticlePreview;

// AMNOTE: The names of the structs and their members in this file are not known

// Simulation times in microseconds, the traces' cost included
struct PetProfilerTimes_t
{
	// AMNOTE: A ring, the latest is at m_nSamples - 1
	float m_flSamples[512];
	uint32 m_nSamples;
	// AMNOTE: Of the samples in the ring
	double m_flSum;
};

// One particle system of the effect
struct PetProfilerNode_t
{
	PetProfilerTimes_t m_Own;
	PetProfilerTimes_t m_WithChildren;
	// AMNOTE: Without the traces' cost, except in the total
	float m_flMax;
	float m_flMaxWithChildren;
	int m_nIntersectionTests;
	int m_nMaxIntersectionTests;
	int m_nTraces;
	int m_nMaxTraces;
	int m_nParticles;
	int m_nMaxParticles;
	int m_nAllocated;
	float m_flPoints[4];
	float m_flMaxPoints[4];
	CBufferStringN< 216 > m_Name;
	CUtlVector< PetProfilerNode_t * > m_Children;
	uint8 m_unk101[64];
};

struct PetProfiler_t
{
	CQParticlePreview *m_pPreview;
	PetProfilerNode_t m_System;
	// AMNOTE: Its name and points are never set
	PetProfilerNode_t m_Total;
	// AMNOTE: The preview's frame turns the measurement on and off by it. It is filled while the preview plays
	bool m_bActive;
	// AMNOTE: Goes up when a system came or went, all times are cleared then
	int m_nTreeSerial;
	// AMNOTE: Microseconds added per trace
	float m_flTraceCost;
};

#endif // PETPROFILER_H
