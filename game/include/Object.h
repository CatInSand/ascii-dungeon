#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "Coord.h"

namespace game
{
	class Room;
	class Object
	{
	public:
		enum class Type : uint8_t
		{
			None = 0,
			Player,
			Exit,
			Rock
		};

		Object(Room*& pCurrentRoom, const Coord& position, Type type);
		virtual ~Object() = default;
		
		virtual void Initialize();
		virtual void Update(float elapsedTime);
		virtual void Render();
		virtual void OnOverlap(Object* pOther);
		
		bool Move(int dx, int dy);
		void Destroy();
		
		void SetPosition(const Coord& position);

		Type GetType() const;
		bool Destroyed() const;
		Coord Position() const;
		
	protected:
		Room*& m_pCurrentRoom;
		Coord m_Position;
		Type m_Type;
		bool m_Destroyed{ false };
	};
}

#endif
