#include "Object.h"
#include "Room.h"

game::Object::Object(Room*& pCurrentRoom, const Coord& position, Type type)
	: m_pCurrentRoom{ pCurrentRoom }
	, m_Position{ position }
	, m_Type{ type }
{
}

void game::Object::Initialize()
{
}
void game::Object::Update(float /*elapsedTime*/)
{
}
void game::Object::OnOverlap(Object* /*pOther*/)
{
}

bool game::Object::Move(int dx, int dy)
{
	return m_pCurrentRoom->MoveObject(this, dx, dy);
}
void game::Object::Destroy()
{
	m_Destroyed = true;
}

void game::Object::SetPosition(const Coord& position)
{
	m_Position = position;
}

game::Object::Type game::Object::GetType() const
{
	return m_Type;
}
bool game::Object::Destroyed() const
{
	return m_Destroyed;
}
game::Coord game::Object::Position() const
{
	return m_Position;
}