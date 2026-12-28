#ifndef GAME_BASE_TILE_H
#define GAME_BASE_TILE_H

#include <cstdint>

namespace game
{
	class Object;
	class Tile
	{
	public:
		enum class Property : uint8_t
		{
			None = 0,
			Ground,
			Wall,
			Spike,
			Void,
			Pit
		};

		Tile(Property property);
		virtual ~Tile() = default;
		
		virtual void Update(float elapsedTime);
		virtual void OnEnter(Object* pObject);
		
		Property GetProperty() const;
		
	protected:
		Property m_Property;
	};
}

#endif
