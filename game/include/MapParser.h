#ifndef GAME_MAP_PARSER_H
#define GAME_MAP_PARSER_H

#include <string>
#include <vector>

#include "RoomData.h"

namespace game
{
	std::vector<RoomData> ParseMap(const std::string& mapPath);
}

#endif
