//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The material editor tool (met): the tool system and the material it edits
//
//===========================================================================//

#ifndef MATERIALEDITOR_H
#define MATERIALEDITOR_H
#ifdef _WIN32
#pragma once
#endif

#include "assetsystem/iassetsystem.h"
#include "materialsystem2/imaterialsystem2.h"
#include "tier0/fileio.h"
#include "tier0/interface.h"
#include "tier0/keyvalues3.h"
#include "tier0/utlbuffer.h"
#include "tier0/utlcommon.h"
#include "tier0/utllinkedlist.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "toolutils2/baseeditorapp.h"

class KeyValues;
class CQMaterialEditor;
class CQMaterialWidget;
class CQVariableControl;
class CQFeaturesList;
class CQFeaturesWindow;
class CQVariablesWindow;
class CQStateCaptureWindow;
class CQStateCaptureWidget;
class CVfxMaterialParamStackMachineBuilder;
class QLayout;
class QTabWidget;
class QWidget;

// AMNOTE: Placeholder name; EMaterialVariable_t::m_unk002. The enumerators follow the editor's own
// UI type names (Unknown, Slider, Color, Texture, ...)
enum MetVariableUiType_t
{
	MET_UI_TYPE_UNKNOWN = 0,
	MET_UI_TYPE_SLIDER = 1,
	MET_UI_TYPE_COLOR = 2,
	MET_UI_TYPE_TEXTURE = 3,
	MET_UI_TYPE_VECTOR_TEXT = 4,
	MET_UI_TYPE_CHECK_BOX = 5,
	MET_UI_TYPE_ENUM = 6,
	MET_UI_TYPE_LAYER_REFERENCE = 7,
	MET_UI_TYPE_HEIGHT_BLEND = 8,
	MET_UI_TYPE_COLOR_CORRECTION = 9,
	MET_UI_TYPE_SPAN = 10,
	MET_UI_TYPE_ANGULAR_SPAN = 11,
	MET_UI_TYPE_HEIGHT_CORRECTION = 12,
	MET_UI_TYPE_SUBSURFACE_PROFILE = 13,
	MET_UI_TYPE_DIRECTION_3D = 14,
};

// A variable of the material's shader, with its value in the material
struct EMaterialVariable_t
{
	// AMNOTE: The key in the .vmat
	CUtlString m_Name;
	CUtlString m_ExportName;
	CUtlString m_UiName;
	CUtlString m_UiOptions;
	// AMNOTE: The current shader uses the variable; only such variables are written
	bool m_bEnabled;
	bool m_bHidden;
	// AMNOTE: Set by the constructor
	bool m_unk001;
	// AMNOTE: The variable's UI type, a MetVariableUiType_t (an index into the editor's UI type names)
	int m_unk002;
	CUtlString m_EnumLabel;
	// AMNOTE: -1 for none
	int m_nLayerId;
	bool m_bLayerAllowOverride;
	bool m_bLayerReference;
	CUtlString m_inheritedValue;
	CUtlString m_inheritedValueSource;
	CUtlString m_Group;
	CUtlString m_SubGroup;
	int m_nSortKeyGroup;
	int m_nSortKeySubGroup;
	int m_nSortKeyVariable;
	CUtlString m_error;
	CUtlString m_expression;
	CUtlString m_referencedExpressionPath;
	CUtlString m_referencedValuePath;
	int m_nElements;
	// AMNOTE: The value as it is written into the .vmat
	CUtlString m_value;
	CUtlString m_default;
	CUtlString m_min;
	CUtlString m_max;
	CUtlString m_step;
	CUtlString m_precision;
	bool m_bInitialTextureInput;
	int m_nTextureAutoFillCount;
	CUtlString m_alternateInput;
	CUtlString m_defaultColor;
	CUtlString m_defaultInput;
	CUtlString m_textureSuffix;
	CUtlString m_defaultSlider;
	float m_fDefaultSlider[2];
};

// A layer of a layered shader
struct EMaterialLayer_t
{
	CUtlVector< CUtlString > m_VariableNames;
	// AMNOTE: The engine's element type is std::pair< CUtlString, CUtlString >
	CUtlVector< CUtlKeyValuePair< CUtlString, CUtlString > > m_HiddenVariableUiNames;
	int m_ReferenceVariableIndex;
	CUtlString m_RefType;
	CUtlString m_RefFileEnding;
	bool m_bActive;
	KeyValues3 inheritedVariableValues;
	KeyValues3 inheritedVariableSources;
};

