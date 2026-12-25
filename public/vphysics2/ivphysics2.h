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
#include "tier0/utldelegate.h"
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
// Part of a hull, made by the model compiler and not by CreateHull
//-----------------------------------------------------------------------------
struct RnPlane_t
{
	Vector m_vNormal;
	float m_flOffset;
};

class CRegionSVM
{
public:
	CUtlVector< RnPlane_t > m_Planes;
	CUtlVector< uint32 > m_Nodes;
};

//-----------------------------------------------------------------------------
// A convex hull. Vertices and faces name one of their half edges, half edges name each other by index
//-----------------------------------------------------------------------------
struct RnVertex_t
{
	uint8 m_nEdge;
};

struct RnHalfEdge_t
{
	uint8 m_nNext;
	uint8 m_nTwin;
	uint8 m_nOrigin;
	uint8 m_nFace;
};

struct RnFace_t
{
	uint8 m_nEdge;
};

struct RnHull_t
{
	Vector m_vCentroid;
	float m_flMaxAngularRadius;
	float m_flMinCentroidRadius;
	AABB_t m_Bounds;
	Vector m_vOrthographicAreas;
	matrix3x4_t m_MassProperties;
	float m_flVolume;
	float m_flSurfaceArea;
	CUtlVector< Vector > m_VertexPositions;
	CUtlVector< RnPlane_t > m_FacePlanes;
	uint32 m_nFlags;
	// AMNOTE: NULL in the hulls CreateHull returns
	CRegionSVM *m_pRegionSVM;
	CUtlVector< RnVertex_t > m_Vertices;
	CUtlVector< RnHalfEdge_t > m_Edges;
	CUtlVector< RnFace_t > m_Faces;
};

//-----------------------------------------------------------------------------
// A triangle mesh with a bounding volume tree over its triangles
//-----------------------------------------------------------------------------
struct RnNode_t
{
	Vector m_vMin;
	uint32 m_nChildren;
	Vector m_vMax;
	uint32 m_nTriangleOffset;
};

struct RnTriangle_t
{
	int32 m_nIndex[3];
};

struct RnWing_t
{
	int32 m_nIndex[3];
};

struct RnMesh_t
{
	Vector m_vMin;
	Vector m_vMax;
	CUtlVector< RnNode_t > m_Nodes;
	CUtlVector< Vector > m_Vertices;
	CUtlVector< RnTriangle_t > m_Triangles;
	CUtlVector< RnWing_t > m_Wings;
	CUtlVector< uint8 > m_TriangleEdgeFlags;
	CUtlVector< uint8 > m_Materials;
	Vector m_vOrthographicAreas;
	uint32 m_nFlags;
	uint32 m_nDebugFlags;
	float m_flSurfaceArea;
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

struct CSweepResult
{
	IPhysicsBody *m_pBody = NULL;
	IPhysicsShape *m_pShape = NULL;
	float m_flFraction = 1.0f;
	int m_nCompoundId = -1;
	int m_nTriangle = -1;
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
	// A disabled body is not simulated and not found by queries
	virtual void SetEnabled( bool bEnabled ) = 0;
	virtual bool IsEnabled() = 0;

	virtual int GetShapeCount() = 0;
	// NULL when nIndex is not below GetShapeCount(); a negative index is not checked
	virtual IPhysicsShape *GetShape( int nIndex ) = 0;
	virtual const IPhysicsShape *GetShape( int nIndex ) const = 0;
	// -1 when the shape is not one of the body
	virtual int GetShapeIndex( const IPhysicsShape *pShape ) = 0;

	// The shape keeps a copy of the sphere or capsule, but only the pointer to a hull, mesh or compound. flScale scales it, bUpdateMass computes the
	// mass properties of the body again. NULL for a hull, mesh or compound that is NULL or not valid
	virtual IPhysicsShape *AddSphereShape( const RnSphere_t *pSphere, float flScale, bool bUpdateMass ) = 0;
	virtual IPhysicsShape *AddCapsuleShape( const RnCapsule_t *pCapsule, float flScale, bool bUpdateMass ) = 0;
	virtual IPhysicsShape *AddHullShape( const RnHull_t *pHull, float flScale, bool bUpdateMass ) = 0;
	// AMNOTE: The use of the last argument is not known; it may be NULL
	virtual IPhysicsShape *AddMeshShape( const RnMesh_t *pMesh, const Vector &vScale, bool bUpdateMass, const void *pUnk ) = 0;
	// AMNOTE: As for the mesh
	virtual IPhysicsShape *AddCompoundShape( const RnCompound_t *pCompound, float flScale, bool bUpdateMass, const void *pUnk ) = 0;
	// Adds a copy of a shape of another body
	virtual IPhysicsShape *AddShapeCopy( const IPhysicsShape *pShape ) = 0;
	virtual void RemoveShape( IPhysicsShape *pShape ) = 0;
	virtual void RemoveAllShapes() = 0;

	// AMNOTE: Sets or clears bit 4 of the last byte of the collision attributes of every shape
	virtual void unk101( bool bUnk ) = 0;
	// Of every shape
	virtual void SetCollisionAttributes( const RnCollisionAttr_t &attr ) = 0;
	// Of every shape; the material is found by the hash of its name
	virtual void SetSurfaceMaterial( CUtlStringToken nameHash ) = 0;
	// Of all shapes
	virtual float GetSurfaceArea() = 0;
	virtual void unk201() = 0;
	virtual void unk202() = 0;
	virtual void unk203() = 0;
	virtual void unk204() = 0;
	// Whether the sphere touches a shape of the body
	virtual bool TestSphereOverlap( const Vector &vCenter, float flRadius ) = 0;
	// On the shapes, in the space of the world
	virtual Vector GetClosestPoint( const Vector &vPoint ) = 0;
	virtual void unk301() = 0;

