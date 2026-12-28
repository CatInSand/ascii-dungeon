#ifndef GAME_TILE_H
#define GAME_TILE_H

#include "Tile.h"

namespace game
{
	class SpikeTile final : public Tile
	{
	public:
		SpikeTile(float interval = 2.f, bool startAsSpike = true)
			: Tile(startAsSpike ? Property::Spike : Property::Ground)
			, m_SwapInterval{ interval }
		{}
		virtual ~SpikeTile() = default;

		virtual void Update(float elapsedTime) override
		{
			m_SwapTimer += elapsedTime;
			if(m_SwapTimer >= m_SwapInterval)
			{
				m_SwapTimer = 0.f;
				SwapActive();
			}
		}

		void SwapActive()
		{
			if (m_Property == Property::Spike)
			{
				m_Property = Property::Ground;
			}
			else if(m_Property == Property::Ground)
			{
				m_Property = Property::Spike;
			}
		}

	private:
		float m_SwapInterval;
		float m_SwapTimer{};
	};
}

#endif
