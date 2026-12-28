#ifndef GAME_BASE_TILE_H
#define GAME_BASE_TILE_H

#include <cstdint>
#include <unordered_map>

#include "Object.h"

namespace game
{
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

		Tile(Property property)
			: m_Property{ property }
		{}
		virtual ~Tile() = default;
		
		virtual void Update(float /*elapsedTime*/)
		{}
		virtual void OnEnter(Object* pObject)
		{
			switch (pObject->GetType())
			{
			case Object::Type::Player:
				if (m_Property == Property::Spike || m_Property == Property::Void || m_Property == Property::Pit)
				{
					pObject->Destroy();
				}
				break;
			case Object::Type::Rock:
				if (m_Property == Property::Void)
				{
					pObject->Destroy();
				}
				else if (m_Property == Property::Pit)
				{
					pObject->Destroy();
					m_Property = Property::Ground;
				}
				break;
			default:
				break;
			}
		}
		
		Property GetProperty() const
		{
			return m_Property;
		}
		
	protected:
		Property m_Property;
	};
}

#endif
