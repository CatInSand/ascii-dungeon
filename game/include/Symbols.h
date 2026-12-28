#ifndef GAME_SYMBOLS_H
#define GAME_SYMBOLS_H

#include <unordered_map>

#include "Tile.h"
#include "Object.h"

namespace game
{
	constexpr std::unordered_map<Tile::Property, char> TILE_SYMBOLS{
		{ Tile::Property::Ground, '_' },
		{ Tile::Property::Wall, 'W' },
		{ Tile::Property::Void, ' ' },
		{ Tile::Property::Spike, '^' },
		{ Tile::Property::Pit, 'U' },
	};
	constexpr std::unordered_map<Object::Type, char> OBJECT_SYMBOLS{
		{ Object::Type::Player, 'P' },
		{ Object::Type::Exit, 'E' },
		{ Object::Type::Rock, 'R' },
	};
}

#endif
