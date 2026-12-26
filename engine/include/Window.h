#ifndef GAME_WINDOW_H
#define GAME_WINDOW_H

#include <array>
#include <iostream>

#include "Settings.h"

namespace game
{
	template<int Width, int Height>
	class _BaseWindow final
	{
	public:
		_BaseWindow()
		{
			Flush();
		}
		
		void SetCell(int x, int y, char value)
		{
			m_ScreenBuffer[IndexFromCoord(x, y)] = value;
		}
		void Flush()
		{
			std::fill(m_ScreenBuffer.begin(), m_ScreenBuffer.end(), EMPTY_CELL);
		}
		
		void Present() const
		{
			std::cout << m_Message << '\n';
			
			std::cout << '+';
			for(int x{ 0 }; x < Width; ++x)
			{
				std::cout << " -";
			}
			std::cout << " +\n";

			for(int y{ Height - 1 }; y >= 0; --y)
			{
				std::cout << '|';
				for(int x{ 0 }; x < Width; ++x)
				{
					std::cout << ' ' << m_ScreenBuffer[IndexFromCoord(x, y)];
				}
				
				std::cout << " |\n";
			}

			std::cout << '+';
			for(int x{ 0 }; x < Width; ++x)
			{
				std::cout << " -";
			}
			std::cout << " +\n";
		}

		void SetMessage(const std::string& message)
		{
			m_Message = message;
		}

		static constexpr char EMPTY_CELL{ ' ' };
		
	private:
		static bool InBounds(int x, int y, bool throwException = false)
		{
			bool inBounds{ x >= 0 && x < Width && y >= 0 && y < Height };

			if(throwException && !inBounds)
				throw std::runtime_error{"Attempted to access out of bounds of Window"};
			
			return inBounds;
		}
		static int IndexFromCoord(int x, int y)
		{
			InBounds(x, y, true);
			return x + y * Width;
		}

		std::array<char, Width * Height> m_ScreenBuffer{ };
		std::string m_Message{};
	};

	using Window = _BaseWindow<WINDOW_WIDTH, WINDOW_HEIGHT>;
}

#endif
