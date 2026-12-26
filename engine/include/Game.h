#ifndef GAME_GAME_H
#define GAME_GAME_H

namespace game
{
	class Game final
	{
	public:
		Game() = default;
		
		void Initialize();
		void Update(float elapsedTime);
		void Render();
		void Cleanup();
	};
}

#endif
