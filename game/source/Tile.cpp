#include "Tile.h"

#include "Object.h"

game::Tile::Tile(Property property)
	: m_Property{ property }
{
}

void game::Tile::Update(float /*elapsedTime*/)
{
}
void game::Tile::OnEnter(Object* pObject)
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

game::Tile::Property game::Tile::GetProperty() const
{
	return m_Property;
}