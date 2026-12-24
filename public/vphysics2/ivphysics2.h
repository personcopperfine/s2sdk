//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The physics app system (vphysics2.dll): worlds, shapes, hull and mesh cooking, collision
//			attributes and surface properties
//
//=============================================================================//

#ifndef IVPHYSICS2_H
#define IVPHYSICS2_H

#ifdef _WIN32
#pragma once
#endif

#include <functional>
#include <span>

#include "appframework/iappsystem.h"
#include "interfaces/interfaces.h"
#include "mathlib/aabb.h"
#include "mathlib/mathlib.h"
#include "mathlib/ray.h"
#include "mathlib/transform.h"
#include "mathlib/vector4d.h"
#include "tier0/smartptr.h"
#include "tier0/utlleanvector.h"
#include "tier0/utlstring.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlvector.h"

class CCommand;
class CFeModel;
class CGJKProxy;
class CPhysAggregateData;
class CPhysSurfaceProperties;
class IDataDescConvertor;
class IIkSolver;
class IPhysAggregateInstance;
class IPhysicsBody;
class IPhysicsJoint;
class IPhysicsRagdollControl;
class IPhysicsShape;
class IPhysicsSoftbody;
class IPhysReflContext;
class IPhysSerialStreamSnapshot;
class ISceneViewDebugOverlays;
class IVConComm;
class IVPhysics2World;

struct CollisionDetailLayerInfo_t;
struct InfoForResourceTypeIMaterial2;
struct PhysicsBodyDef_t;
struct RnCapsule_t;
struct RnCollisionAttr_t;
struct RnCompound_t;
struct RnHull_t;
struct RnMesh_t;
struct RnPlane_t;
struct RnQueryAttr_t;
struct RnQueryShapeAttr_t;
struct RnSphere_t;
struct VPhysics2ShapeDef_t;
struct VPhysXAggregateData_t;
struct VPhysXBodyPart_t;

// AMNOTE: Values unknown
enum OverlapTest_t : int;

template < typename T > class CWeakHandle;

//-----------------------------------------------------------------------------
// The values of a surface property the simulation uses
//-----------------------------------------------------------------------------
struct PhysicsSurfaceMaterial_t
{
	float m_flDensity;		// in kg per cubic inch
	float m_flFriction;
	float m_flElasticity;
	float m_flThickness;	// the shape is hollow when greater than 0
	float m_flSoftContactFrequency;
	float m_flSoftContactDampingRatio;
	float m_flWheelDrag;
	float m_flWheelFrictionScale;
	// AMNOTE: Not written by IPhysSurfacePropertyController
	uint32 m_unk101;
	uint32 m_nNameHash;
	const CPhysSurfaceProperties *m_pSurfaceProperties;
};

//-----------------------------------------------------------------------------
// The surface properties loaded from surfaceproperties/surfaceproperties.vsurf. The physics interface owns them
//-----------------------------------------------------------------------------
abstract_class IPhysSurfacePropertyController
{
public:
	virtual ~IPhysSurfacePropertyController() {}

	// The property with the name's token; when there is none, *pFound (when not NULL) is false and the default
	// property is returned
	virtual CPhysSurfaceProperties *GetSurfaceProperty( CUtlStringToken nameHash, bool *pFound = NULL ) = 0;
	// 0 when the file is not loaded
	virtual int GetSurfacePropertyCount() = 0;
	// NULL outside [0, GetSurfacePropertyCount())
	virtual CPhysSurfaceProperties *GetSurfacePropertyByIndex( int nIndex ) = 0;
	// Appends the names, and the descriptions when pDescriptions is not NULL, in list order; the caller owns both
	// vectors. Hidden properties only with bIncludeHidden. Logs "Surface properties are not loaded." and appends
	// nothing when the file is not loaded
	virtual void GetSurfacePropertyNames( CUtlVector< CUtlString > *pNames, CUtlVector< CUtlString > *pDescriptions, bool bIncludeHidden ) = 0;
	// The property named "default"
	virtual CPhysSurfaceProperties *GetDefaultSurfaceProperty() = 0;

	// AMNOTE: Incremented every time the file is loaded again
	virtual int unk101() = 0;
	// Uses the default property when pProperty is NULL
	virtual void GetSurfaceMaterial( const CPhysSurfaceProperties *pProperty, PhysicsSurfaceMaterial_t *pMaterial ) = 0;
};

//-----------------------------------------------------------------------------
// Names registered for the bits of a mask (interaction layers, detail layers) or for small numbers (collision
// groups). Name lists are separated by whitespace, ',', ';' or '|'
//-----------------------------------------------------------------------------
abstract_class IPhysNameIndex
{
public:
	// The index of the name, registered when it is new
	virtual int AcquireName( const CUtlStringToken &nameHash, const char *pName ) = 0;
	// The mask of a list of names, registering the new ones
	virtual uint64 AcquireNames( const char *pNames ) = 0;
	// Registers a name at a fixed index
	virtual bool AcquirePreindexedName( const CUtlStringToken &nameHash, const char *pName, int nIndex ) = 0;

	virtual int GetCapacity() = 0;
	// The mask of every registered name
	virtual uint64 GetRegisteredMask() = 0;

	// -1 when the name is not registered
	virtual int FindIndex( CUtlStringToken nameHash ) = 0;

	// These skip names that are not registered. The list also never includes the first name
	virtual uint64 GetMaskFromNames( const char *pNames ) = 0;
	virtual uint64 GetMaskFromTokens( std::span< const CUtlStringToken > nameHashes ) = 0;
	virtual uint64 GetMaskFromToken( CUtlStringToken nameHash ) = 0;

	// 0 when nothing is registered at nIndex
	virtual CUtlStringToken GetNameHash( int nIndex ) = 0;
	// NULL when nothing is registered at nIndex
	virtual const char *GetName( int nIndex ) = 0;

	virtual bool IsMaskRegistered( uint64 nMask ) = 0;
	virtual bool IsIndexRegistered( int nIndex ) = 0;

	// What the names are for, like "Interaction Layers"
	virtual const char *GetDescription() = 0;

	virtual ~IPhysNameIndex() {}
};

