//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The model editor tool (ModelDoc): application and document session
//
//===========================================================================//

#ifndef MODELDOC_EDITOR_APP_H
#define MODELDOC_EDITOR_APP_H
#ifdef _WIN32
#pragma once
#endif

#include "modeldoc_lib/modeldoc.h"
#include "resourcesystem/resourcehandle.h"
#include "color.h"
#include "toolutils2/baseeditorapp.h"
#include "toolutils2/baseeditorsession.h"
#include "toolutils2/ibindtarget.h"
#include "toolutils2/itoolsresourcelistener.h"
#include "toolutils2/toolnodetypename.h"
#include "tier0/errorlistener.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"

class CBaseModelDocEditorTool;
class CModelDocEditorSession;
class CModelDocEditorTool_Selection;
class CModelPreviewRoot;
class CQModelDocEditorWnd;
class IAsset;
class IToolGameSimulationAPI;
class KeyValues3;
struct InfoForResourceTypeCModel;

// How the session's preview views the model
enum class ModelDocViewMode_t
{
	INVALID = 0,
	PERSPECTIVE,
	ORTHO_TOP,
	ORTHO_BOTTOM,
	ORTHO_FRONT,
	ORTHO_BACK,
	ORTHO_RIGHT,
	ORTHO_LEFT,
	ATTACHMENT,
	UV_MAP,
};

abstract_class IAssetFingerprintListener
{
public:
	// AMNOTE: Called from IAssetSystem::RunFrame with pAsset, the asset the listener was added for
	virtual void unk001( IAsset *pAsset ) = 0;
};

// AMNOTE: Incomplete class, only these members are known. A file the session's model reads; a change of its asset's
// fingerprint rebuilds the document of the session's CModelDocEditorInputSkeleton
class CModelDocEditorInputAssetFile : public IAssetFingerprintListener
{
public:
	virtual ~CModelDocEditorInputAssetFile();

public:
	// AMNOTE: The session's input object whose list owns it; that object's first member is the session
	void *m_unk011;
	uint8 m_unk012[16];
	// AMNOTE: The asset the fingerprint listener is added for, NULL when there is none
	IAsset *m_unk013;
	uint8 m_unk014[80];
};

// AMNOTE: Incomplete class, only these members are known. A document of the session's own, rebuilt from the session's
// input files when one of them changes
class CModelDocEditorInputSkeleton
{
public:
	// AMNOTE: CToolEventMapRegistrationHelper< CModelDocEditorInputSkeleton >, its event bindings
	uint64 m_unk001[6];
	CModelDocEditorSession *m_unk002;
	CModelDoc m_unk003;
	uint8 m_unk004[64];
};

// AMNOTE: Placeholder name, the binary has none: one line of the error list
struct ModelDocAnalysisEntryUnk_t
{
	// AMNOTE: An error, else a warning
	bool m_unk001;
	CUtlString m_unk002;
	// AMNOTE: The model check that found it, NULL for a check of the node itself and for a reported message
	const void *m_unk003;
	// AMNOTE: The fix; the error list has a "Fix" button when m_unk004 or m_unk005 is set, and calls m_unk005( m_unk004,
	// m_unk006, session ). 0 when it was made. A fix opens its own undo step
	void *m_unk004;
	int ( *m_unk005 )( void *pCheck, const void *pArchetypeCheck, CModelDocEditorSession *pSession );
	// AMNOTE: The check's KeyValues3 in the archetype, NULL without an archetype
	const void *m_unk006;
	// AMNOTE: A CRC of the members above. A node has one entry of an id; entries of two nodes can have the same
	uint32 m_unk007;
};

// The entries of one node, or of the document. The outliner registers the name with Qt
struct NodeAnalysis_t
{
	CUtlVector< ModelDocAnalysisEntryUnk_t > m_unk001;
	// AMNOTE: NULL for the document's own entries
	const CModelDocNode *m_unk002;
	// AMNOTE: The node's place in the document's order, -1 until the entries are sorted
	int m_unk003;
};

