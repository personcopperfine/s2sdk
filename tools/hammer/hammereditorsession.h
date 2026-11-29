//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: A map open in Hammer
//
//===========================================================================//

#ifndef HAMMEREDITORSESSION_H
#define HAMMEREDITORSESSION_H
#ifdef _WIN32
#pragma once
#endif

#include "assetsystem/iassetsystem.h"
#include "toolutils2/baseeditorsession.h"
#include "toolutils2/ibindtarget.h"
#include "toolutils2/itoolsresourcelistener.h"
#include "mapdoclib/mapdoc.h"
#include "mathlib/vector.h"
#include "mathlib/vmatrix.h"
#include "hammer/toolmanager.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CMapViewMgr;
class CManipulatorManager;
class CHammerEditorSession;
class IHammerCommand;
class QWidget;

// AMNOTE: Name not known. Hammer's editor settings, one global object; the members with a name carry the name of their
// key in the settings file
struct HammerEditorSettings_t
{
	uint8 m_unk001[12];
	bool m_bLoadDefaultPositions;
	bool m_bIndependentWindows;
	bool m_bStretchArches;
	bool m_bVisibleMapErrors;
	bool m_bCheckErrorsInActiveWorldOnly;
	bool m_bShowDetailObjects;
	bool m_bShowNoDrawBrushes;
	bool m_bShowHiddentTargetConnections;
	bool m_bShowHiddenTargetsAsBroken;
	bool m_bUseRadiusCulling;
	bool m_bSaveChangesWhenBuildingTheMap;
	bool m_bRenderUnlitMapsAsFullbright;
	bool m_bShowSelectionModeChangeNotificationIcons;
	bool m_bShowToolChangeNotificationIcons;
	bool m_bPauseGameOnActivate;
	uint8 m_unk002[2];
	bool m_bViewFocusStealing;
	bool m_bMoveSelectedEnabled;
	bool m_bPreviewMotionExtraction;
	bool m_bShowSelectionSetCounts;
	uint8 m_unk003[3];
	int m_nViewportFontSize;
	float m_flVertexSnapRadius;
	bool m_bForceStaticPropsForModelDrags;
	bool m_bShowGameObjectsOnly;
	bool m_bShowVisContributorsOnly;
	bool m_bShowAcousticGeometryOnly;
	bool m_bShowToolsMaterials;
	bool m_bShowCollisionModels;
	bool m_bShowCollisionModelEnclosedMeshDebug;
	// AMNOTE: Show the mesh subdivision
	bool m_unk004;
	bool m_bScaleLockingTextures;
	bool m_bLockingTextures;
	bool m_bComponentLockingTextures;
	bool m_bShowHelpers;
	// AMNOTE: The space of the transform gizmo, 0 or 1; the pivot picker's key switches it
	int m_unk005;
	bool m_bLassoSelectThrough;
	bool m_bLassoSelectIntersecting;
	bool m_bSelectBackfacing;
	// AMNOTE: Show the grid nav preview
	bool m_unk006;
	// AMNOTE: Force all lights on
	bool m_unk007;
	bool m_bShowGrass;
	// AMNOTE: Show the particles
	bool m_unk008;
	// AMNOTE: Show the LPV sample grid
	bool m_unk009;
	// AMNOTE: Show the light overlap
	bool m_unk0010;
	bool m_bShowWaterPlanes;
	// AMNOTE: Show the overlay shapes
	bool m_unk0011;
	// AMNOTE: Read by its own getter; loading the settings sets it to true
	bool m_unk0012;
	bool m_bLockWorkplane;
	// AMNOTE: The transform pins are enabled
	bool m_unk0013;
	uint8 m_unk0014[30];
	bool m_bSnappingEnabled;
	bool m_bGridSnappingEnabled;
	bool m_bVertexSnappingEnabled;
	bool m_bRotationSnappingEnabled;
	float m_flGridSpacing;
	float m_flRotationSnapAngle;
	// AMNOTE: The UV set the UV tools edit; its command cycles it through UV1, UV2 and all
	int m_unk0015;
	bool m_bCrosshairs;
	bool m_bGroupCarve;
	bool m_bScrollbars;
	bool m_bRotateConstrain;
	bool m_bDrawVertices;
	bool m_bDrawModels;
	bool m_bWhiteOnBlack;
	bool m_bGridHigh1024;
	bool m_bGridHigh10;
	bool m_bHideSmallGrid;
	bool m_bNudge;
	bool m_bOrientPrimitives;
	bool m_bKeepclonegroup;
	bool m_bGridhigh64;
	bool m_bCenteroncamera;
	bool m_bUsegroupcolors;
	bool m_bGridDots;
	uint8 m_unk0016[3];
	int m_nGridIntensity;
	int m_nGridHighSpec;
	bool m_bShowEntityNames;
	bool m_bShowMeshTiles;
	bool m_bShowGrid2D;
	uint8 m_unk0017[1];
	bool m_bHardware;
	bool m_bReverseY;
	uint8 m_unk0018[2];
	float m_flPanSpeed;
	float m_flRotationScale;
	int m_nBackPlane;
	float m_flNearPlane;
	float m_flShadowFarPlane;
	bool m_bMouseWheelControlsFarPlane;
	uint8 m_unk0019[3];
	int m_nModelDistance;
	int m_nDetailDistance;
	int m_nForwardSpeedMax;
	int m_nTimeToMaxSpeed;
	bool m_bFilterTextures;
	bool m_bPreviewModelFade;
	uint8 m_unk0020[2];
	float m_flFOV;
	uint8 m_unk0021[12];
	int m_nZoomSensitivityMouseMove;
	int m_nZoomSensitivityMouseWheel;
	int m_nCameraTargetDistance;
	// AMNOTE: The key GridIntensity of the 3D views; m_nGridIntensity is the 2D views' key
	int m_nGridIntensity3D;
	bool m_bDrawSelectionOverlay;
	bool m_bDrawInstanceOverlay;
	bool m_bShowDisplacementMapping;
	bool m_bEnableSSAO;
	// AMNOTE: The key ShowMeshTiles of the 3D views; m_bShowMeshTiles is the 2D views' key
	bool m_bShowMeshTiles3D;
	uint8 m_unk0022[3];
	int m_nTonemapMode;
	float m_flTonemapScaleOverride;
	bool m_bPostProcessingEnabled;
	bool m_bFogEnabled;
	uint8 m_unk0023[2];
	float m_flSelectionOverlayAlpha2;
	bool m_bShowSelectionOutline;
	bool m_bSelectionOutlineDepth2;
	bool m_bHighlightDeprecated;
	// AMNOTE: Show the far Z of the fog entities
	bool m_unk0024;
	bool m_bShowGrid3D;
	bool m_bDrawMeshEdges;
	uint8 m_unk0025[2];
	float m_flToolsVisSSAORadiusScale;
	float m_flToolsVisSSAOPowerScale;
	uint8 m_unk0026[3336];
};