//-----------------------------------------------------------------------------
// The interaction layers, detail layers and collision groups by name
//-----------------------------------------------------------------------------
abstract_class IPhysIntersectionDictionary
{
public:
	virtual IPhysNameIndex *GetInteractionLayers() = 0;
	virtual const IPhysNameIndex *GetInteractionLayers() const = 0;
	virtual IPhysNameIndex *GetDetailLayers() = 0;
	virtual const IPhysNameIndex *GetDetailLayers() const = 0;

	virtual bool HasDetailLayerInfos() = 0;
	// NULL when there is none
	virtual const CollisionDetailLayerInfo_t *GetDetailLayerInfo( CUtlStringToken nameHash ) = 0;
	// Replaces the vector's content; sorted by friendly name
	virtual void GetDetailLayerInfos( CUtlVector< const CollisionDetailLayerInfo_t * > *pInfos ) = 0;

	// Sets the detail layer mask and mask type
	virtual void SetDetailLayers( std::span< const char * const > includedNames, std::span< const char * const > excludedNames, RnCollisionAttr_t *pAttr ) = 0;

	virtual IPhysNameIndex *GetCollisionGroups() = 0;
	virtual const IPhysNameIndex *GetCollisionGroups() const = 0;

	// Sets the default collision group, and the default mask as both what the shape is and what it interacts with
	virtual void SetDefaultInteraction( RnCollisionAttr_t *pAttr ) = 0;
	virtual uint64 GetDefaultInteractionMask() = 0;

	// AMNOTE: Adds nMask to a member
	virtual void unk101( uint64 nMask ) = 0;
	// AMNOTE: Sets the member after it, 8 bytes
	virtual void unk102( uint64 nUnk ) = 0;

	// 0 for the interaction layers, 1 for the detail layers, anything else for the collision groups
	virtual IPhysNameIndex *GetNameIndex( int nType ) = 0;
	virtual const IPhysNameIndex *GetNameIndex( int nType ) const = 0;

	// Interaction masks with a name of their own, like "CONTENTS_SOLID"; -1 when there is none
	virtual int FindNamedMask( CUtlStringToken nameHash ) = 0;
	// Neither checks nIndex
	virtual uint64 GetNamedMask( int nIndex ) = 0;
	virtual void SetNamedMask( int nIndex, uint64 nMask ) = 0;
	// Sets the mask when the name exists; returns its index
	virtual int AddNamedMask( const CUtlStringToken &nameHash, std::span< const CUtlStringToken > layerNameHashes ) = 0;

	// Prints the used and all names of the three lists
	virtual void PrintNames() = 0;

	virtual ~IPhysIntersectionDictionary() {}
};

//-----------------------------------------------------------------------------
// What happens between each two of the 64 collision groups, as CollisionFunctionMask_t bits; the order of the
// two groups does not matter
//-----------------------------------------------------------------------------
abstract_class IPhysIntersectionController
{
public:
	virtual void SetGroupFlags( int nGroup1, int nGroup2, uint16 nFlags ) = 0;
	virtual void AddGroupFlags( int nGroup1, int nGroup2, uint16 nFlags ) = 0;
	virtual void RemoveGroupFlags( int nGroup1, int nGroup2, uint16 nFlags ) = 0;
	// Gives nGroup the flags nSourceGroup has with every group
	virtual void CopyGroupFlags( int nGroup, int nSourceGroup ) = 0;

	// AMNOTE: The flags for two shapes
	virtual uint16 unk101( const RnCollisionAttr_t &attr1, const RnCollisionAttr_t &attr2 ) = 0;
	// AMNOTE: Whether a query hits a shape of the world
	virtual bool unk102( const RnQueryShapeAttr_t &queryAttr, const RnCollisionAttr_t &attr, IVPhysics2World *pWorld ) = 0;

	virtual uint16 GetGroupFlags( int nGroup1, int nGroup2 ) = 0;

	// AMNOTE: Empty, arguments unknown
	virtual void unk201() = 0;

	virtual ~IPhysIntersectionController() {}
};

//-----------------------------------------------------------------------------
// How CreateHull simplifies a hull
//-----------------------------------------------------------------------------
enum PhysicsHullSimplificationAlgorithm_t
{
	PHYSICS_HULL_SIMPLIFICATION_QEM = 0,	// quadric error metric
	PHYSICS_HULL_SIMPLIFICATION_IVR,		// incremental vertex reduction
	PHYSICS_HULL_SIMPLIFICATION_IFR,		// incremental face reduction
};

//-----------------------------------------------------------------------------
// The defaults are the ones CreateHull uses without parameters
//-----------------------------------------------------------------------------
struct PhysicsHullBuildParams_t
{
	float m_flFaceMergeAngle = 5.0f;	// in degrees
	// AMNOTE: Vertex weld distance or shortest edge
	float m_flTolerance = 0.0f;
	int m_nMaxFaces = 256;
	int m_nMaxHalfEdges = 256;
	int m_nMaxVertices = 256;
	// AMNOTE: Additional simplification passes
	int m_unk101 = 0;
	PhysicsHullSimplificationAlgorithm_t m_eSimplificationAlgorithm = PHYSICS_HULL_SIMPLIFICATION_QEM;
	// AMNOTE: Runs another pass over the hull, then applies the limits of 256
	bool m_unk102 = true;
	bool m_bRelativeTolerance = true;	// m_flTolerance is relative to the size of the hull
	bool m_bWarnOnFailure = false;		// when the simplification fails
};

//-----------------------------------------------------------------------------
// The defaults are the ones CreateMesh uses without parameters
//-----------------------------------------------------------------------------
struct PhysicsMeshBuildParams_t
{
	bool m_bWeldVertices = true;
	float m_flWeldTolerance = -1.0f;	// 1/32 when negative
	float m_flSimplifyError = 0.0f;		// simplifies when greater than 0
	// AMNOTE: Target of the simplification, which 0 turns off
	int m_nSimplifyTarget = -1;
};

//-----------------------------------------------------------------------------
// A triangle list over vertices of any layout that starts with the position
//-----------------------------------------------------------------------------
struct PhysicsMeshSource_t
{
	const float *m_pVertices;
	// AMNOTE: Not read by CreateHull and CreateMesh
	void *m_unk101;
	const int *m_pIndices;
	int m_nVertexCount;
	int m_nVertexStride;	// in floats
	// AMNOTE: Not read by CreateHull and CreateMesh
	int m_unk201;
	int m_nIndexCount;
};

//-----------------------------------------------------------------------------
// Results of the queries between two shapes
//-----------------------------------------------------------------------------
struct PhysicsShapeCastResult_t
{
	// AMNOTE: 2 when the shapes overlap at the start, 3 when they hit, 4 when they do not (m_flTime is 1)
	int m_nState;
	float m_flTime;
	Vector m_vPoint1;
	Vector m_vPoint2;
	Vector m_vNormal;
};

struct PhysicsTimeOfImpact_t
{
	// AMNOTE: The values of PhysicsShapeCastResult_t::m_nState
	int m_nState;
	float m_flTime;
};

struct PhysicsClosestPoints_t
{
	float m_flDistance;
	Vector m_vPoint1;
	Vector m_vPoint2;
};

struct PhysicsHullFeaturePair_t
{
	// AMNOTE: Types are 0 for a vertex, 1 for an edge, 2 for a face
	int m_nType1;
	int m_nIndex1;
	int m_nType2;
	int m_nIndex2;
};

struct PhysicsSweep_t
{
	Vector m_vStart;
	Vector m_vEnd;
	// AMNOTE: Quaternions, but without Quaternion's alignment
	Vector4D m_vStartRotation;
	Vector4D m_vEndRotation;
};

struct PhysicsMassProperties_t
{
	float m_flInertia[3][4];
	Vector m_vCenter;
	float m_flMass;
};

