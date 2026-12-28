#include <iostream>

#include "Engine.h"
//#include "TerminalMod.h"

int main()
{
	try
	{
		/*// Modify terminal
		game::TerminalMod terminalMod{};
		terminalMod.SetAttribute(ECHO, false);
		terminalMod.SetAttribute(ICANON, false);
		
		//terminalMod.SetStatusFlag(O_NONBLOCK, true);*/

		// Run game
		game::Engine engine{ game::Settings{ "/dev/input/event4" } };
		
		engine.Run();
	}
	catch(std::exception& e)
	{
		std::cout << "Exception thrown: " << e.what() << "\n";
	}
}