abstract_class IBindableCommandListener
{
public:
	virtual void unk001( int, void *, int ) = 0;
};

abstract_class IMapDocSession
{
public:
	// AMNOTE: Updates the views of the owning session
	virtual void unk001() = 0;
	virtual void unk002() = 0;
	virtual bool unk003() = 0;
	virtual void unk004() = 0;
};

// AMNOTE: Placeholder name; a work plane, the plane the tools draw on, with the transform between its frame and the world
struct WorkPlaneUnk_t
{
	// AMNOTE: The origin
	Vector m_unk001;
	// AMNOTE: m_unk002 and m_unk003 are the plane's two axes
	Vector m_unk002;
	Vector m_unk003;
	// AMNOTE: The transform from the plane's frame to the world: the two axes and the normal, with the origin as the
	// translation
	VMatrix m_unk004;
	// AMNOTE: The inverse of m_unk004
	VMatrix m_unk005;
	// AMNOTE: The normal, the cross product of the two axes
	Vector m_unk006;
	// AMNOTE: The plane distance, the origin projected onto the normal
	float m_unk007;
};

// AMNOTE: Owns the map document of a CHammerEditorSession
class CMapDocSession : public IMapDocSession
{
public:
	virtual ~CMapDocSession() = 0;

public:
	uint8 m_unk001[8];
	CMapDoc m_Doc;
	CHammerEditorSession *m_pOwner;
	uint8 m_unk101[152];
	// AMNOTE: The work plane m_unk106 equals the default one m_unk107; updated by each change of the work plane
	bool m_unk102;
	// AMNOTE: The next and the previous link of the session in the list of the workplane marker m_unk104, whose list head
	// is a member of the marker; m_unk105 points to m_unk103
	void *m_unk103[2];
	// AMNOTE: The CMapWorkplaneMarker the work plane is attached to, NULL without one; the marker is told when it is
	// attached and detached
	CMapNode *m_unk104;
	void *m_unk105;
	// AMNOTE: The work plane, the plane the tools build on
	WorkPlaneUnk_t m_unk106;
	// AMNOTE: The default work plane, the world origin with the x and y axes; resetting the work plane copies it
	WorkPlaneUnk_t m_unk107;
	// AMNOTE: Byte 0 is set while a cut, a copy, a paste or a gizmo transform of the selection tool runs, and restored
	// after it
	uint8 m_unk108[16];
};

