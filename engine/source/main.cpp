#include <iostream>

#include "Engine.h"

#if defined __linux__
#include "TerminalMod.h"
#endif

int main()
{
	try
	{
#if defined __linux__
		// Modify terminal
		game::TerminalMod terminalMod{};
		terminalMod.SetAttribute(ECHO, false);
		terminalMod.SetAttribute(ICANON, false);
		
		//terminalMod.SetStatusFlag(O_NONBLOCK, true);
#endif

		// Run game
		game::Engine engine{ game::Settings{ "/dev/input/event4" } };
		
		engine.Run();
	}
	catch(std::exception& e)
	{
		std::cout << "Exception thrown: " << e.what() << "\n";
	}
}