// The variables and layers of a material
struct EMaterialVariables_t
{
	bool m_bIsLayeredShader;
	CUtlVector< EMaterialVariable_t > m_Variables;
	CUtlVector< EMaterialLayer_t > m_Layers;
	// AMNOTE: Owned
	void *m_unk001;
	// AMNOTE: Owned
	KeyValues3 *m_unk002;
};

// AMNOTE: Placeholder name; an option of a feature
struct MetFeatureOptionUnk_t
{
	// AMNOTE: The shader's rules allow the option
	bool m_unk001;
	// AMNOTE: The index of the shader rule that refuses the option, -1 for none
	int m_unk002;
	// AMNOTE: The option's name, written as the comment after the feature's value
	CUtlString m_unk003;
};

// AMNOTE: Placeholder name; a feature (F_*) of the material's shader, with its value in the material
struct MetFeatureUnk_t
{
	int m_unk001;
	// AMNOTE: The key in the .vmat
	CUtlString m_unk002;
	CUtlString m_unk003;
	// AMNOTE: The group the feature is listed and written under
	CUtlString m_unk004;
	// AMNOTE: The first value; the feature is written only when its value differs from it
	int m_unk005;
	// AMNOTE: The value
	int m_unk006;
	int m_unk007;
	// AMNOTE: Some option of the feature is allowed by the shader's rules
	uint8 m_unk008;
	// AMNOTE: The feature is a check box (else a group of options); a check box writes no option comment
	bool m_unk009;
	// AMNOTE: For a check box, the index of the shader rule that refuses checking it, -1 for none
	int m_unk0010;
	// AMNOTE: One per value, indexed by the value minus the first value
	CUtlVector< MetFeatureOptionUnk_t > m_unk0011;
};

// AMNOTE: Placeholder name; the features of a material
struct MetFeatureListUnk_t
{
	CUtlString m_unk001;
	CUtlVector< MetFeatureUnk_t > m_unk002;
};

// AMNOTE: Placeholder name; a shader the editor has looked up, a node of its shader list. A free node's m_unk004
// points to itself
struct MetShaderNodeUnk_t
{
	// AMNOTE: The shader name without its .vfx extension
	CUtlString m_unk001;
	// AMNOTE: The shader's CVfx object; null when the shader could not be loaded
	void *m_unk002;
	void *m_unk003;
	MetShaderNodeUnk_t *m_unk004;
	MetShaderNodeUnk_t *m_unk005;
};

// AMNOTE: Placeholder name; MetShaderAttributeUnk_t::m_unk003, the types the editor reads
enum MetShaderAttributeType_t
{
	// AMNOTE: The value is read as an int (MaterialLayerCount)
	MET_SHADER_ATTRIBUTE_INT = 5,
	// AMNOTE: The value is read as a byte, non-zero for true (SupportsMappingDimensions)
	MET_SHADER_ATTRIBUTE_BYTE = 9,
};

// AMNOTE: Placeholder name; an attribute the material's shader declares (for example SupportsMappingDimensions)
struct MetShaderAttributeUnk_t
{
	// AMNOTE: The attribute's name
	CBufferString m_unk001;
	uint8 m_unk002[28];
	// AMNOTE: The type, a MetShaderAttributeType_t
	int m_unk003;
	uint8 m_unk004[4];
	// AMNOTE: Non-zero when the value is an expression
	int m_unk005;
	// AMNOTE: The value: a byte for type 9, an int for type 5
	uint8 m_unk006[32];
};