	// The bounds of the shapes; inverted for a body without shapes
	virtual AABB_t GetLocalBounds() = 0;
	virtual AABB_t GetWorldBounds() = 0;

	// At most 1000000; 0 or less gives 500. AMNOTE: bUnk is handed on with the change
	virtual void SetMass( float flMass, bool bUnk ) = 0;
	// Replaces the center of mass that comes from the shapes
	virtual void SetLocalCenterOfMass( const Vector &vCenter ) = 0;
	virtual void unk401() = 0;
	// AMNOTE: Bits of the body, set together with its mass properties
	virtual bool unk402() = 0;
	virtual bool unk403() = 0;
	virtual float GetMass() = 0;
	virtual float GetInvMass() = 0;
	// Multiplies the scale of the inverse mass
	virtual void ScaleInvMass( float flScale ) = 0;
	// Sets it back to 1
	virtual void ResetInvMassScale() = 0;
	virtual Vector GetWorldCenterOfMass() = 0;
	virtual Vector GetLocalCenterOfMass() = 0;
	virtual void unk501() = 0;
	// AMNOTE: A bit like the two above
	virtual bool unk502() = 0;
	virtual void unk503() = 0;
	virtual void unk504() = 0;
	// The same for the inverse inertia
	virtual void ScaleInvInertia( float flScale ) = 0;
	virtual void ResetInvInertiaScale() = 0;

	virtual void SetPosition( const Vector &vPosition ) = 0;
	virtual Vector GetPosition() = 0;
	virtual void SetOrientation( const Quaternion &qOrientation ) = 0;
	virtual Quaternion GetOrientation() = 0;
	// The scale of the transform is ignored
	virtual void SetPositionAndOrientation( const CTransform &transform ) = 0;
	// With a scale of 1
	virtual CTransform GetTransform() = 0;
	// With the scale, which must be above 0
	virtual void SetScaledTransform( const CTransform &transform ) = 0;
	virtual CTransform GetScaledTransform() = 0;
	// AMNOTE: The target of the shadow controller when there is one, else GetTransform()
	virtual CTransform unk601() = 0;
	// Between the space of the world and of the body. Vectors are only rotated
	virtual Vector WorldToLocalVector( const Vector &vVector ) = 0;
	virtual Vector LocalToWorldVector( const Vector &vVector ) = 0;
	virtual Vector WorldToLocalPoint( const Vector &vPoint ) = 0;
	virtual Vector LocalToWorldPoint( const Vector &vPoint ) = 0;
	virtual void unk701() = 0;
	virtual void unk702() = 0;

	// Ignored for a body type of 0 and for a velocity that is not finite; wakes the body unless the velocity is very small
	virtual void SetLinearVelocity( const Vector &vVelocity ) = 0;
	virtual void AddLinearVelocity( const Vector &vVelocity ) = 0;
	virtual Vector GetLinearVelocity() = 0;
	// Of a point in the space of the world
	virtual Vector GetVelocityAtPoint( const Vector &vPoint ) = 0;

	// In degrees per second around the axes; otherwise like the linear velocity
	virtual void SetAngularVelocity( const Vector &vVelocity ) = 0;
	virtual void AddAngularVelocity( const Vector &vVelocity ) = 0;
	virtual Vector GetAngularVelocity() = 0;
	// The same, around the axes of the body
	virtual void SetLocalAngularVelocity( const Vector &vVelocity ) = 0;
	virtual void AddLocalAngularVelocity( const Vector &vVelocity ) = 0;
	virtual Vector GetLocalAngularVelocity() = 0;
	virtual void unk801() = 0;
	virtual void unk802() = 0;
	virtual void unk803() = 0;
	virtual void unk804() = 0;
	virtual void unk805() = 0;
	virtual void unk806() = 0;
	virtual void unk807() = 0;
	virtual void unk808() = 0;
	virtual void unk809() = 0;
	virtual void unk810() = 0;
	virtual void unk811() = 0;
	virtual void unk812() = 0;

	// Whether the four drag scales are used; setting the linear or angular one turns it on
	virtual void SetDragEnabled( bool bEnabled ) = 0;
	virtual bool IsDragEnabled() = 0;
	virtual void SetLinearDragScale( float flScale ) = 0;
	virtual float GetLinearDragScale() = 0;
	virtual void SetAngularDragScale( float flScale ) = 0;
	virtual float GetAngularDragScale() = 0;
	virtual void unk901() = 0;
	virtual void unk902() = 0;
	// Not below 0
	virtual void SetLinearDamping( float flDamping ) = 0;
	virtual float GetLinearDamping() = 0;
	virtual void SetAngularDamping( float flDamping ) = 0;
	virtual float GetAngularDamping() = 0;
	// AMNOTE: Set and get a float of the body, 1 for a new one
	virtual void unk1001( float flUnk ) = 0;
	virtual float unk1002() = 0;
	virtual void SetLinearFluidDragScale( float flScale ) = 0;
	virtual void SetAngularFluidDragScale( float flScale ) = 0;
	virtual void SetBuoyancyScale( float flScale ) = 0;
	virtual float GetBuoyancyScale() = 0;
	virtual void unk1101() = 0;