class CHammerEditorSession : public CBaseEditorSession, public IBindTarget, public IToolsResourceListener, public IBindableCommandListener, public IAssetFileListener
{
public:
	// AMNOTE: The document's path, an empty string without a document
	virtual const CUtlString &GetMapFilePath() = 0;

public:
	uint8 m_unk011[136];
	// AMNOTE: A CUtlVector of the session's pane layouts
	uint64 m_unk012[3];
	CToolManager *m_pToolManager;
	// AMNOTE: The session's manipulators and the current one
	CManipulatorManager *m_unk111;
	CMapViewMgr *m_pViewMgr;
	CMapDocSession *m_pDocSession;
	CBindTargetProxy m_unk211;
	uint8 m_unk212[16];
	// AMNOTE: Set while RepeatCommand runs a command of m_unk214 again, so that the run adds no entry
	bool m_unk213;
	// AMNOTE: The command history, at most 100 entries, the newest last; RepeatCommand runs again the newest one whose
	// slot 3 answers false
	CUtlVector< IHammerCommand * > m_unk214;
	// AMNOTE: The pivot picker's key is held
	bool m_unk215;
	uint8 m_unk216[3];
	// AMNOTE: m_unk217 is the mesh component select mode and m_unk218 the object select mode that the select mode cycles
	// return to, 3 and 2 at first
	int m_unk217;
	int m_unk218;
	uint8 m_unk219[36];
	// AMNOTE: A CQSessionOptionsMenuObject, a QObject that points back to the session
	void *m_unk2110;
	uint8 m_unk2111[32];
	// AMNOTE: The directory ImportPrefab opened last
	CUtlString m_unk2112;
	// AMNOTE: The state of the manipulation mode keys: 0 none, 1 pressed, 2 held with the temporary tool active
	int m_unk2113;
	uint8 m_unk2114[24];
	// AMNOTE: The Remap Vertex Data dialog, a CQRemapVertexDataDialog, NULL until it is first shown
	QWidget *m_unk2115;
	// AMNOTE: A CUtlVector of the maps that wait for a vertex data remap
	uint64 m_unk2116[3];
	uint8 m_unk2117[24];
	// AMNOTE: The map load state: 0 no map, 1 a load is pending, 2 this map is loaded in the engine, 3 another map is
	// loaded; LoadMapInEngine tests it for 2
	int m_unk2118;
	uint8 m_unk2119[24];
	// AMNOTE: The map's asset; LoadVisClusters takes the compiled map's path from it
	void *m_unk2120;
};

#endif // HAMMEREDITORSESSION_H
