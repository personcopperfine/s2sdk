#ifndef IRESOURCETYPECOMPILERDYNAMICLOAD_H
#define IRESOURCETYPECOMPILERDYNAMICLOAD_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "resourcecompiler/iresourcetypecompiler.h"

// AMNOTE: Interface name of the map visibility compiler in visbuilder; each dynamically loaded compiler has its own name
#define MAPVISIBILITY_RESOURCE_TYPE_COMPILER_INTERFACE_VERSION "MapVisibilityV001RESOURCE_TYPE_COMPILER_002"

// AMNOTE: Exposed by modules that provide a resource type compiler; the resource compiler loads it
// as an app system by module and interface name the first time a resource needs that compiler.
// The map visibility compiler has a virtual destructor after GetResourceTypeCompiler, which the resource compiler never calls
abstract_class IResourceTypeCompilerDynamicLoad : public IAppSystem
{
public:
	virtual IResourceTypeCompiler *GetResourceTypeCompiler() = 0;
};

#endif // IRESOURCETYPECOMPILERDYNAMICLOAD_H