// AMNOTE: Placeholder name, the binary has none: a message the session's load or compile reported
struct ModelDocAnalysisMessageUnk_t
{
	// AMNOTE: A handle of the node: CModelDocAtom's m_unk004, m_unk005 and m_unk006; all of it empty without a node
	int m_unk001;
	int m_unk002;
	void *m_unk003;
	// AMNOTE: An error, else a warning
	bool m_unk004;
	CUtlString m_unk005;
};

// The error list of a session: what the checks of the document's nodes find, and the messages of its last load or compile
class CModelDocAnalysis : public IErrorListener
{
public:
	virtual void ReportMessage( const ErrorListenerMessage_t &message ) override;
	virtual bool FormatMessageLocation( const ErrorListenerMessage_t &message, CBufferString &sOutLocation, const char *pszSuffix ) override;
	virtual const char *GetSourceName( int *pLineAndColumn ) override;
	virtual bool AppendContextPath( CBufferString &sOutContextPath ) override;
	virtual ErrorContextHandle_t PushContext( PRINTF_FORMAT_STRING const char *pszFormat, ... ) FMTFUNCTION( 2, 3 ) override;
	virtual void PopContext( int nContextLength ) override;

public:
	// AMNOTE: Rebuilds m_unk004: runs the checks on the session's m_pDoc and adds m_unk005 to them. The session's frame
	// calls it when m_unk006 is set. Changes nothing in the document
	void unk011();

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CModelDocAnalysis >, its event bindings
	uint64 m_unk001[6];
	CModelDocEditorSession *m_unk002;
	// AMNOTE: A hash map from the node to its NodeAnalysis_t
	uint64 m_unk003[4];
	// AMNOTE: Owned, in the document's order
	CUtlVector< NodeAnalysis_t * > m_unk004;
	// AMNOTE: Emptied when a compile starts
	CUtlVector< ModelDocAnalysisMessageUnk_t > m_unk005;
	// AMNOTE: m_unk004 is out of date: a node was added, removed, renamed or modified, or a compile ran. m_unk004 can hold
	// removed nodes until the next unk011
	bool m_unk006;
	// AMNOTE: A CRC of m_unk004; the analysis changed event is posted when it changes
	uint32 m_unk007;
};

// AMNOTE: Placeholder name, the binary has none: the game preview state of a session, made when the gameinfo turns on
// the ModelDoc feature "gamepreview"
struct ModelDocGamePreviewUnk_t
{
	CModelDocEditorSession *m_unk001;
	// AMNOTE: The game simulation interface IToolService hands out, fetched when the session is set up
	IToolGameSimulationAPI *m_unk002;
	// AMNOTE: 0 to 3, updated by the session's frame from the running game
	int m_unk003;
};

