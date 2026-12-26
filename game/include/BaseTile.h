#ifndef GAME_BASE_TILE_H
#define GAME_BASE_TILE_H

namespace game
{
	class BaseTile
	{
	public:
		BaseTile(bool wall, bool hazard, char symbol)
			: m_Wall{ wall }
			, m_Hazard{ hazard }
			, m_Symbol{ symbol }
		{}
		virtual ~BaseTile() = default;
		
		virtual void Start()
		{}
		virtual void Update(float /*elapsedTime*/)
		{}
		virtual void OnEnter()
		{}
		
		bool Wall() const
		{
			return m_Wall;
		}
		bool Hazard() const
		{
			return m_Hazard;
		}
		char Symbol() const
		{
			return m_Symbol;
		}
		
	protected:
		bool m_Wall;
		bool m_Hazard;
		char m_Symbol;
	};
}

#endif
