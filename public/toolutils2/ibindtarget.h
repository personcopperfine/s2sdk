//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Target of the tools' input bindings (editor apps, sessions, tool widgets)
//
//===========================================================================//

#ifndef IBINDTARGET_H
#define IBINDTARGET_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlvector.h"

class IBindTarget;

// AMNOTE: The input stages of a bindable command; a command has one handler per stage, and a stage without one does
// nothing
enum BindableCommandStage_t
{
	// AMNOTE: The input went down; a command that captures the mouse begins the capture before it
	BINDABLE_COMMAND_STAGE_UNK0 = 0,
	// AMNOTE: The pointer moved past the drag threshold while the input is down
	BINDABLE_COMMAND_STAGE_UNK1,
	// AMNOTE: The pointer moved during a drag, once per move
	BINDABLE_COMMAND_STAGE_UNK2,
	// AMNOTE: The input of an active command repeated (key auto-repeat)
	BINDABLE_COMMAND_STAGE_UNK3,
	// AMNOTE: The input is still down when its hold delay ran out, run from the frame step
	BINDABLE_COMMAND_STAGE_UNK4,
	// AMNOTE: The press of a command that does not capture the mouse, the release of one that does; what a menu entry
	// runs between BINDABLE_COMMAND_STAGE_UNK0 and BINDABLE_COMMAND_STAGE_UNK6
	BINDABLE_COMMAND_STAGE_UNK5,
	// AMNOTE: The input went up, or the command was ended because its target stopped being live
	BINDABLE_COMMAND_STAGE_UNK6,
	// AMNOTE: The command was dropped because another binding took over its input during a drag
	BINDABLE_COMMAND_STAGE_UNK7,
};

// AMNOTE: Placeholder name. A stage handler, std::function< void( T * ) > of the MSVC STL: the callable lives in the
// first bytes or on the heap, and m_unk002 points at it
struct BindableCommandFunctionUnk_t
{
	uint64 m_unk001[7];
	// AMNOTE: The callable, NULL when the stage has no handler
	void *m_unk002;
};

// AMNOTE: Placeholder name. Returns false while the command is unavailable: a key does not run it and its menu entry
// is greyed out
typedef bool ( *BindableCommandGateUnk_t )();

// AMNOTE: A named command of a bind target class, with a handler per input stage
class CBaseBindableCommand
{
public:
	// AMNOTE: Runs the stage's handler on pTarget->unk107(); returns false when the stage has no handler
	virtual bool unk001( IBindTarget *pTarget, BindableCommandStage_t nStage ) = 0;
	// AMNOTE: Returns whether the stage has a handler
	virtual bool unk002( BindableCommandStage_t nStage ) = 0;

public:
	// AMNOTE: The command's name, the one the key bindings file uses
	const char *m_unk001;
	// AMNOTE: The token of m_unk001
	CUtlStringToken m_unk002;
	// AMNOTE: NULL in every command the registrations build
	void *m_unk003;
	// AMNOTE: The bits IBindTarget::unk104 must all return for a key to run the command, 0 for none
	uint32 m_unk004;
	// AMNOTE: The modifier slot of a held modifier, -1 for a command that is not one. A modifier has no handler; a handler
	// of its target asks the input bind manager whether the modifier in a slot is held
	int m_unk005;
	// AMNOTE: Bit 0: the command captures the mouse from BINDABLE_COMMAND_STAGE_UNK0 to BINDABLE_COMMAND_STAGE_UNK6. Bit 1:
	// the cursor is blank during the capture. Bit 2: the pointer is put back where the capture began after every move.
	// Bit 3: the pointer is put back there when the capture ends
	uint32 m_unk006;
	// AMNOTE: Bit 0: BINDABLE_COMMAND_STAGE_UNK0 and BINDABLE_COMMAND_STAGE_UNK5 put the command into the session's
	// command history. Bit 1: copied into that history entry
	uint32 m_unk007;
	// AMNOTE: 1 for a command that does not wait for a drag: its press counts as past the drag threshold at once. The
	// threshold is 5 pixels when it is 0
	int m_unk008;
	// AMNOTE: NULL when the command is always available
	BindableCommandGateUnk_t m_unk009;
};

