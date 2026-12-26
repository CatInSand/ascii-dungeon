#ifndef GAME_UTILS_H
#define GAME_UTILS_H

namespace game
{
	template<typename Tparam, typename Target>
	bool IsClass(Tparam* ptr)
	{
		return dynamic_cast<Target*>(ptr) != nullptr;
	}
}

#endif
