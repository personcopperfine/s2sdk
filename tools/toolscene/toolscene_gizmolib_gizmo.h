//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The tools' transform gizmo and its helpers, one per gizmo mode, which turn mouse drags and a typed value
// into transforms for the gizmo's listener
//
//===========================================================================//

#ifndef TOOLSCENE_GIZMOLIB_GIZMO_H
#define TOOLSCENE_GIZMOLIB_GIZMO_H
#ifdef _WIN32
#pragma once
#endif

#include "toolutils2/itoolrenderableviewhost.h"
#include "mathlib/mathlib.h"
#include "mathlib/vector.h"
#include "mathlib/vector2d.h"
#include "tier0/utlstring.h"
#include "tier0/platform.h"

class IGizmo;
class IGizmoListener;
class IGizmoSnapRules;

// AMNOTE: The helper a gizmo drives; enumerator names follow the helper classes, the prefix is in no binary
enum GizmoMode_t
{
	// AMNOTE: CTranslateGizmoHelper
	GIZMO_MODE_TRANSLATE = 0,
	// AMNOTE: CPivotTranslateGizmoHelper
	GIZMO_MODE_PIVOT_TRANSLATE,
	// AMNOTE: CRotateGizmoHelper
	GIZMO_MODE_ROTATE,
	// AMNOTE: CScaleGizmoHelper
	GIZMO_MODE_SCALE,
	// AMNOTE: CBoxScaleGizmoHelper
	GIZMO_MODE_BOX_SCALE,
};

// AMNOTE: Placeholder name; the transform of a gizmo drag, which a helper passes to IGizmoListener::unk002 and unk003
struct GizmoTransformUnk_t
{
	// AMNOTE: The handle being dragged, -1 for none
	int m_unk001;
	// AMNOTE: The transform since the drag began; a translation is its fourth column
	matrix3x4_t m_unk002;
	// AMNOTE: The rotation helper writes the change of its angle here
	float m_unk003;
	// AMNOTE: The pivot the helper had when the transform was handed on
	Vector m_unk004;
	// AMNOTE: The helper's frame
	matrix3x4_t m_unk005;
	Vector m_unk006;
	Vector m_unk007;
	// AMNOTE: The scale, 1 on each axis when nothing scales
	Vector m_unk008;
	// AMNOTE: The translation of a typed value turned into the helper's frame
	Vector m_unk009;
	// AMNOTE: The rotation helper writes the axis of a typed value turned into its frame here
	Vector m_unk0010;
	matrix3x4_t m_unk0011;
	bool m_unk0012;
	Vector m_unk0013;
	Vector m_unk0014;
	uint8 m_unk0015[12];
	// AMNOTE: The flags of the drag: the helper's unk105, 0x200 for a typed value, 0x10 a scale, 0x40 a rotation
	uint32 m_unk0016;
	uint8 m_unk0017[4];
};

// AMNOTE: The object that owns a gizmo: the gizmo asks it for the options, the hit test and the redraws. Hammer's
// CGizmoHelper implements it
abstract_class IGizmoOuter
{
public:
	// AMNOTE: The drag flags the editor options give: 0 when an option is off, else bits 2 and 4 from two more options
	virtual uint32 unk001() = 0;
	// AMNOTE: Makes the gizmo smaller and redraws it
	virtual void unk002() = 0;
	// AMNOTE: Makes the gizmo larger and redraws it
	virtual void unk003() = 0;
	// AMNOTE: The gizmo handle under vecPos in pView, -1 for none or when the gizmo is hidden
	virtual int unk004( IToolRenderableViewHost *pView, const Vector2D &vecPos ) = 0;
	// AMNOTE: Shows or hides the gizmo
	virtual void unk005( bool bVisible ) = 0;
	// AMNOTE: The gizmo is shown
	virtual bool unk006() = 0;
	// AMNOTE: Redraws the gizmo
	virtual void unk007() = 0;
};