// AMNOTE: Placeholder name; a material open in the editor. The editor window keeps them in a linked list whose
// nodes put the previous and the next node after the material
struct MetMaterialUnk_t
{
	IAsset *m_unk001;
	// AMNOTE: The material's panel
	CQMaterialWidget *m_unk002;
	// AMNOTE: While it exists, the asset's automatic recompile is suppressed (IAsset::SetAutoRecompileSuppressed)
	void *m_unk003;
	uint8 m_unk004;
	// AMNOTE: The file path
	CUtlString m_unk005;
	// AMNOTE: The shader name without its .vfx extension
	CUtlString m_unk006;
	// AMNOTE: The shader's node in the editor's shader list, -1 for none
	MetShaderNodeUnk_t *m_unk007;
	// AMNOTE: The file text as first read
	CUtlString m_unk008;
	MetFeatureListUnk_t *m_unk009;
	EMaterialVariables_t *m_unk0010;
	void *m_unk0011;
	void *m_unk0012;
	KeyValues3 *m_unk0013;
	// AMNOTE: The file's "StateHistory" block
	KeyValues3 *m_unk0014;
	// AMNOTE: The file's "VariableState" block
	KeyValues3 *m_unk0015;
	CUtlString m_unk0016;
	CUtlString m_unk0017;
	// AMNOTE: The "Attributes", "SystemAttributes", "DecalAttributes" and "ToolAttributes" blocks: name, value. The
	// engine's element type is std::pair< CUtlString, CUtlString >
	CUtlVector< CUtlKeyValuePair< CUtlString, CUtlString > > m_unk0018;
	CUtlVector< CUtlKeyValuePair< CUtlString, CUtlString > > m_unk0019;
	CUtlVector< CUtlKeyValuePair< CUtlString, CUtlString > > m_unk0020;
	CUtlVector< CUtlKeyValuePair< CUtlString, CUtlString > > m_unk0021;
	// AMNOTE: The shader's attributes
	CUtlVector< MetShaderAttributeUnk_t > m_unk0022;
	// AMNOTE: The load status: 0 loaded, -1 the asset has no source in CONTENT, -2 the file could not be read,
	// -3 not text or not parsed, -4 no shader key
	int m_unk0023;
	// AMNOTE: The log of the last compile, as its buffered logging listener writes it: per message the channel and
	// the severity, the colour, then the text with its terminating null
	CUtlBuffer m_unk0024;
	// AMNOTE: Set when the last compile failed
	bool m_unk0025;
	// AMNOTE: The highest severity the last compile logged, at least 2
	int m_unk0026;
	// AMNOTE: When the next automatic History capture is due
	float m_unk0027;
	// AMNOTE: Counts the modifications; 0 after a load
	int m_unk0028;
	// AMNOTE: Set once the material has been the active one
	bool m_unk0029;
	// AMNOTE: Compiled in memory since the last disk compile
	bool m_unk0030;
	// AMNOTE: The material has unsaved changes
	bool m_unk0031;
	// AMNOTE: Written to disk, the disk compile is pending
	bool m_unk0032;
	// AMNOTE: The material has no file yet
	bool m_unk0033;
	// AMNOTE: Its panels are rebuilt when it next becomes the active material
	bool m_unk0034;
	uint8 m_unk0035;
	// AMNOTE: Compilation suppressed; also set while the material is being closed
	bool m_unk0036;
	// AMNOTE: The file resolves in CONTENT
	bool m_unk0037;
	bool m_unk0038;
	// AMNOTE: The file is in a read-only mod
	bool m_unk0039;
	// AMNOTE: The file is its asset's content file
	bool m_unk0040;
	bool m_unk0041;
	bool m_unk0042;
};

// AMNOTE: Placeholder name; a node of the editor window's material list. A free node's m_unk002 points to itself
struct MetMaterialNodeUnk_t
{
	MetMaterialUnk_t m_unk001;
	MetMaterialNodeUnk_t *m_unk002;
	MetMaterialNodeUnk_t *m_unk003;
};

// AMNOTE: Placeholder name; an entry of the editor window's two update queues
struct MetMaterialUpdateUnk_t
{
	MetMaterialUnk_t *m_unk001;
	// AMNOTE: The change is final
	bool m_unk002;
	// AMNOTE: The variable and its value for a single-variable update; empty for a recompile
	CUtlString m_unk003;
	CUtlString m_unk004;
};

// AMNOTE: Placeholder name; the editor window's list of open materials, its nodes taken from a pool
struct MetMaterialListUnk_t
{
	MetMaterialNodeUnk_t *m_unk001;
	MetMaterialNodeUnk_t *m_unk002;
	// AMNOTE: The free nodes
	MetMaterialNodeUnk_t *m_unk003;
	int m_unk004;
	uint8 m_unk005[28];

	// AMNOTE: Takes a node from the pool, links it at the tail and clears its material
	MetMaterialUnk_t *AllocMaterial();
};

// AMNOTE: Placeholder name; the editor window's list of the shaders looked up so far, its nodes taken from a pool
struct MetShaderListUnk_t
{
	MetShaderNodeUnk_t *m_unk001;
	MetShaderNodeUnk_t *m_unk002;
	// AMNOTE: The free nodes
	MetShaderNodeUnk_t *m_unk003;
	int m_unk004;
	uint8 m_unk005[28];
};

// AMNOTE: Placeholder name
struct MetRenderAttributeTestUnk_t
{
	CUtlString m_unk001;
	// AMNOTE: Copied as one 128-bit value
	uint8 m_unk002[16];
};

