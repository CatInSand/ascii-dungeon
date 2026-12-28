#include <chrono>
#include <thread>

#include "Engine.h"
#include "Input.h"
#include "Output.h"

namespace game
{
	constexpr int MILLI_PER_FRAME{ 100 };
	constexpr std::chrono::milliseconds FRAME_DURATION{ MILLI_PER_FRAME };
}

game::Engine::Engine(const Settings& settings)
	: m_Settings{ settings }
{
}

void game::Engine::Run()
{
	using namespace std::chrono_literals;

	Initialize();
	
	while(!m_Break)
	{	
		std::chrono::time_point frameStart{ std::chrono::high_resolution_clock::now() };
		
		m_Break = Input();
		Update(MILLI_PER_FRAME / 1000.f);
		Render();
		
		std::chrono::time_point frameEnd{ std::chrono::high_resolution_clock::now() };

		std::chrono::milliseconds elapsedTime{ std::chrono::duration_cast<std::chrono::milliseconds>(frameEnd - frameStart) };
		if(elapsedTime < FRAME_DURATION)
		{
			std::this_thread::sleep_for(FRAME_DURATION - elapsedTime);
		}
	}

	Cleanup();
}

void game::Engine::Initialize()
{
	Input::Initialize(m_Settings.inputPath);
	Output::Initialize();

	m_Game.Initialize();
}

bool game::Engine::Input()
{
	Input::Update();

	if (Input::Quit())
		return true;

	return false;
}

void game::Engine::Update(float deltaTime)
{
	m_Game.Update(deltaTime);
}

void game::Engine::Render()
{
	m_Game.Render();

	Output::Present();
}

void game::Engine::Cleanup()
{
	m_Game.Cleanup();
}
