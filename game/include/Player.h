#ifndef GAME_PLAYER_H
#define GAME_PLAYER_H

#include "Input.h"
#include "Output.h"
#include "Room.h"

namespace game
{
	class Player final : public Object
	{
	public:
		Player(Room*& pCurrentRoom, const Coord& position)
			: Object(pCurrentRoom, position, 'P', false)
		{}
		virtual ~Player() = default;

		virtual void Update(float /*elapsedTime*/) override
		{
			bool up{ Input::KeyState(KEY_W) == KeyState::DownTF };
			bool down{ Input::KeyState(KEY_S) == KeyState::DownTF };
			bool left{ Input::KeyState(KEY_A) == KeyState::DownTF };
			bool right{ Input::KeyState(KEY_D) == KeyState::DownTF };
			
			if(up)
				Move(0, 1);
			if(down)
				Move(0, -1);
			if(left)
				Move(-1, 0);
			if(right)
				Move(1, 0);
			
			if(m_pCurrentRoom->IsHazard({ m_Position.x, m_Position.y }))
				Die();
			
			m_pCurrentRoom->Enter({ m_Position.x, m_Position.y });
		}
		
		bool Dead() const
		{
			return m_Dead;
		}
		
	private:
		void Die()
		{
			m_Dead = true;
		}
		
		bool m_Dead{ false };
	};
}

#endif
