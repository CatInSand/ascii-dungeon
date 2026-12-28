#ifndef GAME_ROOM_H
#define GAME_ROOM_H

#include <memory>
#include <array>
#include <vector>
#include <algorithm>

#include "Settings.h"

#include "TileTypes.h"
#include "Output.h"
#include "Coord.h"
#include "Object.h"

namespace game
{
	struct RoomData
	{
		std::array<char, WINDOW_WIDTH * WINDOW_HEIGHT> grid;
		int index;
		std::vector<int> roomIndices;
	};
	
	class Player;
	class Room final
	{
	public:
		Room(const RoomData& roomData);
		
		void LoadRoomData(const RoomData& roomData);
		
		std::unique_ptr<BaseTile> TileFromChar(char tileCode, int index, std::vector<int>& roomIndices);
		
		void Update(float elapsedTime);
		void Render();

		bool MoveObject(Object* pObject, int dx, int dy);
		void ExitTriggered(int roomIndex);
		
		bool IsWall(const Coord& coord);
		bool IsHazard(const Coord& coord);
		
		bool PlayerDied() const;
		bool ReachedEnd() const;
		int NextRoomIndex() const;
		
		static constexpr int WIN_ROOM_INDEX{ -1 };
		
	private:
		static bool InBounds(const Coord& coord);
		
		std::array<std::unique_ptr<BaseTile>, WINDOW_WIDTH * WINDOW_HEIGHT> m_Grid{};
		std::vector<Coord> m_EndPosList{};
		std::vector<std::unique_ptr<Object>> m_Objects{};
		std::unique_ptr<Player> m_pPlayer{};
		
		bool m_ReachedEnd{ false };
		int m_NextRoomIndex{};
	};
}

#endif
