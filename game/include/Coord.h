#ifndef GAME_COORD_H
#define GAME_COORD_H

#include "Settings.h"

namespace game
{
	struct Coord
	{
		Coord(int index = 0)
			: x{ index % WINDOW_WIDTH }
			, y{ index / WINDOW_WIDTH }
		{}

		Coord(int _x, int _y)
			: x{ _x }
			, y{ _y }
		{}

		int x;
		int y;

		int index() const
		{
			return x + y * WINDOW_WIDTH;
		}

		bool operator==(const Coord& other) const
		{
			return x == other.x && y == other.y;
		}
	};
}

#endif