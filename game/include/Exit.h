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
			: Object(pCurrentRoom, position, 'E', false)
			, m_Index{ index }
		{}
		virtual ~Exit() = default;

		virtual void OnOverlap(Object* pOther) override
		{
			if (IsClass<Object, Player>(pOther))
			{
				m_pCurrentRoom->ExitTriggered(m_Index);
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
