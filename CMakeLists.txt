cmake_minimum_required(VERSION 3.26)
project(game)

# Use C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
	engine/source/main.cpp
	engine/source/Engine.cpp
	engine/source/TerminalMod.cpp
	engine/source/Input.cpp
	engine/source/Output.cpp

	game/source/Game.cpp
	game/source/Object.cpp
	game/source/Room.cpp
	game/source/Tile.cpp
	game/source/MapParser.cpp
)
set(HEADERS
	PUBLIC ./engine/include
	PUBLIC ./game/include
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Add include directories
target_include_directories(${PROJECT_NAME} ${HEADERS})

# Set warning level
if(MSVC)
	target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX)
else()
	target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Werror)
endif()

# Copy resources
add_custom_target(copy_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/game/resources
            ${CMAKE_BINARY_DIR}/game/resources
    COMMENT "Copying resource folder to build directory"
)