//-----------------------------------------------------------------------------
// A rigid body of a world
//-----------------------------------------------------------------------------
// AMNOTE: Incomplete class: the arguments and results of unknown functions without a comment were not read
abstract_class IPhysicsBody
{
public:
	virtual void unk001() = 0;

	// NULL when the body is in no world
	virtual IVPhysics2World *GetWorld() = 0;
	virtual const IVPhysics2World *GetWorld() const = 0;
	// AMNOTE: 0 does not move, likely 1 is keyframed and 2 dynamic
	virtual void SetBodyType( int nBodyType ) = 0;
	virtual int GetBodyType() = 0;

	virtual void unk101() = 0;
	virtual void unk102() = 0;

	virtual int GetShapeCount() = 0;
	// NULL when nIndex is not below GetShapeCount(); a negative index is not checked
	virtual IPhysicsShape *GetShape( int nIndex ) = 0;
	virtual const IPhysicsShape *GetShape( int nIndex ) const = 0;
	// -1 when the shape is not one of the body
	virtual int GetShapeIndex( const IPhysicsShape *pShape ) = 0;

	virtual void unk201() = 0;
	virtual void unk202() = 0;
	virtual void unk203() = 0;
	virtual void unk204() = 0;
	virtual void unk205() = 0;
	virtual void unk206() = 0;
	virtual void unk207() = 0;
	virtual void unk208() = 0;
	virtual void unk209() = 0;
	virtual void unk210() = 0;
	virtual void unk211() = 0;
	virtual void unk212() = 0;
	virtual void unk213() = 0;
	virtual void unk214() = 0;
	virtual void unk215() = 0;
	virtual void unk216() = 0;
	virtual void unk217() = 0;
	virtual void unk218() = 0;
	virtual void unk219() = 0;

	// The bounds of the shapes; inverted for a body without shapes
	virtual AABB_t GetLocalBounds() = 0;
	virtual AABB_t GetWorldBounds() = 0;

	virtual void unk301() = 0;
	virtual void unk302() = 0;
	virtual void unk303() = 0;
	virtual void unk304() = 0;
	virtual void unk305() = 0;

	virtual float GetMass() = 0;
	virtual float GetInvMass() = 0;

	virtual void unk401() = 0;
	virtual void unk402() = 0;

	virtual Vector GetWorldCenterOfMass() = 0;
	virtual Vector GetLocalCenterOfMass() = 0;

	virtual void unk501() = 0;
	virtual void unk502() = 0;
	virtual void unk503() = 0;
	virtual void unk504() = 0;
	virtual void unk505() = 0;
	virtual void unk506() = 0;
	virtual void unk507() = 0;
	virtual void unk508() = 0;
	virtual void unk509() = 0;

	virtual Quaternion GetOrientation() = 0;

	virtual void unk601() = 0;

	virtual CTransform GetTransform() = 0;

	virtual void unk701() = 0;
	virtual void unk702() = 0;
	virtual void unk703() = 0;
	virtual void unk704() = 0;
	virtual void unk705() = 0;
	virtual void unk706() = 0;
	virtual void unk707() = 0;
	virtual void unk708() = 0;
	virtual void unk709() = 0;

	// Ignored for a body type of 0 and for a velocity that is not finite; wakes the body unless the velocity is very small
	virtual void SetLinearVelocity( const Vector &vVelocity ) = 0;
	virtual void AddLinearVelocity( const Vector &vVelocity ) = 0;
	virtual Vector GetLinearVelocity() = 0;

	virtual void unk801() = 0;

	// In degrees per second around the axes; otherwise like the linear velocity
	virtual void SetAngularVelocity( const Vector &vVelocity ) = 0;
	virtual void AddAngularVelocity( const Vector &vVelocity ) = 0;
	virtual Vector GetAngularVelocity() = 0;

	virtual void unk901() = 0;
	virtual void unk902() = 0;
	virtual void unk903() = 0;
	virtual void unk904() = 0;
	virtual void unk905() = 0;
	virtual void unk906() = 0;
	virtual void unk907() = 0;
	virtual void unk908() = 0;
	virtual void unk909() = 0;
	virtual void unk910() = 0;
	virtual void unk911() = 0;
	virtual void unk912() = 0;
	virtual void unk913() = 0;
	virtual void unk914() = 0;
	virtual void unk915() = 0;
	virtual void unk916() = 0;
	virtual void unk917() = 0;
	virtual void unk918() = 0;
	virtual void unk919() = 0;
	virtual void unk920() = 0;
	virtual void unk921() = 0;
	virtual void unk922() = 0;
	virtual void unk923() = 0;
	virtual void unk924() = 0;
	virtual void unk925() = 0;
	virtual void unk926() = 0;
	virtual void unk927() = 0;
	virtual void unk928() = 0;
	virtual void unk929() = 0;
	virtual void unk930() = 0;
	virtual void unk931() = 0;
	virtual void unk932() = 0;
	virtual void unk933() = 0;
	virtual void unk934() = 0;
	virtual void unk935() = 0;
	virtual void unk936() = 0;
	virtual void unk937() = 0;
	virtual void unk938() = 0;
	virtual void unk939() = 0;
	virtual void unk940() = 0;
	virtual void unk941() = 0;
	virtual void unk942() = 0;
	virtual void unk943() = 0;
	virtual void unk944() = 0;
	virtual void unk945() = 0;
	virtual void unk946() = 0;
	virtual void unk947() = 0;
	virtual void unk948() = 0;
	virtual void unk949() = 0;
	virtual void unk950() = 0;
	virtual void unk951() = 0;
	virtual void unk952() = 0;
	virtual void unk953() = 0;
	virtual void unk954() = 0;
	virtual void unk955() = 0;
	virtual void unk956() = 0;
	virtual void unk957() = 0;
	virtual void unk958() = 0;
	virtual void unk959() = 0;
	virtual void unk960() = 0;
	virtual void unk961() = 0;
	virtual void unk962() = 0;
	virtual void unk963() = 0;
	virtual void unk964() = 0;
	virtual void unk965() = 0;
	virtual void unk966() = 0;
	virtual void unk967() = 0;
	virtual void unk968() = 0;
	virtual void unk969() = 0;
	virtual void unk970() = 0;
	virtual void unk971() = 0;
	virtual void unk972() = 0;
	virtual void unk973() = 0;
	virtual void unk974() = 0;
	virtual void unk975() = 0;
	virtual void unk976() = 0;
	virtual void unk977() = 0;
	virtual void unk978() = 0;
	virtual void unk979() = 0;

	virtual ~IPhysicsBody() {}
};