// A change of one variable, sent by a variable control. Passed by value: the receiver destroys it
// AMNOTE: Placeholder name; VariableChange_t::m_unk001
enum MetVariableChangeType_t
{
	MET_VARIABLE_CHANGE_VALUE = 0,
	MET_VARIABLE_CHANGE_REFERENCE = 1,
	MET_VARIABLE_CHANGE_SAVE_TO_REFERENCE = 2,
	MET_VARIABLE_CHANGE_EXPRESSION = 3,
	MET_VARIABLE_CHANGE_RENDER_ATTRIBUTE_TEST = 4,
	MET_VARIABLE_CHANGE_AUTO_FILL = 5,
	MET_VARIABLE_CHANGE_AUTO_FILL_GROUP = 6,
	MET_VARIABLE_CHANGE_AUTO_FILL_RESOLUTION = 7,
};

struct VariableChange_t
{
	// AMNOTE: The change's type, a MetVariableChangeType_t
	int m_unk001;
	// AMNOTE: The variable's name
	CUtlString m_unk002;
	// AMNOTE: The value text; the expression for type 3
	CUtlString m_unk003;
	CUtlString m_unk004;
	// AMNOTE: The sending control's index in its variables page
	int m_unk005;
	// AMNOTE: False while the user is still dragging or previewing
	bool m_unk006;
	// AMNOTE: The reference path (types 1, 2)
	CUtlString m_unk007;
	// AMNOTE: The render attribute test values (type 4): name, value
	CUtlVector< MetRenderAttributeTestUnk_t > m_unk008;
	// AMNOTE: The resolution (type 7)
	int m_unk009;
};

// AMNOTE: Placeholder name
enum MetResolveReferenceResult_t
{
	MET_RESOLVE_REFERENCE_NOT_A_REFERENCE = 0,
	MET_RESOLVE_REFERENCE_RESOLVED = 1,
	MET_RESOLVE_REFERENCE_ERROR = 2,
};

// AMNOTE: Placeholder name; the keys of a texture's settings file
enum MetTextureSettingId_t
{
	MET_TEXTURE_SETTING_UNK000 = 0,
	MET_TEXTURE_SETTING_CLAMPU,
	MET_TEXTURE_SETTING_CLAMPV,
	MET_TEXTURE_SETTING_CLAMPW,
	MET_TEXTURE_SETTING_NOCOMPRESS,
	MET_TEXTURE_SETTING_FORCEBC3,
	MET_TEXTURE_SETTING_NOLOD,
	MET_TEXTURE_SETTING_MAXRES,
	MET_TEXTURE_SETTING_MIP_ALGORITHM,
	MET_TEXTURE_SETTING_MIP_FILTER_STRENGTH,
	MET_TEXTURE_SETTING_NOMIP,
	MET_TEXTURE_SETTING_LEGACY_SOURCE1_INVERTED_NORMAL,
	MET_TEXTURE_SETTING_BRIGHTNESS,
	MET_TEXTURE_SETTING_BRIGHTNESS_OFFSET,
	MET_TEXTURE_SETTING_UNK014,
	MET_TEXTURE_SETTING_MINIMUM_ENCODE_QUALITY,
};

// AMNOTE: Placeholder name; one value of a texture's settings file
struct MetTextureSettingUnk_t
{
	int m_unk001;
	float m_unk002;
	CUtlString m_unk003;
	MetTextureSettingId_t m_unk004;
};

// AMNOTE: Placeholder name; a texture's settings file (<texture>.txt), as the texture settings dialog edits it
struct MetTextureSettingsUnk_t
{
	// AMNOTE: One entry per key of the settings table, in table order
	CUtlVector< MetTextureSettingUnk_t > m_unk001;
	// AMNOTE: The settings file exists in CONTENT
	bool m_unk002;
	// AMNOTE: The settings file's full path
	CUtlString m_unk003;
	// AMNOTE: The material that is recompiled after a write
	MetMaterialUnk_t *m_unk004;
	// AMNOTE: The texture path, as the variable holds it
	CUtlString m_unk005;

	// AMNOTE: Fills the entries from the settings file, or the defaults
	bool Read();
	// AMNOTE: Writes the entries that differ from the defaults, queues the material's recompile while the editor's
	// update flag is set; shows a warning box when the texture path is unclear or the write fails
	bool Write( CQMaterialEditor *pEditor );
	// AMNOTE: The settings file's full path, empty when the texture path does not resolve; returns whether the file
	// exists
	bool GetPath( CUtlString *pPath, bool *pbExistsInContent );
};

// AMNOTE: The number of rows of the texture settings key table
constexpr int MET_TEXTURE_SETTING_ROW_COUNT = 20;

