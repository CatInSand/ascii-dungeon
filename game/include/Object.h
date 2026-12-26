#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "Output.h"

namepsace game
{
	class Object
	{
	public:
		Object(Room*& pCurrentRoom, const Coord& position, char symbol, bool pushable)
			: m_pCurrentRoom{ pCurrentRoom }
			, m_Position{ position }
			, m_Symbol{ symbol }
			, m_Pushable{ pushable }
		{}
		virtual ~Object() = default;
		
		virtual void Initialize()
		{
		}
		virtual void Update(float elapsedTime)
		{
		}
		virtual void Render()
		{
			Output::SetCell(m_Position.x, m_Position.y, m_Symbol);
		}
		virtual void OnOverlap()
		{
		}
		
		bool Move(int dx, int dy)
		{
			return m_pCurrentRoom->MoveObject(this, dx, dy);
		}
		
		bool Pushable() const
		{
			return m_Pushable;
		}
		Coord Position() const
		{
			return m_Position;
		}
		
	protected:
		Room*& m_pCurrentRoom;
		Coord m_Position;
		chat m_Symbol;
		bool m_Pushable;
	};
}

#endif