//-----------------------------------------------------------------------------
// A shape of a body
//-----------------------------------------------------------------------------
// AMNOTE: Incomplete class: the arguments and results of unknown functions without a comment were not read
abstract_class IPhysicsShape
{
public:
	virtual void unk001() = 0;
	virtual void unk002() = 0;

	// NULL when the shape has no body
	virtual IPhysicsBody *GetBody() = 0;
	// AMNOTE: 0 for a sphere, 1 for a capsule, 2 for a hull; likely 3 for a mesh and 4 for a compound
	virtual int GetShapeType() = 0;

	virtual void unk101() = 0;

	// AMNOTE: bUpdateMass has an effect only when the density changes
	virtual void SetSurfaceMaterial( const PhysicsSurfaceMaterial_t &material, bool bUpdateMass ) = 0;
	virtual const PhysicsSurfaceMaterial_t &GetSurfaceMaterial() = 0;

	virtual void unk201() = 0;

	virtual CUtlStringToken GetSurfaceNameHash() = 0;

	virtual void unk301() = 0;

	virtual const RnCollisionAttr_t &GetCollisionAttributes() = 0;
	virtual uint8 GetCollisionGroup() = 0;

	virtual void unk401() = 0;
	virtual void unk402() = 0;
	virtual void unk403() = 0;
	virtual void unk404() = 0;
	virtual void unk405() = 0;
	virtual void unk406() = 0;
	virtual void unk407() = 0;
	virtual void unk408() = 0;
	virtual void unk409() = 0;
	virtual void unk410() = 0;
	virtual void unk411() = 0;
	virtual void unk412() = 0;

	virtual AABB_t GetLocalBounds() = 0;
	virtual AABB_t GetWorldBounds() = 0;

	virtual void unk501() = 0;
	virtual void unk502() = 0;
	virtual void unk503() = 0;
	virtual void unk504() = 0;
	virtual void unk505() = 0;
	virtual void unk506() = 0;
	virtual void unk507() = 0;
	virtual void unk508() = 0;
	virtual void unk509() = 0;
	virtual void unk510() = 0;
	virtual void unk511() = 0;
	// AMNOTE: Set and get a byte of the shape
	virtual void unk512( uint8 nUnk ) = 0;
	virtual uint8 unk513() = 0;
	virtual void unk514() = 0;
	virtual void unk515() = 0;
	// AMNOTE: Set and get a pointer the shape only stores
	virtual void unk516( void *pUnk ) = 0;
	virtual void *unk517() = 0;
	virtual void unk518() = 0;
	virtual void unk519() = 0;
	virtual void unk520() = 0;
	// AMNOTE: Set and get a second such pointer
	virtual void unk521( void *pUnk ) = 0;
	virtual void *unk522() = 0;
	virtual void unk523() = 0;
	// AMNOTE: Set and get a float of the shape
	virtual void unk524( float flUnk ) = 0;
	virtual float unk525() = 0;

	virtual ~IPhysicsShape() {}
};

//-----------------------------------------------------------------------------
// The hit of a cast through the world
//-----------------------------------------------------------------------------
struct PhysicsTraceResult_t
{
	IPhysicsBody *m_pBody = NULL;
	IPhysicsShape *m_pShape = NULL;
	Vector m_vPoint = Vector( 0.0f, 0.0f, 0.0f );
	Vector m_vNormal = Vector( 0.0f, 0.0f, 0.0f );
	const CPhysSurfaceProperties *m_pSurfaceProperties = NULL;
	float m_flPlaneDistance = 0.0f;	// of m_vPoint along m_vNormal
	float m_flFraction = 1.0f;
	// AMNOTE: Likely the triangle
	int m_unk101 = -1;
	int m_unk102 = 0;
	// AMNOTE: Likely whether the cast started inside the shape
	bool m_unk103 = false;
};