	virtual bool HasJoints() = 0;
	virtual bool unk1201() = 0;
	// NULL when there is none
	virtual IPhysicsJoint *GetFirstJoint() = 0;
	virtual IPhysicsJoint *GetNextJoint( IPhysicsJoint *pJoint ) = 0;
	// The joint between the two bodies
	virtual IPhysicsJoint *FindJoint( IPhysicsBody *pOther ) = 0;
	virtual void unk1301() = 0;
	virtual void unk1302() = 0;
	virtual void unk1303() = 0;
	virtual void unk1304() = 0;
	virtual void *CreateFrictionSnapshot() = 0;
	virtual void DestroyFrictionSnapshot( void *pSnapshot ) = 0;
	virtual void *CreateShadowController() = 0;
	virtual void DestroyShadowController() = 0;
	virtual void unk1401() = 0;
	virtual void *GetShadowController() = 0;
	virtual void unk1501() = 0;
	virtual void unk1502() = 0;
	virtual void unk1503() = 0;
	virtual void unk1504() = 0;
	virtual void unk1505() = 0;

	// AMNOTE: Set and get a bit of the body; false wakes a dynamic body, likely whether it may fall asleep
	virtual void unk1506( bool bUnk ) = 0;
	virtual bool unk1507() = 0;
	virtual void Sleep() = 0;
	virtual void WakeUp() = 0;
	virtual bool IsSleeping() = 0;

	virtual void SetGravityScale( float flScale ) = 0;
	virtual float GetGravityScale() = 0;
	// Used instead of the gravity of the world unless it is 0
	virtual void SetGravity( const Vector &vGravity, bool bWakeUp ) = 0;
	// The gravity that acts on the body: its own or that of the world, with the scale
	virtual Vector GetGravity() = 0;
	virtual float GetTimeScale() = 0;
	// Below 0.01 gives 0
	virtual void SetTimeScale( float flScale ) = 0;
	virtual void SetMassPriority( int8 nPriority ) = 0;
	virtual int8 GetMassPriority() = 0;

	// A pointer the body only stores
	virtual void SetUserData( void *pData ) = 0;
	virtual void *GetUserData() = 0;
	virtual uint32 GetGameFlags() = 0;
	virtual void SetGameFlags( uint32 nFlags ) = 0;
	// AMNOTE: Likely the handle of the entity
	virtual void unk1601( uint32 nUnk ) = 0;
	virtual uint32 unk1602() = 0;
	virtual void SetGameIndex( uint16 nIndex ) = 0;
	virtual uint16 GetGameIndex() = 0;
	// AMNOTE: Set and get 8 bytes of the body
	virtual void unk1701( uint64 nUnk ) = 0;
	virtual uint64 unk1702() = 0;
	// Empty in this build, setting it does nothing
	virtual const char *GetDebugName() = 0;
	virtual void SetDebugName( const char *pszName ) = 0;