// AMNOTE: Placeholder name; one row of the texture settings key table, 20 rows (the first row of each section is a
// header without a key)
struct MetTextureSettingRowUnk_t
{
	// AMNOTE: The setting's id; 14 for a section header
	int m_unk001;
	// AMNOTE: The label the dialog shows
	const char *m_unk002;
	// AMNOTE: The key in the settings file, NULL for a section header
	const char *m_unk003;
	// AMNOTE: 0 section header, 1 check box (int), 2 combo box (int), 3 float, 4 string
	int m_unk004;
	// AMNOTE: The default of an int row
	int m_unk005;
	// AMNOTE: The default of a float row
	float m_unk006;
	// AMNOTE: The default of a string row
	const char *m_unk007;
};

// AMNOTE: Placeholder name; one function of the expression compiler's function table, a table that ends with a
// row whose name is NULL
struct MetExpressionFunctionUnk_t
{
	const char *m_unk001;
	// AMNOTE: The argument count
	int m_unk002;
	int m_unk003;
	void *m_unk004;
};

// AMNOTE: Incomplete class: the Qt base and the members before the variable's name are not declared
class CQVariableControl
{
public:
	uint8 m_unk001[64];
	// AMNOTE: The variable it edits
	CUtlString m_unk002;
	uint8 m_unk003[16];
	// AMNOTE: Its index in the variables page, sent in VariableChange_t
	int m_unk004;
};

// AMNOTE: Incomplete class: the QScrollArea base is not declared. A scrolling column of widgets
class CQWidgetList
{
public:
	uint8 m_unk001[48];
	QLayout *m_unk002;
	// AMNOTE: The widget inside the scroll area that holds the column
	QWidget *m_unk003;
	// AMNOTE: The widgets of the column in order; a page of variables holds a CQVariableControl per shown variable
	// and labels, which are not controls
	CUtlVector< QWidget * > m_unk004;
};

// AMNOTE: Incomplete class: the Qt base is not declared. The variables page lists one control per variable
class CQVariablesWindow
{
public:
	uint8 m_unk001[56];
	CQMaterialEditor *m_unk002;
	MetMaterialUnk_t *m_unk003;
	uint8 m_unk004[16];
	// AMNOTE: The window's tabs; changes are applied only while the variables page is the current one
	QTabWidget *m_unk005;
	// AMNOTE: The variables page; a control's index in VariableChange_t is its index in the page's widgets
	CQWidgetList *m_unk006;

	// AMNOTE: Applies a change sent by one of its controls
	void OnVariableChanged( MetMaterialUnk_t *pMaterial, VariableChange_t change );
};

// AMNOTE: Incomplete class: the Qt base is not declared. One button or radio group per feature
class CQFeaturesList
{
public:
	uint8 m_unk001[48];
	CQMaterialEditor *m_unk002;
	MetMaterialUnk_t *m_unk003;
	uint8 m_unk004[8];
	// AMNOTE: The features' values, indexed by the feature's index: the count, then the values
	int m_unk005;
	int *m_unk006;
	uint8 m_unk007[8];
	// AMNOTE: Per feature: set when the shader's rules leave an option selectable: the count, then the flags
	int m_unk008;
	int *m_unk009;

	// AMNOTE: Lets the shader's rules constrain the features' values, updates the buttons, writes the values into
	// the material's features and emits SIG_FeaturesChanged
	void ApplyFeatureRules();
};

// AMNOTE: Incomplete class: the Qt base is not declared
class CQFeaturesWindow
{
public:
	uint8 m_unk001[48];
	CQMaterialEditor *m_unk002;
	MetMaterialUnk_t *m_unk003;
	uint8 m_unk004[32];
	CQFeaturesList *m_unk005;
};

// AMNOTE: Incomplete class: the Qt base is not declared. One per open material: its features, variables and
// History panels
class CQMaterialWidget
{
public:
	uint8 m_unk001[52];
	// AMNOTE: The material's row in the Assets window
	int m_unk002;
	CQFeaturesWindow *m_unk003;
	CQVariablesWindow *m_unk004;
	// AMNOTE: The material's History; the editor's History panel shows the active material's
	CQStateCaptureWindow *m_unk005;
	CQMaterialEditor *m_unk006;
	MetMaterialUnk_t *m_unk007;
};

// AMNOTE: Incomplete class: the QWidget base is not declared. One History capture
class CQStateCaptureWidget
{
public:
	uint8 m_unk001[48];
	// AMNOTE: The capture's annotation
	CUtlString m_unk002;
	// AMNOTE: The selected capture
	bool m_unk003;
	// AMNOTE: A favourite
	bool m_unk004;
	// AMNOTE: Loaded or pasted, or no image was rendered for it
	bool m_unk005;
	uint8 m_unk006[77];
	// AMNOTE: The material's text at the capture
	CUtlBuffer m_unk007;
	// AMNOTE: The full-size image, the window and two members cleared when the image is set
	uint8 m_unk008[56];