//-----------------------------------------------------------------------------
// A world of bodies, joints and softbodies
//-----------------------------------------------------------------------------
// AMNOTE: Incomplete class: the arguments and results of unknown functions without a comment were not read
abstract_class IVPhysics2World
{
public:
	// AMNOTE: Simulates one substep; bUnk is true for the first
	virtual void unk001( float flTimeStep, bool bUnk ) = 0;
	// AMNOTE: Ends the simulation of a tick; pUnk receives results when it is not NULL
	virtual void unk002( void *pUnk ) = 0;
	virtual void unk003() = 0;
	virtual void unk004() = 0;
	// AMNOTE: The id of the thread that simulated the last substep
	virtual uint32 unk005() = 0;
	// AMNOTE: Deletes the objects waiting in a list
	virtual void unk006() = 0;
	virtual void unk007() = 0;
	virtual void unk008() = 0;
	virtual void unk009() = 0;
	virtual void unk010() = 0;
	virtual void unk011() = 0;
	virtual void unk012() = 0;
	virtual void unk013() = 0;
	virtual void unk014() = 0;
	virtual void unk015() = 0;
	virtual void unk016() = 0;
	virtual void unk017() = 0;
	virtual void unk018() = 0;
	virtual void unk019() = 0;
	virtual void unk020() = 0;
	virtual void unk021() = 0;
	virtual void unk022() = 0;
	virtual void unk023() = 0;
	virtual void unk024() = 0;
	virtual void unk025() = 0;
	virtual void unk026() = 0;
	virtual void unk027() = 0;
	virtual void unk028() = 0;
	virtual void unk029() = 0;
	virtual void unk030() = 0;
	virtual void unk031() = 0;
	virtual void unk032() = 0;
	virtual void unk033() = 0;
	virtual void unk034() = 0;
	virtual void unk035() = 0;
	virtual void unk036() = 0;
	virtual void unk037() = 0;
	virtual void unk038() = 0;
	virtual void unk039() = 0;
	virtual void unk040() = 0;
	virtual void unk041() = 0;
	virtual void unk042() = 0;
	virtual void unk043() = 0;
	virtual void unk044() = 0;
	virtual void unk045() = 0;
	virtual void unk046() = 0;
	virtual void unk047() = 0;
	virtual void unk048() = 0;
	virtual void unk049() = 0;
	virtual void unk050() = 0;
	virtual void unk051() = 0;
	virtual void unk052() = 0;
	virtual void unk053() = 0;
	virtual void unk054() = 0;
	virtual void unk055() = 0;
	virtual void unk056() = 0;

	virtual int GetBodyCount() = 0;
	virtual IPhysicsBody *GetBody( int nIndex ) = 0;
	virtual const IPhysicsBody *GetBody( int nIndex ) const = 0;

	virtual void unk101() = 0;

	// At the origin, not rotated, with scale 1
	virtual IPhysicsBody *CreateBody() = 0;
	virtual IPhysicsBody *CreateBody( const Vector &vPosition, const Quaternion &qOrientation, float flScale ) = 0;
	// Also destroys the shapes of the body
	virtual void DestroyBody( IPhysicsBody *pBody ) = 0;

	virtual void unk201() = 0;
	virtual void unk202() = 0;

	virtual IPhysicsSoftbody *CreateSoftbody( const CFeModel *pModel ) = 0;
	virtual void DestroySoftbody( IPhysicsSoftbody *pSoftbody ) = 0;
	virtual int GetSoftbodyCount() = 0;
	virtual IPhysicsSoftbody *GetSoftbody( int nIndex ) = 0;
	virtual const IPhysicsSoftbody *GetSoftbody( int nIndex ) const = 0;

	virtual void unk301() = 0;
	virtual void unk302() = 0;
	virtual void unk303() = 0;
	virtual void unk304() = 0;
	virtual void unk305() = 0;
	virtual void unk306() = 0;
	virtual void unk307() = 0;
	virtual void unk308() = 0;
	virtual void unk309() = 0;
	virtual void unk310() = 0;
	virtual void unk311() = 0;
	virtual void unk312() = 0;
	virtual void unk313() = 0;
	virtual void unk314() = 0;
	virtual void unk315() = 0;
	virtual void unk316() = 0;
	virtual void unk317() = 0;
	virtual void unk318() = 0;
	virtual void unk319() = 0;
	virtual void unk320() = 0;
	virtual void unk321() = 0;
	virtual void unk322() = 0;
	virtual void unk323() = 0;
	virtual void unk324() = 0;
	virtual void unk325() = 0;
	virtual void unk326() = 0;
	virtual void unk327() = 0;
	virtual void unk328() = 0;
	virtual void unk329() = 0;
	virtual void unk330() = 0;
	virtual void unk331() = 0;
	virtual void unk332() = 0;
	virtual void unk333() = 0;
	virtual void unk334() = 0;
	virtual void unk335() = 0;
	virtual void unk336() = 0;
	virtual void unk337() = 0;
	virtual void unk338() = 0;
	virtual void unk339() = 0;
	virtual void unk340() = 0;
	virtual void unk341() = 0;
	virtual void unk342() = 0;
	virtual void unk343() = 0;
	virtual void unk344() = 0;
	virtual void unk345() = 0;
	virtual void unk346() = 0;
	virtual void unk347() = 0;
	virtual void unk348() = 0;
	virtual void unk349() = 0;
	virtual void unk350() = 0;
	virtual void unk351() = 0;
	virtual void unk352() = 0;
	virtual void unk353() = 0;
	// AMNOTE: Clears several lists of the inner world
	virtual void unk354() = 0;
	virtual void unk355() = 0;
	virtual void unk356() = 0;
	virtual void unk357() = 0;
	virtual void unk358() = 0;

	virtual int GetAggregateInstanceCount() = 0;

	virtual void unk401() = 0;

	virtual IPhysAggregateInstance *GetAggregateInstance( int nIndex ) = 0;
	// AMNOTE: NULL when pData has no parts. nEntityHandle and nMotionType are likely
	virtual IPhysAggregateInstance *CreateAggregateInstance( const CPhysAggregateData *pData, const CTransform &transform, uint32 nEntityHandle, int nMotionType ) = 0;
	virtual void DestroyAggregateInstance( IPhysAggregateInstance *pInstance ) = 0;

	virtual void unk501() = 0;
	virtual void unk502() = 0;
	// AMNOTE: Create a ragdoll control; the arguments are not certain
	virtual IPhysicsRagdollControl *unk503( void *pRagdoll, void *const &pBoneMap ) = 0;
	virtual IPhysicsRagdollControl *unk503( void *pRagdoll, const void *pBoneNames ) = 0;
	virtual void unk504() = 0;
	virtual void unk505() = 0;
	virtual void unk506() = 0;
	virtual void unk507() = 0;
	virtual void unk508() = 0;
	virtual void unk509() = 0;
	virtual void unk510() = 0;
	virtual void unk511() = 0;
	virtual void unk512() = 0;
	virtual void unk513() = 0;
	virtual void unk514() = 0;
	virtual void unk515() = 0;
	virtual void unk516() = 0;
	// AMNOTE: Whether a query with attr hits the shape
	virtual bool unk517( IPhysicsShape *pShape, const RnQueryAttr_t &attr ) = 0;
	virtual void unk518() = 0;
	virtual void unk519() = 0;
	virtual void unk520() = 0;
	// AMNOTE: The bounds of everything in the world
	virtual AABB_t unk521() = 0;
	// AMNOTE: Other bounds of the world
	virtual AABB_t unk522() = 0;
	virtual void unk523() = 0;
	virtual void unk524() = 0;
	virtual void unk525() = 0;

	// Cast against the shapes attr can hit. The first of each two finds the closest hit, m_flFraction is 1 when
	// there is none; the second finds all
	virtual void CastRayClosest( PhysicsTraceResult_t &result, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr ) = 0;
	virtual void CastRayAll( CUtlVectorFixedGrowable< PhysicsTraceResult_t, 128 > &results, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr ) = 0;

	virtual void unk601() = 0;
	virtual void unk602() = 0;
	virtual void unk603() = 0;
	virtual void unk604() = 0;
	virtual void unk605() = 0;

	virtual void CastSphereClosest( PhysicsTraceResult_t &result, const Vector &vStart, const Vector &vDelta, float flRadius, const RnQueryAttr_t &attr ) = 0;
	virtual void CastSphereAll( CUtlVectorFixedGrowable< PhysicsTraceResult_t, 128 > &results, const Vector &vStart, const Vector &vDelta, float flRadius, const RnQueryAttr_t &attr ) = 0;

	virtual void unk701() = 0;

	virtual void CastBoxClosest( PhysicsTraceResult_t &result, const Vector &vStart, const Vector &vDelta, const Vector &vHalfExtents, const RnQueryAttr_t &attr ) = 0;
	virtual void CastBoxAll( CUtlVectorFixedGrowable< PhysicsTraceResult_t, 128 > &results, const Vector &vStart, const Vector &vDelta, const Vector &vHalfExtents, const RnQueryAttr_t &attr ) = 0;
	// These return whether anything was hit
	virtual bool CastShapeClosest( PhysicsTraceResult_t &result, const Ray_t &shape, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr ) = 0;
	virtual bool CastShapeAll( CUtlVectorFixedGrowable< PhysicsTraceResult_t, 128 > &results, const Ray_t &shape, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr ) = 0;

	virtual void unk801() = 0;
	virtual void unk802() = 0;
	virtual void unk803() = 0;
	virtual void unk804() = 0;
	virtual void unk805() = 0;
	virtual void unk806() = 0;
	virtual void unk807() = 0;

	// Append the shapes attr can hit
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Vector &vCenter, float flRadius, const RnQueryAttr_t &attr, OverlapTest_t eOverlapTest ) = 0;
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const AABB_t &bounds, const RnQueryAttr_t &attr, OverlapTest_t eOverlapTest ) = 0;
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Vector &vStart, const Vector &vDelta, const Vector &vHalfExtents, const RnQueryAttr_t &attr ) = 0;
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr ) = 0;
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Vector &vStart, const Vector &vDelta, float flRadius, const RnQueryAttr_t &attr ) = 0;
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Ray_t &shape, const Vector &vOrigin, const RnQueryAttr_t &attr, OverlapTest_t eOverlapTest ) = 0;
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Ray_t &shape, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr ) = 0;
	// AMNOTE: The arguments are not certain
	virtual void Query( void *pUnk1, void *pUnk2 ) = 0;

	// AMNOTE: Calls callback for the shapes in bounds; nUnk likely selects static, keyframed and dynamic ones
	virtual void unk901( const AABB_t &bounds, uint8 nUnk, const std::function< void ( IPhysicsShape * ) > &callback ) = 0;
	virtual void unk902() = 0;
	virtual void unk903() = 0;
	// AMNOTE: The distance to the closest shape; the last two arguments are not certain
	virtual float unk904( const Vector &vPoint, float flMaxDistance, const std::function< bool ( IPhysicsShape * ) > &filter, void *pUnk ) = 0;
	virtual float unk904( const Vector &vPoint, float flMaxDistance, const std::function< bool ( IPhysicsShape * ) > &filter, Vector *pClosestPoint ) = 0;
	virtual void unk905() = 0;
	virtual void unk906() = 0;
	virtual void unk907() = 0;
	virtual void unk908() = 0;

	// The flags the world was created with
	virtual uint32 GetFlags() = 0;

	// AMNOTE: Set and get a pointer the world only stores
	virtual void unk1001( void *pUnk ) = 0;
	virtual void *unk1002() = 0;
	virtual void unk1003() = 0;
	virtual void unk1004() = 0;
	virtual void unk1005() = 0;
	virtual void unk1006() = 0;
	virtual void unk1007() = 0;
	// AMNOTE: Does nothing in release builds
	virtual void unk1008( const char *pUnk ) = 0;
	virtual void unk1009() = 0;
	virtual void unk1010() = 0;
	virtual void unk1011() = 0;
	virtual void unk1012() = 0;
	virtual void unk1013() = 0;
	virtual void unk1014() = 0;
	virtual void unk1015() = 0;
	virtual void unk1016() = 0;
	virtual void unk1017() = 0;

	virtual IPhysReflContext *GetReflContext() = 0;

	// AMNOTE: Likely updates debug drawing
	virtual void unk1101( bool bUnk ) = 0;
	virtual void unk1102() = 0;
	virtual void unk1103() = 0;
	virtual void unk1104() = 0;
	virtual void unk1105() = 0;
	virtual void unk1106() = 0;
	virtual void unk1107() = 0;
	virtual void unk1108() = 0;
	virtual void unk1109() = 0;
	virtual void unk1110() = 0;
	virtual void unk1111() = 0;
	// AMNOTE: Sets a pointer of the inner world, then updates debug drawing
	virtual void unk1112( void *pUnk ) = 0;
	virtual void unk1113() = 0;
	virtual void unk1114() = 0;
	virtual void unk1115() = 0;
	virtual void unk1116() = 0;
	virtual void unk1117() = 0;
	virtual void unk1118() = 0;
	virtual void unk1119() = 0;
	// AMNOTE: Whether debug drawing includes these
	virtual bool unk1120( const RnCollisionAttr_t &attr ) = 0;
	virtual bool unk1120( IPhysicsShape *pShape ) = 0;
	virtual bool unk1120( IPhysicsBody *pBody, bool bUnk ) = 0;
	virtual bool unk1120( IPhysicsSoftbody *pSoftbody ) = 0;
	virtual bool unk1120( IPhysicsJoint *pJoint ) = 0;
	virtual void unk1121() = 0;
	// AMNOTE: Likely names the world for the physics debugger
	virtual void unk1122( const char *pName ) = 0;
	virtual void unk1123() = 0;
	virtual void unk1124() = 0;
	virtual void unk1125() = 0;
	virtual void unk1126() = 0;
	virtual void unk1127() = 0;
	virtual void unk1128() = 0;
	virtual void unk1129() = 0;
	virtual void unk1130() = 0;
	virtual void unk1131() = 0;
};

