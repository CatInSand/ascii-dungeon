#ifndef GAME_PLAYER_H
#define GAME_PLAYER_H

#include "Input.h"
#include "Output.h"
#include "Room.h"

namespace game
{
	class Player final
	{
	public:
		Player(Room*& pCurrentRoom)
			: m_pCurrentRoom{ pCurrentRoom }
		{}

		void Initialize()
		{
			m_PosX = m_pCurrentRoom->StartPos().x;
			m_PosY = m_pCurrentRoom->StartPos().y;
		}
		
		void Update(float /*elapsedTime*/)
		{
			bool up{ Input::KeyState(KEY_W) == KeyState::DownTF };
			bool down{ Input::KeyState(KEY_S) == KeyState::DownTF };
			bool left{ Input::KeyState(KEY_A) == KeyState::DownTF };
			bool right{ Input::KeyState(KEY_D) == KeyState::DownTF };
			
			if(up)
				TryMove(0, 1);
			if(down)
				TryMove(0, -1);
			if(left)
				TryMove(-1, 0);
			if(right)
				TryMove(1, 0);
			
			if(m_pCurrentRoom->IsHazard({ m_PosX, m_PosY }))
				Die();
			
			m_pCurrentRoom->Enter({ m_PosX, m_PosY });
		}
		void Render()
		{
			Output::SetCell(m_PosX, m_PosY, SYMBOL);
		}
		
		bool Dead() const
		{
			return m_Dead;
		}
		
	private:
		void TryMove(int dx, int dy)
		{
			int newX{ m_PosX + dx };
			int newY{ m_PosY + dy };

			if(!m_pCurrentRoom->IsWall({ newX, newY }))
			{
				m_PosX = newX;
				m_PosY = newY;
			}
		}
		void Die()
		{
			m_Dead = true;
		}
		
		static constexpr char SYMBOL{ 'P' };
		
		Room*& m_pCurrentRoom;
		int m_PosX{};
		int m_PosY{};
		bool m_Dead{ false };
	};
}

#endif