	// AMNOTE: Marks the capture as a favourite and updates its icon
	void SetFavorite( bool bFavorite );
	// AMNOTE: Sets the capture's annotation and updates its icon
	void SetAnnotation( const CUtlString *pAnnotation );
};

// AMNOTE: Incomplete class: the QScrollArea base is not declared. A scrolling row of widgets; a class of its own
// (RTTI: CQHorizontalWidgetList, QScrollArea its base), not a CQWidgetList. The History keeps its captures in one
class CQHorizontalWidgetList
{
public:
	uint8 m_unk001[64];
	// AMNOTE: The widgets of the row in order (the History reads its count and array here)
	CUtlVector< QWidget * > m_unk002;
};

// AMNOTE: Incomplete class: the Qt base is not declared. A material's History: its captures, oldest first
class CQStateCaptureWindow
{
public:
	uint8 m_unk001[48];
	CQMaterialEditor *m_unk002;
	MetMaterialUnk_t *m_unk003;
	uint8 m_unk004[24];
	// AMNOTE: The captures, CQStateCaptureWidget objects in order
	CQHorizontalWidgetList *m_unk005;
	// AMNOTE: The selected capture, null for none
	CQStateCaptureWidget *m_unk006;

	// AMNOTE: Takes a capture of the material's text and preview. An automatic one is skipped when only manual
	// captures are allowed and the material changed; without bForce one is taken only when the material changed
	// since the last one or there is none yet
	void CaptureState( bool bAutomatic, bool bForce );
	// AMNOTE: Selects a capture, null for none; bLoad loads its text back into the material
	bool SelectState( CQStateCaptureWidget *pCapture, bool bLoad );
	void OnClearAllAction();
};

// AMNOTE: Incomplete class. Builds the stack machine program of a material's dynamic expression
class CVfxMaterialParamStackMachineBuilder
{
public:
	CVfxMaterialParamStackMachineBuilder();
	virtual ~CVfxMaterialParamStackMachineBuilder();

	uint8 m_unk001[176];
	// AMNOTE: The parser's message after a failed parse
	CUtlString m_unk002;
	uint8 m_unk003[64];
};

// AMNOTE: Incomplete class: the QMainWindow base and most members are not declared. The material editor's main
// window; it holds several materials, one per tab
class CQMaterialEditor
{
public:
	uint8 m_unk001[384];
	// AMNOTE: The open materials
	MetMaterialListUnk_t m_unk002;
	// AMNOTE: The shaders looked up so far
	MetShaderListUnk_t m_unk003;
	// AMNOTE: The materials to recompile in memory
	CUtlVector< MetMaterialUpdateUnk_t * > m_unk004;
	// AMNOTE: The single-variable updates of the loaded materials
	CUtlVector< MetMaterialUpdateUnk_t * > m_unk005;
	// AMNOTE: The materials whose automatic History capture is due
	CUtlVector< MetMaterialUnk_t * > m_unk006;
	// AMNOTE: The active material, -1 for none
	MetMaterialUnk_t *m_unk007;
	// AMNOTE: The window's number
	uint8 m_unk008;
	uint8 m_unk009[47];
	// AMNOTE: The answer to the last "modified" prompt of a multiple close
	int m_unk0010;
	// AMNOTE: Edits queue recompiles and variable updates only while it is set; set by the constructor
	bool m_unk0011;
	uint8 m_unk0012[3];
	CUtlBuffer m_unk0013;
	// AMNOTE: Set while the recent files are not updated
	bool m_unk0014;

