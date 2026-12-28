#ifndef GAME_INPUT_HANDLER_H
#define GAME_INPUT_HANDLER_H

#if defined __linux__
#include <linux/input.h>
#elif defined _WIN32
#include <windows.h>
#endif

#include <string>

namespace game
{
#if defined __linux__
	using key_t = unsigned short;
#elif defined _WIN32
	using key_t = int;
#endif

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
