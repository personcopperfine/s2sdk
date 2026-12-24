#ifndef IMODELPROCESSINGSERVICES_H
#define IMODELPROCESSINGSERVICES_H

#ifdef COMPILER_MSVC
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "mathlib/vector.h"
#include "tier0/utlbuffer.h"
#include "tier0/utlvector.h"

class CModelDoc;
class CModelDocNode;
class IModelDocErrorHandler;

// AMNOTE: One physics shape a ModelDoc shape node compiles to
struct ModelPhysicsShapeUnk_t
{
	// AMNOTE: 2 for a hull, 3 for a mesh, else the type of a shape that leaves the counts 0
	int m_nShapeType;
	// AMNOTE: The counts are -1 for a hull that could not be built
	int m_nVertices;
	int m_nFaces;
	// AMNOTE: Set for a hull only, likely its edges
	int m_unk101;
};

// AMNOTE: The parts of the model compile that ModelDoc uses for its previews and its cloth import
abstract_class IModelProcessingServices : public IAppSystem
{
public:
	// AMNOTE: Forwards to IModelDocUtils::unk201
	virtual bool unk001( const char *pFileName, float flUnk, const Vector *pUnk, int nUnk, CUtlBuffer *pOut ) = 0;

	// AMNOTE: Builds the physics and the cloth of pDoc. pOut is a 968 byte block the caller constructs: two CUtlLeanVectors of pointers,
	// the bodies and likely the joints, then the 936 byte cloth block that unk004 fills. pszFileName is the full path of the document, pErrors gets the messages
	virtual void unk002( CModelDoc *pDoc, void *pOut, const char *pszFileName, IModelDocErrorHandler *pErrors ) = 0;

	// AMNOTE: Appends the shapes pShape compiles to to pShapes and computes their mass, written to pflMass. Returns 0 on success,
	// 1 when the node gives no shape, which leaves pflMass as it is, and 3 when a shape is a mesh, which has no mass
	virtual int unk003( CModelDocNode *pShape, IModelDocErrorHandler *pErrors, CUtlVector< ModelPhysicsShapeUnk_t > *pShapes, float *pflMass ) = 0;

	// AMNOTE: Adds the cloth of a DMX or FBX source file to pCloth, the cloth block of unk002; false, with a warning, when the file does not load.
	// pOptions holds the file name as a CUtlString at +8, its other members are not known
	virtual bool unk004( void *pCloth, const void *pOptions ) = 0;
};

#endif // IMODELPROCESSINGSERVICES_H