// AMNOTE: The static descriptor of a bind target class: its bind context and its commands
class CBaseBindTargetDescriptor
{
public:
	// AMNOTE: Returns m_unk002
	virtual const char *unk001() { return m_unk002; }
	// AMNOTE: Returns m_unk003
	virtual const char *unk002() { return m_unk003; }
	// AMNOTE: Returns m_unk001
	virtual CUtlStringToken unk003() { return m_unk001; }
	// AMNOTE: Returns the number of commands
	virtual int unk004() = 0;
	// AMNOTE: Returns the command at nIndex, in registration order
	virtual CBaseBindableCommand *unk005( int nIndex ) = 0;

public:
	// AMNOTE: The token of m_unk002
	CUtlStringToken m_unk001;
	// AMNOTE: The name of the bind context, the one the key bindings file uses
	const char *m_unk002;
	// AMNOTE: The name of the bind target class
	const char *m_unk003;
	// AMNOTE: The source file and line of the registration
	const char *m_unk004;
	int m_unk005;
	// AMNOTE: Set to NULL by the constructor
	void *m_unk006;
	// AMNOTE: The descriptor constructed before this one: each descriptor puts itself at the head of a list of all of them
	CBaseBindTargetDescriptor *m_unk007;
};

// AMNOTE: The descriptor of the bind target class T. T::StaticBindableTargetDescriptor returns a function-local
// instance of a class derived from it, whose constructor fills the names and registers the commands, and which adds
// no member and overrides no slot
template < class T >
class CBindTargetDescriptor : public CBaseBindTargetDescriptor
{
public:
	// AMNOTE: A command of T: its stage handlers are called with the target's unk107() as a T *
	class CBindableCommand : public CBaseBindableCommand
	{
	public:
		virtual bool unk001( IBindTarget *pTarget, BindableCommandStage_t nStage ) override;
		virtual bool unk002( BindableCommandStage_t nStage ) override { return m_unk011[nStage].m_unk002 != NULL; }

	public:
		// AMNOTE: The handler of each BindableCommandStage_t
		BindableCommandFunctionUnk_t m_unk011[8];
	};

	virtual int unk004() override { return m_unk011.Count(); }
	virtual CBaseBindableCommand *unk005( int nIndex ) override { return m_unk011[nIndex]; }

public:
	// AMNOTE: The commands, in registration order
	CUtlVector< CBindableCommand * > m_unk011;
};

abstract_class IBindTarget
{
public:
	virtual ~IBindTarget() = 0;
	// AMNOTE: Called on the bind targets the input bind manager knows when the pointer moved
	virtual void unk101() {}
	// AMNOTE: unk102 and unk103 are called on the bind targets the input bind manager knows when its mouse capture begins
	// and when it ends
	virtual void unk102() {}
	virtual void unk103() {}
	// AMNOTE: The bits a command's context mask is tested against, see CBaseBindableCommand::m_unk004
	virtual int unk104() { return 0; }
	// AMNOTE: Returns the class's static descriptor of its bindable commands
	virtual CBaseBindTargetDescriptor *unk105() = 0;
	virtual IBindTarget *unk106() { return this; }
	// AMNOTE: The target the command handlers run on and the input bind manager compares; CBindTargetProxy returns the
	// one it forwards to
	virtual IBindTarget *unk107() { return this; }
	// AMNOTE: Returns m_unk001, drawn from the input bind manager's counter on the first call
	virtual int unk108();

public:
	// AMNOTE: A number unique to the target, -1 until unk108 draws it; the command history keeps it to find the target
	// again
	int m_unk001;
};

// AMNOTE: A bind target that forwards to another one: the menus and toolbars of an editor run their commands on it,
// and it is pointed at the target that is live at the time (the active session, the active tool)
class CBindTargetProxy : public IBindTarget
{
public:
	virtual ~CBindTargetProxy() {}
	virtual void unk101() override { if ( m_unk011 ) m_unk011->unk101(); }
	virtual int unk104() override { return m_unk011 ? m_unk011->unk104() : 0; }
	virtual CBaseBindTargetDescriptor *unk105() override { return m_unk011 ? m_unk011->unk105() : NULL; }
	virtual IBindTarget *unk106() override { return m_unk011; }
	virtual IBindTarget *unk107() override { return m_unk011; }
	virtual int unk108() override { return m_unk011 ? m_unk011->unk108() : -1; }

public:
	// AMNOTE: The target it forwards to, NULL for none. Pointing it at another target first ends every active command of
	// the previous one with BINDABLE_COMMAND_STAGE_UNK6
	IBindTarget *m_unk011;
};

#endif // IBINDTARGET_H
