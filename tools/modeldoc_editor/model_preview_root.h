//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The model editor tool (ModelDoc): the preview of the compiled model and its parts
//
//===========================================================================//

#ifndef MODEL_PREVIEW_ROOT_H
#define MODEL_PREVIEW_ROOT_H
#ifdef _WIN32
#pragma once
#endif

#include "mathlib/transform.h"
#include "modeldoc_lib/imodelconfigpreviewhost.h"
#include "modeldoc_lib/modeldocnode.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/platform.h"

class CModelDocEditorSession;
class CModelPreviewRoot;

// AMNOTE: Incomplete class, only the tree members are known. A part of the preview the editor builds from the compiled
// model (bones, meshes, sequences, physics shapes, cloth nodes, ...), shown in the preview outliner
class CModelPreviewPart : public CModelDocAtom
{
public:
	// AMNOTE: The image the preview outliner shows for the part
	virtual const char *unk021() { return ""; }
	// AMNOTE: The text the preview outliner shows for the part instead of unk024's; false when it has none
	virtual bool unk022( CUtlString *pText ) { return false; }
	virtual void unk023( CUtlString *pText ) {}
	virtual const char *unk024() { return ""; }
	// AMNOTE: Its arguments are not proven: no body reads one and no call site was read
	virtual bool unk025() { return false; }
	// AMNOTE: Called with false and with true as the preview root changes its selection
	virtual void unk026( bool bUnk ) {}
	// AMNOTE: The preview root the part is in
	virtual CModelPreviewRoot *unk027() { return m_unk011->unk027(); }
	// AMNOTE: Its arguments are not proven: no body reads one and no call site was read
	virtual bool unk028() { return false; }
	virtual bool unk029() { return false; }
	virtual bool unk0210() { return false; }
	// AMNOTE: A LOD level part: its LOD is the preview root's
	virtual bool unk0211() { return false; }
	// AMNOTE: A LOD level part makes its LOD the preview root's
	virtual void unk0212() {}
	virtual void unk0213() {}
	// AMNOTE: The part's type name ("Root", "Bone", ...), which CModelDocAtom::unk1115 returns
	virtual const char *unk0214() = 0;
	virtual bool unk0215() { return false; }
	virtual bool unk0216() { return true; }
	// AMNOTE: Its arguments are not proven: no body reads one and no call site was read
	virtual void unk0217() {}
	// AMNOTE: Its arguments are not proven: no body reads one and no call site was read
	virtual bool unk0218() { return false; }
	// AMNOTE: Appends the part's context menu entries to pEntries, a CUtlVector of 32-byte entries: the command name,
	// the label, the icon and an enabled bool
	virtual void unk0219( void *pEntries ) {}
	virtual void *unk0220() { return NULL; }
	// AMNOTE: Runs the context menu command pszCommand, one of the names unk0219 added
	virtual void unk0221( const char *pszCommand ) {}
	virtual bool unk0222( void *pUnk, CUtlVector< CModelPreviewPart * > *pParts ) { return false; }
	virtual bool unk0223() { return false; }
	virtual void unk0224( void *pUnk ) {}

public:
	// AMNOTE: The parent part, NULL for the preview root. CModelDocAtom::unk114 returns it
	CModelPreviewPart *m_unk011;
	// AMNOTE: The child parts; the constructor appends the part to its parent's
	CUtlVector< CModelPreviewPart * > m_unk012;
	// AMNOTE: The part's name, CModelDocAtom::unk1114
	CUtlString m_unk013;
};

// AMNOTE: The part of a pose parameter
class CModelPreviewPoseParameter : public CModelPreviewPart
{
public:
	// AMNOTE: Sets m_unk031; with bApply it reaches the previewed model too and the parts changed event is posted
	void unk031( float flValue, bool bApply );

public:
	float m_unk031;
	uint8 m_unk032[4];
};

// AMNOTE: The part of a render mesh. Its unk0221 takes "SetDefault", "SetForceVisible" and "SetForceHidden"
class CModelPreviewMesh : public CModelPreviewPart
{
public:
	uint64 m_unk031[2];
	int m_unk032;
	// AMNOTE: 0 shown as the body groups say, 1 always, 2 never
	int m_unk033;
	uint8 m_unk034[32];
};