	// AMNOTE: Reads the material's file (when it is not untitled) into the material, creates its panels
	bool LoadMaterial( MetMaterialUnk_t *pMaterial, const char *pszPath, bool bUntitled );
	bool LoadMaterialFromBuffer( MetMaterialUnk_t *pMaterial, CUtlBuffer *pBuffer, bool bUnk );
	// AMNOTE: Returns the open material of the asset's path (pPath without an asset), else opens it; -1 when it
	// cannot. Does not make it the active one
	MetMaterialUnk_t *OpenMaterial( IAsset *pAsset, const CUtlString *pPath );
	void SetActiveMaterial( MetMaterialUnk_t *pMaterial );
	// AMNOTE: Writes the material to its file, or an untitled one to pszNewPath; only an untitled one is then
	// compiled from disk, a saved one is left to CompileMaterial (or CloseMaterial). False when nothing was written;
	// an untitled material without pszNewPath is not saved
	bool SaveMaterial( MetMaterialUnk_t *pMaterial, const char *pszNewPath );
	// AMNOTE: Compiles the material in memory (bInMemory) or its file from disk (asset RecompileAsset, mode bUnk + 1,
	// notifications suppressed) when it is its asset's content file; keeps the log, its line count and whether the
	// compile failed in the material, and clears its written-but-not-compiled flag. A saved material is compiled from
	// disk here, not by SaveMaterial; CloseMaterial compiles one that is still pending. bCapture takes a History
	// capture; bReleaseSuppress first ends the suppression of the asset's automatic recompile. False when the compile
	// failed
	bool CompileMaterial( MetMaterialUnk_t *pMaterial, bool bInMemory, bool bUnk, bool bCapture, bool bReleaseSuppress );
	// AMNOTE: Without bNoPrompt a modified material asks whether to save; compiles a written material that is not
	// compiled yet, removes the material and its panels and makes the first open material the active one
	bool CloseMaterial( MetMaterialUnk_t *pMaterial, bool bMultiple, bool bNoPrompt );
	// AMNOTE: Sets the material's shader and rebuilds its features and variables for it, keeping the values
	void SetMaterialShader( MetMaterialUnk_t *pMaterial, const CUtlString *pShader );
	// AMNOTE: Never null; the shader could not be loaded when the node's CVfx object is null
	MetShaderNodeUnk_t *FindOrLoadShader( const CUtlString *pShader );

	// AMNOTE: Sets a key of the material's SystemAttributes, only when the value differs; marks the material modified
	// and, while the update flag is set, queues a recompile. Nothing for an empty key
	void SetSystemAttribute( MetMaterialUnk_t *pMaterial, const char *pszKey, const char *pszValue );
	// AMNOTE: Removes a key of the SystemAttributes (case-insensitive); nothing happens when it is absent
	void RemoveSystemAttribute( MetMaterialUnk_t *pMaterial, const char *pszKey );
	// AMNOTE: As SetSystemAttribute, for the DecalAttributes
	void SetDecalAttribute( MetMaterialUnk_t *pMaterial, const char *pszKey, const char *pszValue );
	void RemoveDecalAttribute( MetMaterialUnk_t *pMaterial, const char *pszKey );
	// AMNOTE: As SetSystemAttribute, for the ToolAttributes
	void SetToolAttribute( MetMaterialUnk_t *pMaterial, const char *pszKey, const char *pszValue );
	void RemoveToolAttribute( MetMaterialUnk_t *pMaterial, const char *pszKey );
	// AMNOTE: Counts the modification and sets the modified flag; refreshes the material's row, tab, preview and title
	void MarkMaterialModified( MetMaterialUnk_t *pMaterial, bool bUnk );
	// AMNOTE: While the update flag is set: a recompile of the material (pszVariable NULL) or an update of one variable
	// of the loaded material, both taken in the next frame
	void QueueMaterialUpdate( MetMaterialUnk_t *pMaterial, bool bFinal, const char *pszVariable, const char *pszValue );
	// AMNOTE: Writes the material as KeyValues text; pszGroup limits it to one variable group
	bool WriteMaterialText( MetMaterialUnk_t *pMaterial, int nFlags, const char *pszGroup, CUtlBuffer *pBuffer );
	// AMNOTE: Builds a new variables object from the material's own text, references and layers resolved; *ppOut is
	// NULL when it fails
	EMaterialVariables_t **ReadVariablesFromOwnText( EMaterialVariables_t **ppOut, MetMaterialUnk_t *pMaterial );
	// AMNOTE: The active material's panels are rebuilt and, while the update flag is set, a recompile queued; one that
	// was active before is rebuilt when it next becomes the active one
	void RefreshMaterialPanels( MetMaterialUnk_t *pMaterial );
	// AMNOTE: Opens an untitled copy of the material, named copy_of_<name>, with its shader and values; -1 when it
	// cannot. Does not make it the active one
	MetMaterialUnk_t *CopyMaterial( MetMaterialUnk_t *pSource );
	// AMNOTE: A modified saved material is read again from its file; false otherwise
	bool RevertMaterial( MetMaterialUnk_t *pMaterial );
	// AMNOTE: Saves the material, a material that cannot be saved in place through Save As, then compiles it from disk
	bool ForceCompileMaterial( MetMaterialUnk_t *pMaterial );
	// AMNOTE: The other texture variables of the material, of pszGroup only when given, get the files named after the
	// source texture and their suffix; with a NULL pszSource only the empty ones are filled. The names of the changed
	// variables are added to pChanged, which may be NULL
	bool AutoFillTextures( MetMaterialUnk_t *pMaterial, const char *pszGroup, const char *pszSource, CUtlVector< CUtlString > *pChanged );
	// AMNOTE: Sets the maximum resolution in the settings files of the other textures of the material; pszSource is
	// required
	bool AutoFillTextureResolution( MetMaterialUnk_t *pMaterial, int nMaxRes, const char *pszSource, CUtlVector< CUtlString > *pChanged );
	// AMNOTE: Applies the variables of one group found in pSource, their values and dynamic expressions; true when one
	// changed
	bool ApplyGroupFromKV3( MetMaterialUnk_t *pMaterial, const char *pszGroup, KeyValues3 *pSource, CUtlVector< CUtlString > *pChanged, CUtlVector< CUtlString > *pUnk );
	// AMNOTE: Works on the active material: swaps every numbered variable of the two layers
	void SwapLayers( int nLayer1, int nLayer2 );
	void RefreshAction();

