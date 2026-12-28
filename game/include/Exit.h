#ifndef GAME_EXIT_H
#define GAME_EXIT_H

#include "Utils.h"

#include "Object.h"
#include "Room.h"

namespace game
{
	class Exit final : public Object
	{
	public:
		Exit(Room*& pCurrentRoom, const Coord& position, int index)
			: Object(pCurrentRoom, position, Type::Exit)
			, m_Index{ index }
		{}
		virtual ~Exit() = default;

		virtual void OnOverlap(Object* pOther) override
		{
			if (pOther->m_Type == Type::Player)
			{
				m_pCurrentRoom->TriggerExit(m_Index);
			}
		}

		int RoomIndex() const
		{
			return m_RoomIndex;
		}

	private:
		int m_Index;
	};
}

#endif