// AMNOTE: A helper of a gizmo, the part that handles one gizmo mode: it hit-tests its handles, runs the drags and
// the typed value, and hands each transform to its listener
abstract_class IGizmoHelper
{
public:
	// AMNOTE: Sets the listener and the snap rules
	virtual void unk001( IGizmoListener *pListener, IGizmoSnapRules *pSnapRules ) = 0;
	// AMNOTE: Places the helper: vecUnk is the pivot a reset returns to, vecPivot the pivot, pUnk and pUnk2 six floats
	// each, matTransform its transform; ends a running drag first
	virtual void unk002( int nUnk, int nUnk2, const Vector &vecUnk, const Vector &vecPivot, const float *pUnk, const float *pUnk2,
		const matrix3x4_t &matTransform, const matrix3x4_t &matUnk ) = 0;
	// AMNOTE: Places pHelper where this helper is (its unk002 with this helper's values)
	virtual void unk003( IGizmoHelper *pHelper ) = 0;
	// AMNOTE: The next pivot candidate after the current pivot
	virtual Vector unk004() = 0;
	// AMNOTE: The pivot candidate before the current pivot
	virtual Vector unk005() = 0;
	// AMNOTE: Sets the pivot unless a drag is running
	virtual void unk006( const Vector &vecPivot ) = 0;
	// AMNOTE: Puts the pivot back to where unk002 placed it unless a drag is running
	virtual void unk007() = 0;
	// AMNOTE: The pivot
	virtual Vector unk008() = 0;
	virtual void unk009() = 0;
	virtual void unk0010() = 0;
	virtual void unk0011() = 0;
	// AMNOTE: The pointer moved over pView: the handle under vecPos becomes the hovered one unless a drag is running
	virtual bool unk0012( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) = 0;
	// AMNOTE: A press at vecPos: with the hovered handle (or the one under vecPos) begins a drag of it (unk102, unk108)
	virtual void unk0013( IToolRenderableViewHost *pView, const Vector2D &vecPos ) = 0;
	// AMNOTE: A move while a handle is held: unk103, then unk109
	virtual void unk0014( IToolRenderableViewHost *pView, const Vector2D &vecPos ) = 0;
	// AMNOTE: The release: ends the drag (unk104, unk1010 with 0) and tells the listener (its unk007)
	virtual void unk0015( IToolRenderableViewHost *pView ) = 0;
	// AMNOTE: The translation and rotation helpers: with a handle held, tell the listener to leave a copy behind (its
	// unk004)
	virtual void unk0016() = 0;
	// AMNOTE: The box scale helper scales about the center while bUnk is set
	virtual void unk0017( bool bUnk ) = 0;
	// AMNOTE: The box scale helper scales uniformly while bUnk is set
	virtual void unk0018( bool bUnk ) = 0;
	// AMNOTE: With a handle held, runs the move again at the pointer of pView (after a modifier changed)
	virtual void unk0019( IToolRenderableViewHost *pView ) = 0;
	// AMNOTE: Sets the held handle, -1 for none, and tells the listener (its unk006)
	virtual void unk0020( int nHandle ) = 0;
	// AMNOTE: The held handle, -1 for none
	virtual int unk0021() = 0;
	// AMNOTE: A drag is running (between unk108 and unk1010)
	virtual bool unk0022() = 0;
	// AMNOTE: A handle is held
	virtual bool unk0023() = 0;
	virtual void unk0024( const Vector &vecUnk ) = 0;
	virtual void unk0025( void *pUnk, void *pUnk2 ) = 0;
	virtual bool unk0026() = 0;
	virtual void unk0027() = 0;
	// AMNOTE: Sets the six floats pUnk and pUnk2 of unk002
	virtual void unk0028( const float *pUnk, const float *pUnk2 ) = 0;
	virtual int unk0029( const Vector &vecUnk, float flUnk ) = 0;
	// AMNOTE: The gizmo's debugging hook; the box scale helper scales by 2 about the center of its box
	virtual void unk0030() = 0;
	// AMNOTE: bReset forgets the last drag (and the typed value with it), else only the typed value is emptied
	virtual void unk0031( bool bReset ) = 0;
	// AMNOTE: Sets the typed value
	virtual void unk0032( const char *pszText ) = 0;
	// AMNOTE: Appends c to the typed value when unk101 is true; a '-' only as the first character and only when
	// m_unk0122 is set. Then shows the value (unk0037)
	virtual void unk0033( char c ) = 0;
	// AMNOTE: Empties the typed value and shows it when the gizmo is shown
	virtual void unk0034() = 0;
	// AMNOTE: Applies the typed value as one drag (unk108, unk109, unk1010 with 0x200) when unk101 is true and pView is not
	// NULL; a value that does not parse is shown as "<Bad value> : " and the text. The typed value is emptied
	virtual void unk0035( IToolRenderableViewHost *pView ) = 0;
	// AMNOTE: Copies the typed value to pText
	virtual void unk0036( CUtlString *pText ) = 0;
	// AMNOTE: Shows pszText (NULL: the typed value) as the gizmo's value through the editor event of the mode
	virtual void unk0037( const char *pszText ) = 0;
	// AMNOTE: unk109
	virtual void unk0038() = 0;
	// AMNOTE: Moves (or turns) one step in nDirection (the selection tool's NudgeDirection_t) in pView's frame, as one drag
	virtual void unk0039( IToolRenderableViewHost *pView, int nDirection ) = 0;
	// AMNOTE: Redraws the gizmo
	virtual void unk0040() = 0;
	// AMNOTE: Writes the transform the gizmo was placed with to pTransform
	virtual void unk0041( matrix3x4_t *pTransform ) = 0;
	virtual ~IGizmoHelper() {}
	// AMNOTE: A typed value can be applied, after a drag of the mode has begun: see each helper
	virtual bool unk101() = 0;
	// AMNOTE: A drag of the held handle begins at vecPos; empties the typed value
	virtual void unk102( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) = 0;
	// AMNOTE: The drag moved to vecPos: the helper writes the transform
	virtual void unk103( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) = 0;
	// AMNOTE: The drag ends
	virtual void unk104() = 0;
	// AMNOTE: The flags of a drag (GizmoTransformUnk_t::m_unk0016)
	virtual uint32 unk105() = 0;
	// AMNOTE: The snap rules say grid snapping is on
	virtual bool unk106() = 0;
	// AMNOTE: The snap rules say rotation snapping is on
	virtual bool unk107() = 0;
	// AMNOTE: Begins a drag: tells the listener (its unk001 with unk105)
	virtual void unk108() = 0;
	// AMNOTE: Hands the transform to the listener (its unk002)
	virtual void unk109() = 0;
	// AMNOTE: Ends the drag: hands the transform with nFlags added to the listener (its unk003)
	virtual void unk1010( uint32 nFlags ) = 0;
};

