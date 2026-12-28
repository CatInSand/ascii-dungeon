#ifndef GAME_INPUT_HANDLER_H
#define GAME_INPUT_HANDLER_H

//#include <linux/input.h>
#include <string>

namespace game
{
	using key_t = unsigned short;
	enum class KeyState
	{
		None = 0,
		Up,
		UpTF,
		Down,
		DownTF
	};

	namespace Input
	{
		void Initialize(const std::string& inputPath);
		void Update();
		game::KeyState KeyState(key_t key);
		bool Quit();
	}
}

#endif