// AMNOTE: Placeholder name, the binary has none: a session's display and preview settings. The application holds one more
// with no session, the settings a new session starts with. A quoted name is the key the setting is saved under
struct ModelDocDisplaySettingsUnk_t
{
public:
	// AMNOTE: Takes the settings of other. Each one that differs is applied to the session's viewport and preview and its
	// event is posted; with bForce all of them. A change in the active session is saved with the application's settings.
	// The settings an AMNOTE below names stay as they are
	void unk011( const ModelDocDisplaySettingsUnk_t &other, bool bForce );
	// AMNOTE: Resets the settings to their defaults, then reads the saved ones; nothing is applied to a viewport after that
	void unk012( const KeyValues3 *pSettings );
	void unk013( KeyValues3 *pSettings );
	// AMNOTE: m_unk0019; to and from UV_MAP the preview and its helpers change too
	void unk014( ModelDocViewMode_t eViewMode, bool bUnk );

public:
	CModelDocEditorSession *m_unk001;
	// AMNOTE: "drawGroundAndAxis"
	bool m_unk002;
	// AMNOTE: "groundPlaneEnabled"
	bool m_unk003;
	// AMNOTE: "groundPlaneWireframe"
	bool m_unk004;
	// AMNOTE: "treadmillEnabled"
	bool m_unk005;
	// AMNOTE: "initialOffsetEnabled"
	bool m_unk006;
	// AMNOTE: "axisOriginEnabled"
	bool m_unk007;
	// AMNOTE: "groundSize"
	float m_unk008;
	// AMNOTE: "groundGridScale"
	float m_unk009;
	// AMNOTE: "groundHeight"
	float m_unk0010;
	// AMNOTE: "axisOriginSize"
	float m_unk0011;
	// AMNOTE: The model rotation the RotateModel command changes, in degrees; not saved
	float m_unk0012;
	// AMNOTE: "lassoSelectIntersecting"
	bool m_unk0013;
	// AMNOTE: "showAbsoluteFrameNumbers"
	bool m_unk0014;
	// AMNOTE: "showAnimationHUD"
	bool m_unk0015;
	// AMNOTE: "previewAnimationEvents"
	bool m_unk0016;
	// AMNOTE: "limitPlayback"
	bool m_unk0017;
	bool m_unk0018;
	// AMNOTE: The preview's view mode, PERSPECTIVE by default; not saved
	ModelDocViewMode_t m_unk0019;
	// AMNOTE: "renderWireframe"
	bool m_unk0020;
	// AMNOTE: "drawShadows"
	bool m_unk0021;
	// AMNOTE: "drawSkybox"
	bool m_unk0022;
	// AMNOTE: "smoothToolCamera"
	bool m_unk0023;
	// AMNOTE: "spaceWalkCamera"
	bool m_unk0024;
	// AMNOTE: "Show Active Sequence Bounds"; not saved
	bool m_unk0025;
	// AMNOTE: "Show Hull Bounds"; not saved
	bool m_unk0026;
	// AMNOTE: "Show View Bounds"; not saved
	bool m_unk0027;
	// AMNOTE: "showFPS"
	bool m_unk0028;
	// AMNOTE: "showRenderingInfo"
	bool m_unk0029;
	// AMNOTE: "showPhysicsInfo"
	bool m_unk0030;
	// AMNOTE: "showNormals"
	bool m_unk0031;
	// AMNOTE: "showTangents"
	bool m_unk0032;
	// AMNOTE: "showBentNormals"
	bool m_unk0033;
	// AMNOTE: "normalSize"
	float m_unk0034;
	// AMNOTE: "wireframeBackfaces"
	bool m_unk0035;
	// AMNOTE: "wireframeColor"
	Color m_unk0036;
	// AMNOTE: "lightRig"
	CUtlString m_unk0037;
	// AMNOTE: "toolsVisMode"
	CUtlString m_unk0038;
	// AMNOTE: "tonemappingMode". 0 none, 1 automatic, 2 the scale
	int m_unk0039;
	// AMNOTE: "tonemappingScale"
	float m_unk0040;
	// AMNOTE: "cameraFOV". In degrees
	int m_unk0041;
	// AMNOTE: "Lock Camera To Selection"; not saved, unk011 leaves it
	bool m_unk0042;
	// AMNOTE: "First-Person Camera Preview"; not saved, unk011 leaves it
	bool m_unk0043;
	// AMNOTE: The preview camera
	uint8 m_unk0044[26];
	// AMNOTE: The preview shows the document instead of the compiled model; not saved
	bool m_unk0045;
	// AMNOTE: "Show Model": 0 default, 1 always, 2 never; not saved
	int m_unk0046;
	// AMNOTE: "showModelConfig"
	bool m_unk0047;
	// AMNOTE: "showAllAttachments"
	bool m_unk0048;
	// AMNOTE: "showAllHitboxes"
	bool m_unk0049;
	// AMNOTE: "showAllConstraints"
	bool m_unk0050;
	// AMNOTE: "showAllJiggleBones"
	bool m_unk0051;
	// AMNOTE: "showAllClothShapes"
	bool m_unk0052;
	// AMNOTE: "showAllPhysicsJoints"
	bool m_unk0053;
	// AMNOTE: "showAllPhysicsShapes"
	bool m_unk0054;
	// AMNOTE: "physicsHighlightSilhouette". unk013 writes it as "physicsHighlightSilhouette", unk012 reads
	// "hilightSilhouette"
	bool m_unk0055;
	// AMNOTE: "physicsHideSourceMesh". unk013 writes it as "physicsHideSourceMesh", unk012 reads "hideSourceMesh"
	bool m_unk0056;
	// AMNOTE: "physicsSelfCollision"
	bool m_unk0057;
	// AMNOTE: "showCloth"
	bool m_unk0058;
	// AMNOTE: "showSimulatedCloth"
	bool m_unk0059;
	// AMNOTE: "simulatedClothColorRenderChannel"
	int m_unk0060;
	// AMNOTE: "showParticleCollisionSpheres"
	bool m_unk0061;
	// AMNOTE: "showParticleStrayRadii"
	bool m_unk0062;
	// AMNOTE: "showGoalCloth"
	bool m_unk0063;
	// AMNOTE: "showTrajectoryTrails"
	bool m_unk0064;
	// AMNOTE: "showClothBendConstraints"
	bool m_unk0065;
	// AMNOTE: "showClothWireframe"
	bool m_unk0066;
	// AMNOTE: "clothXRay"
	float m_unk0067;
	// AMNOTE: "clothPressureForceScale". unk011 leaves it
	float m_unk0068;
	// AMNOTE: "clothGoalTween". unk011 leaves it
	float m_unk0069;
	// AMNOTE: "showClothNormals"
	bool m_unk0070;
	// AMNOTE: "showClothVolumetricElements"
	bool m_unk0071;
	// AMNOTE: "resetSimOnLoop"
	bool m_unk0072;
	// AMNOTE: "simulateClothDuringPause"
	bool m_unk0073;
	// AMNOTE: "clothHideRenderTriangles"
	bool m_unk0074;
	// AMNOTE: "clothColor"
	Color m_unk0075;
	// AMNOTE: "clothCollider0Color"
	Color m_unk0076;
	// AMNOTE: "clothCollider1Color"
	Color m_unk0077;
	// AMNOTE: "clothIgnoreTreadmill"
	bool m_unk0078;
	// AMNOTE: "clothGroundCollision"
	bool m_unk0079;
	// AMNOTE: "clothSDFGradientLines"
	bool m_unk0080;
	// AMNOTE: "...Debug" of the cloth popup; not saved, unk011 leaves it
	bool m_unk0081;
	// AMNOTE: "clothWobblePreview"
	bool m_unk0082;
	// AMNOTE: "clothPreviewRealtimeUpdate"
	bool m_unk0083;
	// AMNOTE: "restoreClothSimStateOnReload"
	bool m_unk0084;
	// AMNOTE: "clothChainUi", a KeyValues3, and 8 bytes that are not known
	uint64 m_unk0085[3];
	// AMNOTE: "showSkeleton"
	bool m_unk0086;
	// AMNOTE: "showBoneLines"
	bool m_unk0087;
	// AMNOTE: "showBoneNames"
	bool m_unk0088;
	// AMNOTE: "showClothBones"
	bool m_unk0089;
	// AMNOTE: "showBonePositionsLabels"
	bool m_unk0090;
	// AMNOTE: "showBoneOrientationLabels"
	bool m_unk0091;
	// AMNOTE: "boneLabelsParentSpace"
	bool m_unk0092;
	// AMNOTE: "showBoneEnds"
	bool m_unk0093;
	// AMNOTE: "showAxisOnAllBones"
	bool m_unk0094;
	// AMNOTE: "boneAxisSize"
	float m_unk0095;
	// AMNOTE: "boneEndSize"
	float m_unk0096;
	// AMNOTE: "boneLineThickness"
	float m_unk0097;
	// AMNOTE: The model export dialog's options ("exportOptions", "exportAnimSettings")
	uint8 m_unk0098[72];
	// AMNOTE: "autoRecompileOnExternalChange"
	bool m_unk0099;
	// AMNOTE: "autoPropertyEditorLabelColumnSize"
	bool m_unk00100;
	// AMNOTE: "showModelModifierWarnings"
	bool m_unk00101;
	// AMNOTE: "deltaAnimPreviewOverBindPose"
	bool m_unk00102;
	// AMNOTE: The stream visualization's settings
	uint8 m_unk00103[52];
	// AMNOTE: "channelName". The UV map view's texture coordinate set
	CUtlString m_unk00104;
	// AMNOTE: "materialFilter". The UV map view's material, empty for all
	CUtlString m_unk00105;
	// AMNOTE: "drawGrid". To shadeReversedFaces: the UV map view
	bool m_unk00106;
	// AMNOTE: "drawTileGuides"
	bool m_unk00107;
	// AMNOTE: "drawTextureBackdrop"
	bool m_unk00108;
	// AMNOTE: "textureTiling"
	bool m_unk00109;
	// AMNOTE: "textureOnUVs"
	bool m_unk00110;
	// AMNOTE: "shadeReversedFaces"
	bool m_unk00111;
	// AMNOTE: "gridSubdivisions". 1 to 64
	int m_unk00112;
	// AMNOTE: "wireframeOpacity". 10 to 255
	int m_unk00113;
	// AMNOTE: "snapshotImageSize"
	int m_unk00114;
	// AMNOTE: "interiorLineColor"
	Color m_unk00115;
	// AMNOTE: "borderLineColor"
	Color m_unk00116;
	// AMNOTE: "reversedFaceColor"
	Color m_unk00117;
	// AMNOTE: The document outliner's singleton order and its expanded types, two vectors
	uint8 m_unk00118[48];
	// AMNOTE: The preview outliner's category order and its expanded categories; clearing them marks the app's settings
	// dirty
	CUtlVector< CUtlString > m_unk00119;
	CUtlVector< CUtlString > m_unk00120;
	// AMNOTE: "weightListEditorShowValues"
	int m_unk00121;
};

