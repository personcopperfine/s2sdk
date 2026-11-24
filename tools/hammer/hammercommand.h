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

#endif // HAMMERCOMMAND_H