	void OnFeaturesChanged();
	void NewFileAction();
	void SaveAction();
	void CloseAction();
};

// AMNOTE: Parses and compiles a dynamic expression with pBuilder's functions into pOut; on failure pError, which may be
// NULL, gets the parser's message
bool VfxParseAndCompileExpression( const char *pszExpression, CUtlBuffer *pOut, CVfxMaterialParamStackMachineBuilder *pBuilder, CUtlString *pError );
// AMNOTE: Resolves a "ref://" string in *pValue against the reference file it names: not a reference leaves it, a
// resolved one replaces it by the referenced value, an error puts the message in pError (else a console warning). A
// table value has each member resolved
MetResolveReferenceResult_t ResolveReferenceValue( const char *pszVariable, KeyValues3 *pValue, const char *pszSubsection, CUtlVector< CUtlString > *pDependencies, CUtlString *pError );
// AMNOTE: Writes pszKey = pszValue into a reference file; asks before it creates a missing file and before it changes
// a key that has another value
bool WriteReferenceKey( QWidget *pParent, const char *pszReferencePath, const char *pszKey, const char *pszValue, int nUiType, const char *pszSubsection );
// AMNOTE: Sets pszKey in a list of name and value pairs; false when the key is empty or already has that value
// (case-insensitive)
bool SetKeyValueInList( CUtlVector< CUtlKeyValuePair< CUtlString, CUtlString > > *pList, const char *pszKey, const char *pszValue );

// AMNOTE: Incomplete class, it adds no virtual of its own. The module's ToolSystem2 object
class CMaterialEditorTool : public CBaseToolSystem2, public IAssetFileListener, public IAssetCacheListener, public IShaderReloadListener
{
public:
	// AMNOTE: The open editor windows; its element count reaching 1 registers the asset listeners
	CUtlLinkedList< CQMaterialEditor *, int > m_unk001;
	uint8 m_unk002[4];
	bool m_unk003;
	// AMNOTE: Set by InitToolSystem when SHADER_SOURCE holds .vfx files; only then is the shader reload listener registered
	bool m_unk004;
	// AMNOTE: Set by the shader reload listener
	bool m_unk005;
	// AMNOTE: The "VFX_DLL_001" interface of the dynamic shader compiler, loaded with Plat_LoadInterface from
	// vfx_vulkan (vfx_dx11 for another render API), and its module
	void *m_unk006;
	HMODULE m_unk007;
	KeyValues *m_unk008;
	KeyValues3 *m_unk009;
	uint8 m_unk0010[24];
	KeyValues3 *m_unk0011;
	uint8 m_unk0012[24];
	CDirTreeWatchManager *m_unk0013;
	CDirTreeWatchManager *m_unk0014;
	// AMNOTE: The asset types of the texture extensions (psd, tga, tif, pfm, mks, png, jpg, exr, vtex)
	CUtlVector< IAssetType * > m_unk0015;
	bool m_unk0016;
	bool m_unk0017;
	CUtlVector< int > m_unk0018;

	// AMNOTE: Opens the material assets (and the materials of a material collection asset) in the editor window
	// at nWindow in m_unk001, else in the first one, else in a new window; makes the first opened material the
	// active one, then shows and activates the window (also when nothing was opened)
	void OpenMaterialsInWindow( int nWindow, const CUtlVector< IAsset * > *pAssets );
};

#endif // MATERIALEDITOR_H
