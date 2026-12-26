#ifndef GAME_ROOM_H
#define GAME_ROOM_H

#include <memory>
#include <array>
#include <vector>
#include <algorithm>

#include "Tile.h"
#include "Output.h"

namespace game
{
	constexpr int ROOM_WIDTH{ 16 };
	constexpr int ROOM_HEIGHT{ 9 };
	
	struct RoomData
	{
		std::array<char, ROOM_WIDTH * ROOM_HEIGHT> grid;
		int index;
		std::vector<int> roomIndices;
	};

	struct Coord
	{
		Coord(int index = 0)
			: x{ index % ROOM_WIDTH }
			, y{ index / ROOM_WIDTH }
		{
		}
		
		Coord(int _x, int _y)
			: x{ _x }
			, y{ _y }
		{
		}
		
		int x;
		int y;

		int index() const
		{
			return x + y * ROOM_WIDTH;
		}

		bool operator==(const Coord& other) const
		{
			return x == other.x && y == other.y;
		}
	};
	
	class Room final
	{
	public:
		Room(const RoomData& roomData)
		{
			LoadRoomData(roomData);
		}
		
		void LoadRoomData(const RoomData& roomData)
		{
			std::vector<int> roomIndices{ roomData.roomIndices };
			std::reverse(roomIndices.begin(), roomIndices.end());
			
			int index{ 0 };
			for(auto& pTile : m_Grid)
			{
				pTile = TileFromChar(roomData.grid[index], index, roomIndices);
				++index;
			}
		}
		
		std::unique_ptr<BaseTile> TileFromChar(char tileCode, int index, std::vector<int>& roomIndices)
		{
			switch(tileCode)
			{
			case '_':
				return std::make_unique<GroundTile>();
			case ' ':
				return std::make_unique<VoidTile>();
			case '^':
				return std::make_unique<SpikeTile>();
			case 'W':
				return std::make_unique<WallTile>();
			case 'S':
				m_StartPos = Coord{ index };
				return std::make_unique<StartTile>();
			case 'E':
				return [&](){ 
					std::unique_ptr<EndTile> endTile{ std::make_unique<EndTile>(roomIndices.back()) };
					roomIndices.pop_back();
					m_EndPosList.push_back( Coord{ index } );
					return endTile;
				}();
			default:
				return nullptr;
			}
		}
		
		void Update(float elapsedTime)
		{
			for(auto& pTile : m_Grid)
			{
				pTile->Update(elapsedTime);
			}
		}
		void Render()
		{
			for(int y{ 0 }; y < ROOM_HEIGHT; ++y)
			{
				for(int x{ 0 }; x < ROOM_WIDTH; ++x)
				{
					Output::SetCell(x, y, m_Grid[x + y * ROOM_WIDTH]->Symbol());
				}
			}
		}

		bool MoveObject(Object* pObject, int dx, int dy)
		{
			return false;
		}
		
		bool IsWall(const Coord& coord)
		{
			if(!InBounds(coord))
				return true;
			
			return m_Grid[coord.index()]->Wall();
		}
		bool IsHazard(const Coord& coord)
		{
			if(!InBounds(coord))
				return false;
			
			return m_Grid[coord.index()]->Hazard();
		}
		Coord StartPos() const
		{
			return m_StartPos;
		}
		
		void Enter(const Coord& coord)
		{
			auto it{ std::find(m_EndPosList.cbegin(), m_EndPosList.cend(), coord) };
			
			if(it != m_EndPosList.cend())
			{
				m_ReachedEnd = true;
				m_NextRoomIndex = dynamic_cast<EndTile*>(m_Grid[it->index()].get())->RoomIndex();
			}
		}
		
		bool ReachedEnd() const
		{
			return m_ReachedEnd;
		}
		int NextRoomIndex() const
		{
			return m_NextRoomIndex;
		}
		
		static constexpr int WIN_ROOM_INDEX{ -1 };
		
	private:
		static bool InBounds(const Coord& coord)
		{
			return coord.x > 0 && coord.x < ROOM_WIDTH && coord.y >= 0 && coord.y < ROOM_HEIGHT;
		}
		
		std::array<std::unique_ptr<BaseTile>, ROOM_WIDTH * ROOM_HEIGHT> m_Grid{};
		Coord m_StartPos{};
		std::vector<Coord> m_EndPosList{};
		
		bool m_ReachedEnd{ false };
		int m_NextRoomIndex{};
	};
}

#endif