// AMNOTE: Incomplete class, only these members are known
class CModelDocEditorSession : public CSimpleBaseEditorSession, public IBindTarget, public IAssetFingerprintListener, public IToolsResourceListener
{
public:
	// Compiles the session's file through m_pAsset's RecompileAsset with the compiler hints _ModelDocCompileProgressListener,
	// _ModelDocEditorDocument and SuppressVNotifyMessages, m_Analysis receiving the errors. A modified document is saved
	// first, and a failed save compiles nothing. The result is the status text ("Compile succeeded" or "Compile failed")
	// and the document compiled event, which carries nUnk
	void Compile( int nUnk );
	// Renames pNode in an undo step "Rename node %s"; with bUpdateReferringNodes the nodes that refer to it by name are
	// changed too. False when the name is refused
	bool RenameNode( CModelDocNode *pNode, const char *pszNewName, bool bUpdateReferringNodes );
	// AMNOTE: These work on the document's primary selection
	void CopySelectedNodes();
	void CutSelectedNodes();
	// AMNOTE: Asks in a modal message box whether to rename pasted nodes whose names collide with prefab nodes
	void PasteNodes();
	bool DeleteSelectedNodes();
	void DuplicateSelectedNodes();
	// AMNOTE: Removes the selected nodes in an undo step labelled pszVerb ("Delete", "Cut"); false when nothing is selected
	bool RemoveSelectedNodesWithVerb( const char *pszVerb );
	// The commands of the same names, on the preview. Playback_Play does nothing while the preview steps or simulates
	void Playback_Play();
	void Playback_Pause();
	void ToggleLoopAnimation();
	void ToggleForceBindPose();

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CModelDocEditorSession >, the session's event bindings
	uint64 m_unk021[6];
	// AMNOTE: The event target that receives the session's events after m_unk023
	void *m_unk022;
	uint8 m_unk023[72];
	// AMNOTE: No event is posted while it is above 0
	int m_unk024;
	CQModelDocEditorWnd *m_pMainWnd;
	// AMNOTE: Replaced on every load and reload
	CModelDoc *m_pDoc;
	// AMNOTE: The Compile Debugger's step document, shown instead of m_pDoc while it is set
	CModelDoc *m_unk121;
	uint8 m_unk122[80];
	int m_unk123;
	// AMNOTE: The document the listener list in m_unk122 is registered with
	CModelDoc *m_unk124;
	// AMNOTE: The changed files the session's frame hands to its file changed dialog, emptied each frame
	CUtlVector< CUtlString > m_unk125;
	// AMNOTE: Assets of files the model references, collected by the check-out step before a save; their auto recompile
	// is suppressed until the document is replaced
	CUtlVector< IAsset * > m_unk126;
	// AMNOTE: Set by the fingerprint listener; the session's frame posts an event and clears it
	bool m_unk127;
	// AMNOTE: An object that holds the session, a CModelDoc and the session's CModelDocEditorInputAssetFile objects
	uint64 m_unk128[155];
	CModelDocEditorInputSkeleton m_unk129;
	bool m_unk1210;
	// AMNOTE: The CModelDocHelperManager
	uint64 m_unk1211[9];
	uint8 m_unk1212[4];
	int m_unk1213;
	// AMNOTE: The mode the SetManipulationMode_* commands set: 0 Selection, 1 Translate, 2 Rotate, 3 Scale; SetManipulationMode
	// also takes 4
	int m_unk1214;
	// AMNOTE: The space the SetManipulationSpace_* commands set: 0 World, 1 Local
	int m_unk1215;
	int m_unk1216;
	uint8 m_unk1217[36];
	CModelPreviewRoot *m_unk1218;
	// AMNOTE: The compiled model of the session's .vmdl; a change of its resource state rebuilds the preview
	CStrongHandle< InfoForResourceTypeCModel > m_unk1219;
	bool m_unk1220;
	// AMNOTE: The resource state of m_unk1219 the preview was last built for
	int m_unk1221;
	bool m_unk1222;
	// AMNOTE: Asset system object of the session's file, NULL when the file has none
	IAsset *m_pAsset;
	// AMNOTE: NULL unless the gameinfo turns on the ModelDoc feature "gamepreview"
	ModelDocGamePreviewUnk_t *m_unk221;
	// AMNOTE: Rebuilds the preview on the next frame
	bool m_unk222;
	uint32 m_unk223;
	// AMNOTE: The view mode the UV map view returns to
	ModelDocViewMode_t m_unk224;
	// AMNOTE: Node types; a node's type is compared with each
	CUtlVector< CToolNodeTypeName > m_unk225;
	// AMNOTE: A CModelDocNodeSet
	uint8 m_unk226[72];
	void *m_unk227;
	void *m_unk228;
	// AMNOTE: Owned, destroyed with the session
	CUtlVector< void * > m_unk229;
	void *m_unk2210;
	void *m_unk2211;
	// AMNOTE: The physics simulation mode; SetManipulationMode sets it to 0 for every mode but 4
	int m_unk2212;
	bool m_unk2213;
	int m_unk2214;
	bool m_unk2215;
	uint64 m_unk2216;
	// AMNOTE: Plat_FloatTime of the session's last frame
	double m_unk2217;
	uint64 m_unk2218;
	// AMNOTE: The active tool set, 0 or 1, and each set's index into m_unk2222
	int m_unk2219;
	int m_unk2220[2];
	uint64 m_unk2221[2];
	// AMNOTE: Owned, the viewport tools; SetActiveTool deactivates one and activates another
	CBaseModelDocEditorTool *m_unk2222[6];
	// AMNOTE: The selection tool, the first of m_unk2222
	CModelDocEditorTool_Selection *m_unk2223;
	// AMNOTE: CBindTargetProxy, made to point at the active viewport tool
	uint64 m_unk2224[3];
	CUtlString m_unk2225;
	bool m_unk2226;
	// AMNOTE: Cleared by a compile that succeeds
	bool m_unk2227;
	// AMNOTE: Passed to the compile as the compiler hint _ModelDocCompileProgressListener
	void *m_unk2228;
	ModelDocDisplaySettingsUnk_t m_unk2229;
	uint8 m_unk2230[24];
	// AMNOTE: The error listener the session's compile reports to
	CModelDocAnalysis m_Analysis;
	uint8 m_unk321[88];
};

class CModelDocEditorApp : public CBaseEditorSeparateWindowApp
{
public:
	// AMNOTE: Owned, made by the tool init (unk176) and freed by the tool shutdown (unk179); handed to each new session's
	// set-up, and the node editor's property editor registers its event handlers with the object 8 bytes into it
	void *m_unk021;
	// AMNOTE: Owned, the entity FGD the tool init (unk176) loads and hands to IHelpSystem::AddGameDataHelp
	void *m_unk022;
	// AMNOTE: The app's display settings, made with no session: the tool settings are read into and written from it, and
	// each new session copies it into its own
	ModelDocDisplaySettingsUnk_t m_unk023;
};

#endif // MODELDOC_EDITOR_APP_H
