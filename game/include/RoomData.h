#ifndef GAME_ROOM_DATA_H
#define GAME_ROOM_DATA_H

#include <array>
#include <vector>

#include "Settings.h"

namespace game
{
	struct RoomData
	{
		int index;
		std::array<char, WINDOW_WIDTH* WINDOW_HEIGHT> grid;
		std::vector<int> roomIndices;
	};
}

#endif
