//===== Copyright © Valve Corporation, All rights reserved. ======//
//
// Purpose: The map physics builder: turns the meshes and the static props of a map into the model world_physics.vmdl
//
//===========================================================================//

#ifndef IPHYSICSBUILDER_H
#define IPHYSICSBUILDER_H
#ifdef _WIN32
#pragma once
#endif

// IMapBuilderMgr, exposed as PHYSICSBUILDER_INTERFACE_VERSION (g_pPhysicsBuilderMgr)
#include "interfaces/interfaces.h"
#include "resourcecompiler/imapbuilder.h"

// The map a builder reads, IMapBuilderContext::unk002
#include "physicsbuilder/imapdataprovider.h"

// Name of the custom compile argument that carries the CModelDoc the physics builder made to the .vmdl compile,
// which then doesn't read a source file
#define PHYSICSBUILDER_MODEL_DOC_ARG "_InMemoryModelDocPtr"

#endif // IPHYSICSBUILDER_H
