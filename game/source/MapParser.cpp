#include "MapParser.h"

#include <fstream>
#include <iostream>
#include <optional>

#include "Coord.h"

std::string ReadLine(std::ifstream& file, char delim = '\n')
{
	std::string line{};
	std::getline(file, line, delim);

	return line;
}

bool NextLineIs(std::ifstream& file, std::string comparisonString, bool skip = true)
{
	std::streampos startPos{ file.tellg() };

	std::string line{};
	std::getline(file, line);

	if(!skip)
		file.seekg(startPos);

	return line == comparisonString;
}

std::optional<game::RoomData> ParseRoom(std::ifstream& file)
{
	if (!NextLineIs(file, "index:"))
		return {};

	std::string indexString{ ReadLine(file) };

	if (!NextLineIs(file, "/") || !NextLineIs(file, "grid:"))
		return {};

	std::vector<std::string> cellStrings{};
	for (int y{ 0 }; y < game::WINDOW_HEIGHT; ++y)
	{
		for (int x{ 0 }; x < game::WINDOW_WIDTH - 1; ++x)
		{
			cellStrings.push_back(ReadLine(file, ' '));
		}

		cellStrings.push_back(ReadLine(file));
	}

	if (!NextLineIs(file, "/") || !NextLineIs(file, "exitIndex:"))
		return {};

	std::vector<std::string> roomIndexStrings{};
	while (!NextLineIs(file, "/", false))
	{
		roomIndexStrings.push_back(ReadLine(file));
	}

	ReadLine(file); // skip last '/'

	// Create RoomData
	game::RoomData result{};

	result.index = std::stoi(indexString);

	for (int y{ 0 }; y < game::WINDOW_HEIGHT; ++y)
	{
		for (int x{ 0 }; x < game::WINDOW_WIDTH; ++x)
		{
			result.grid[game::Coord{ x, y }.index()] = cellStrings[game::Coord{ x, game::WINDOW_HEIGHT - 1 - y }.index()][0];
		}
	}

	for (std::string& roomIndexString : roomIndexStrings)
	{
		result.roomIndices.push_back(std::stoi(roomIndexString));
	}

	return result;
}

std::vector<game::RoomData> game::ParseMap(const std::string& mapPath)
{
	if (std::ifstream file{ mapPath }; file.is_open())
	{
		std::vector<game::RoomData> result{};

		while (true)
		{
			std::optional<game::RoomData> newRoom{ ParseRoom(file) };

			if (!newRoom.has_value())
				break;

			result.push_back(*std::move(newRoom));
		}

		return result;
	}
	else
	{
		throw std::runtime_error{ "Failed to open map file: " + mapPath + '\n' };
	}
}