// AMNOTE: Incomplete class, only the members the drags and the typed value use are known. The base of the gizmo's
// helpers; unk0025 and unk101 are left to each helper, and unk009 to unk0011, unk0027, unk0030, unk0031, unk0035,
// unk0037, unk0039 and unk102 to unk104 are empty here
class CBaseGizmoHelper : public IGizmoHelper
{
public:
	virtual void unk001( IGizmoListener *pListener, IGizmoSnapRules *pSnapRules ) override;
	virtual void unk002( int nUnk, int nUnk2, const Vector &vecUnk, const Vector &vecPivot, const float *pUnk, const float *pUnk2,
		const matrix3x4_t &matTransform, const matrix3x4_t &matUnk ) override;
	virtual void unk003( IGizmoHelper *pHelper ) override;
	virtual Vector unk004() override;
	virtual Vector unk005() override;
	virtual void unk006( const Vector &vecPivot ) override;
	virtual void unk007() override;
	virtual Vector unk008() override;
	virtual void unk009() override {}
	virtual void unk0010() override {}
	virtual void unk0011() override {}
	virtual bool unk0012( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;
	virtual void unk0013( IToolRenderableViewHost *pView, const Vector2D &vecPos ) override;
	virtual void unk0014( IToolRenderableViewHost *pView, const Vector2D &vecPos ) override;
	virtual void unk0015( IToolRenderableViewHost *pView ) override;
	virtual void unk0016() override {}
	virtual void unk0017( bool bUnk ) override {}
	virtual void unk0018( bool bUnk ) override {}
	virtual void unk0019( IToolRenderableViewHost *pView ) override;
	virtual void unk0020( int nHandle ) override;
	virtual int unk0021() override { return m_unk0117; }
	virtual bool unk0022() override { return m_unk017; }
	virtual bool unk0023() override { return m_unk0117 != -1; }
	virtual void unk0024( const Vector &vecUnk ) override { m_unk014.m_unk0013 = vecUnk; }
	virtual bool unk0026() override { return false; }
	virtual void unk0027() override {}
	virtual void unk0028( const float *pUnk, const float *pUnk2 ) override;
	virtual int unk0029( const Vector &vecUnk, float flUnk ) override;
	virtual void unk0030() override {}
	virtual void unk0031( bool bReset ) override {}
	virtual void unk0032( const char *pszText ) override { m_unk0121.Set( pszText ); }
	virtual void unk0033( char c ) override;
	virtual void unk0034() override;
	virtual void unk0035( IToolRenderableViewHost *pView ) override {}
	virtual void unk0036( CUtlString *pText ) override;
	virtual void unk0037( const char *pszText ) override {}
	virtual void unk0038() override { unk109(); }
	virtual void unk0039( IToolRenderableViewHost *pView, int nDirection ) override {}
	virtual void unk0040() override;
	virtual void unk0041( matrix3x4_t *pTransform ) override;
	virtual void unk102( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override {}
	virtual void unk103( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override {}
	virtual void unk104() override {}
	virtual uint32 unk105() override;
	virtual bool unk106() override;
	virtual bool unk107() override;
	virtual void unk108() override;
	virtual void unk109() override;
	virtual void unk1010( uint32 nFlags ) override;

public:
	// AMNOTE: The gizmo that owns the helper
	IGizmo *m_unk011;
	IGizmoListener *m_unk012;
	IGizmoSnapRules *m_unk013;
	// AMNOTE: The transform of the running drag or typed value, emptied when a drag begins and ends
	GizmoTransformUnk_t m_unk014;
	int m_unk015;
	// AMNOTE: Set when the pivot was moved away from where unk002 placed it
	bool m_unk016;
	// AMNOTE: A drag is running: set by unk108, cleared by unk1010
	bool m_unk017;
	// AMNOTE: A mouse drag is running: set by the press, cleared by the release
	bool m_unk018;
	// AMNOTE: The plane the translation helper drags in: its normal and its distance
	Vector m_unk019;
	float m_unk0110;
	// AMNOTE: The helper's frame, identity from the constructor
	matrix3x4_t m_unk0111;
	matrix3x4_t m_unk0112;
	matrix3x4_t m_unk0113;
	// AMNOTE: The pivot unk007 returns to
	Vector m_unk0114;
	// AMNOTE: The pivot
	Vector m_unk0115;
	// AMNOTE: The hovered handle, -1 for none
	int m_unk0116;
	// AMNOTE: The held handle, -1 for none
	int m_unk0117;
	int m_unk0118;
	float m_unk0119[6];
	float m_unk0120[6];
	// AMNOTE: The typed value, the text the GizmoNumKey commands type
	CUtlString m_unk0121;
	// AMNOTE: A '-' may be typed first: set by the constructor, cleared by the scale and box scale helpers
	bool m_unk0122;
	// AMNOTE: Set by unk108, cleared by unk1010
	bool m_unk0123;
};

// AMNOTE: Incomplete class, only the members the drags and the typed value use are known. The helper of
// GIZMO_MODE_TRANSLATE. A drag of an axis or a plane moves along it; every move keeps the translation in m_unk023 and
// its direction in m_unk024, which stay after the drag until the mode changes (unk0031 with true). Of its overrides,
// unk101 is true while m_unk024 is not zero, so a value can be typed once a drag has moved the gizmo; unk0035 reads the
// typed value with "%f" and moves by that length along m_unk024 minus m_unk023, so the drag's translation becomes the
// typed length; unk0037 posts EventGizmoLengthChanged_t; unk102 keeps the held handle in m_unk022 and unk103 runs unk021
// or unk022 and writes m_unk023 and m_unk024; unk0039 moves one grid step
class CTranslateGizmoHelper : public CBaseGizmoHelper
{
public:
	virtual ~CTranslateGizmoHelper();
	// AMNOTE: The drag on a plane facing pView, used for the free handle and by a drag a tool starts itself
	virtual void unk021( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos );
	// AMNOTE: The drag along an axis or on an axis plane
	virtual void unk022( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos );

public:
	Vector m_unk021;
	// AMNOTE: The handle of the last drag, -1 after a reset
	int m_unk022;
	// AMNOTE: The translation of the last drag (or of the last typed value)
	Vector m_unk023;
	// AMNOTE: The unit direction of m_unk023 as the drag last moved; zero after a reset
	Vector m_unk024;
	// AMNOTE: A drag a tool started through the gizmo (IGizmo::unk026) is running
	bool m_unk025;
	Vector m_unk026;
	bool m_unk027;
	bool m_unk028;
	bool m_unk029;
};

// AMNOTE: Incomplete class, only the size is known. The helper of GIZMO_MODE_PIVOT_TRANSLATE: the translation helper
// that moves the pivot; it overrides unk002, unk021 and unk022
class CPivotTranslateGizmoHelper : public CTranslateGizmoHelper
{
public:
	virtual void unk002( int nUnk, int nUnk2, const Vector &vecUnk, const Vector &vecPivot, const float *pUnk, const float *pUnk2,
		const matrix3x4_t &matTransform, const matrix3x4_t &matUnk ) override;
	virtual void unk0025( void *pUnk, void *pUnk2 ) override;
	virtual void unk0037( const char *pszText ) override;
	virtual ~CPivotTranslateGizmoHelper();
	virtual void unk021( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;
	virtual void unk022( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;

public:
	// AMNOTE: A 136-byte object the constructor creates with this helper and 5
	void *m_unk031;
	void *m_unk032;
	bool m_unk033;
};

// AMNOTE: Incomplete class, only the members the drags and the typed value use are known. The helper of
// GIZMO_MODE_SCALE
class CScaleGizmoHelper : public CBaseGizmoHelper
{
public:
	virtual void unk0025( void *pUnk, void *pUnk2 ) override;
	// AMNOTE: With true also forgets the handle of the last drag (m_unk022 = -1)
	virtual void unk0031( bool bReset ) override;
	// AMNOTE: Reads "%f" for the uniform handle 1 and a one-axis handle, else "%f<c>%f" or "%f" for both axes of the
	// handle's plane; the value is the new size, scaled from m_unk023, as one drag
	virtual void unk0035( IToolRenderableViewHost *pView ) override;
	// AMNOTE: Posts EventGizmoScaleChanged_t
	virtual void unk0037( const char *pszText ) override;
	virtual ~CScaleGizmoHelper();
	// AMNOTE: m_unk022 is not -1: a drag of a handle has begun since the mode was set
	virtual bool unk101() override { return m_unk022 != -1; }
	// AMNOTE: Keeps the held handle in m_unk022; empties the typed value
	virtual void unk102( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;
	virtual void unk103( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;
	virtual uint32 unk105() override;
	virtual void unk108() override;

public:
	Vector m_unk021;
	// AMNOTE: The handle of the last drag, -1 after a reset; 1 is the uniform handle
	int m_unk022;
	Vector m_unk023;
	float m_unk024[6];
	// AMNOTE: The position the last drag began at
	Vector2D m_unk025;
	// AMNOTE: Bounds, FLT_MAX and -FLT_MAX from the constructor
	Vector m_unk026;
	Vector m_unk027;
};

// AMNOTE: Incomplete class, only the members the drags and the typed value use are known. The helper of
// GIZMO_MODE_BOX_SCALE, which scales a box by its corner, edge and face handles
class CBoxScaleGizmoHelper : public CBaseGizmoHelper
{
public:
	virtual void unk0010() override;
	virtual bool unk0012( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;
	virtual void unk0017( bool bUnk ) override;
	virtual void unk0018( bool bUnk ) override;
	virtual void unk0025( void *pUnk, void *pUnk2 ) override;
	virtual void unk0030() override;
	// AMNOTE: With true also forgets the handle of the last drag (m_unk022 = -1)
	virtual void unk0031( bool bReset ) override;
	// AMNOTE: Reads "%f<c>%f" or "%f" as the new size along the held handle's axes, as one drag
	virtual void unk0035( IToolRenderableViewHost *pView ) override;
	// AMNOTE: Posts EventGizmoScaleChanged_t
	virtual void unk0037( const char *pszText ) override;
	virtual void unk0041( matrix3x4_t *pTransform ) override;
	virtual ~CBoxScaleGizmoHelper();
	// AMNOTE: m_unk022 is not -1: a drag of a handle has begun since the mode was set
	virtual bool unk101() override { return m_unk022 != -1; }
	// AMNOTE: Keeps the held handle in m_unk022 and its entry of m_unk025 in m_unk026; empties the typed value
	virtual void unk102( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;
	virtual void unk103( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;
	virtual void unk104() override;
	virtual uint32 unk105() override;
	virtual bool unk106() override;
	virtual void unk108() override;
	virtual void unk1010( uint32 nFlags ) override;

public:
	Vector m_unk021;
	// AMNOTE: The handle of the last drag, -1 after a reset
	int m_unk022;
	int m_unk023;
	float m_unk024[3];
	// AMNOTE: Six floats per handle
	float m_unk025[29][6];
	float m_unk026[4];
	uint8 m_unk027[8];
	float m_unk028[9];
	bool m_unk029;
	bool m_unk0210;
	bool m_unk0211;
};

// AMNOTE: Incomplete class, only the members the drags and the typed value use are known. The helper of
// GIZMO_MODE_ROTATE
class CRotateGizmoHelper : public CBaseGizmoHelper
{
public:
	virtual void unk0016() override;
	virtual void unk0025( void *pUnk, void *pUnk2 ) override;
	// AMNOTE: With true also forgets the handle of the last drag (m_unk024 = -1)
	virtual void unk0031( bool bReset ) override;
	// AMNOTE: Reads "%f" as the angle the last drag turned by (its sign kept from m_unk025), as one drag about the
	// handle's axis
	virtual void unk0035( IToolRenderableViewHost *pView ) override;
	// AMNOTE: Posts EventGizmoAngleChanged_t
	virtual void unk0037( const char *pszText ) override;
	virtual void unk0039( IToolRenderableViewHost *pView, int nDirection ) override;
	virtual ~CRotateGizmoHelper();
	// AMNOTE: m_unk024 is not -1: a drag of a handle has begun since the mode was set
	virtual bool unk101() override { return m_unk024 != -1; }
	// AMNOTE: Keeps the held handle in m_unk024 and the start position in m_unk022; empties the typed value
	virtual void unk102( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;
	virtual void unk103( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;
	virtual uint32 unk105() override;

public:
	Vector m_unk021;
	// AMNOTE: The position the last drag began at
	Vector2D m_unk022;
	uint8 m_unk023[8];
	// AMNOTE: The handle of the last drag, -1 after a reset
	int m_unk024;
	// AMNOTE: The angle of the last drag (or of the last typed value)
	float m_unk025;
	// AMNOTE: The axis of the last drag
	Vector m_unk026;
	uint8 m_unk027[4];
	Vector m_unk028;
	Vector m_unk029;
	Vector m_unk0210;
	uint8 m_unk0211[8];
};

// AMNOTE: A transform gizmo: one helper per GizmoMode_t, of which the current one gets the input; most virtuals forward
// to it
abstract_class IGizmo
{
public:
	// AMNOTE: Drops the current helper and calls unk009 of every helper
	virtual void unk001() = 0;
	// AMNOTE: The current helper's unk0010, then a redraw
	virtual void unk002() = 0;
	// AMNOTE: The current helper's unk0011, then hides the gizmo (unk006 with false) and releases the held handle
	virtual void unk003() = 0;
	// AMNOTE: The pointer moved over pView (the current helper's unk0012) while the gizmo is shown
	virtual bool unk004( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) = 0;
	// AMNOTE: The mode
	virtual GizmoMode_t unk005() = 0;
	// AMNOTE: Shows or hides the gizmo (the outer's unk005)
	virtual void unk006( bool bVisible ) = 0;
	// AMNOTE: The gizmo is shown (the outer's unk006)
	virtual bool unk007() = 0;
	// AMNOTE: Redraws (the outer's unk007)
	virtual void unk008() = 0;
	// AMNOTE: Sets the listener and the snap rules of every helper
	virtual void unk009( IGizmoListener *pListener, IGizmoSnapRules *pSnapRules ) = 0;
	// AMNOTE: Sets the mode and places the gizmo: a change of mode forgets the last drag of both helpers (their unk0031
	// with true); the other arguments go to the helper's unk002, matTransform and vecPivot are also kept here
	virtual void unk010( GizmoMode_t nMode, int nUnk, int nUnk2, const Vector &vecUnk, const Vector &vecPivot, const float *pUnk,
		const float *pUnk2, const matrix3x4_t &matTransform, const matrix3x4_t &matUnk ) = 0;
	// AMNOTE: Writes m_unk017 to pTransform
	virtual void unk011( matrix3x4_t *pTransform ) = 0;
	// AMNOTE: The current helper's unk0041, m_unk017 without one
	virtual void unk012( matrix3x4_t *pTransform ) = 0;
	virtual void unk013( bool bUnk ) = 0;
	virtual bool unk014() = 0;
	// AMNOTE: unk015 to unk019 are the current helper's unk004 to unk008
	virtual Vector unk015() = 0;
	virtual Vector unk016() = 0;
	virtual void unk017( const Vector &vecPivot ) = 0;
	virtual void unk018() = 0;
	virtual Vector unk019() = 0;
	// AMNOTE: unk020 to unk022 are the current helper's press, move and release (unk0013 to unk0015) while the gizmo is
	// shown
	virtual void unk020( IToolRenderableViewHost *pView, const Vector2D &vecPos ) = 0;
	virtual void unk021( IToolRenderableViewHost *pView, const Vector2D &vecPos ) = 0;
	virtual void unk022( IToolRenderableViewHost *pView ) = 0;
	// AMNOTE: unk023 to unk025 are the current helper's unk0020 to unk0022
	virtual void unk023( int nHandle ) = 0;
	virtual int unk024() = 0;
	virtual bool unk025() = 0;
	// AMNOTE: unk026 to unk028 are a translation drag a tool runs itself: begin, move and end on the translation helper,
	// which is placed where the current helper is for the drag
	virtual void unk026( IToolRenderableViewHost *pView, const void *pUnk, const Vector &vecPivot ) = 0;
	virtual void unk027( IToolRenderableViewHost *pView, const void *pUnk ) = 0;
	virtual void unk028() = 0;
	// AMNOTE: The current helper's unk0024
	virtual void unk029( const Vector &vecUnk ) = 0;
	// AMNOTE: The handle under vecPos in pView (the outer's unk004)
	virtual int unk030( IToolRenderableViewHost *pView, const Vector2D &vecPos ) = 0;
	// AMNOTE: The current helper's unk0029
	virtual int unk031( const Vector &vecUnk, float flUnk ) = 0;
	// AMNOTE: The current helper's unk0028
	virtual void unk032( const float *pUnk, const float *pUnk2 ) = 0;
	// AMNOTE: Smaller and larger (the outer's unk002 and unk003)
	virtual void unk033() = 0;
	virtual void unk034() = 0;
	// AMNOTE: The current helper's debugging hook (unk0030)
	virtual void unk035() = 0;
	// AMNOTE: unk036 to unk040 are the current helper's typed value (unk0032 to unk0036): set, type a character, empty,
	// apply in a view, read
	virtual void unk036( const char *pszText ) = 0;
	virtual void unk037( char c ) = 0;
	virtual void unk038() = 0;
	virtual void unk039( IToolRenderableViewHost *pView ) = 0;
	virtual void unk040( CUtlString *pText ) = 0;
	// AMNOTE: One nudge step in nDirection (the selection tool's NudgeDirection_t) in pView's frame with the helper of
	// nMode, GIZMO_MODE_TRANSLATE or GIZMO_MODE_ROTATE when that is not the current mode (the current helper's unk0039)
	virtual void unk041( IToolRenderableViewHost *pView, GizmoMode_t nMode, int nDirection ) = 0;
	// AMNOTE: The outer's unk001
	virtual uint32 unk042() = 0;
	// AMNOTE: Redraws (the outer's unk007)
	virtual void unk043() = 0;
};

// AMNOTE: Incomplete class, only the mode, the helpers and the modifier state are known. The gizmo of a tool; Hammer's
// CGizmoHelper holds one and is its outer. A program sets the mode with unk010, types with unk036 or unk037 and applies
// with unk039
class CGizmo : public IGizmo
{
public:
	virtual void unk001() override;
	virtual void unk002() override;
	virtual void unk003() override;
	virtual bool unk004( IToolRenderableViewHost *pView, int nUnk, const Vector2D &vecPos ) override;
	virtual GizmoMode_t unk005() override { return m_unk012; }
	virtual void unk006( bool bVisible ) override;
	virtual bool unk007() override;
	virtual void unk008() override;
	virtual void unk009( IGizmoListener *pListener, IGizmoSnapRules *pSnapRules ) override;
	virtual void unk010( GizmoMode_t nMode, int nUnk, int nUnk2, const Vector &vecUnk, const Vector &vecPivot, const float *pUnk,
		const float *pUnk2, const matrix3x4_t &matTransform, const matrix3x4_t &matUnk ) override;
	virtual void unk011( matrix3x4_t *pTransform ) override { *pTransform = m_unk017; }
	virtual void unk012( matrix3x4_t *pTransform ) override;
	virtual void unk013( bool bUnk ) override { m_unk013 = bUnk; }
	virtual bool unk014() override { return m_unk013; }
	virtual Vector unk015() override;
	virtual Vector unk016() override;
	virtual void unk017( const Vector &vecPivot ) override;
	virtual void unk018() override;
	virtual Vector unk019() override;
	virtual void unk020( IToolRenderableViewHost *pView, const Vector2D &vecPos ) override;
	virtual void unk021( IToolRenderableViewHost *pView, const Vector2D &vecPos ) override;
	virtual void unk022( IToolRenderableViewHost *pView ) override;
	virtual void unk023( int nHandle ) override;
	virtual int unk024() override;
	virtual bool unk025() override;
	virtual void unk026( IToolRenderableViewHost *pView, const void *pUnk, const Vector &vecPivot ) override;
	virtual void unk027( IToolRenderableViewHost *pView, const void *pUnk ) override;
	virtual void unk028() override;
	virtual void unk029( const Vector &vecUnk ) override;
	virtual int unk030( IToolRenderableViewHost *pView, const Vector2D &vecPos ) override;
	virtual int unk031( const Vector &vecUnk, float flUnk ) override;
	virtual void unk032( const float *pUnk, const float *pUnk2 ) override;
	virtual void unk033() override;
	virtual void unk034() override;
	virtual void unk035() override;
	virtual void unk036( const char *pszText ) override;
	virtual void unk037( char c ) override;
	virtual void unk038() override;
	virtual void unk039( IToolRenderableViewHost *pView ) override;
	virtual void unk040( CUtlString *pText ) override;
	virtual void unk041( IToolRenderableViewHost *pView, GizmoMode_t nMode, int nDirection ) override;
	virtual uint32 unk042() override;
	virtual void unk043() override;

public:
	IGizmoOuter *m_unk011;
	GizmoMode_t m_unk012;
	bool m_unk013;
	// AMNOTE: The modifiers the GizmoManipulator commands pass: LockedManipulation, AlternateManipulation and
	// ToggleSnapping (which inverts the snapping while held); a change of the first two empties the typed value
	bool m_unk014;
	bool m_unk015;
	bool m_unk016;
	// AMNOTE: The transform the gizmo was placed with (unk010)
	matrix3x4_t m_unk017;
	// AMNOTE: The pivot the gizmo was placed with (unk010)
	Vector m_unk018;
	// AMNOTE: The current helper, the one of m_unk012
	IGizmoHelper *m_unk019;
	// AMNOTE: m_unk0110 to m_unk0114 are the helpers, held in place: a CTranslateGizmoHelper, a
	// CPivotTranslateGizmoHelper, a CScaleGizmoHelper, a CBoxScaleGizmoHelper and a CRotateGizmoHelper
	uint8 m_unk0110[0x280];
	uint8 m_unk0111[0x298];
	uint8 m_unk0112[0x298];
	uint8 m_unk0113[0x558];
	uint8 m_unk0114[0x2A0];
};

#endif // TOOLSCENE_GIZMOLIB_GIZMO_H
