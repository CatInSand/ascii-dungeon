#include "Input.h"

/*#include <unordered_map>
#include <mutex>
#include <stop_token>
#include <thread>
#include <fstream>

namespace game
{
	class InputHandler
	{
	public:
		InputHandler(key_t quitKey, const std::string& inputPath);
		~InputHandler();
		
		void Update();
		
		game::KeyState KeyState(key_t key);
		
		bool Quit();
		
	private:
		void InputMain(std::stop_token stopToken);
		void HandleInput(unsigned short keyCode, int value);
		
		std::unordered_map<key_t, game::KeyState> m_KeyStatesBuffered{};
		const key_t m_QuitKey;
		const std::string m_InputPath;
		std::mutex m_Mutex{};
		std::jthread m_Thread{};
		
		// Mutex protected members
		std::unordered_map<key_t, game::KeyState> m_KeyStates{};
		bool m_Quit{ false };
		
		std::stop_source m_StopSource;
		std::stop_token m_StopToken{ m_StopSource.get_token() };

	};
}


game::InputHandler::InputHandler(game::key_t quitKey, const std::string& inputPath)
	: m_QuitKey{ quitKey }
	, m_InputPath{ inputPath }
{
	m_Thread = std::jthread{ &game::InputHandler::InputMain, this, m_StopToken };
}

game::InputHandler::~InputHandler()
{
	std::unique_lock<std::mutex> lock{ m_Mutex };
	
	m_StopSource.request_stop();
}

void game::InputHandler::Update()
{
	std::unique_lock<std::mutex> lock{ m_Mutex };
	
	for(auto& [key, state] : m_KeyStates)
	{
		// Sync buffered states with actual states
		m_KeyStatesBuffered[key] = state;
		
		// Update actual states for next call
		switch(state)
		{
		case KeyState::DownTF:
			state = KeyState::Down;
			break;
		case KeyState::UpTF:
			state = KeyState::Up;
			break;
		default:
			break;
		}
	}
}

bool game::InputHandler::Quit()
{
	std::unique_lock<std::mutex> lock{ m_Mutex };
	return m_Quit;
}

void game::InputHandler::InputMain(std::stop_token stopToken)
{
	if(std::ifstream inputStream{ m_InputPath, std::ios::binary }; inputStream.is_open())
	{
		while(!stopToken.stop_requested())
		{
			struct input_event e;
			inputStream.read(reinterpret_cast<char*>(&e), sizeof(e));

			if(e.type == EV_KEY)
			{
				if(e.code == m_QuitKey)
				{
					std::unique_lock<std::mutex> lock{ m_Mutex };
					m_Quit = true;
					return;
				}
				
				HandleInput(e.code, e.value);
			}
		}
	}
}

void game::InputHandler::HandleInput(unsigned short keyCode, int value)
{
	game::KeyState keyState{};

	if(value == 0)
	{
		keyState = KeyState::UpTF;
	}
	else if(value == 1)
	{
		keyState = KeyState::DownTF;
	}

	std::unique_lock<std::mutex> lock{ m_Mutex };
	m_KeyStates[keyCode] = keyState;
}

game::KeyState game::InputHandler::KeyState(game::key_t key)
{
	std::unique_lock<std::mutex> lock{ m_Mutex };
	
	if(!m_KeyStatesBuffered.contains(key))
		m_KeyStatesBuffered[key] = KeyState::Up;

	return m_KeyStatesBuffered[key];
}


namespace game
{
	InputHandler& Get(const std::string& inputPath = "")
	{
		static InputHandler singleton{ KEY_Q, inputPath };
		return singleton;
	}
}

void game::Input::Initialize(const std::string& inputPath)
{
	Get(inputPath);
}
void game::Input::Update()
{
	Get().Update();
}
game::KeyState game::Input::KeyState(game::key_t key)
{
	return Get().KeyState(key);
}
bool game::Input::Quit()
{
	return Get().Quit();
}*/

void game::Input::Initialize(const std::string&)
{
}
void game::Input::Update()
{
}
game::KeyState game::Input::KeyState(game::key_t)
{
	return KeyState::Up;
}
bool game::Input::Quit()
{
	return false;
}
