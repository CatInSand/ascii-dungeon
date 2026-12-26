#ifndef GAME_OUTPUT_H
#define GAME_OUTPUT_H

#include <string>

namespace game
{
	namespace Output
	{
		void Initialize();
		void SetCell(int x, int y, char value);
		void Flush();
		void Present();
		void SetMessage(const std::string& message);
	}
}

#endif
