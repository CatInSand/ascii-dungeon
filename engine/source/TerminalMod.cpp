#include "TerminalMod.h"

game::TerminalMod::TerminalMod()
{
	tcgetattr(STDIN_FILENO, &m_OldTerm);
	m_NewTerm = m_OldTerm;
	m_Flags = fcntl(STDIN_FILENO, F_GETFL, 0);
}

game::TerminalMod::~TerminalMod()
{
	fcntl(STDIN_FILENO, F_SETFL, m_Flags);
	tcsetattr(STDIN_FILENO, 0, &m_OldTerm);
}

void game::TerminalMod::SetAttribute(tcflag_t flag, bool active)
{
	if(active)
		m_NewTerm.c_lflag |= flag;
	else
		m_NewTerm.c_lflag &= ~flag;

	tcsetattr(STDIN_FILENO, 0, &m_NewTerm);
}

void game::TerminalMod::SetStatusFlag(int flag, bool active)
{
	if(active)
		fcntl(STDIN_FILENO, F_SETFL, m_Flags | flag);
	else
		fcntl(STDIN_FILENO, F_SETFL, m_Flags & ~flag);
}
