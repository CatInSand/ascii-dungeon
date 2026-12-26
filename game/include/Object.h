#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "Output.h"
#include "Coord.h"

namespace game
{
	class Room;
	class Object
	{
	public:
		Object(Room*& pCurrentRoom, const Coord& position, char symbol, bool pushable);
		virtual ~Object() = default;
		
		virtual void Initialize();
		virtual void Update(float elapsedTime);
		virtual void Render();
		virtual void OnOverlap(Object* pOther);
		
		bool Move(int dx, int dy);
		
		void SetPosition(const Coord& position);

		bool Pushable() const;
		Coord Position() const;
		
	protected:
		Room*& m_pCurrentRoom;
		Coord m_Position;
		char m_Symbol;
		bool m_Pushable;
	};
}

#endif
