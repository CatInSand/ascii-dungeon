#ifndef GAME_PLAYER_H
#define GAME_PLAYER_H

#include "Input.h"
#include "Output.h"
#include "Room.h"
#include "Object.h"

namespace game
{
	class Player final : public Object
	{
	public:
		Player(Room*& pCurrentRoom, const Coord& position)
			: Object(pCurrentRoom, position, Type::Player)
		{}
		virtual ~Player() = default;

		virtual void Update(float /*elapsedTime*/) override
		{
#if defined __linux__
			bool up{ Input::KeyState(KEY_W) == KeyState::DownTF};
			bool down{ Input::KeyState(KEY_S) == KeyState::DownTF };
			bool left{ Input::KeyState(KEY_A) == KeyState::DownTF };
			bool right{ Input::KeyState(KEY_D) == KeyState::DownTF };
#elif defined _WIN32
			bool up{ Input::KeyState('W') == KeyState::DownTF};
			bool down{ Input::KeyState('S') == KeyState::DownTF };
			bool left{ Input::KeyState('A') == KeyState::DownTF };
			bool right{ Input::KeyState('D') == KeyState::DownTF };
#endif
			if(up)
				Move(0, 1);
			if(down)
				Move(0, -1);
			if(left)
				Move(-1, 0);
			if(right)
				Move(1, 0);
		}
	};
}

#endif