// AMNOTE: Placeholder name, the binary has none: one of the preview's four sequence layers
struct ModelPreviewSequenceLayerUnk_t
{
	// AMNOTE: The sequence, or "vsnd:" and a sound's path for a sound event
	CUtlString m_unk001;
	// AMNOTE: The blend weight
	float m_unk002;
	// AMNOTE: The cycle, 0 to 1
	float m_unk003;
	// AMNOTE: The sequence is a delta animation shown over the bind pose
	bool m_unk004;
	// AMNOTE: The sound event's sound, its name and its game event data
	uint64 m_unk005[10];
};

// AMNOTE: Incomplete class, only these members are known. The preview of a session's compiled model, rebuilt when the
// compiled model changes; the new root takes the old one's state
class CModelPreviewRoot : public CModelPreviewPart, public IModelConfigPreviewHost
{
public:
	// AMNOTE: Shows pszSequence on the layer; false when the layer shows it already. bUnk becomes m_unk0210. With
	// pszSoundEvent, pszSequence is the "vsnd:" name of its sound
	bool unk021( int nLayer, const char *pszSequence, bool bUnk, const char *pszSoundEvent );
	// AMNOTE: The layer's blend weight
	void unk022( int nLayer, float flWeight );
	// AMNOTE: The cycle of the active layer, with the preview's pose and helpers brought up to it
	void unk023( float flCycle );
	float unk024( int nLayer );
	// AMNOTE: The last frame of the layer's sequence, 0 when it has none; frame / unk025 is the cycle
	int unk025( int nLayer );
	// AMNOTE: Changes m_unk024 and tells the parts; bClear empties it first, with bAdd pParts are added, else removed
	void unk026( CModelPreviewPart *const *ppParts, int nParts, bool bAdd, bool bClear );
	// AMNOTE: Brings the preview's scene models to the pose the preview shows; Export As calls it before unk031
	void unk030();
	// AMNOTE: One transform per bone of the preview's model, in the model's space; empty without a scene model
	void unk031( CUtlVectorFixedGrowable< CTransform, 64 > *pBones );

public:
	// AMNOTE: CToolEventMapRegistrationHelper< CModelPreviewRoot >, the root's event bindings
	uint64 m_unk021[6];
	CModelDocEditorSession *m_unk022;
	uint8 m_unk023[968];
	// AMNOTE: The selected parts; each is told through CModelPreviewPart::unk026
	CUtlVector< CModelPreviewPart * > m_unk024;
	// AMNOTE: A hash map from each part of m_unk024 to its index, the parts CModelDocAtom::unk117 finds a part in
	uint64 m_unk025[4];
	// AMNOTE: The preview is playing, and starts over at the end
	bool m_unk027;
	bool m_unk028;
	// AMNOTE: The timeline lock
	bool m_unk029;
	bool m_unk0210;
	// AMNOTE: The weight of every morph channel, in the order of the "Morph Channels" parts; the morph explorer's sliders
	// write them
	CUtlVector< float > m_unk0211;
	// AMNOTE: The animation drives the morph channels, not m_unk0211
	bool m_unk0212;
	// AMNOTE: The treadmill
	bool m_unk0213;
	bool m_unk0214;
	// AMNOTE: The bind pose is shown instead of the animation
	bool m_unk0215;
	bool m_unk0216[5];
	// AMNOTE: The cycle stays in m_unk0218 to m_unk0219, the timeline's visible range
	bool m_unk0217;
	float m_unk0218;
	float m_unk0219;
	// AMNOTE: The LOD the preview shows, -1 for the automatic one; the LOD level parts compare with it and set it
	int m_unk0220;
	float m_unk0221;
	bool m_unk0222;
	// AMNOTE: The body group choices and the material group, a model config of its own
	uint64 m_unk0223[7];
	// AMNOTE: The active layer
	int m_unk0224;
	ModelPreviewSequenceLayerUnk_t m_unk0225[4];
	uint8 m_unk0226[88];
};

#endif // MODEL_PREVIEW_ROOT_H
