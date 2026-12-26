#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H

#include <string>

#include "Game.h"

namespace game
{
	struct Settings
	{
		std::string inputPath;
	};

	class Engine final
	{
	public:
		Engine(const Settings& settings);

		void Run();

	private:
		void Initialize();
		bool Input();
		void Update(float deltaTime);
		void Render();
		void Cleanup();

		Settings m_Settings{};
		Game m_Game{};
		bool m_Break{ false };
	};
}

#endif
