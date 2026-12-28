#include "TerminalMod.h"

#if defined __linux__
game::TerminalMod::TerminalMod()
{
	tcgetattr(STDIN_FILENO, &m_OldTerm);
	m_NewTerm = m_OldTerm;

	m_OldFlags = fcntl(STDIN_FILENO, F_GETFL, 0);
	m_NewFlags = m_OldFlags;
}

game::TerminalMod::~TerminalMod()
{
	fcntl(STDIN_FILENO, F_SETFL, m_OldFlags);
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
	if (active)
		m_NewFlags |= flag;
	else
		m_NewFlags &= ~flag;

	fcntl(STDIN_FILENO, F_SETFL, m_NewFlags);
}
#endif
