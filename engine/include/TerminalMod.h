#ifndef GAME_TERMINAL_MOD_H
#define GAME_TERMINAL_MOD_H

#if defined __linux__
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

namespace game
{
	class TerminalMod
	{
	public:
		TerminalMod();
		~TerminalMod();

		void SetAttribute(tcflag_t flag, bool active);
		void SetStatusFlag(int flag, bool active);
		
	private:
		struct termios m_OldTerm;
		struct termios m_NewTerm;
		int m_OldFlags;
		int m_NewFlags;
	};
}
#endif

#endif
