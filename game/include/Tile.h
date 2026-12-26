#ifndef GAME_TILE_H
#define GAME_TILE_H

#include "BaseTile.h"

namespace game
{
	class GroundTile final : public BaseTile
	{
	public:
		GroundTile()
			: BaseTile(false, false, '_')
		{}
		virtual ~GroundTile() = default;
	};

	class StartTile final : public BaseTile
	{
	public:
		StartTile()
			: BaseTile(false, false, '_')
		{}
		virtual ~StartTile() = default;
	};
	
	class EndTile final : public BaseTile
	{
	public:
		EndTile(int roomIndex)
			: BaseTile(false, false, 'E')
			, m_RoomIndex{ roomIndex }
		{}
		virtual ~EndTile() = default;
		
		int RoomIndex() const
		{
			return m_RoomIndex;
		}
		
	private:
		int m_RoomIndex;
	};
	
	class WallTile final : public BaseTile
	{
	public:
		WallTile()
			: BaseTile(true, false, 'W')
		{}
		virtual ~WallTile() = default;
	};

	class VoidTile final : public BaseTile
	{
	public:
		VoidTile()
			: BaseTile(false, true, ' ')
		{}
		virtual ~VoidTile() = default;
	};

	class SpikeTile final : public BaseTile
	{
	public:
		SpikeTile()
			: BaseTile(false, false, '-')
		{}
		virtual ~SpikeTile() = default;

		virtual void Update(float elapsedTime) override
		{
			m_SwapTimer += elapsedTime;
			if(m_SwapTimer >= m_SwapDuration)
			{
				m_SwapTimer = 0.f;
				SwapActive();
			}
		}

		void SwapActive()
		{
			m_Hazard = !m_Hazard;
			m_Symbol = m_Hazard ? '^' : '-';
		}

	private:
		static float m_SwapDuration;
		float m_SwapTimer{ 0.f };
	};

	float SpikeTile::m_SwapDuration{ 2.f };
}

#endif
