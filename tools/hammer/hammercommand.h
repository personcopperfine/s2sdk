//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The commands Hammer keeps in a session's command history, the ones the RepeatCommand bind command
// runs again
//
//===========================================================================//

#ifndef HAMMERCOMMAND_H
#define HAMMERCOMMAND_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "tier0/utlstring.h"

class CHammerEditorSession;
class IHammerGizmoCommand;

// AMNOTE: A command of the session's command history; the session owns it and deletes it when the history drops it
abstract_class IHammerCommand
{
public:
	virtual ~IHammerCommand() {}
	// AMNOTE: Runs the command again on the current selection; the session's RepeatCommand calls it
	virtual void unk101() = 0;
	// AMNOTE: The text the command history panel shows for the command
	virtual const char *unk102() = 0;
	// AMNOTE: True makes RepeatCommand pass the command over and repeat an older one
	virtual bool unk103() = 0;
	// AMNOTE: The command as a gizmo command, NULL when it is not one
	virtual IHammerGizmoCommand *unk104() { return nullptr; }
};

// AMNOTE: A command that repeats a gizmo drag; it keeps the gizmo's transform
abstract_class IHammerGizmoCommand : public IHammerCommand
{
public:
	// AMNOTE: The gizmo transform the command keeps, the struct the gizmo passes to IGizmoListener::unk002 and unk003
	virtual void *unk011() = 0;
};

// AMNOTE: Name not known. The Paste Special dialog's settings: the dialog edits a copy of one global block and OK saves
// it back; CPasteSpecialCommand keeps its own copy, which CMapDoc::PasteSpecial reads
struct PasteSpecialSettings_t
{
	// AMNOTE: The number of copies (the dialog takes 1 to 1000)
	int m_unk001;
	// AMNOTE: Group the copies: a new group is added first and every copy goes under it
	bool m_unk002;
	// AMNOTE: The offset, added once more for each copy
	Vector m_unk003;
	// AMNOTE: The rotation (pitch, yaw, roll) about the clipboard bounds' centre, added once more for each copy
	QAngle m_unk004;
	// AMNOTE: Start at the centre of the original; when false the command fills m_unk006 with the move from the
	// clipboard bounds' centre to the paste point under the pointer, when true m_unk006 stays zero
	bool m_unk005;
	Vector m_unk006;
	// AMNOTE: Make the pasted entity names unique (passed to CMapDoc::Paste with m_unk011)
	bool m_unk007;
	// AMNOTE: Add the prefix; CMapDoc::PasteSpecial does not read it (m_unk011 is passed whatever it holds)
	bool m_unk008;
	// AMNOTE: Rotate from the clipboard's work plane
	bool m_unk009;
	// AMNOTE: Rotate to the current work plane; the dialog's three choices give m_unk009 / m_unk010 0/0 (ignore the
	// work planes), 1/1 (the clipboard's to the current one) and 0/1 (the world to the current one)
	bool m_unk010;
	// AMNOTE: The name prefix
	CUtlString m_unk011;
};

// AMNOTE: The command CHammerEditorSession::PasteSpecial adds to the command history after the dialog's OK
class CPasteSpecialCommand : public IHammerCommand
{
public:
	// AMNOTE: Pastes the Hammer clipboard with m_Settings into the session's document: the clipboard bounds, the paste
	// point when m_Settings.m_unk005 is false, then CMapDoc::PasteSpecial with the session's work plane
	virtual void unk101() override;
	virtual const char *unk102() override;
	// AMNOTE: Answers false
	virtual bool unk103() override;
	// AMNOTE: Answers NULL: not a gizmo command
	virtual IHammerGizmoCommand *unk104() override;

public:
	CHammerEditorSession *m_pSession;
	PasteSpecialSettings_t m_Settings;
};

#endif // HAMMERCOMMAND_H
