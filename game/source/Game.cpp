#include "Game.h"
// - - - - - - - - - - - - -

#include "Output.h"

#include "Room.h"
#include "Player.h"

bool gameOver{ false };
bool win{ false };

std::vector<game::Room> rooms{};

game::RoomData roomData{
	0,
	{ 
	' ',' ',' ',' ',' ',' ',' ','E',' ',' ',' ',' ',' ',' ',' ',' ',
	' ',' ',' ',' ',' ',' ',' ','_',' ',' ',' ',' ',' ',' ',' ',' ',
	' ',' ',' ',' ',' ',' ',' ','_',' ',' ',' ',' ',' ',' ',' ',' ',
	' ',' ',' ',' ',' ',' ',' ','_',' ',' ',' ',' ',' ',' ',' ',' ',
	' ',' ',' ',' ',' ',' ',' ','^',' ',' ',' ',' ',' ',' ',' ',' ',
	' ',' ',' ',' ',' ',' ',' ','_',' ',' ',' ',' ',' ',' ',' ',' ',
	' ',' ',' ',' ',' ',' ',' ','_',' ',' ',' ',' ',' ',' ',' ',' ',
	' ',' ',' ',' ',' ',' ',' ','_',' ',' ',' ',' ',' ',' ',' ',' ',
	' ',' ',' ',' ',' ',' ',' ','S',' ',' ',' ',' ',' ',' ',' ',' '
	},
	{ game::Room::WIN_ROOM_INDEX }
};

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
	rooms.push_back(game::Room{ roomData });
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
