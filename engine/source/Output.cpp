#include "Output.h"
#include "Window.h"

game::Window g_Window{};

void game::Output::Initialize()
{
}

void game::Output::SetCell(int x, int y, char value)
{
	g_Window.SetCell(x, y, value);
}

void game::Output::Flush()
{
	g_Window.Flush();
}

void game::Output::Present()
{
	g_Window.Present();
}

void game::Output::SetMessage(const std::string& message)
{
	g_Window.SetMessage(message);
}
