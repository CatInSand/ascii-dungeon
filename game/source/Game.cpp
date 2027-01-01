#include "Game.h"
// - - - - - - - - - - - - -

#include "Output.h"

#include "Room.h"
#include "Player.h"
#include "MapParser.h"

bool gameOver{ false };
bool win{ false };

std::vector<game::Room> rooms{};

game::Room* pCurrentRoom{ nullptr };

void LoadRoom(int roomIndex)
{
	if(roomIndex == game::Room::WIN_ROOM_INDEX)
	{
		win = true;
		game::Output::SetMessage("Win!");
		return;
	}
	
	pCurrentRoom = &(rooms[roomIndex]);
}

void game::Game::Initialize()
{
	std::vector<game::RoomData> roomDataList{ game::ParseMap("C:/Programming_Projects/ascii-dungeon/game/resources/MapData.txt") };

	for (RoomData& roomData : roomDataList)
	{
		rooms.emplace_back(pCurrentRoom, roomData);
	}

	LoadRoom(0);
}

void game::Game::Update(float elapsedTime)
{
	if(!gameOver && !win)
	{
		pCurrentRoom->Update(elapsedTime);
	
		if(pCurrentRoom->PlayerDied())
		{
			gameOver = true;
			Output::SetMessage("Game Over");
			return;
		}
		
		if(pCurrentRoom->ReachedEnd())
		{
			LoadRoom(pCurrentRoom->NextRoomIndex());
		}
	}
}

void game::Game::Render()
{
	pCurrentRoom->Render();
}

void game::Game::Cleanup()
{
}
