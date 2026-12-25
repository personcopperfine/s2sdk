//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: The map visibility builder: its interfaces and the data it shares with the other map builders
//
//===========================================================================//

#ifndef IVISBUILDER_H
#define IVISBUILDER_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/utlvector.h"
#include "mathlib/aabb.h"

// IMapBuilderMgr, exposed as VISBUILDER_INTERFACE_VERSION (g_pVisBuilderMgr)
#include "interfaces/interfaces.h"
#include "resourcecompiler/imapbuilder.h"

// IResourceTypeCompiler of world_visibility.vvis, exposed as MAPVISIBILITY_RESOURCE_TYPE_COMPILER_INTERFACE_VERSION
#include "resourcecompiler/iresourcetypecompilerdynamicload.h"

// Names of the custom compile arguments that carry the tables below to the .vvis compile
#define VISBUILDER_FLAT_VIS_CLUSTER_VECTOR_ARG "FlatVisClusterVector"
#define VISBUILDER_MUTUAL_VISIBILITY_MATRIX_ARG "MutualVisibilityMatrix"

// AMNOTE: The boxes that make up each vis cluster, by cluster index. IMapBuilderContext::unk3013 returns it,
// or NULL when the vis step is off. The map builder context owns it; it stays empty when visibility was not computed
typedef CUtlVector< CUtlVector< AABB_t > > FlatVisClusterVector_t;

// AMNOTE: A square, symmetric matrix over the vis clusters. IMapBuilderContext::unk3015 returns it,
// or NULL when the vis step is off. For i <= j, [i][j] is the number of clusters that see both i and j,
// divided by the number that see j.
// The map builder context owns it; it stays empty when visibility was not computed
typedef CUtlVector< CUtlVector< float > > MutualVisibilityMatrix_t;

#endif // IVISBUILDER_H