	virtual ~IPhysicsBody() {}
};

//-----------------------------------------------------------------------------
// A shape of a body
//-----------------------------------------------------------------------------
// AMNOTE: Incomplete class: the arguments and results of unknown functions without a comment were not read
abstract_class IPhysicsShape
{
public:
	// AMNOTE: Whether the body finds the shape in queries and contacts; set and get
	virtual bool unk001() = 0;
	virtual void unk002( bool bUnk ) = 0;
	// NULL when the shape has no body
	virtual IPhysicsBody *GetBody() = 0;
	// 0 for a sphere, 1 for a capsule, 2 for a hull, 3 for a mesh, 4 for a compound
	virtual int GetShapeType() = 0;
	virtual void unk101() = 0;

	// AMNOTE: bUpdateMass has an effect only when the density changes
	virtual void SetSurfaceMaterial( const PhysicsSurfaceMaterial_t &material, bool bUpdateMass ) = 0;
	virtual const PhysicsSurfaceMaterial_t &GetSurfaceMaterial() = 0;
	// The material is found by the hash of its name
	virtual void SetSurfaceMaterialByName( CUtlStringToken nameHash ) = 0;
	virtual CUtlStringToken GetSurfaceNameHash() = 0;

	// AMNOTE: The use of bUnk is not known
	virtual void SetCollisionAttributes( const RnCollisionAttr_t &attr, bool bUnk ) = 0;
	virtual const RnCollisionAttr_t &GetCollisionAttributes() = 0;
	virtual uint8 GetCollisionGroup() = 0;
	virtual void unk201() = 0;
	virtual void unk202() = 0;
	virtual void unk203() = 0;
	virtual void unk204() = 0;
	virtual void unk205() = 0;

	// Whether the shape touches a sphere, box or other shape. The transform is that of the body
	virtual bool TestOverlap( const Vector &vCenter, float flRadius ) = 0;
	virtual bool TestOverlap( const matrix3x4_t &transform, const AABB_t &bounds ) = 0;
	virtual bool TestOverlap( const CTransform &transform, const AABB_t &bounds ) = 0;
	virtual bool TestOverlap( const CTransform &transform, const Ray_t &shape ) = 0;
	virtual void unk301() = 0;
	virtual void unk302() = 0;
	virtual void unk303() = 0;

	virtual AABB_t GetLocalBounds() = 0;
	virtual AABB_t GetWorldBounds() = 0;
	// The plane that touches the shape on the side of vDirection: normal and distance
	virtual Vector4D GetSupportPlane( const Vector &vDirection ) = 0;
	virtual Vector4D GetSupportPlane( const CTransform &transform, const Vector &vDirection ) = 0;
	virtual void unk401() = 0;
	virtual float GetVolume() = 0;
	virtual void unk501() = 0;
	virtual void unk502() = 0;
	virtual void unk503() = 0;
	virtual void unk504() = 0;
	virtual void unk505() = 0;
	virtual void unk506() = 0;
	virtual void unk507() = 0;
	// AMNOTE: Set and get a byte of the shape
	virtual void unk508( uint8 nUnk ) = 0;
	virtual uint8 unk509() = 0;
	virtual void unk510() = 0;
	virtual void unk511() = 0;
	// A pointer the shape only stores
	virtual void SetUserData( void *pData ) = 0;
	virtual void *GetUserData() = 0;
	virtual void unk601() = 0;
	virtual void unk602() = 0;
	// Empty in this build
	virtual const char *GetBodyDebugName() = 0;
	// AMNOTE: Set and get a second pointer it only stores
	virtual void unk701( void *pUnk ) = 0;
	virtual void *unk702() = 0;
	virtual void unk703() = 0;
	// AMNOTE: Set and get a float of the shape
	virtual void unk704( float flUnk ) = 0;
	virtual float unk705() = 0;

	virtual ~IPhysicsShape() {}
};

//-----------------------------------------------------------------------------
// A list of bodies
//-----------------------------------------------------------------------------
abstract_class IPhysicsBodyList
{
public:
	virtual void unk001() = 0;
	virtual ~IPhysicsBodyList() {}
	virtual int GetBodyCount() = 0;
	// NULL when nIndex is not one of a body
	virtual IPhysicsBody *GetBody( int nIndex ) = 0;
	virtual const IPhysicsBody *GetBody( int nIndex ) const = 0;
};

//-----------------------------------------------------------------------------
// The bodies and joints made from one CPhysAggregateData
//-----------------------------------------------------------------------------
// AMNOTE: Incomplete class: the arguments and results of unknown functions without a comment were not read
abstract_class IPhysAggregateInstance : public IPhysicsBodyList
{
public:
	virtual IVPhysics2World *GetWorld() = 0;
	// Changes the type of every body. AMNOTE: nMotionType as in IVPhysics2World::CreateAggregateInstance; 1 follows the flags of the data
	virtual void SetMotionType( int nMotionType ) = 0;
	virtual void unk101() = 0;
	virtual void unk102() = 0;
	virtual const CPhysAggregateData *GetData() = 0;
	virtual void unk201() = 0;
	// No bodies and no joints
	virtual bool IsEmpty() = 0;
	// Of the first body, 0 0 0 without bodies
	virtual Vector GetPosition() = 0;
	// AMNOTE: False after unk302, which makes the next functions that set transforms do nothing
	virtual bool unk301() = 0;
	virtual void unk302() = 0;
	virtual void unk303() = 0;
	virtual void unk304() = 0;
	virtual void unk305() = 0;
	virtual float GetScale() = 0;
	// A change below 0.001 and a scale of 0 or less are ignored
	virtual void SetScale( float flScale ) = 0;
	virtual void unk401() = 0;
	virtual void unk402() = 0;
	virtual void unk403() = 0;

	// Overrides of IPhysicsBodyList call these
	virtual IPhysicsBody *GetAggregateBody( int nIndex ) = 0;
	virtual const IPhysicsBody *GetAggregateBody( int nIndex ) const = 0;
	// -1 when the body is not one of it
	virtual int GetBodyIndex( const IPhysicsBody *pBody ) = 0;
	// An empty string when nIndex is too large
	virtual const char *GetBodyName( int nIndex ) = 0;
	// The hash of that name
	virtual uint32 GetBodyNameHash( int nIndex ) = 0;
	// The first body for 0, else NULL when there is none with that name
	virtual IPhysicsBody *FindBody( uint32 nNameHash ) = 0;

	// Those of the data; also copied to pAttr unless it is NULL. AMNOTE: Returns the first 8 bytes, the layers it interacts as
	virtual uint64 GetCollisionAttributes( RnCollisionAttr_t *pAttr ) = 0;
	// Of every body
	virtual void SetCollisionAttributes( const RnCollisionAttr_t &attr ) = 0;
	// Of every shape; the material is found by the hash of its name
	virtual void SetSurfaceMaterial( CUtlStringToken nameHash ) = 0;
	virtual void unk501() = 0;
	virtual void unk502() = 0;
	virtual void unk503() = 0;
	virtual int GetJointCount() = 0;
	virtual IPhysicsJoint *GetJoint( int nIndex ) = 0;
	virtual const IPhysicsJoint *GetJoint( int nIndex ) const = 0;
	virtual void unk601() = 0;
	virtual void unk602() = 0;
	// Of the dynamic bodies
	virtual Vector GetWorldCenterOfMass() = 0;
	virtual float GetMass() = 0;
	virtual void unk701() = 0;
	virtual void unk702() = 0;

	// These set the value of every body, see IPhysicsBody
	virtual void SetMassPriority( int8 nPriority ) = 0;
	// AMNOTE: IPhysicsBody::unk1506
	virtual void unk801( bool bUnk ) = 0;
	virtual void WakeUp() = 0;
	virtual void Sleep() = 0;
	// Whether every body sleeps
	virtual bool IsSleeping() = 0;
	virtual void SetDragEnabled( bool bEnabled ) = 0;
	virtual void SetLinearDragScale( float flScale ) = 0;
	virtual void SetAngularDragScale( float flScale ) = 0;
	virtual void SetLinearDamping( float flDamping ) = 0;
	virtual void SetAngularDamping( float flDamping ) = 0;
	virtual void unk901() = 0;
	virtual void SetBuoyancyScale( float flScale ) = 0;
	virtual void SetLinearFluidDragScale( float flScale ) = 0;
	virtual void SetAngularFluidDragScale( float flScale ) = 0;
	virtual void unk1001() = 0;
	virtual void unk1002() = 0;
	virtual void unk1003() = 0;
	virtual void unk1004() = 0;
	virtual void unk1005() = 0;
	virtual void unk1006() = 0;
	virtual void unk1007() = 0;
	virtual void unk1008() = 0;
	// AMNOTE: Set and get the value IPhysicsBody::unk1601 sets for one body
	virtual void unk1009( uint32 nUnk ) = 0;
	virtual uint32 unk1010() = 0;
	// Does nothing for the bodies in this build
	virtual void SetDebugName( const char *pszName ) = 0;
	// AMNOTE: Appends a text about the bodies
	virtual void unk1101( CUtlString *pText ) = 0;
};

//-----------------------------------------------------------------------------
// What the functions of IVPhysics2World that create joints take
//-----------------------------------------------------------------------------
struct PhysicsJointDesc_t
{
	// AMNOTE: The type of the joint; not read when a weld joint is made
	int m_nType = -1;
	// They must differ. One may be NULL only with m_unk301
	IPhysicsBody *m_pBody1 = NULL;
	IPhysicsBody *m_pBody2 = NULL;
	// The joint in the space of each body; the orientations x, y, z, w are normalized
	Vector m_vPosition1 = Vector( 0.0f, 0.0f, 0.0f );
	float m_flOrientation1[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
	Vector m_vPosition2 = Vector( 0.0f, 0.0f, 0.0f );
	float m_flOrientation2[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
	bool m_unk101 = true;
	bool m_unk102 = true;
	bool m_unk103 = true;
	bool m_unk104 = false;
	bool m_unk105 = true;
	// AMNOTE: Not below 0. The last two are used with m_unk206 when one is above 0
	float m_unk201 = 0.0f;
	float m_unk202 = 0.0f;
	float m_unk203 = 0.0f;
	float m_unk204 = 0.0f;
	float m_unk205 = 0.0f;
	// AMNOTE: The arguments are not known, likely called when the joint breaks
	CUtlAbstractDelegate m_unk206;
	CUtlString m_sName;
	bool m_unk301 = false;
};

struct PhysicsWeldJointDesc_t : public PhysicsJointDesc_t
{
	// AMNOTE: Selects one of two weld joints, likely the one that solves all axes together
	bool m_unk401 = false;
	// AMNOTE: By the values that are used, likely frequency in Hz and damping ratio, first linear and then angular, each with a third value
	float m_unk402 = 0.0f;
	float m_unk403 = 0.0f;
	float m_unk404 = 0.0f;
	float m_unk405 = 0.0f;
	float m_unk406 = 0.0f;
	float m_unk407 = 0.0f;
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
// A cloth in the world
//-----------------------------------------------------------------------------
// AMNOTE: Incomplete class: the arguments and results of unknown functions without a comment were not read
abstract_class IPhysicsSoftbody
{
public:
	virtual ~IPhysicsSoftbody() {}

	virtual void unk101() = 0;
	virtual void unk102() = 0;
	// AMNOTE: The scale of the cloth
	virtual float GetScale() = 0;

	virtual void unk201() = 0;
	// The model it was made from
	virtual const CFeModel *GetModel() = 0;
	virtual const CFeModel *GetModel() const = 0;

	virtual void unk301() = 0;
	virtual void unk302() = 0;
	virtual void unk303() = 0;
	// AMNOTE: Moves the nodes that bones drive to a pose. pUnk maps the bones to the nodes, pBones are their transforms; does nothing
	// when pBones is NULL
	virtual void unk304( const void *pUnk, const CTransform *pBones ) = 0;
	// AMNOTE: The transforms of the nodes, worked out from pPositions, or from the present positions when it is NULL
	virtual const CTransform *unk305( const VectorAligned *pPositions, uint32 nFlags ) = 0;

	virtual void unk401() = 0;
	virtual void unk402() = 0;
	virtual void unk403() = 0;
	virtual void unk404() = 0;
	virtual void unk405() = 0;
	virtual void unk406() = 0;
	virtual void unk407() = 0;
	virtual void unk408() = 0;
	// AMNOTE: Stores a number of two bits
	virtual void unk409( int nUnk ) = 0;

	virtual void unk501() = 0;
	virtual void unk502() = 0;
	virtual void unk503() = 0;
	// AMNOTE: Like unk304, but also puts the previous positions there, so that nothing moves; pBones must not be NULL
	virtual void unk504( const void *pUnk, const CTransform *pBones ) = 0;
	// The positions of the nodes: 0 for those of the previous step, anything else for the present ones
	virtual VectorAligned *GetNodePositions( int nUnk ) = 0;
	virtual const VectorAligned *GetNodePositions( int nUnk ) const = 0;

	virtual void unk601() = 0;
	virtual void unk602() = 0;
	virtual void unk603() = 0;
	virtual void unk604() = 0;
	virtual void unk605() = 0;
	virtual void unk606() = 0;
	virtual void unk607() = 0;
	virtual void unk608() = 0;
	// AMNOTE: Damps the motion: scales the last step of each node by flScale and limits it to flMaxDistance. Nothing moves when either is 0
	virtual void unk609( float flMaxDistance, float flScale ) = 0;

	virtual void unk701() = 0;
	virtual void unk702() = 0;
	virtual void unk703() = 0;
	virtual void unk704() = 0;
	virtual void unk705() = 0;
	virtual void unk706() = 0;
	virtual void unk707() = 0;
	virtual void unk708() = 0;
	virtual void unk709() = 0;
	virtual void unk7010() = 0;
	virtual void unk7011() = 0;
	// AMNOTE: Sets a flag
	virtual void unk7012( bool bUnk ) = 0;

	virtual void unk801() = 0;
	virtual void unk802() = 0;
	virtual void unk803() = 0;
	virtual void unk804() = 0;
	virtual void unk805() = 0;
	virtual void unk806() = 0;
	virtual void unk807() = 0;
	// AMNOTE: Likely wakes the cloth up when it sleeps
	virtual void unk808() = 0;

	virtual void unk901() = 0;
	virtual void unk902() = 0;
	virtual void unk903() = 0;
	virtual void unk904() = 0;
	virtual void unk905() = 0;
	virtual void unk906() = 0;
	virtual void unk907() = 0;
	virtual void unk908() = 0;
	virtual void unk909() = 0;
	virtual void unk9010() = 0;
	virtual void unk9011() = 0;
	virtual void unk9012() = 0;
	virtual void unk9013() = 0;
	virtual void unk9014() = 0;
	virtual void unk9015() = 0;
	virtual void unk9016() = 0;
	// AMNOTE: Stores a float
	virtual void unk9017( float flUnk ) = 0;

	virtual void unk1001() = 0;
	virtual void unk1002() = 0;
	virtual void unk1003() = 0;
	virtual void unk1004() = 0;
	virtual void unk1005() = 0;
	virtual void unk1006() = 0;
	// AMNOTE: Likely lets the cloth fall asleep. Counts its calls, false for the first four
	virtual bool unk1007() = 0;
	// AMNOTE: Sets a flag
	virtual void unk1008( bool bUnk ) = 0;

	virtual void unk1101() = 0;
	virtual void unk1102() = 0;
	virtual void unk1103() = 0;
	virtual AABB_t GetBounds() = 0;

	virtual void unk1201() = 0;
	virtual void unk1202() = 0;
	virtual void unk1203() = 0;
	virtual void unk1204() = 0;
	// AMNOTE: Clears or sets one bit of a byte
	virtual void unk1205( int nBit, bool bClear ) = 0;

	virtual void unk1301() = 0;
	virtual void unk1302() = 0;
	virtual void unk1303() = 0;
	virtual void unk1304() = 0;
	virtual void unk1305() = 0;
	virtual void unk1306() = 0;
	virtual void unk1307() = 0;
	virtual void unk1308() = 0;
	virtual void unk1309() = 0;
	virtual void unk13010() = 0;
	virtual void unk13011() = 0;
	virtual void unk13012() = 0;
	virtual void unk13013() = 0;
	virtual void unk13014() = 0;
	virtual void unk13015() = 0;
	virtual void unk13016() = 0;
	virtual void unk13017() = 0;
	virtual void unk13018() = 0;
	virtual void unk13019() = 0;
	virtual void unk13020() = 0;
	virtual void unk13021() = 0;
	virtual void unk13022() = 0;
	virtual void unk13023() = 0;
	virtual void unk13024() = 0;
	virtual void unk13025() = 0;
	virtual void unk13026() = 0;
	virtual void unk13027() = 0;
	virtual void unk13028() = 0;
	virtual void unk13029() = 0;
	virtual void unk13030() = 0;
	virtual void unk13031() = 0;
	virtual void unk13032() = 0;
	virtual void unk13033() = 0;
	virtual void unk13034() = 0;
	virtual void unk13035() = 0;
	virtual void unk13036() = 0;
	virtual void unk13037() = 0;
	virtual void unk13038() = 0;
	// Empty in this build
	virtual void SetDebugName( const char *pszName ) = 0;

	virtual void unk1401() = 0;
	virtual void unk1402() = 0;
	virtual void unk1403() = 0;
	virtual void unk1404() = 0;
};

//-----------------------------------------------------------------------------
// A joint between two bodies
//-----------------------------------------------------------------------------
// AMNOTE: Incomplete class: the arguments and results of unknown functions without a comment were not read
abstract_class IPhysicsJoint
{
public:
	virtual void unk001() = 0;
	virtual void unk002() = 0;
	virtual void unk003() = 0;
	virtual void unk004() = 0;
	virtual void unk005() = 0;
	virtual void unk006() = 0;
	virtual void unk007() = 0;
	virtual void unk008() = 0;
	virtual void unk009() = 0;
	virtual void unk0010() = 0;
	virtual void unk0011() = 0;
	virtual void unk0012() = 0;
	virtual void unk0013() = 0;
	virtual void unk0014() = 0;
	virtual void unk0015() = 0;
	virtual void unk0016() = 0;
	virtual void unk0017() = 0;
	virtual void unk0018() = 0;
	virtual void unk0019() = 0;
	virtual void unk0020() = 0;
	virtual void unk0021() = 0;
	virtual void unk0022() = 0;
	virtual void unk0023() = 0;
	virtual void unk0024() = 0;
	virtual void unk0025() = 0;
	virtual void unk0026() = 0;
	virtual void unk0027() = 0;
	virtual void unk0028() = 0;
	virtual void unk0029() = 0;
	virtual void unk0030() = 0;
	virtual void unk0031() = 0;
	virtual void unk0032() = 0;
	virtual void unk0033() = 0;
	virtual void unk0034() = 0;
	virtual void unk0035() = 0;
	virtual void unk0036() = 0;
	virtual void unk0037() = 0;
	virtual void unk0038() = 0;
	virtual void unk0039() = 0;
	virtual void unk0040() = 0;
	virtual void unk0041() = 0;
	virtual void unk0042() = 0;
	virtual void unk0043() = 0;
	virtual void unk0044() = 0;
	virtual void unk0045() = 0;
	virtual void unk0046() = 0;
	virtual void unk0047() = 0;
	// AMNOTE: Clears or sets a flag
	virtual void unk0048( bool bUnk ) = 0;

	virtual void unk101() = 0;
	virtual void unk102() = 0;
	virtual void unk103() = 0;
	virtual void unk104() = 0;
	virtual void unk105() = 0;
	virtual void unk106() = 0;
	virtual void unk107() = 0;
	virtual void unk108() = 0;
	virtual void unk109() = 0;
	virtual void unk1010() = 0;
	virtual void unk1011() = 0;
	virtual void unk1012() = 0;
	virtual void unk1013() = 0;
	virtual void unk1014() = 0;
	virtual void unk1015() = 0;
	virtual void unk1016() = 0;
	virtual void unk1017() = 0;
	virtual void unk1018() = 0;
	virtual void unk1019() = 0;
	virtual void unk1020() = 0;
	virtual void unk1021() = 0;
	virtual void unk1022() = 0;
	virtual void unk1023() = 0;
	virtual void unk1024() = 0;
	virtual void unk1025() = 0;
	virtual void unk1026() = 0;
	virtual void unk1027() = 0;
	virtual ~IPhysicsJoint() {}
};

//-----------------------------------------------------------------------------
// Access to a shape through functions, made in the caller's memory by IVPhysics2::ConstructFnPhysicsAnyShape.
// AMNOTE: Incomplete class, more methods follow
//-----------------------------------------------------------------------------
abstract_class IFnPhysicsShape
{
public:
	virtual void unk001( void *pUnk ) = 0;
	// pShape may be NULL
	virtual void Set( IPhysicsShape *pShape ) = 0;
	virtual IPhysicsShape *Get() = 0;
	// Appends the shape's triangles, three indices each, in the shape's own space. Spheres and capsules are made into
	// triangles, compounds come in the order of their parts.
	// AMNOTE: The last argument is a vector with an element per triangle, or NULL
	virtual void AppendTriangles( CUtlVector< Vector > *pVertices, CUtlVector< int > *pIndices, void *pPerTriangle ) = 0;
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
	// AMNOTE: Deletes the waiting objects that the last call of unk533 marked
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
	// AMNOTE: These make a joint from a description of their own type, NULL when it is not valid
	virtual IPhysicsJoint *CreatePrismaticJoint( const void *pDesc ) = 0;
	virtual IPhysicsJoint *CreateConicalJoint( const void *pDesc ) = 0;
	virtual IPhysicsJoint *CreateWeldJoint( const PhysicsWeldJointDesc_t *pDesc ) = 0;
	virtual IPhysicsJoint *CreateGenericJoint( const void *pDesc ) = 0;
	virtual IPhysicsJoint *CreateSpringJoint( const void *pDesc ) = 0;
	virtual IPhysicsJoint *CreatePulleyJoint( const void *pDesc ) = 0;
	virtual IPhysicsJoint *CreateNullJoint( const void *pDesc ) = 0;
	virtual IPhysicsJoint *CreateSplineJoint( const void *pDesc ) = 0;
	virtual IPhysicsJoint *CreateWheelJoint( const void *pDesc ) = 0;
	virtual void unk401() = 0;
	virtual void DestroyJoint( IPhysicsJoint *pJoint ) = 0;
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
	virtual void unk512() = 0;
	virtual void unk513() = 0;
	virtual void unk514() = 0;
	virtual void unk515() = 0;
	virtual void unk516() = 0;
	virtual void unk517() = 0;
	virtual void unk518() = 0;
	virtual void unk519() = 0;
	virtual void unk520() = 0;
	virtual void unk521() = 0;
	virtual void unk522() = 0;
	virtual void unk523() = 0;
	virtual void unk524() = 0;
	virtual void unk525() = 0;
	virtual void unk526() = 0;
	virtual void unk527() = 0;
	virtual void unk528() = 0;
	virtual void unk529() = 0;
	virtual void unk530() = 0;
	virtual void unk531() = 0;
	virtual void unk532() = 0;
	// AMNOTE: Clears the events of the simulation and marks the objects waiting to be deleted for unk004
	virtual void unk533() = 0;
	virtual void unk534() = 0;
	virtual void unk535() = 0;
	virtual void unk536() = 0;
	virtual void unk537() = 0;

	virtual int GetAggregateInstanceCount() = 0;

	virtual void unk601() = 0;

	virtual IPhysAggregateInstance *GetAggregateInstance( int nIndex ) = 0;
	// AMNOTE: NULL when pData has no parts. nEntityHandle and nMotionType are likely
	virtual IPhysAggregateInstance *CreateAggregateInstance( const CPhysAggregateData *pData, const CTransform &transform, uint32 nEntityHandle, int nMotionType ) = 0;
	virtual void DestroyAggregateInstance( IPhysAggregateInstance *pInstance ) = 0;

	virtual void unk701() = 0;
	virtual void unk702() = 0;
	// AMNOTE: Create a ragdoll control; the arguments are not certain
	virtual IPhysicsRagdollControl *unk703( void *pRagdoll, void *const &pBoneMap ) = 0;
	virtual IPhysicsRagdollControl *unk703( void *pRagdoll, const void *pBoneNames ) = 0;
	virtual void unk704() = 0;
	virtual void unk705() = 0;
	virtual void unk706() = 0;
	virtual void unk707() = 0;
	virtual void unk708() = 0;
	virtual void unk709() = 0;
	virtual void unk710() = 0;
	virtual void unk711() = 0;
	virtual void unk712() = 0;
	virtual void unk713() = 0;
	virtual void unk714() = 0;
	virtual void unk715() = 0;
	virtual void unk716() = 0;
	// AMNOTE: Whether a query with attr hits the shape
	virtual bool unk717( IPhysicsShape *pShape, const RnQueryAttr_t &attr ) = 0;
	virtual void unk718() = 0;
	virtual void unk719() = 0;
	virtual void unk720() = 0;
	// AMNOTE: The bounds of everything in the world
	virtual AABB_t unk721() = 0;
	// AMNOTE: Other bounds of the world
	virtual AABB_t unk722() = 0;
	virtual void unk723() = 0;
	virtual void unk724() = 0;
	virtual void unk725() = 0;

	// Cast against the shapes attr can hit. The first of each two finds the closest hit, m_flFraction is 1 when
	// there is none; the second finds all
	virtual void CastRayClosest( PhysicsTraceResult_t &result, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr ) = 0;
	virtual void CastRayAll( CUtlVectorFixedGrowable< PhysicsTraceResult_t, 128 > &results, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr ) = 0;

	virtual void unk801() = 0;
	virtual void unk802() = 0;
	virtual void unk803() = 0;
	virtual void unk804() = 0;
	virtual void unk805() = 0;

	virtual void CastSphereClosest( PhysicsTraceResult_t &result, const Vector &vStart, const Vector &vDelta, float flRadius, const RnQueryAttr_t &attr ) = 0;
	virtual void CastSphereAll( CUtlVectorFixedGrowable< PhysicsTraceResult_t, 128 > &results, const Vector &vStart, const Vector &vDelta, float flRadius, const RnQueryAttr_t &attr ) = 0;

	virtual void unk901() = 0;

	virtual void CastBoxClosest( PhysicsTraceResult_t &result, const Vector &vStart, const Vector &vDelta, const Vector &vHalfExtents, const RnQueryAttr_t &attr ) = 0;
	virtual void CastBoxAll( CUtlVectorFixedGrowable< PhysicsTraceResult_t, 128 > &results, const Vector &vStart, const Vector &vDelta, const Vector &vHalfExtents, const RnQueryAttr_t &attr ) = 0;
	// These return whether anything was hit
	virtual bool CastShapeClosest( PhysicsTraceResult_t &result, const Ray_t &shape, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr ) = 0;
	virtual bool CastShapeAll( CUtlVectorFixedGrowable< PhysicsTraceResult_t, 128 > &results, const Ray_t &shape, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr ) = 0;

	virtual void unk1001() = 0;
	virtual void unk1002() = 0;
	virtual void unk1003() = 0;
	// AMNOTE: Sweeps a sphere, capsule or mesh between two transforms (nothing is hit by other types) and returns the closest
	// hit; bUnk skips the shapes it overlaps at the start
	virtual CSweepResult unk1004( const CTransform &start, const CTransform &end, const Ray_t &shape, const RnQueryAttr_t &attr, bool bUnk ) = 0;
	virtual void unk1005() = 0;
	virtual void unk1006() = 0;
	virtual void unk1007() = 0;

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
	virtual void unk1101( const AABB_t &bounds, uint8 nUnk, const std::function< void ( IPhysicsShape * ) > &callback ) = 0;
	virtual void unk1102() = 0;
	virtual void unk1103() = 0;
	// AMNOTE: The distance to the closest shape; the last two arguments are not certain
	virtual float unk1104( const Vector &vPoint, float flMaxDistance, const std::function< bool ( IPhysicsShape * ) > &filter, void *pUnk ) = 0;
	virtual float unk1104( const Vector &vPoint, float flMaxDistance, const std::function< bool ( IPhysicsShape * ) > &filter, Vector *pClosestPoint ) = 0;
	virtual void unk1105() = 0;
	virtual void unk1106() = 0;
	virtual void unk1107() = 0;
	virtual void unk1108() = 0;

	// The flags the world was created with
	virtual uint32 GetFlags() = 0;

	// AMNOTE: Set and get a pointer the world only stores
	virtual void unk1201( void *pUnk ) = 0;
	virtual void *unk1202() = 0;
	virtual void unk1203() = 0;
	virtual void unk1204() = 0;
	virtual void unk1205() = 0;
	virtual void unk1206() = 0;
	virtual void unk1207() = 0;
	// AMNOTE: Does nothing in release builds
	virtual void unk1208( const char *pUnk ) = 0;
	virtual void unk1209() = 0;
	virtual void unk1210() = 0;
	virtual void unk1211() = 0;
	virtual void unk1212() = 0;
	virtual void unk1213() = 0;
	virtual void unk1214() = 0;
	virtual void unk1215() = 0;
	virtual void unk1216() = 0;
	virtual void unk1217() = 0;

	virtual IPhysReflContext *GetReflContext() = 0;

	// AMNOTE: Likely updates debug drawing
	virtual void unk1301( bool bUnk ) = 0;
	virtual void unk1302() = 0;
	virtual void unk1303() = 0;
	virtual void unk1304() = 0;
	virtual void unk1305() = 0;
	virtual void unk1306() = 0;
	virtual void unk1307() = 0;
	virtual void unk1308() = 0;
	virtual void unk1309() = 0;
	virtual void unk1310() = 0;
	virtual void unk1311() = 0;
	// AMNOTE: Sets a pointer of the inner world, then updates debug drawing
	virtual void unk1312( void *pUnk ) = 0;
	virtual void unk1313() = 0;
	virtual void unk1314() = 0;
	virtual void unk1315() = 0;
	virtual void unk1316() = 0;
	virtual void unk1317() = 0;
	virtual void unk1318() = 0;
	virtual void unk1319() = 0;
	// AMNOTE: Whether debug drawing includes these
	virtual bool unk1320( const RnCollisionAttr_t &attr ) = 0;
	virtual bool unk1320( IPhysicsShape *pShape ) = 0;
	virtual bool unk1320( IPhysicsBody *pBody, bool bUnk ) = 0;
	virtual bool unk1320( IPhysicsSoftbody *pSoftbody ) = 0;
	virtual bool unk1320( IPhysicsJoint *pJoint ) = 0;
	virtual void unk1321() = 0;
	// AMNOTE: Likely names the world for the physics debugger
	virtual void unk1322( const char *pName ) = 0;
	virtual void unk1323() = 0;
	virtual void unk1324() = 0;
	virtual void unk1325() = 0;
	virtual void unk1326() = 0;
	virtual void unk1327() = 0;
	virtual void unk1328() = 0;
	virtual void unk1329() = 0;
	virtual void unk1330() = 0;
	virtual void unk1331() = 0;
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
	virtual IFnPhysicsShape *ConstructFnPhysicsAnyShape( void *pMemory, uint32 nSize ) = 0;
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
