#include "Room.h"

#include <algorithm>

#include "Output.h"
#include "Symbols.h"

#include "Object.h"
#include "Player.h"
#include "Exit.h"
#include "TileTypes.h"

game::Room::Room(Room*& pCurrentRoom, const RoomData& roomData)
	: m_pCurrentRoom{ pCurrentRoom }
{
	LoadRoomData(roomData);
}

void game::Room::LoadRoomData(const RoomData& roomData)
{
	std::vector<int> roomIndices{ roomData.roomIndices };
	std::reverse(roomIndices.begin(), roomIndices.end());

	int index{ 0 };
	for (auto& pTile : m_Grid)
	{
		pTile = TileFromChar(roomData.grid[index], index, roomIndices);
		++index;
	}
}

std::unique_ptr<game::Tile> game::Room::TileFromChar(char tileCode, int index, std::vector<int>& roomIndices)
{
	switch (tileCode)
	{
	case '_':
		return std::make_unique<Tile>(Tile::Property::Ground);
	case '.':
		return std::make_unique<Tile>(Tile::Property::Void);
	case '^':
		return std::make_unique<SpikeTile>();
	case 'W':
		return std::make_unique<Tile>(Tile::Property::Wall);
	case 'S':
		m_pPlayer = std::make_unique<Player>(m_pCurrentRoom, Coord{ index });
		return std::make_unique<Tile>(Tile::Property::Ground);
	case 'E':
		m_Objects.push_back(std::make_unique<Exit>(m_pCurrentRoom, Coord{ index }, roomIndices.back()));
		roomIndices.pop_back();
		return std::make_unique<Tile>(Tile::Property::Ground);
	default:
		return nullptr;
	}
}

void game::Room::Update(float elapsedTime)
{
	for (auto& pTile : m_Grid)
	{
		pTile->Update(elapsedTime);
	}

	for (auto& pObject : m_Objects)
	{
		pObject->Update(elapsedTime);
	}
	
	m_Objects.erase(std::remove_if(m_Objects.begin(), m_Objects.end(),
			[](std::unique_ptr<Object>& pObject) { return pObject->Destroyed(); }),
		m_Objects.end()
	);

	m_pPlayer->Update(elapsedTime);
}
void game::Room::Render()
{
	for (int y{ 0 }; y < WINDOW_HEIGHT; ++y)
	{
		for (int x{ 0 }; x < WINDOW_WIDTH; ++x)
		{
			Output::SetCell(x, y, TILE_SYMBOLS[m_Grid[Coord{ x, y }.index()]->GetProperty()]);
		}
	}

	for (auto& pObject : m_Objects)
	{
		Output::SetCell(pObject->Position().x, pObject->Position().y, OBJECT_SYMBOLS[pObject->GetType()]);
	}

	Output::SetCell(m_pPlayer->Position().x, m_pPlayer->Position().y, OBJECT_SYMBOLS[m_pPlayer->GetType()]);
}

bool game::Room::MoveObject(Object* pObject, int dx, int dy)
{
	Coord newPos{ pObject->Position().x + dx, pObject->Position().y + dy };

	if (IsWall(newPos))
		return false;

	std::vector<Object*> overlappingObjects{};

	for (auto& pListObject : m_Objects)
	{
		if (pListObject->Position() == newPos)
		{
			if (pListObject->GetType() == Object::Type::Rock)
			{
				if (!MoveObject(pListObject.get(), dx, dy))
				{
					return false;
				}
			}
			else
			{
				overlappingObjects.push_back(pListObject.get());
			}
		}
	}

	for (Object* pOverlappingObject : overlappingObjects)
	{
		pOverlappingObject->OnOverlap(pObject);
		pObject->OnOverlap(pOverlappingObject);
	}

	pObject->SetPosition(newPos);
	m_Grid[newPos.index()]->OnEnter(pObject);

	return true;
}
void game::Room::TriggerExit(int roomIndex)
{
	m_ReachedEnd = true;
	m_NextRoomIndex = roomIndex;
}

bool game::Room::IsWall(const Coord& coord)
{
	if (!InBounds(coord))
		return true;

	return m_Grid[coord.index()]->GetProperty() == Tile::Property::Wall;
}
bool game::Room::IsHazard(const Coord& coord)
{
	if (!InBounds(coord))
		return false;

	Tile::Property tileProperty{ m_Grid[coord.index()]->GetProperty() };

	return tileProperty == Tile::Property::Spike || tileProperty == Tile::Property::Void || tileProperty == Tile::Property::Pit;
}

bool game::Room::PlayerDied() const
{
	return m_pPlayer->Destroyed();
}
bool game::Room::ReachedEnd() const
{
	return m_ReachedEnd;
}
int game::Room::NextRoomIndex() const
{
	return m_NextRoomIndex;
}


// static functions
bool game::Room::InBounds(const Coord& coord)
{
	return coord.x >= 0 && coord.x < WINDOW_WIDTH && coord.y >= 0 && coord.y < WINDOW_HEIGHT;
}