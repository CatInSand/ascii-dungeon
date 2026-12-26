#include "Object.h"
#include "Room.h"

game::Object::Object(Room*& pCurrentRoom, const Coord& position, char symbol, bool pushable)
	: m_pCurrentRoom{ pCurrentRoom }
	, m_Position{ position }
	, m_Symbol{ symbol }
	, m_Pushable{ pushable }
{
}

void game::Object::Initialize()
{
}
void game::Object::Update(float /*elapsedTime*/)
{
}
void game::Object::Render()
{
	Output::SetCell(m_Position.x, m_Position.y, m_Symbol);
}
void game::Object::OnOverlap(Object* pOther);
{
}

bool game::Object::Move(int dx, int dy)
{
	return m_pCurrentRoom->MoveObject(this, dx, dy);
}

void game::Object::SetPosition(const Coord& position)
{
	m_Position = position;
}

bool game::Object::Pushable() const
{
	return m_Pushable;
}
game::Coord game::Object::Position() const
{
	return m_Position;
}