// Counts the references of aggregate data through the physics interface
class CPhysAggregateDataAccessor
{
public:
	static void AddRef( CPhysAggregateData *pData );
	static void Release( CPhysAggregateData *pData );
};

typedef CSmartPtr< CPhysAggregateData, CPhysAggregateDataAccessor > PhysAggregateDataPtr_t;

abstract_class IVPhysics2 : public IAppSystem
{
public:
	virtual ~IVPhysics2() {}

	virtual IVPhysics2World *CreateWorld( uint32 nFlags ) = 0;
	virtual void DestroyWorld( IVPhysics2World *pWorld ) = 0;
	virtual int GetWorldCount() = 0;
	virtual IVPhysics2World *GetWorld( int nIndex ) = 0;

	// AMNOTE: Passes pUnk to every world after the last substep
	virtual void SimulateWorlds( IVPhysics2World **ppWorlds, int nWorldCount, float flTimeStep, int nSubsteps, bool bThreaded, void *pUnk ) = 0;
	// AMNOTE: nSubsteps is likely
	virtual void SimulateSoftbodies( IVPhysics2World **ppWorlds, int nWorldCount, float flTimeStep, int nSubsteps ) = 0;

	// AMNOTE: Clears the per-thread results of the last simulation in every world
	virtual void unk101() = 0;

	virtual bool IsMultithreadingEnabled() = 0;
	virtual void SetMultithreadingEnabled( bool bEnabled ) = 0;
	virtual bool IsSIMDEnabled() = 0;
	virtual void SetSIMDEnabled( bool bEnabled ) = 0;

	// The surface properties, loaded by Init
	virtual IPhysSurfacePropertyController *GetSurfacePropertyController() = 0;

	// AMNOTE: Keeps a copy of the intersection dictionary and resets its names
	virtual void unk201() = 0;
	// AMNOTE: Ends unk201: moves the collision attributes of all worlds and aggregate data from the copy's indices to
	// the new ones and frees the copy. With bUnk only when the indices changed
	virtual void unk202( bool bUnk ) = 0;

	virtual IPhysIntersectionDictionary *GetIntersectionDictionary() = 0;
	virtual const IPhysIntersectionDictionary *GetIntersectionDictionary() const = 0;
	virtual IPhysIntersectionController *GetIntersectionController() = 0;
	virtual const IPhysIntersectionController *GetIntersectionController() const = 0;

	virtual IPhysicsShape *CreateSphereShape( const RnSphere_t &sphere, float flScale ) = 0;
	virtual IPhysicsShape *CreateCapsuleShape( const RnCapsule_t &capsule, float flScale ) = 0;
	virtual IPhysicsShape *CreateHullShape( const RnHull_t *pHull, float flScale ) = 0;
	virtual IPhysicsShape *CreateMeshShape( const RnMesh_t *pMesh, const Vector &vScale ) = 0;
	virtual IPhysicsShape *CreateCompoundShape( const RnCompound_t *pCompound, float flScale ) = 0;
	virtual void DestroyShape( IPhysicsShape *pShape ) = 0;

	// AMNOTE: Whether the shape type, the collision group and the three interaction masks are equal
	virtual bool unk301( IPhysicsShape *pShape1, IPhysicsShape *pShape2 ) = 0;

	// AMNOTE: Cast two moving proxies against each other
	virtual PhysicsShapeCastResult_t unk302( const CTransform &transform1, const CGJKProxy &proxy1, const Vector &vDelta1, const CTransform &transform2, const CGJKProxy &proxy2, const Vector &vDelta2, float flUnk1, float flUnk2 ) = 0;
	virtual PhysicsShapeCastResult_t unk302( const CTransform &transform1, const CGJKProxy &proxy1, float flRadius1, const Vector &vDelta1, const CTransform &transform2, const CGJKProxy &proxy2, float flRadius2, const Vector &vDelta2 ) = 0;

	// AMNOTE: Time of impact of two shapes that move and turn
	virtual PhysicsTimeOfImpact_t unk303( const PhysicsSweep_t &sweep1, IPhysicsShape *pShape1, const PhysicsSweep_t &sweep2, IPhysicsShape *pShape2 ) = 0;
	virtual PhysicsTimeOfImpact_t unk303( const PhysicsSweep_t &sweep1, const RnHull_t *pHull1, const PhysicsSweep_t &sweep2, const RnHull_t *pHull2 ) = 0;
	virtual PhysicsTimeOfImpact_t unk303( const PhysicsSweep_t &sweep1, const Ray_t &shape1, const PhysicsSweep_t &sweep2, const Ray_t &shape2 ) = 0;
	virtual PhysicsTimeOfImpact_t unk303( const PhysicsSweep_t &sweep1, const CGJKProxy &proxy1, float flRadius1, const PhysicsSweep_t &sweep2, const CGJKProxy &proxy2, float flRadius2 ) = 0;

	// AMNOTE: Cast a ray against a mesh and a hull
	virtual bool unk304( void *pResult, const RnMesh_t *pMesh, const Vector &vScale, const Vector &vStart, const Vector &vDelta ) = 0;
	virtual bool unk305( void *pResult, const RnHull_t *pHull, float flRadius, const Vector &vStart, const Vector &vDelta ) = 0;
	// AMNOTE: Cast ray against shape; the return values are not certain. pShapeTransform may be NULL for unk307
	virtual bool unk306( void *pResult, const Ray_t &ray, const Vector &vStart, const Vector &vDelta, const Ray_t &shape, const CTransform *pShapeTransform ) = 0;
	virtual void unk307( void *pResult, const Ray_t &ray, const Vector &vStart, const Vector &vDelta, const Ray_t &shape, const CTransform *pShapeTransform ) = 0;

	// AMNOTE: The closest points of two shapes
	virtual PhysicsClosestPoints_t unk308( const CTransform &transform1, IPhysicsShape *pShape1, const CTransform &transform2, IPhysicsShape *pShape2 ) = 0;
	virtual PhysicsClosestPoints_t unk308( const CTransform &transform1, const RnHull_t *pHull1, const CTransform &transform2, const RnHull_t *pHull2, void *pCache ) = 0;
	virtual PhysicsClosestPoints_t unk308( const matrix3x4_t &transform1, const CGJKProxy &proxy1, const matrix3x4_t &transform2, const CGJKProxy &proxy2, void *pCache, int nMaxIterations ) = 0;

	// AMNOTE: The distance between the convex hulls of two point sets; 0 when it is 0.125 or less
	virtual float unk309( const Vector *pPoints1, int nPoints1, const Vector *pPoints2, int nPoints2 ) = 0;
	virtual float unk309( const matrix3x4_t &transform1, const Vector *pPoints1, int nPoints1, const matrix3x4_t &transform2, const Vector *pPoints2, int nPoints2 ) = 0;
	// AMNOTE: The distance between two shapes, less their radii
	virtual float unk310( IPhysicsShape *pShape1, const matrix3x4_t &transform1, IPhysicsShape *pShape2, const matrix3x4_t &transform2 ) = 0;

	// AMNOTE: The features of the two hulls that touch in a cache unk308 filled
	virtual PhysicsHullFeaturePair_t unk311( const void *pCache, const RnHull_t *pHull1, const RnHull_t *pHull2 ) = 0;

	// AMNOTE: Build the contact manifold of two shapes; the pointers are not certain
	virtual bool unk312( void *pUnk1, void *pManifold, const matrix3x4_t &transform1, float flScale1, const void *pShape1, const matrix3x4_t &transform2, float flScale2, const RnHull_t *pHull2, void *pUnk2, int nUnk ) = 0;
	virtual bool unk312( void *pUnk1, void *pManifold, const CTransform &transform1, const RnHull_t *pHull1, void *pUnk2, const CTransform &transform2, const RnHull_t *pHull2, void *pUnk3, void *pUnk4, int nUnk ) = 0;
	virtual bool unk312( void *pUnk1, void *pManifold, const matrix3x4_t &transform1, float flScale1, const RnHull_t *pHull1, void *pUnk2, const matrix3x4_t &transform2, float flScale2, const RnHull_t *pHull2, void *pUnk3, void *pUnk4, int nUnk ) = 0;
	virtual bool unk312( void *pUnk1, void *pManifold, const matrix3x4_t &transform1, const RnCapsule_t *pCapsule1, const matrix3x4_t &transform2, float flScale2, const RnHull_t *pHull2, int nUnk, float flUnk ) = 0;
	virtual bool unk312( void *pUnk1, void *pManifold, const matrix3x4_t &transform1, const void *pShape1, const matrix3x4_t &transform2, float flScale2, const RnHull_t *pHull2, void *pUnk2, void *pUnk3, float flUnk ) = 0;

	// Hulls. These fill pDestHull, or a new hull when it is NULL
	virtual RnHull_t *CreateBoxHull( const Vector &vHalfExtents, const Vector &vCenter, RnHull_t *pDestHull ) = 0;
	// NULL when vStart and vEnd are closer than 1/32
	virtual RnHull_t *CreateConeHull( const Vector &vStart, const Vector &vEnd, float flRadius, RnHull_t *pDestHull ) = 0;
	virtual RnHull_t *CreateCylinderHull( const Vector &vStart, const Vector &vEnd, float flRadius, RnHull_t *pDestHull ) = 0;
	virtual RnHull_t *CreateHull( int nPoints, const Vector *pPoints, RnHull_t *pDestHull, const PhysicsHullBuildParams_t *pParams ) = 0;
	virtual RnHull_t *CreateHull( const PhysicsMeshSource_t *pSource, RnHull_t *pDestHull, const PhysicsHullBuildParams_t *pParams ) = 0;
	virtual RnHull_t *CreateRuntimeHull( int nPoints, const Vector *pPoints ) = 0;
	virtual RnHull_t *CreateRuntimeHullFromPlanes( int nPlanes, const RnPlane_t *pPlanes, float flUnk, const Vector &vUnk ) = 0;
	virtual RnHull_t *CreateRandomHull( int nPoints, float flRadius, float flMaxVolume ) = 0;
	virtual RnHull_t *CloneHull( RnHull_t *pDestHull, const RnHull_t *pHull ) = 0;
	virtual void DestroyHull( RnHull_t *pHull ) = 0;

	// Meshes. CreateMesh fills pDestMesh, or a new mesh when it is NULL
	virtual RnMesh_t *CreateGridMesh( int nHalfExtent, float flSpacing, float flHeight ) = 0;
	// pMaterials has one index per triangle
	virtual RnMesh_t *CreateMesh( int nTriangles, const int *pIndices, const uint8 *pMaterials, int nVertices, const Vector *pVertices, RnMesh_t *pDestMesh, const PhysicsMeshBuildParams_t *pParams ) = 0;
	virtual RnMesh_t *CreateMesh( const PhysicsMeshSource_t *pSource, RnMesh_t *pDestMesh, const PhysicsMeshBuildParams_t *pParams ) = 0;
	virtual RnMesh_t *CloneMesh( RnMesh_t *pDestMesh, const RnMesh_t *pMesh ) = 0;
	virtual void DestroyMesh( RnMesh_t *pMesh ) = 0;
	virtual void UpdateMeshChangedVertices( RnMesh_t *pMesh ) = 0;
	virtual void UpdateMeshTriangleAABBs( RnMesh_t *pMesh, std::span< const AABB_t > triangleBounds ) = 0;
	virtual void HideMeshTriangles( RnMesh_t *pMesh, std::span< const int > triangles ) = 0;

	virtual RnCompound_t *CreateCompound( std::span< const RnSphere_t > spheres, std::span< const RnCapsule_t > capsules, std::span< const RnHull_t * const > hulls, std::span< const RnMesh_t * const > meshes, std::span< const uint8 > materials, RnCompound_t *pDestCompound ) = 0;
	virtual RnCompound_t *CloneCompound( RnCompound_t *pDestCompound, const RnCompound_t *pCompound ) = 0;
	virtual void DestroyCompound( RnCompound_t *pCompound ) = 0;

	// AMNOTE: pParams holds the resource's loading state
	virtual PhysAggregateDataPtr_t CreateAggregateDataFromResource( const void *pParams ) = 0;
	virtual void ReplaceAggregateData( CPhysAggregateData *pOldData, CPhysAggregateData *pNewData ) = 0;
	virtual void AddRefAggregateData( CPhysAggregateData *pData ) = 0;
	virtual void ReleaseAggregateData( CPhysAggregateData *pData ) = 0;
	// AMNOTE: pResult starts with a CUtlVector< PhysicsBodyDef_t >, more vectors follow
	virtual bool ConvertAggregateData( void *pResult, const VPhysXAggregateData_t *pData ) = 0;
	virtual void ConvertBodies( CUtlVector< PhysicsBodyDef_t > &bodies, const VPhysXAggregateData_t *pData ) = 0;
	virtual void ConvertBody( PhysicsBodyDef_t &body, const VPhysXAggregateData_t *pData, int nPart ) = 0;

	// AMNOTE: Combines the shapes into compounds when there are 20 or more and no compound yet; returns whether it did
	virtual bool unk401( VPhysics2ShapeDef_t *pShapeDef ) = 0;
	// AMNOTE: Rebuilds the part's list of collision attribute indices from its shapes, unless all use the part's own
	virtual void unk402( VPhysXBodyPart_t *pPart ) = 0;

	virtual PhysAggregateDataPtr_t CreateAggregateData( const VPhysXAggregateData_t *pData ) = 0;

	virtual IPhysicsSoftbody *CreateSoftbody( const CFeModel *pModel ) = 0;
	virtual void DestroySoftbody( IPhysicsSoftbody *pSoftbody ) = 0;
	// AMNOTE: Create and destroy a softbody that is in the interface's own list
	virtual IPhysicsSoftbody *unk501( const CFeModel *pModel ) = 0;
	virtual void unk502( IPhysicsSoftbody *pSoftbody ) = 0;
	// AMNOTE: The number of softbodies in the list and in all worlds
	virtual int unk503() = 0;
	// AMNOTE: Writes these softbodies and returns their number. Flags: 1 and 2 skip some, 4 skips the interface's own
	virtual int unk504( uint32 nFlags, IPhysicsSoftbody **ppSoftbodies ) = 0;

	// AMNOTE: The type of pDefinition is unknown
	virtual IIkSolver *CreateIkSolver( const void *pDefinition ) = 0;
	virtual void DestroyIkSolver( IIkSolver *pSolver ) = 0;

	// AMNOTE: Two values about the manifolds of a contact
	virtual Vector2D unk601( const void *pContact ) = 0;
	// AMNOTE: Allocate and free an array of nCount elements; pooled when small
	virtual void *unk602( int nCount ) = 0;
	virtual void unk603( void *pArray ) = 0;

	// The low two bits of nTaggedPointer are the type: 0 hull, 1 mesh, 2 compound
	virtual void DestroyTaggedGeometry( uintp nTaggedPointer ) = 0;

	virtual PhysicsMassProperties_t ComputeMassProperties( const RnSphere_t &sphere, const PhysicsSurfaceMaterial_t &material ) = 0;
	virtual PhysicsMassProperties_t ComputeMassProperties( const RnCapsule_t &capsule, const PhysicsSurfaceMaterial_t &material ) = 0;
	virtual PhysicsMassProperties_t ComputeMassProperties( const RnHull_t *pHull, float flScale, const PhysicsSurfaceMaterial_t &material ) = 0;

	// AMNOTE: A material for drawing debug geometry; nType is 1 or 3
	virtual CWeakHandle< InfoForResourceTypeIMaterial2 > unk701( int nType, uint32 nUnk ) = 0;

	// Construct the script function tables in the caller's memory; NULL when nSize is too small
	virtual void *ConstructFnPhysicsContact( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsAnyJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsWheelJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsWeldJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsPrismaticJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsRevoluteJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsConicalJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsSpringJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsSphericalJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsPulleyJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsGenericJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsSplineJoint( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsAnyShape( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsSphereShape( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsCapsuleShape( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsHullShape( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsMeshShape( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsCompoundShape( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsBody( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsSoftbody( void *pMemory, uint32 nSize ) = 0;
	virtual void *ConstructFnPhysicsWorld( void *pMemory, uint32 nSize ) = 0;

	// AMNOTE: Sets the log channel; returns whether the physics debugger is connected
	virtual bool unk801( const uint32 *pChannel ) = 0;
	virtual void SetVConComm( IVConComm *pVConComm ) = 0;
	// AMNOTE: Updates the connection to the physics debugger
	virtual void unk901() = 0;
	// AMNOTE: Whether the state of the connection is not 0
	virtual bool unk902() = 0;
	virtual bool StreamToPhysicsDebugger( bool bStart ) = 0;
	virtual bool IsStreamingToPhysicsDebugger() = 0;

	// AMNOTE: Always NULL on Windows
	virtual CSmartPtr< IPhysSerialStreamSnapshot > unk1001( const void *pUnk ) = 0;
	// AMNOTE: Returns 0, arguments unknown
	virtual int unk1002() = 0;
	virtual CSmartPtr< IDataDescConvertor > unk1003( const void *pUnk ) = 0;
	// AMNOTE: Empty in release builds
	virtual void unk1004( int nUnk ) = 0;
	virtual void unk1005( void *pUnk ) = 0;
	// AMNOTE: Prints information about the physics; options -collision, -mem and -sdk
	virtual void unk1006( const CCommand &args ) = 0;
	// AMNOTE: Draws every world
	virtual void unk1007( ISceneViewDebugOverlays *pDebugOverlays ) = 0;

	// AMNOTE: Returns a scene object
	virtual void *CreateDebugSceneObject( const void *pParams, void *pBuffers ) = 0;
	virtual void DestroyDebugSceneObject( void *pSceneObject ) = 0;

	// AMNOTE: Fills the vertices and indices of a debug mesh
	virtual void unk1101( const void *pParams, void *pMeshBuilder1, void *pMeshBuilder2 ) = 0;
	// AMNOTE: Empty, arguments unknown
	virtual void unk1102() = 0;
	// AMNOTE: Copies 1056 bytes from pUnk2 to every world; pUnk1 is not read
	virtual void unk1103( const void *pUnk1, const void *pUnk2 ) = 0;
	// AMNOTE: A description of a mass, like "really freaking heavy"
	virtual const char *unk1104( float flMass ) = 0;
	// AMNOTE: A member of the interface that manages the surface properties
	virtual void *unk1105() = 0;

public:
	// Every CPhysAggregateData that exists. The constructor and destructor add and remove it, also from other modules
	CUtlLeanVector< CPhysAggregateData * > m_AggregateData;
};

inline void CPhysAggregateDataAccessor::AddRef( CPhysAggregateData *pData )
{
	g_pVPhysics2->AddRefAggregateData( pData );
}

inline void CPhysAggregateDataAccessor::Release( CPhysAggregateData *pData )
{
	g_pVPhysics2->ReleaseAggregateData( pData );
}

#endif // IVPHYSICS2_H
